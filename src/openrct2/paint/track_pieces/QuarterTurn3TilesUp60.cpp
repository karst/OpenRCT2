/*****************************************************************************
 * Copyright (c) 2014-2027 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "QuarterTurn3TilesUp60.h"

namespace OpenRCT2
{
    const TrackPieceBoundingBoxes<kQuarterTurn3TilesUp60SequenceCount, 2> kLeftQuarterTurn3TilesUp60BoundingBoxes = { {
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 96 }, { 20, 32, 1 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 0, 6, 96 }, { 32, 20, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 112 }, { 20, 32, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 112 }, { 32, 20, 1 } } } },
        } },
    } };

    const TrackPieceBoundingBoxes<kQuarterTurn3TilesUp60SequenceCount, 2>
        kRightQuarterTurn3TilesUp60BoundingBoxes = flipTrackSequenceBoundBoxesXAxis(kLeftQuarterTurn3TilesUp60BoundingBoxes);
} // namespace OpenRCT2
