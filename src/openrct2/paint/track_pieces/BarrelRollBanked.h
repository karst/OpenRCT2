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
    static constexpr uint8_t kBarrelRollBankedSequenceCount = 3;

    extern const TrackPieceBoundingBoxes<kBarrelRollBankedSequenceCount, 2> kLeftBarrelRollUpToDownBankedBoundingBoxes;
    static constexpr bool kLeftBarrelRollUpToDownBankedSpriteMapArray[kNumOrthogonalDirections][kBarrelRollBankedSequenceCount]
                                                                     [2]
        = {
              {
                  { true, true },
                  { true, true },
                  { true, true },
              },
              {
                  { true, true },
                  { true, true },
                  { true, true },
              },
              {
                  { true, true },
                  { true, true },
                  { true, true },
              },
              {
                  { true, true },
                  { true, true },
                  { true, true },
              },
          };
    static constexpr uint64_t kLeftBarrelRollUpToDownBankedSpriteMap = createSpriteMap<false>(
        kLeftBarrelRollUpToDownBankedSpriteMapArray);
    extern const TrackPieceBoundingBoxes<kBarrelRollBankedSequenceCount, 2> kRightBarrelRollUpToDownBankedBoundingBoxes;
    static constexpr uint64_t kRightBarrelRollUpToDownBankedSpriteMap = createSpriteMap<true>(
        kLeftBarrelRollUpToDownBankedSpriteMapArray);
} // namespace OpenRCT2
