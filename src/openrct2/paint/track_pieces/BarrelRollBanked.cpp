/*****************************************************************************
 * Copyright (c) 2014-2027 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "BarrelRollBanked.h"

namespace OpenRCT2
{
    const TrackPieceBoundingBoxes<kBarrelRollBankedSequenceCount, 2> kLeftBarrelRollUpToDownBankedBoundingBoxes = { {
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 28 }, { 32, 20, 0 } } } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 36 }, { 32, 20, 0 } } } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 44 }, { 32, 20, 0 } } } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 28 }, { 20, 32, 0 } } } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 36 }, { 20, 32, 0 } } } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 44 }, { 20, 32, 0 } } } },
        } },
        { {
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 28 }, { 32, 20, 0 } } } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 36 }, { 32, 20, 0 } } } },
            { { { { 0, 6, 0 }, { 32, 20, 3 } }, { { 0, 6, 44 }, { 32, 20, 0 } } } },
        } },
        { {
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 28 }, { 20, 32, 0 } } } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 36 }, { 20, 32, 0 } } } },
            { { { { 6, 0, 0 }, { 20, 32, 3 } }, { { 6, 0, 44 }, { 20, 32, 0 } } } },
        } },
    } };

    const TrackPieceBoundingBoxes<kBarrelRollBankedSequenceCount, 2>
        kRightBarrelRollUpToDownBankedBoundingBoxes = flipTrackSequenceBoundBoxesXAxis(
            kLeftBarrelRollUpToDownBankedBoundingBoxes);
} // namespace OpenRCT2
