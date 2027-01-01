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
    static constexpr uint8_t kDiagSlope25To60BankedSequenceCount = 4;

    extern const TrackPieceBoundingBoxes<kDiagSlope25To60BankedSequenceCount, 2> kDiagLeftBankedUp25ToUp60BoundingBoxes;
    static constexpr bool kDiagLeftBankedUp25ToUp60SpriteMapArray[kNumOrthogonalDirections][kDiagSlope25To60BankedSequenceCount]
                                                                 [2]
        = {
              {
                  { false, false },
                  { true, true },
                  { false, false },
                  { false, false },
              },
              {
                  { false, false },
                  { false, false },
                  { false, false },
                  { true, true },
              },
              {
                  { false, false },
                  { false, false },
                  { true, false },
                  { false, false },
              },
              {
                  { true, false },
                  { false, false },
                  { false, false },
                  { false, false },
              },
          };
    static constexpr uint64_t kDiagLeftBankedUp25ToUp60SpriteMap = createSpriteMap<false>(
        kDiagLeftBankedUp25ToUp60SpriteMapArray);
    extern const TrackPieceBoundingBoxes<kDiagSlope25To60BankedSequenceCount, 2> kDiagRightBankedUp25ToUp60BoundingBoxes;
    static constexpr bool kDiagRightBankedUp25ToUp60SpriteMapArray[kNumOrthogonalDirections]
                                                                  [kDiagSlope25To60BankedSequenceCount][2]
        = {
              {
                  { false, false },
                  { true, false },
                  { false, false },
                  { false, false },
              },
              {
                  { false, false },
                  { false, false },
                  { false, false },
                  { true, true },
              },
              {
                  { false, false },
                  { false, false },
                  { true, true },
                  { false, false },
              },
              {
                  { true, false },
                  { false, false },
                  { false, false },
                  { false, false },
              },
          };
    static constexpr uint64_t kDiagRightBankedUp25ToUp60SpriteMap = createSpriteMap<false>(
        kDiagRightBankedUp25ToUp60SpriteMapArray);
    extern const TrackPieceBoundingBoxes<kDiagSlope25To60BankedSequenceCount, 2> kDiagUp60ToLeftBankedUp25BoundingBoxes;
    static constexpr bool kDiagUp60ToLeftBankedUp25SpriteMapArray[kNumOrthogonalDirections][kDiagSlope25To60BankedSequenceCount]
                                                                 [2]
        = {
              {
                  { false, false },
                  { true, true },
                  { false, false },
                  { false, false },
              },
              {
                  { false, false },
                  { false, false },
                  { false, false },
                  { true, false },
              },
              {
                  { false, false },
                  { false, false },
                  { true, false },
                  { false, false },
              },
              {
                  { true, false },
                  { false, false },
                  { false, false },
                  { false, false },
              },
          };
    static constexpr uint64_t kDiagUp60ToLeftBankedUp25SpriteMap = createSpriteMap<false>(
        kDiagUp60ToLeftBankedUp25SpriteMapArray);
    extern const TrackPieceBoundingBoxes<kDiagSlope25To60BankedSequenceCount, 2> kDiagUp60ToRightBankedUp25BoundingBoxes;
    static constexpr bool kDiagUp60ToRightBankedUp25SpriteMapArray[kNumOrthogonalDirections]
                                                                  [kDiagSlope25To60BankedSequenceCount][2]
        = {
              {
                  { false, false },
                  { true, false },
                  { false, false },
                  { false, false },
              },
              {
                  { false, false },
                  { false, false },
                  { false, false },
                  { true, false },
              },
              {
                  { false, false },
                  { false, false },
                  { true, true },
                  { false, false },
              },
              {
                  { true, false },
                  { false, false },
                  { false, false },
                  { false, false },
              },
          };
    static constexpr uint64_t kDiagUp60ToRightBankedUp25SpriteMap = createSpriteMap<false>(
        kDiagUp60ToRightBankedUp25SpriteMapArray);
} // namespace OpenRCT2
