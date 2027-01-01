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
    static constexpr uint8_t kQuarterTurn3TilesUp60SequenceCount = 4;

    extern const TrackPieceBoundingBoxes<kQuarterTurn3TilesUp60SequenceCount, 2> kLeftQuarterTurn3TilesUp60BoundingBoxes;
    static constexpr bool kLeftQuarterTurn3TilesUp60SpriteMapArray[kNumOrthogonalDirections]
                                                                  [kQuarterTurn3TilesUp60SequenceCount][2]
        = {
              {
                  { true, false },
                  { false, false },
                  { false, false },
                  { true, false },
              },
              {
                  { true, true },
                  { false, false },
                  { false, false },
                  { true, false },
              },
              {
                  { true, false },
                  { false, false },
                  { false, false },
                  { true, false },
              },
              {
                  { true, false },
                  { false, false },
                  { false, false },
                  { true, true },
              },
          };
    static constexpr uint64_t kLeftQuarterTurn3TilesUp60SpriteMap = createSpriteMap<false>(
        kLeftQuarterTurn3TilesUp60SpriteMapArray);
    extern const TrackPieceBoundingBoxes<kQuarterTurn3TilesUp60SequenceCount, 2> kRightQuarterTurn3TilesUp60BoundingBoxes;
    static constexpr uint64_t kRightQuarterTurn3TilesUp60SpriteMap = createSpriteMap<true>(
        kLeftQuarterTurn3TilesUp60SpriteMapArray);
} // namespace OpenRCT2
