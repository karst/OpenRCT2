#!/usr/bin/env python3
"""
Renders the sample track attachments with Blender and packs them into .parkobj files.

Usage: pip install bpy numpy pillow; python generate.py [output directory]

Coordinates are the game's own: 32 units per tile, height 0 is the top of the rails.
track.json holds the tiles and the vehicle path of every supported track piece.
"""

import json
import math
import os
import sys
import tempfile
import zipfile

import bpy
import numpy as np
from mathutils import Matrix, Vector
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
OUTPUT = sys.argv[1] if len(sys.argv) > 1 else HERE
TRACK = json.load(open(os.path.join(HERE, "track.json")))

SIDES = {"left": 1, "right": -1}
SUPERSAMPLING = 4
CELL_WIDTH, CELL_HEIGHT = 112, 96
ORIGIN_X, ORIGIN_Y = 56, 46
Z_SCALE = 1 / (math.sqrt(2) * math.cos(math.radians(30)))

PRIMARY, SECONDARY, GREY = (1, 0, 0), (0, 1, 0), (0, 0, 1)
RAMPS = {0: list(range(243, 255)), 1: list(range(202, 214)), 2: list(range(11, 22))}


class Path:
    """Smooth centre line through the vehicle positions of a track piece."""

    def __init__(self, piece):
        raw = np.array(piece["path"][0], float)
        start_dir, end_dir = self.heading(raw[6] - raw[0]), self.heading(raw[-1] - raw[-7])
        start, end = self.snap(raw[0], -start_dir), self.snap(raw[-1], end_dir)
        start_slope, end_slope = self.slope(raw[:9]), self.slope(raw[-9:])
        start[2] = round(raw[0][2] / 8) * 8
        end[2] = round(raw[-1][2] / 8) * 8

        steps = np.arange(1, 25)[:, None]
        before = start - steps[::-1] * np.append(start_dir, start_slope)
        after = end + steps * np.append(end_dir, end_slope)
        points = self.resample(np.vstack([before, start, raw[3:-3], end, after]), 0.5)
        kernel = np.exp(-0.5 * (np.arange(-24, 25) / 8) ** 2)
        points = np.stack([np.convolve(points[:, i], kernel / kernel.sum(), "valid") for i in range(3)], 1)

        first = np.argmin(np.linalg.norm(points[:, :2] - start[:2], axis=1))
        last = np.argmin(np.linalg.norm(points[:, :2] - end[:2], axis=1))
        points = points[first : last + 1]
        points[0], points[-1] = start, end
        self.points = points
        self.s = np.append(0, np.cumsum(np.linalg.norm(np.diff(points[:, :2], axis=0), axis=1)))
        self.length = self.s[-1]
        self.start_dir, self.end_dir = start_dir, end_dir

    @staticmethod
    def heading(delta):
        angle = round(math.atan2(delta[1], delta[0]) / (math.pi / 4)) * math.pi / 4
        return np.array([math.cos(angle), math.sin(angle)])

    @staticmethod
    def snap(point, direction):
        result = point.copy()
        if abs(direction[0] * direction[1]) > 0.1:
            result[:2] = np.round((point[:2] - 16) / 32) * 32 + 16
        else:
            axis = 0 if abs(direction[0]) > 0.5 else 1
            result[axis] = round(point[axis] / 32) * 32
            result[1 - axis] = round((point[1 - axis] - 16) / 32) * 32 + 16
        return result

    @staticmethod
    def slope(points):
        run = np.linalg.norm(points[-1][:2] - points[0][:2])
        return round((points[-1][2] - points[0][2]) / run * 2) / 2

    @staticmethod
    def resample(points, step):
        s = np.append(0, np.cumsum(np.linalg.norm(np.diff(points[:, :2], axis=0), axis=1)))
        keep = np.append(True, np.diff(s) > 0)
        at = np.arange(0, s[-1], step)
        return np.stack([np.interp(at, s[keep], points[keep, i]) for i in range(3)], 1)

    def at(self, s):
        return np.array([np.interp(s, self.s, self.points[:, i]) for i in range(3)])

    def left(self, s):
        if s <= 1:
            tangent = self.start_dir
        elif s >= self.length - 1:
            tangent = self.end_dir
        else:
            tangent = (self.at(s + 0.75) - self.at(s - 0.75))[:2]
            tangent = tangent / np.linalg.norm(tangent)
        return np.array([-tangent[1], tangent[0]])

    def offset(self, s, u, z):
        point = self.at(s)
        point[:2] += self.left(s) * u
        point[2] += z
        return point


