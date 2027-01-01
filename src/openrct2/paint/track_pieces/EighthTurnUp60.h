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
    static constexpr uint8_t kEighthTurnUp60SequenceCount = 5;

    extern const TrackPieceBoundingBoxes<kEighthTurnUp60SequenceCount, 1> kLeftEighthToDiagUp60BoundingBoxes;
    static constexpr bool kLeftEighthToDiagUp60SpriteMapArray[kNumOrthogonalDirections][kEighthTurnUp60SequenceCount][1] = {
        {
            { true },
            { true },
            { true },
            { false },
            { true },
        },
        {
            { true },
            { true },
            { true },
            { false },
            { true },
        },
        {
            { true },
            { true },
            { true },
            { false },
            { true },
        },
        {
            { true },
            { true },
            { true },
            { false },
            { true },
        },
    };
    static constexpr uint64_t kLeftEighthToDiagUp60SpriteMap = createSpriteMap<false>(kLeftEighthToDiagUp60SpriteMapArray);
    extern const TrackPieceBoundingBoxes<kEighthTurnUp60SequenceCount, 1> kRightEighthToDiagUp60BoundingBoxes;
    static constexpr uint64_t kRightEighthToDiagUp60SpriteMap = createSpriteMap<true>(kLeftEighthToDiagUp60SpriteMapArray);
    extern const TrackPieceBoundingBoxes<kEighthTurnUp60SequenceCount, 1> kLeftEighthToOrthogonalUp60BoundingBoxes;
    static constexpr bool kLeftEighthToOrthogonalUp60SpriteMapArray[kNumOrthogonalDirections][kEighthTurnUp60SequenceCount][1]
        = {
              {
                  { true },
                  { true },
                  { false },
                  { true },
                  { true },
              },
              {
                  { true },
                  { true },
                  { false },
                  { true },
                  { true },
              },
              {
                  { true },
                  { true },
                  { false },
                  { true },
                  { true },
              },
              {
                  { true },
                  { true },
                  { false },
                  { true },
                  { true },
              },
          };
    static constexpr uint64_t kLeftEighthToOrthogonalUp60SpriteMap = createSpriteMap<false>(
        kLeftEighthToOrthogonalUp60SpriteMapArray);
    extern const TrackPieceBoundingBoxes<kEighthTurnUp60SequenceCount, 1> kRightEighthToOrthogonalUp60BoundingBoxes;
    static constexpr uint64_t kRightEighthToOrthogonalUp60SpriteMap = createSpriteMap<true>(
        kLeftEighthToOrthogonalUp60SpriteMapArray);
} // namespace OpenRCT2
