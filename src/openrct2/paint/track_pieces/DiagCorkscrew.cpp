/*****************************************************************************
 * Copyright (c) 2014-2027 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "DiagCorkscrew.h"

namespace OpenRCT2
{
    const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagLeftCorkscrewUpBoundingBoxes = { {
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 4, 30, 0 }, { 32, 0, 64 } }, kBoundingBoxUnimplemented } },
            { { { { 4, 30, 0 }, { 32, 0, 48 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 16, 16, 26 }, { 32, 32, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { 8, 16, 80 }, { 20, 32, 1 } } } },
            { { { { -9, 0, 44 }, { 20, 32, 1 } }, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 26 }, { 32, 40, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -4, 2, 0 }, { 32, 0, 64 } }, kBoundingBoxUnimplemented } },
            { { { { -8, 6, 0 }, { 32, 1, 32 } }, { { 16, 24, 50 }, { 32, 32, 1 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 21, -16, 32 }, { 0, 32, 32 } }, kBoundingBoxUnimplemented } },
            { { { { 20, 0, 0 }, { 0, 32, 40 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 26 }, { 40, 40, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
    } };

    const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagLeftCorkscrewUpBoundingBoxesStandUp = { {
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 4, 30, 0 }, { 32, 0, 64 } }, kBoundingBoxUnimplemented } },
            { { { { 4, 30, 0 }, { 32, 0, 48 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 16, 16, 21 }, { 32, 32, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { 8, 16, 80 }, { 20, 32, 1 } } } },
            { { { { -9, 0, 39 }, { 20, 32, 1 } }, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 21 }, { 32, 40, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -4, 2, 0 }, { 32, 0, 64 } }, kBoundingBoxUnimplemented } },
            { { { { -8, 6, 0 }, { 32, 1, 32 } }, { { 16, 24, 45 }, { 32, 32, 1 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 21, -16, 32 }, { 0, 32, 32 } }, kBoundingBoxUnimplemented } },
            { { { { 20, 0, 0 }, { 0, 32, 40 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 21 }, { 40, 40, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
    } };

    const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagLeftCorkscrewUpBoundingBoxesSingleRail = { {
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 4, 30, 0 }, { 32, 0, 64 } }, kBoundingBoxUnimplemented } },
            { { { { 4, 30, 0 }, { 32, 0, 48 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 16, 16, 16 }, { 32, 32, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { 8, 16, 80 }, { 20, 32, 1 } } } },
            { { { { -9, 0, 34 }, { 20, 32, 1 } }, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 16 }, { 32, 40, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -4, 2, 0 }, { 32, 0, 64 } }, kBoundingBoxUnimplemented } },
            { { { { -8, 6, 0 }, { 32, 1, 32 } }, { { 16, 24, 40 }, { 32, 32, 1 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 21, -16, 32 }, { 0, 32, 32 } }, kBoundingBoxUnimplemented } },
            { { { { 20, 0, 0 }, { 0, 32, 40 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 16 }, { 40, 40, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
    } };

    const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagRightCorkscrewUpBoundingBoxes = { {
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 2, -4, 0 }, { 0, 32, 64 } }, kBoundingBoxUnimplemented } },
            { { { { 6, -8, 0 }, { 1, 32, 32 } }, { { 24, 16, 50 }, { 32, 32, 1 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { 16, 8, 80 }, { 32, 20, 1 } } } },
            { { { { 0, -9, 44 }, { 32, 20, 1 } }, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 26 }, { 40, 32, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 30, 4, 0 }, { 0, 32, 64 } }, kBoundingBoxUnimplemented } },
            { { { { 30, 4, 0 }, { 0, 32, 48 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 16, 16, 26 }, { 32, 32, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, 21, 32 }, { 32, 0, 32 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 20, 0 }, { 32, 0, 40 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 26 }, { 40, 40, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
    } };

    const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagRightCorkscrewUpBoundingBoxesStandUp = { {
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 2, -4, 0 }, { 0, 32, 64 } }, kBoundingBoxUnimplemented } },
            { { { { 6, -8, 0 }, { 1, 32, 32 } }, { { 24, 16, 45 }, { 32, 32, 1 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { 16, 8, 80 }, { 32, 20, 1 } } } },
            { { { { 0, -9, 39 }, { 32, 20, 1 } }, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 21 }, { 40, 32, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 30, 4, 0 }, { 0, 32, 64 } }, kBoundingBoxUnimplemented } },
            { { { { 30, 4, 0 }, { 0, 32, 48 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 16, 16, 21 }, { 32, 32, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, 21, 32 }, { 32, 0, 32 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 20, 0 }, { 32, 0, 40 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 21 }, { 40, 40, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
    } };

    const TrackPieceBoundingBoxes<kDiagCorkscrewSequenceCount, 2> kDiagRightCorkscrewUpBoundingBoxesSingleRail = { {
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 2, -4, 0 }, { 0, 32, 64 } }, kBoundingBoxUnimplemented } },
            { { { { 6, -8, 0 }, { 1, 32, 32 } }, { { 24, 16, 40 }, { 32, 32, 1 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { 16, 8, 80 }, { 32, 20, 1 } } } },
            { { { { 0, -9, 34 }, { 32, 20, 1 } }, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 16 }, { 40, 32, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { { { 30, 4, 0 }, { 0, 32, 64 } }, kBoundingBoxUnimplemented } },
            { { { { 30, 4, 0 }, { 0, 32, 48 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { 16, 16, 16 }, { 32, 32, 1 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, 21, 32 }, { 32, 0, 32 } }, kBoundingBoxUnimplemented } },
            { { { { 0, 20, 0 }, { 32, 0, 40 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 16 }, { 40, 40, 1 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
    } };
} // namespace OpenRCT2
