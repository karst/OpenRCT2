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
    static constexpr uint8_t kDiagCorkscrewSequenceCount = 8;

    extern const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagLeftCorkscrewUpBoundingBoxes;
    extern const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagLeftCorkscrewUpBoundingBoxesStandUp;
    extern const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagLeftCorkscrewUpBoundingBoxesSingleRail;
    static constexpr bool kDiagLeftCorkscrewUpSpriteMapArray[kNumOrthogonalDirections][kDiagCorkscrewSequenceCount][2] = {
        {
            { false, false },
            { false, false },
            { true, false },
            { true, false },
            { true, false },
            { false, false },
            { false, false },
            { true, false },
        },
        {
            { false, false },
            { false, false },
            { false, false },
            { true, true },
            { true, false },
            { true, false },
            { false, false },
            { false, false },
        },
        {
            { false, false },
            { true, false },
            { false, false },
            { true, false },
            { true, true },
            { false, false },
            { false, false },
            { false, false },
        },
        {
            { true, false },
            { false, false },
            { false, false },
            { true, false },
            { true, false },
            { false, false },
            { true, false },
            { false, false },
        },
    };
    static constexpr uint64_t kDiagLeftCorkscrewUpSpriteMap = createSpriteMap<false>(kDiagLeftCorkscrewUpSpriteMapArray);
    extern const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagRightCorkscrewUpBoundingBoxes;
    extern const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagRightCorkscrewUpBoundingBoxesStandUp;
    extern const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagRightCorkscrewUpBoundingBoxesSingleRail;
    static constexpr bool kDiagRightCorkscrewUpSpriteMapArray[kNumOrthogonalDirections][kDiagCorkscrewSequenceCount][2] = {
        {
            { false, false },
            { true, false },
            { false, false },
            { true, false },
            { true, true },
            { false, false },
            { false, false },
            { false, false },
        },
        {
            { false, false },
            { false, false },
            { false, false },
            { true, true },
            { true, false },
            { true, false },
            { false, false },
            { false, false },
        },
        {
            { false, false },
            { false, false },
            { true, false },
            { true, false },
            { true, false },
            { false, false },
            { false, false },
            { true, false },
        },
        {
            { true, false },
            { false, false },
            { false, false },
            { true, false },
            { true, false },
            { false, false },
            { true, false },
            { false, false },
        },
    };
    static constexpr uint64_t kDiagRightCorkscrewUpSpriteMap = createSpriteMap<false>(kDiagRightCorkscrewUpSpriteMapArray);
} // namespace OpenRCT2
