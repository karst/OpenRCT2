/*****************************************************************************
 * Copyright (c) 2014-2027 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#pragma once

#include "../../paint/track/TrackPaintGeneric.h"

namespace OpenRCT2
{
    static constexpr uint8_t kZeroGRollBankedSequenceCount = 3;

    extern const TrackPieceBoundingBoxes<kZeroGRollBankedSequenceCount, 2> kLeftZeroGRollUpBankedBoundingBoxes;
    extern const TrackPieceBoundingBoxes<kZeroGRollBankedSequenceCount, 2> kLeftZeroGRollUpBankedBoundingBoxesSingleRail;
    static constexpr bool kLeftZeroGRollUpBankedSpriteMapArray[kNumOrthogonalDirections][kZeroGRollBankedSequenceCount][2] = {
        {
            { true, true },
            { true, false },
            { true, false },
        },
        {
            { true, true },
            { true, false },
            { true, false },
        },
        {
            { true, false },
            { true, false },
            { true, true },
        },
        {
            { true, false },
            { true, false },
            { true, true },
        },
    };
    static constexpr uint64_t kLeftZeroGRollUpBankedSpriteMap = createSpriteMap<false>(kLeftZeroGRollUpBankedSpriteMapArray);
    extern const TrackPieceBoundingBoxes<kZeroGRollBankedSequenceCount, 2> kRightZeroGRollUpBankedBoundingBoxes;
    extern const TrackPieceBoundingBoxes<kZeroGRollBankedSequenceCount, 2> kRightZeroGRollUpBankedBoundingBoxesSingleRail;
    static constexpr uint64_t kRightZeroGRollUpBankedSpriteMap = createSpriteMap<true>(kLeftZeroGRollUpBankedSpriteMapArray);
} // namespace OpenRCT2
