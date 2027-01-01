/*****************************************************************************
 * Copyright (c) 2014-2027 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "DiagHalfLoop.h"

namespace OpenRCT2
{
    const TrackPieceBoundingBoxes<kDiagHalfLoopSequenceCount, 2> kDiagHalfLoopUpBoundingBoxes = { {
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 0, 16, 0 }, { 16, 16, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 0, 0, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { -8, -24, 40 }, { 32, 32, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 0, 0, 0 }, { 32, 32, 3 } }, { { 0, 0, 96 }, { 40, 40, 1 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 0, 0, 128 }, { 32, 32, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 16, 16, 40 }, { 32, 32, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 16, 0, 0 }, { 16, 16, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 0, 0, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -24, 8, 40 }, { 32, 32, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { -16, -16, 8 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 0, 0, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, -16 }, { 32, 32, 1 } }, { { -16, -16, 40 }, { 32, 32, 1 } } } },
        } },
    } };
} // namespace OpenRCT2
