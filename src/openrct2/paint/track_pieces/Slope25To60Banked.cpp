/*****************************************************************************
 * Copyright (c) 2014-2027 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "Slope25To60Banked.h"

namespace OpenRCT2
{
    const TrackPieceBoundingBoxes<kSlope25To60BankedSequenceCount, 2> kLeftBankedUp25ToUp60BoundingBoxes = { {
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 31, 0, 0 }, { 1, 32, 58 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 31, 0 }, { 32, 1, 58 } } } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
        } },
    } };

    const TrackPieceBoundingBoxes<kSlope25To60BankedSequenceCount, 2>
        kRightBankedUp25ToUp60BoundingBoxes = flipTrackSequenceBoundBoxesXAxis(kLeftBankedUp25ToUp60BoundingBoxes);

    const TrackPieceBoundingBoxes<kSlope25To60BankedSequenceCount, 2> kUp60ToLeftBankedUp25BoundingBoxes = { {
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 31, 0, 0 }, { 1, 32, 58 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 31, 0 }, { 32, 1, 58 } } } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
        } },
    } };

    const TrackPieceBoundingBoxes<kSlope25To60BankedSequenceCount, 2>
        kUp60ToRightBankedUp25BoundingBoxes = flipTrackSequenceBoundBoxesXAxis(kUp60ToLeftBankedUp25BoundingBoxes);
} // namespace OpenRCT2
