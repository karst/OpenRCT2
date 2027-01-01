/*****************************************************************************
 * Copyright (c) 2014-2027 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "EighthTurnUp60.h"

namespace OpenRCT2
{
    const TrackPieceBoundingBoxes<kEighthTurnUp60SequenceCount, 1> kLeftEighthToDiagUp60BoundingBoxes = { {
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } } } },
            { { { { 0, 0, 0 }, { 32, 16, 3 } } } },
            { { { { 0, 16, 0 }, { 16, 16, 2 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 16, 16, 0 }, { 16, 16, 2 } } } },
        } },
        { {
            { { { { 6, 0, 96 }, { 20, 32, 1 } } } },
            { { { { 0, 0, 96 }, { 16, 32, 1 } } } },
            { { { { 16, 16, 0 }, { 16, 16, 2 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 16, 0, 0 }, { 16, 16, 2 } } } },
        } },
        { {
            { { { { 0, 6, 96 }, { 32, 20, 1 } } } },
            { { { { 0, 16, 96 }, { 32, 16, 1 } } } },
            { { { { 16, 0, 96 }, { 16, 16, 2 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 0, 0, 96 }, { 16, 16, 2 } } } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } } } },
            { { { { 16, 0, 0 }, { 16, 32, 3 } } } },
            { { { { 0, 0, 0 }, { 16, 16, 2 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 0, 16, 0 }, { 16, 16, 2 } } } },
        } },
    } };

    const TrackPieceBoundingBoxes<kEighthTurnUp60SequenceCount, 1>
        kRightEighthToDiagUp60BoundingBoxes = flipTrackSequenceBoundBoxesXAxis(kLeftEighthToDiagUp60BoundingBoxes);

    const TrackPieceBoundingBoxes<kEighthTurnUp60SequenceCount, 1> kLeftEighthToOrthogonalUp60BoundingBoxes = { {
        { {
            { { { { 0, 16, 0 }, { 16, 16, 3 } } } },
            { { { { 16, 16, 0 }, { 16, 16, 3 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 0, 0, 0 }, { 32, 16, 3 } } } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } } } },
        } },
        { {
            { { { { 16, 16, 56 }, { 16, 16, 1 } } } },
            { { { { 16, 0, 120 }, { 16, 16, 1 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 0, 0, 88 }, { 16, 32, 1 } } } },
            { { { { 6, 2, 84 }, { 20, 28, 1 } } } },
        } },
        { {
            { { { { 16, 0, 0 }, { 16, 16, 3 } } } },
            { { { { 0, 0, 0 }, { 16, 16, 3 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 0, 16, 0 }, { 32, 16, 3 } } } },
            { { { { 2, 6, 84 }, { 28, 20, 1 } } } },
        } },
        { {
            { { { { 0, 0, 0 }, { 16, 16, 3 } } } },
            { { { { 0, 16, 0 }, { 16, 16, 3 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 16, 0, 0 }, { 16, 32, 3 } } } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } } } },
        } },
    } };

    const TrackPieceBoundingBoxes<kEighthTurnUp60SequenceCount, 1> kRightEighthToOrthogonalUp60BoundingBoxes = { {
        { {
            { { { { 0, 16, 0 }, { 16, 16, 3 } } } },
            { { { { 0, 0, 0 }, { 16, 16, 3 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 16, 0, 0 }, { 16, 32, 3 } } } },
            { { { { 6, 2, 84 }, { 20, 28, 1 } } } },
        } },
        { {
            { { { { 16, 16, 56 }, { 16, 16, 1 } } } },
            { { { { 0, 16, 120 }, { 16, 16, 1 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 0, 0, 88 }, { 32, 16, 1 } } } },
            { { { { 2, 6, 84 }, { 28, 20, 1 } } } },
        } },
        { {
            { { { { 16, 0, 0 }, { 16, 16, 3 } } } },
            { { { { 16, 16, 0 }, { 16, 16, 3 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 0, 0, 0 }, { 16, 32, 3 } } } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } } } },
        } },
        { {
            { { { { 0, 0, 0 }, { 16, 16, 3 } } } },
            { { { { 16, 0, 0 }, { 16, 16, 3 } } } },
            { { kBoundingBoxUnimplemented } },
            { { { { 0, 16, 0 }, { 32, 16, 3 } } } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } } } },
        } },
    } };
} // namespace OpenRCT2
