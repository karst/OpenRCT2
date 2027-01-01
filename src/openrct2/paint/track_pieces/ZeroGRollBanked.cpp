/*****************************************************************************
 * Copyright (c) 2014-2027 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "ZeroGRollBanked.h"

namespace OpenRCT2
{
    const TrackPieceBoundingBoxes<kZeroGRollBankedSequenceCount, 2> kLeftZeroGRollUpBankedBoundingBoxes = { {
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 32 }, { 32, 20, 1 } } } },
            { { { { 0, 6, 32 }, { 32, 20, 1 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 32 }, { 40, 20, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 31, 0, 0 }, { 1, 40, 32 } } } },
            { { { { 6, 0, 32 }, { 20, 40, 1 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 32 }, { 20, 32, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 36 }, { 32, 20, 0 } } } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 31 }, { 20, 32, 0 } } } },
        } },
    } };

    const TrackPieceBoundingBoxes<kZeroGRollBankedSequenceCount, 2> kLeftZeroGRollUpBankedBoundingBoxesSingleRail = { {
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 28 }, { 32, 20, 1 } } } },
            { { { { 0, 6, 28 }, { 32, 20, 1 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 28 }, { 40, 20, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 31, 0, 0 }, { 1, 40, 32 } } } },
            { { { { 6, 0, 28 }, { 20, 40, 1 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 28 }, { 20, 32, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 33 }, { 32, 20, 0 } } } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 33 }, { 20, 32, 0 } } } },
        } },
    } };

    const TrackPieceBoundingBoxes<kZeroGRollBankedSequenceCount, 2> kRightZeroGRollUpBankedBoundingBoxes = { {
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 36 }, { 32, 20, 0 } } } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 36 }, { 20, 32, 0 } } } },
        } },
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 31, 0 }, { 40, 1, 32 } } } },
            { { { { 0, 31, 0 }, { 44, 1, 32 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 32 }, { 32, 20, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 32 }, { 20, 32, 1 } } } },
            { { { { 6, 0, 32 }, { 20, 32, 1 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 32 }, { 20, 40, 1 } }, kBoundingBoxUnimplemented } },
        } },
    } };

    const TrackPieceBoundingBoxes<kZeroGRollBankedSequenceCount, 2> kRightZeroGRollUpBankedBoundingBoxesSingleRail = { {
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 33 }, { 32, 20, 0 } } } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 33 }, { 20, 32, 0 } } } },
        } },
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 31, 0 }, { 40, 1, 32 } } } },
            { { { { 0, 31, 0 }, { 44, 1, 32 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 6, 28 }, { 32, 20, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 28 }, { 20, 32, 1 } } } },
            { { { { 6, 0, 28 }, { 20, 32, 1 } }, kBoundingBoxUnimplemented } },
            { { { { 6, 0, 28 }, { 20, 40, 1 } }, kBoundingBoxUnimplemented } },
        } },
    } };
} // namespace OpenRCT2