class Model:
    """Collects solid parts per tile of a track piece."""

    def __init__(self, piece, side):
        self.piece = piece
        self.path = Path(piece)
        self.sign = SIDES[side]
        self.tiles = np.array([t[:2] for t in piece["seq"]], float) + 16
        self.parts = [[] for _ in self.tiles]

    def point(self, s, u, z):
        return self.path.offset(s, u * self.sign, z)

    def tile_of(self, point):
        distance = np.abs(self.tiles - point[:2]).max(axis=1)
        return int(np.argmin(np.round(distance, 2)))

    def add(self, corners, colour, layer=0, brightness=1.0):
        corners = np.array(corners)
        tile = self.tile_of(corners.mean(axis=0))
        self.parts[tile].append((corners, colour, layer, brightness))
        return tile

    def beam(self, a, b, size, colour):
        a, b = np.array(a, float), np.array(b, float)
        direction = (b - a) / np.linalg.norm(b - a)
        reference = np.array([0, 0, 1.0]) if abs(direction[2]) < 0.9 else np.array([1.0, 0, 0])
        w = np.cross(direction, reference)
        w = w / np.linalg.norm(w) * size / 2
        h = np.cross(w, direction)
        h = h / np.linalg.norm(h) * size / 2
        self.add([p + i * w + j * h for p in (a, b) for i, j in ((-1, -1), (1, -1), (1, 1), (-1, 1))], colour)

    def slab(self, s0, s1, u0, u1, z0, z1, thickness, colour, layer=0, brightness=1.0):
        tops = [self.point(s0, u0, z0), self.point(s0, u1, z0), self.point(s1, u1, z1), self.point(s1, u0, z1)]
        down = np.array([0, 0, thickness])
        corners = [tops[0], tops[1], tops[1] - down, tops[0] - down, tops[3], tops[2], tops[2] - down, tops[3] - down]
        self.add(corners, colour, layer, brightness)

    def spans(self, step):
        edges = np.linspace(0, self.path.length, max(1, round(self.path.length / step)) + 1)
        for a, b in zip(edges, edges[1:]):
            yield a, min(b + 0.15, self.path.length)

    def spread(self, spacing):
        count = max(1, round(self.path.length / spacing))
        return [(i + 0.5) * self.path.length / count for i in range(count)]

    def run(self, u, z, size, colour):
        for a, b in self.spans(2):
            self.beam(self.point(a, u, z), self.point(b, u, z), size, colour)


def build_catwalk(piece, side):
    model = Model(piece, side)
    path, deck, inner, outer = model.path, -1.0, 8.5, 14.0
    for index, (a, b) in enumerate(model.spans(4)):
        height = path.at((a + b) / 2)[2]
        z0, z1 = deck + height - path.at(a)[2], deck + height - path.at(b)[2]
        model.slab(a, b, inner, outer, z0, z1, 0.7, GREY, brightness=1.0 if index % 2 else 0.8)
    model.run(inner, deck - 0.9, 1.1, PRIMARY)
    model.run(outer + 0.3, deck - 0.9, 1.1, PRIMARY)
    model.run(outer + 0.3, deck + 5.5, 0.8, PRIMARY)
    model.run(outer + 0.3, deck + 10.5, 1.0, PRIMARY)
    for s in model.spread(8):
        model.beam(model.point(s, outer + 0.3, deck - 1), model.point(s, outer + 0.3, deck + 10.5), 0.9, PRIMARY)
    for s in model.spread(16):
        model.beam(model.point(s, 2, deck - 2), model.point(s, outer, deck - 1.5), 1.2, PRIMARY)
        model.beam(model.point(s, 2, deck - 6), model.point(s, outer - 1, deck - 1.5), 1.0, PRIMARY)
    return model


