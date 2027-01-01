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
    static constexpr uint8_t kDiagVerticalLoopSequenceCount = 16;

    extern const TrackPieceBoundingBoxes<kDiagVerticalLoopSequenceCount, 2> kDiagLeftVerticalLoopBoundingBoxes;
    static constexpr std::array<uint8_t, kNumOrthogonalDirections * kDiagVerticalLoopSequenceCount * 2>
        kDiagLeftVerticalLoopImageOffsets = {
            kNoImage, kNoImage, 0,        kNoImage, kNoImage, kNoImage, 1,        kNoImage, kNoImage, kNoImage, kNoImage,
            kNoImage, 2,        kNoImage, 3,        kNoImage, 11,       kNoImage, 10,       kNoImage, kNoImage, kNoImage,
            9,        kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 8,        kNoImage, kNoImage, kNoImage, kNoImage,
            kNoImage, kNoImage, kNoImage, 4,        5,        kNoImage, kNoImage, kNoImage, kNoImage, 6,        kNoImage,
            kNoImage, kNoImage, 7,        kNoImage, 14,       15,       kNoImage, kNoImage, kNoImage, kNoImage, kNoImage,
            kNoImage, kNoImage, kNoImage, 13,       kNoImage, kNoImage, kNoImage, 12,       kNoImage, kNoImage, kNoImage,
            8,        kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 9,        kNoImage, kNoImage, kNoImage, 10,
            kNoImage, 11,       kNoImage, 3,        kNoImage, 2,        kNoImage, kNoImage, kNoImage, kNoImage, kNoImage,
            1,        kNoImage, kNoImage, kNoImage, 0,        kNoImage, kNoImage, kNoImage, 12,       kNoImage, kNoImage,
            kNoImage, 13,       kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage,
            14,       15,       7,        kNoImage, kNoImage, kNoImage, 6,        kNoImage, kNoImage, kNoImage, kNoImage,
            kNoImage, 4,        5,        kNoImage, kNoImage, kNoImage, kNoImage,
        };
    extern const TrackPieceBoundingBoxes<kDiagVerticalLoopSequenceCount, 2> kDiagRightVerticalLoopBoundingBoxes;
    static constexpr std::array<uint8_t, kNumOrthogonalDirections * kDiagVerticalLoopSequenceCount * 2>
        kDiagRightVerticalLoopImageOffsets = {
            kNoImage, kNoImage, 0,        kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 1,        kNoImage, kNoImage,
            kNoImage, 2,        kNoImage, 3,        kNoImage, 11,       kNoImage, 10,       kNoImage, kNoImage, kNoImage,
            kNoImage, kNoImage, 9,        kNoImage, kNoImage, kNoImage, 8,        kNoImage, kNoImage, kNoImage, kNoImage,
            kNoImage, kNoImage, kNoImage, 4,        5,        kNoImage, kNoImage, kNoImage, kNoImage, 6,        kNoImage,
            kNoImage, kNoImage, 7,        kNoImage, 14,       15,       kNoImage, kNoImage, kNoImage, kNoImage, kNoImage,
            kNoImage, kNoImage, kNoImage, 13,       kNoImage, kNoImage, kNoImage, 12,       kNoImage, kNoImage, kNoImage,
            8,        kNoImage, kNoImage, kNoImage, 9,        kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 10,
            kNoImage, 11,       kNoImage, 3,        kNoImage, 2,        kNoImage, kNoImage, kNoImage, 1,        kNoImage,
            kNoImage, kNoImage, kNoImage, kNoImage, 0,        kNoImage, kNoImage, kNoImage, 12,       kNoImage, kNoImage,
            kNoImage, 13,       kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage,
            14,       15,       7,        kNoImage, kNoImage, kNoImage, 6,        kNoImage, kNoImage, kNoImage, kNoImage,
            kNoImage, 4,        5,        kNoImage, kNoImage, kNoImage, kNoImage,
        };
} // namespace OpenRCT2
