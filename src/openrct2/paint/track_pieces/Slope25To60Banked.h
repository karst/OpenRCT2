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
    static constexpr uint8_t kSlope25To60BankedSequenceCount = 1;

    extern const TrackPieceBoundingBoxes<kSlope25To60BankedSequenceCount, 2> kLeftBankedUp25ToUp60BoundingBoxes;
    static constexpr bool kLeftBankedUp25ToUp60SpriteMapArray[kNumOrthogonalDirections][kSlope25To60BankedSequenceCount][2] = {
        {
            { true, false },
        },
        {
            { true, false },
        },
        {
            { true, true },
        },
        {
            { true, false },
        },
    };
    static constexpr uint64_t kLeftBankedUp25ToUp60SpriteMap = createSpriteMap<false>(kLeftBankedUp25ToUp60SpriteMapArray);
    extern const TrackPieceBoundingBoxes<kSlope25To60BankedSequenceCount, 2> kRightBankedUp25ToUp60BoundingBoxes;
    static constexpr uint64_t kRightBankedUp25ToUp60SpriteMap = createSpriteMap<true>(kLeftBankedUp25ToUp60SpriteMapArray);
    extern const TrackPieceBoundingBoxes<kSlope25To60BankedSequenceCount, 2> kUp60ToLeftBankedUp25BoundingBoxes;
    static constexpr bool kUp60ToLeftBankedUp25SpriteMapArray[kNumOrthogonalDirections][kSlope25To60BankedSequenceCount][2] = {
        {
            { true, false },
        },
        {
            { true, false },
        },
        {
            { true, true },
        },
        {
            { true, false },
        },
    };
    static constexpr uint64_t kUp60ToLeftBankedUp25SpriteMap = createSpriteMap<false>(kUp60ToLeftBankedUp25SpriteMapArray);
    extern const TrackPieceBoundingBoxes<kSlope25To60BankedSequenceCount, 2> kUp60ToRightBankedUp25BoundingBoxes;
    static constexpr uint64_t kUp60ToRightBankedUp25SpriteMap = createSpriteMap<true>(kUp60ToLeftBankedUp25SpriteMapArray);
} // namespace OpenRCT2
