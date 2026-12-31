/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#pragma once

#include "../CommandFlag.h"
#include "../GameActionResult.h"

namespace OpenRCT2
{
    struct GameState_t;
    struct Ride;
    struct TrackSwitch;
} // namespace OpenRCT2

namespace OpenRCT2::GameActions
{
    /**
     * Checks if the pieces of a track switch can be built. Tiles that are already occupied by `existingSwitch` are skipped.
     */
    Result queryTrackSwitchPieces(
        GameState_t& gameState, const Ride& ride, const TrackSwitch& trackSwitch, const TrackSwitch* existingSwitch,
        uint8_t colour, CommandFlags flags);
    Result placeTrackSwitchPieces(
        GameState_t& gameState, const Ride& ride, const TrackSwitch& trackSwitch, uint8_t colour, CommandFlags flags);
    Result queryRemoveTrackSwitchPieces(GameState_t& gameState, const TrackSwitch& trackSwitch, CommandFlags flags);
    Result removeTrackSwitchPieces(GameState_t& gameState, const TrackSwitch& trackSwitch, CommandFlags flags);
} // namespace OpenRCT2::GameActions