def build_netting(piece, side):
    model = Model(piece, side)
    root, knee, edge = (4.5, -1.5), (9.5, 0.5), (14.3, 7.0)
    for a, b in model.spans(2):
        for lower, upper in ((root, knee), (knee, edge)):
            corners = [model.point(s, *p) for s in (a, b) for p in (lower, upper)]
            corners = [corners[0], corners[1], corners[3], corners[2]]
            model.add(corners + [c - np.array([0, 0, 0.05]) for c in corners], SECONDARY, 1)
    model.run(edge[0], edge[1], 0.9, GREY)
    model.run(root[0], root[1], 0.8, GREY)
    for s in model.spread(16):
        model.beam(model.point(s, 2, root[1] - 0.5), model.point(s, knee[0], knee[1] - 0.6), 1.1, GREY)
        model.beam(model.point(s, knee[0], knee[1] - 0.6), model.point(s, edge[0], edge[1]), 1.1, GREY)
        model.beam(model.point(s, 2, root[1] - 4), model.point(s, knee[0] + 1, knee[1] + 0.8), 0.9, GREY)
    return model


def rotate(points, direction):
    """Same as CoordsXY::rotate, around the centre of the tile."""
    result = np.array(points, float)
    x, y = result[:, 0] - 16, result[:, 1] - 16
    for _ in range(direction):
        x, y = y, -x
    result[:, 0], result[:, 1] = x + 16, y + 16
    return result


FACES = [(0, 1, 2, 3), (7, 6, 5, 4), (0, 4, 5, 1), (1, 5, 6, 2), (2, 6, 7, 3), (3, 7, 4, 0)]
RIGHT = np.array([-1, 1, 0]) / math.sqrt(2)
FORWARD = -np.array([math.cos(math.radians(30)) / math.sqrt(2)] * 2 + [math.sin(math.radians(30))])
UP = np.cross(RIGHT, FORWARD)


def setup_scene():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene = bpy.context.scene
    scene.render.engine = "CYCLES"
    scene.cycles.device = "CPU"
    scene.cycles.samples = 12
    scene.cycles.use_denoising = False
    scene.cycles.max_bounces = 0
    scene.cycles.filter_width = 0.01
    scene.render.film_transparent = True
    scene.render.resolution_percentage = 100
    scene.render.image_settings.file_format = "PNG"
    scene.render.image_settings.color_mode = "RGBA"
    scene.view_settings.view_transform = "Raw"

    scene.world = bpy.data.worlds.new("Sky")
    scene.world.use_nodes = True
    background = next(n for n in scene.world.node_tree.nodes if n.type == "BACKGROUND")
    background.inputs["Color"].default_value = (1, 1, 1, 1)
    background.inputs["Strength"].default_value = 0.35

    camera = bpy.data.objects.new("Camera", bpy.data.cameras.new("Camera"))
    camera.data.type = "ORTHO"
    camera.data.clip_end = 100000
    basis = Matrix([list(RIGHT), list(UP), list(-FORWARD)]).transposed()
    camera.matrix_world = Matrix.Translation(-FORWARD * 5000) @ basis.to_4x4()
    scene.collection.objects.link(camera)
    scene.camera = camera

    sun = bpy.data.objects.new("Sun", bpy.data.lights.new("Sun", "SUN"))
    sun.data.energy = 2.6
    sun.data.angle = 0.05
    source = Vector((0.9, -0.35, 1.2))
    sun.rotation_euler = source.to_track_quat("Z", "Y").to_euler()
    scene.collection.objects.link(sun)
    return scene


