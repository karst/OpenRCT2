/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "TrackSwitchPieces.h"

#include "../../GameState.h"
#include "../../localisation/StringIds.h"
#include "../../management/Finance.h"
#include "../../ride/Ride.h"
#include "../../ride/TrackSwitch.h"
#include "../../world/tile_element/TrackElement.h"
#include "../GameActionRunner.h"
#include "TrackPlaceAction.h"
#include "TrackRemoveAction.h"

namespace OpenRCT2::GameActions
{
    static Result createResult(const TrackSwitch& trackSwitch)
    {
        auto res = Result();
        res.expenditure = ExpenditureType::rideConstruction;
        res.position.x = trackSwitch.origin.x + 16;
        res.position.y = trackSwitch.origin.y + 16;
        res.position.z = trackSwitch.origin.z;
        return res;
    }

    static TrackPlaceAction createPlaceAction(
        const Ride& ride, const TrackSwitch& trackSwitch, const CoordsXYZD& location, uint8_t colour, CommandFlags flags)
    {
        const auto trackType = trackSwitch.getTrackTypeForTile(*trackSwitch.getTile(location));
        auto action = TrackPlaceAction(ride.id, trackType, ride.type, location, 0, colour, 0, {}, false);
        action.SetFlags(flags);
        return action;
    }

    Result queryTrackSwitchPieces(
        GameState_t& gameState, const Ride& ride, const TrackSwitch& trackSwitch, const TrackSwitch* existingSwitch,
        uint8_t colour, CommandFlags flags)
    {
        auto res = createResult(trackSwitch);
        TrackPlaceActionResult resultData{};
        for (const auto& location : trackSwitch.getTileLocations())
        {
            if (existingSwitch != nullptr && existingSwitch->getTile(location).has_value())
                continue;

            auto action = createPlaceAction(ride, trackSwitch, location, colour, flags);
            auto pieceRes = QueryNested(&action, gameState);
            if (pieceRes.error != Status::ok)
                return pieceRes;

            res.cost += pieceRes.cost;
            resultData = pieceRes.getData<TrackPlaceActionResult>();
        }
        res.setData<TrackPlaceActionResult>(resultData);
        return res;
    }

    Result placeTrackSwitchPieces(
        GameState_t& gameState, const Ride& ride, const TrackSwitch& trackSwitch, uint8_t colour, CommandFlags flags)
    {
        auto res = createResult(trackSwitch);
        TrackPlaceActionResult resultData{};
        for (const auto& location : trackSwitch.getTileLocations())
        {
            auto action = createPlaceAction(ride, trackSwitch, location, colour, flags);
            auto pieceRes = ExecuteNested(&action, gameState);
            if (pieceRes.error != Status::ok)
            {
                removeTrackSwitchPieces(gameState, trackSwitch, flags);
                return pieceRes;
            }

            res.cost += pieceRes.cost;
            resultData = pieceRes.getData<TrackPlaceActionResult>();
        }
        res.setData<TrackPlaceActionResult>(resultData);
        return res;
    }

    Result queryRemoveTrackSwitchPieces(GameState_t& gameState, const TrackSwitch& trackSwitch, CommandFlags flags)
    {
        auto res = createResult(trackSwitch);
        for (const auto& location : trackSwitch.getTileLocations())
        {
            const auto trackType = trackSwitch.getTrackTypeForTile(*trackSwitch.getTile(location));
            if (trackSwitchGetElement(location, trackType, flags.has(CommandFlag::ghost)) == nullptr)
                continue;

            auto action = TrackRemoveAction(trackType, 0, location, false);
            action.SetFlags(flags);
            auto pieceRes = QueryNested(&action, gameState);
            if (pieceRes.error != Status::ok)
                return pieceRes;

            res.cost += pieceRes.cost;
        }
        return res;
    }

    Result removeTrackSwitchPieces(GameState_t& gameState, const TrackSwitch& trackSwitch, CommandFlags flags)
    {
        auto res = createResult(trackSwitch);
        for (const auto& location : trackSwitch.getTileLocations())
        {
            const auto trackType = trackSwitch.getTrackTypeForTile(*trackSwitch.getTile(location));
            if (trackSwitchGetElement(location, trackType, flags.has(CommandFlag::ghost)) == nullptr)
                continue;

            auto action = TrackRemoveAction(trackType, 0, location, false);
            action.SetFlags(flags);
            const auto pieceRes = ExecuteNested(&action, gameState);
            if (pieceRes.error == Status::ok)
                res.cost += pieceRes.cost;
        }
        return res;
    }
} // namespace OpenRCT2::GameActions
