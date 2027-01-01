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
    static constexpr uint8_t kDiagHalfLoopSequenceCount = 10;

    extern const TrackPieceBoundingBoxes<kDiagHalfLoopSequenceCount, 2> kDiagHalfLoopUpBoundingBoxes;
    static constexpr std::array<uint8_t, kNumOrthogonalDirections * kDiagHalfLoopSequenceCount * 2>
        kDiagHalfLoopUpImageOffsets = {
            kNoImage, kNoImage, 0,        kNoImage, kNoImage, kNoImage, 1,        kNoImage, kNoImage, kNoImage,
            kNoImage, kNoImage, 2,        kNoImage, 3,        kNoImage, kNoImage, kNoImage, kNoImage, kNoImage,
            kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 4,        5,        kNoImage, kNoImage,
            kNoImage, kNoImage, 6,        kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 7,        kNoImage,
            kNoImage, kNoImage, kNoImage, kNoImage, 8,        kNoImage, 9,        kNoImage, kNoImage, kNoImage,
            kNoImage, kNoImage, 10,       kNoImage, kNoImage, kNoImage, 11,       kNoImage, kNoImage, kNoImage,
            12,       kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, kNoImage,
            kNoImage, kNoImage, 13,       kNoImage, kNoImage, kNoImage, kNoImage, kNoImage, 14,       15,
        };
} // namespace OpenRCT2