def material(colour, brightness):
    name = "RGB"[colour.index(1)] + f"{brightness:.2f}"
    if name in bpy.data.materials:
        return bpy.data.materials[name]
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    nodes = mat.node_tree.nodes
    nodes.clear()
    diffuse = nodes.new("ShaderNodeBsdfDiffuse")
    diffuse.inputs["Color"].default_value = [c * 0.8 * brightness for c in colour] + [1]
    output = nodes.new("ShaderNodeOutputMaterial")
    mat.node_tree.links.new(diffuse.outputs[0], output.inputs[0])
    return mat


def render(scene, name, cells, columns, layer):
    """cells is a list of part lists, already rotated and relative to their own tile."""
    rows = math.ceil(len(cells) / columns)
    width, height = columns * CELL_WIDTH, rows * CELL_HEIGHT
    collection = bpy.data.collections.new(f"{name} {layer}")
    scene.collection.children.link(collection)

    for index, parts in enumerate(cells):
        dx = (index % columns) * CELL_WIDTH + ORIGIN_X - width / 2
        dy = height / 2 - ((index // columns) * CELL_HEIGHT + ORIGIN_Y)
        shift = (RIGHT * dx + UP * dy) / math.sqrt(2)
        vertices, faces, slots, materials = [], [], [], []
        for corners, colour, part_layer, brightness in parts:
            if part_layer != layer:
                continue
            mat = material(colour, brightness)
            if mat not in materials:
                materials.append(mat)
            base = len(vertices)
            scaled = corners * np.array([1, 1, Z_SCALE]) + shift
            vertices += [tuple(v) for v in scaled]
            faces += [tuple(base + i for i in f) for f in FACES]
            slots += [materials.index(mat)] * len(FACES)
        if not vertices:
            continue
        mesh = bpy.data.meshes.new(f"{name} {index}")
        mesh.from_pydata(vertices, [], faces)
        for mat in materials:
            mesh.materials.append(mat)
        mesh.polygons.foreach_set("material_index", slots)
        bpy_object = bpy.data.objects.new(mesh.name, mesh)
        collection.objects.link(bpy_object)

    scene.render.resolution_x = width * SUPERSAMPLING
    scene.render.resolution_y = height * SUPERSAMPLING
    scene.camera.data.ortho_scale = max(width, height) / math.sqrt(2)
    scene.render.filepath = os.path.join(tempfile.gettempdir(), "track_attachment.png")
    bpy.ops.render.render(write_still=True)
    image = np.asarray(Image.open(scene.render.filepath).convert("RGBA"), float) / 255
    collection.hide_render = True
    image = image.reshape(height, SUPERSAMPLING, width, SUPERSAMPLING, 4)
    alpha = image[..., 3:].mean(axis=(1, 3))
    colour = (image[..., :3] * image[..., 3:]).mean(axis=(1, 3))
    return colour, alpha[..., 0]


def quantise(colour, alpha, threshold):
    channel = colour.argmax(axis=2)
    light = np.where(alpha > 0, colour.sum(axis=2) / np.maximum(alpha, 1e-6), 0)
    result = np.zeros(alpha.shape, np.uint8)
    for index, ramp in RAMPS.items():
        shade = np.clip(light / 0.85, 0, 1) * (len(ramp) - 1)
        result = np.where((alpha >= threshold) & (channel == index), np.array(ramp)[np.round(shade).astype(int)], result)
    return result.astype(np.uint8)


def draw_net(pixels, net):
    """Two-pixel-wide diamonds that repeat every 8 pixels, so that the pattern continues on the next tile."""
    y, x = np.mgrid[0 : pixels.shape[0], 0 : pixels.shape[1]]
    x, y = x % CELL_WIDTH - ORIGIN_X, y % CELL_HEIGHT - ORIGIN_Y
    pattern = ((x + 2 * y) % 8 < 2) | ((x - 2 * y) % 8 < 2)
    return np.where((pixels == 0) & (net > 0) & pattern, net, pixels)


def bound_box(points, normal):
    low, high, mean = points.min(axis=0), points.max(axis=0), points.mean(axis=0)
    in_front = normal.sum() > 0
    for axis in (0, 1):
        if abs(normal[axis]) > 0.35:
            if in_front:
                low[axis] = mean[axis]
            else:
                high[axis] = mean[axis]
    low[:2], high[:2] = np.clip(np.floor(low[:2]), 0, 31), np.clip(np.ceil(high[:2]), 1, 32)
    size = np.maximum(high - low, 1)
    if in_front:
        return [int(low[0]), int(low[1]), 0, int(size[0]), int(size[1]), max(1, math.ceil(high[2]))]
    return [int(low[0]), int(low[1]), -3, int(size[0]), int(size[1]), 1]


def drawn_over(a, b):
    """Same as CheckBoundingBox in Paint.cpp, for arrays of low and high corners."""
    (a_low, a_high), (b_low, b_high) = a, b
    return (a_high >= b_low).all(axis=-1) & ~(a_low < b_high).all(axis=-1)


def side_direction(path, sign):
    """Per point of the path: 1 when the attachment is nearer to the viewer than the train, -1 when further away."""
    tangent = np.gradient(path[:, :2], axis=0)
    tangent = tangent / np.linalg.norm(tangent, axis=1)[:, None]
    depth = (tangent[:, 0] - tangent[:, 1]) * sign
    return np.where(np.abs(depth) < 0.35, 0, np.sign(depth))


def fit_box(box, sprite, path, sign):
    """Finds the box closest to the given one that sorts correctly with a train at every point of the path."""
    pixels, offset_x, offset_y = sprite
    side = side_direction(path, sign)
    screen_x, screen_y = path[:, 1] - path[:, 0], (path[:, 0] + path[:, 1]) / 2 - path[:, 2]
    visible = (screen_x > offset_x - 9) & (screen_x < offset_x + pixels.shape[1] + 9) & (side != 0)
    visible &= (screen_y > offset_y - 5) & (screen_y < offset_y + pixels.shape[0] + 12)
    centres = path[visible]
    if len(centres) == 0:
        return box

    trains = [(centres - [size, size, -1], centres + [size, size, 12]) for size in (3, 5)]
    train = tuple(np.vstack(corner)[None] for corner in zip(*trains))
    in_front = np.tile(side[visible] > 0, 2)
    height = box[2] + box[5] if box[2] == 0 else 16
    edges = [(a, b) for a in range(0, 32, 4) for b in range(a + 4, 36, 4)]
    options = [box] + [
        [x0, y0, z, x1 - x0, y1 - y0, length]
        for z, length in ((-3, 1), (0, height))
        for x0, x1 in edges
        for y0, y1 in edges
    ]
    options = np.array(options, float)[:, None]
    attachment = options[..., :3], options[..., :3] + options[..., 3:] - [1, 1, 0]

    above, below = drawn_over(attachment, train), drawn_over(train, attachment)
    correct = np.where(in_front, above & ~below, below & ~above)
    distance = np.abs(attachment[0] - attachment[0][0]) + np.abs(attachment[1] - attachment[1][0])
    score = (~correct).sum(axis=1) * 1000 + distance.sum(axis=(1, 2))
    return [int(v) for v in options[np.argmin(score), 0]]


def generate(identifier, build, properties, strings, patterned):
    scene = setup_scene()
    palette = [c for rgb in TRACK["palette"] for c in rgb]
    sprites, boxes = [], []

    def finish(name, cells, columns):
        solid = quantise(*render(scene, name, cells, columns, 0), 0.35)
        if patterned:
            net = quantise(*render(scene, name, cells, columns, 1), 0.35)
            solid = draw_net(solid, net)
        for index in range(len(cells)):
            top, left = (index // columns) * CELL_HEIGHT, (index % columns) * CELL_WIDTH
            cell = solid[top : top + CELL_HEIGHT, left : left + CELL_WIDTH]
            ys, xs = np.nonzero(cell)
            if len(xs) == 0:
                yield None
                continue
            x0, y0 = xs.min(), ys.min()
            yield cell[y0 : ys.max() + 1, x0 : xs.max() + 1], int(x0 - ORIGIN_X), int(y0 - ORIGIN_Y)

    flat = TRACK["pieces"][0]
    preview = [p for side in SIDES for p in build(flat, side).parts[0]]
    pixels, x, y = next(finish("preview", [preview], 1))
    sprites.append((pixels, -(pixels.shape[1] // 2), -(pixels.shape[0] // 2)))

    for piece in TRACK["pieces"]:
        models = [build(piece, side) for side in SIDES]
        cells, piece_boxes, rails = [], [], []
        for sequence, tile in enumerate(piece["seq"]):
            for direction in range(4):
                for model in models:
                    parts = [
                        (rotate(c - np.array([tile[0], tile[1], 0]), direction), *rest)
                        for c, *rest in model.parts[sequence]
                    ]
                    cells.append(parts)
                    rail = rotate(model.path.points - np.array([tile[0], tile[1], 0]), direction)
                    rails.append((rail[::2], model.sign))
                    if not parts:
                        piece_boxes.append([0] * 6)
                        continue
                    points = np.vstack([p[0] for p in parts])
                    centre = points[:, :2].mean(axis=0)
                    nearest = rail[np.argmin(np.linalg.norm(rail[:, :2] - centre, axis=1)), :2]
                    normal = (centre - nearest) / max(np.linalg.norm(centre - nearest), 1e-6)
                    piece_boxes.append(bound_box(points, normal))
        for sprite, box, (rail, sign) in zip(finish(piece["name"], cells, 8), piece_boxes, rails):
            sprites.append(sprite or (np.zeros((1, 1), np.uint8), 0, 0))
            boxes.append(fit_box(box, sprite, rail, sign) if sprite else [0] * 6)
        print(identifier, piece["name"], flush=True)

    sheet_width, x, y, row = 1024, 0, 0, 0
    images, places = [], []
    for pixels, offset_x, offset_y in sprites:
        height, width = pixels.shape
        if x + width > sheet_width:
            x, y, row = 0, y + row, 0
        places.append((x, y))
        images.append({
            "path": "images/sprites.png", "x": offset_x, "y": offset_y, "palette": "keep",
            "srcX": x, "srcY": y, "srcWidth": width, "srcHeight": height,
        })
        x, row = x + width, max(row, height)
    sheet = np.zeros((y + row, sheet_width), np.uint8)
    for (pixels, *_), (x, y) in zip(sprites, places):
        sheet[y : y + pixels.shape[0], x : x + pixels.shape[1]] = pixels

    root = {
        "id": identifier,
        "authors": ["karst"],
        "version": "0.1",
        "sourceGame": "custom",
        "objectType": "track_attachment",
        "properties": {**properties, "trackPieces": [p["name"] for p in TRACK["pieces"]], "boundBoxes": boxes},
        "images": images,
        "strings": strings,
    }

    os.makedirs(OUTPUT, exist_ok=True)
    png = os.path.join(tempfile.gettempdir(), "sprites.png")
    image = Image.fromarray(sheet, "P")
    image.putpalette(palette)
    image.save(png, transparency=0)
    with zipfile.ZipFile(os.path.join(OUTPUT, identifier + ".parkobj"), "w", zipfile.ZIP_DEFLATED) as archive:
        archive.writestr("object.json", json.dumps(root))
        archive.write(png, "images/sprites.png")
    for collection in bpy.data.collections:
        collection.hide_render = collection.hide_viewport = not collection.name.startswith("leftQuarterTurn5Tiles")
    bpy.ops.wm.save_as_mainfile(filepath=os.path.join(OUTPUT, identifier + ".blend"), compress=True)


if __name__ == "__main__":
    generate(
        "openrct2.track_attachment.catwalk", build_catwalk, {"price": 12, "cursor": "CURSOR_FENCE_DOWN"},
        {"name": {"en-GB": "Catwalk"}}, False,
    )
    generate(
        "openrct2.track_attachment.safety_netting", build_netting, {"price": 8, "cursor": "CURSOR_FENCE_DOWN"},
        {"name": {"en-GB": "Safety Netting"}}, True,
    )
