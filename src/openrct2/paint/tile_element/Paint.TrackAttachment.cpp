/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "Paint.TrackAttachment.h"

#include "../../interface/Viewport.h"
#include "../../object/ObjectEntryManager.h"
#include "../../object/TrackAttachmentEntry.h"
#include "../../object/TrackAttachmentObject.h"
#include "../../ride/RideData.h"
#include "../../ride/TrackData.h"
#include "../../ride/ted/TrackElementDescriptor.h"
#include "../../world/Scenery.h"
#include "../../world/tile_element/TrackElement.h"
#include "../Boundbox.h"
#include "../Paint.h"

using namespace OpenRCT2;
using namespace OpenRCT2::TrackMetadata;

static bool IsPartOfGhostPiece(const PaintSession& session, const TrackElement& trackElement)
{
    const auto& ghost = gTrackAttachmentGhost;
    if (ghost.entryIndex == kObjectEntryIndexNull || trackElement.isGhost() || trackElement.getTrackType() != ghost.trackType
        || trackElement.getDirection() != ghost.origin.direction)
    {
        return false;
    }

    const auto& ted = GetTrackElementDescriptor(ghost.trackType);
    const auto sequence = trackElement.getSequenceIndex();
    if (sequence >= ted.sequenceData.numSequences)
        return false;

    const auto& firstBlock = ted.sequenceData.sequences[0].clearance;
    const auto& block = ted.sequenceData.sequences[sequence].clearance;
    const auto offset = CoordsXY{ block.x, block.y }.rotate(ghost.origin.direction);
    const auto expected = CoordsXYZ{ ghost.origin.x + offset.x, ghost.origin.y + offset.y,
                                     ghost.origin.z - firstBlock.z + block.z };
    return CoordsXYZ{ session.MapPosition, trackElement.getBaseZ() } == expected;
}

void PaintTrackAttachment(PaintSession& session, Direction direction, int32_t height, const TrackElement& trackElement)
{
    auto entryIndex = trackElement.getAttachmentEntryIndex();
    auto sides = trackElement.getAttachmentSides();
    auto imageTemplate = session.SupportColours;

    const bool isGhost = IsPartOfGhostPiece(session, trackElement);
    if (isGhost)
    {
        entryIndex = gTrackAttachmentGhost.entryIndex;
        sides = gTrackAttachmentGhost.sides;
        imageTemplate = ConstructionMarker;
    }

    if (sides.isEmpty())
        return;

    const auto* attachmentEntry = ObjectEntryManager::GetObjectEntry<TrackAttachmentEntry>(entryIndex);
    // Can be null if the object is not loaded.
    if (attachmentEntry == nullptr)
        return;

    const auto* piece = attachmentEntry->getPiece(trackElement.getTrackType());
    const auto sequence = trackElement.getSequenceIndex();
    if (piece == nullptr || sequence >= piece->numSequences)
        return;

    const auto attachmentHeight = height + GetRideTypeDescriptor(trackElement.getRideType()).Heights.VehicleZOffset;
    const auto previousInteractionType = session.InteractionType;
    session.InteractionType = isGhost || trackElement.isGhost() ? ViewportInteractionItem::none
                                                                : ViewportInteractionItem::trackAttachment;

    for (const auto side : { TrackAttachmentSide::left, TrackAttachmentSide::right })
    {
        if (!sides.has(side))
            continue;

        const auto sprite = piece->firstSprite + (sequence * kNumOrthogonalDirections + direction) * kNumTrackAttachmentSides
            + EnumValue(side);
        const auto& boundBox = attachmentEntry->boundBoxes[sprite];
        if (boundBox.length.x == 0)
            continue;

        const auto imageIndex = attachmentEntry->image + TrackAttachmentObject::kSpritesStart + sprite;
        PaintAddImageAsParentHeight(
            session, imageTemplate.WithIndex(imageIndex), attachmentHeight, { 0, 0, 0 }, { boundBox.offset, boundBox.length });
    }

    session.InteractionType = previousInteractionType;
}
