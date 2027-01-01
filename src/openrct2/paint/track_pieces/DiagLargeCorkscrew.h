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
    static constexpr uint8_t kDiagLargeCorkscrewSequenceCount = 9;

    extern const TrackPieceBoundingBoxes<kDiagLargeCorkscrewSequenceCount, 2> kDiagLeftLargeCorkscrewUpBoundingBoxes;
    extern const TrackPieceBoundingBoxes<kDiagLargeCorkscrewSequenceCount, 2> kDiagLeftLargeCorkscrewUpBoundingBoxesStandUp;
    extern const TrackPieceBoundingBoxes<kDiagLargeCorkscrewSequenceCount, 2> kDiagLeftLargeCorkscrewUpBoundingBoxesSingleRail;
    static constexpr std::array<uint8_t, kNumOrthogonalDirections * kDiagLargeCorkscrewSequenceCount * 2>
        kDiagLeftLargeCorkscrewUpImageOffsets = {
            kNoImage, kNoImage, kNoImage, kNoImage, 0,        kNoImage, 1,        kNoImage, 2,        kNoImage, 3,
            kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 4,        kNoImage, kNoImage, kNoImage, kNoImage, kNoImage,
            kNoImage, kNoImage, 5,        6,        7,        kNoImage, 8,        kNoImage, 9,        kNoImage, kNoImage,
            kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 10,       kNoImage, kNoImage, kNoImage, 11,       kNoImage,
            12,       kNoImage, 13,       14,       kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 15,
            kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 16,       kNoImage, 17,       kNoImage, 18,       kNoImage,
            kNoImage, kNoImage, 19,       kNoImage, kNoImage, kNoImage,
        };
    extern const TrackPieceBoundingBoxes<kDiagLargeCorkscrewSequenceCount, 2> kDiagRightLargeCorkscrewUpBoundingBoxes;
    extern const TrackPieceBoundingBoxes<kDiagLargeCorkscrewSequenceCount, 2> kDiagRightLargeCorkscrewUpBoundingBoxesStandUp;
    extern const TrackPieceBoundingBoxes<kDiagLargeCorkscrewSequenceCount, 2> kDiagRightLargeCorkscrewUpBoundingBoxesSingleRail;
    static constexpr std::array<uint8_t, kNumOrthogonalDirections * kDiagLargeCorkscrewSequenceCount * 2>
        kDiagRightLargeCorkscrewUpImageOffsets = {
            kNoImage, kNoImage, 0,        kNoImage, kNoImage, kNoImage, 1,        kNoImage, 2,        kNoImage, 3,
            4,        kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage,
            kNoImage, kNoImage, 5,        6,        7,        kNoImage, 8,        kNoImage, 9,        kNoImage, kNoImage,
            kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 10,       kNoImage, 11,       kNoImage,
            12,       kNoImage, 13,       kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 14,       kNoImage, 15,
            kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 16,       kNoImage, 17,       kNoImage, 18,       kNoImage,
            kNoImage, kNoImage, 19,       kNoImage, kNoImage, kNoImage,
        };
} // namespace OpenRCT2
