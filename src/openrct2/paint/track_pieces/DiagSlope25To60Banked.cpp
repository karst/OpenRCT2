/*****************************************************************************
 * Copyright (c) 2014-2027 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "DiagSlope25To60Banked.h"

namespace OpenRCT2
{
    const TrackPieceBoundingBoxes<kDiagSlope25To60BankedSequenceCount, 2> kDiagLeftBankedUp25ToUp60BoundingBoxes = { {
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { -16, -16, 66 }, { 32, 32, 0 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { 16, 16, 66 }, { 32, 32, 0 } } } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
    } };

    const TrackPieceBoundingBoxes<kDiagSlope25To60BankedSequenceCount, 2> kDiagRightBankedUp25ToUp60BoundingBoxes = { {
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { 16, 16, 66 }, { 32, 32, 0 } } } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { -16, -16, 66 }, { 32, 32, 0 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
    } };

    const TrackPieceBoundingBoxes<kDiagSlope25To60BankedSequenceCount, 2> kDiagUp60ToLeftBankedUp25BoundingBoxes = { {
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { -16, -16, 66 }, { 32, 32, 0 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
    } };

    const TrackPieceBoundingBoxes<kDiagSlope25To60BankedSequenceCount, 2> kDiagUp60ToRightBankedUp25BoundingBoxes = { {
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
        } },
        { {
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, { { -16, -16, 66 }, { 32, 32, 0 } } } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
        { {
            { { { { -16, -16, 0 }, { 32, 32, 3 } }, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
            { { kBoundingBoxUnimplemented, kBoundingBoxUnimplemented } },
        } },
    } };
} // namespace OpenRCT2
