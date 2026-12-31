/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "TrackSwitchSetSettingsAction.h"

#include "../../Diagnostic.h"
#include "../../GameState.h"
#include "../../localisation/StringIds.h"
#include "../../management/Finance.h"
#include "../../ride/Ride.h"
#include "../../ride/Track.h"
#include "../../ride/ted/TrackElemType.h"
#include "../../world/Map.h"
#include "../../world/tile_element/TrackElement.h"
#include "../GameActionRunner.h"
#include "TrackSwitchPieces.h"

namespace OpenRCT2::GameActions
{
    TrackSwitchSetSettingsAction::TrackSwitchSetSettingsAction(
        RideId rideIndex, const CoordsXYZ& loc, const TrackSwitchSettings& settings)
        : _rideIndex(rideIndex)
        , _loc(loc)
        , _settings(settings)
    {
    }

    void TrackSwitchSetSettingsAction::AcceptParameters(GameActionParameterVisitor& visitor)
    {
        visitor.Visit("ride", _rideIndex);
        visitor.Visit(_loc);
        visitor.Visit("length", _settings.length);
        visitor.Visit("width", _settings.width);
        visitor.Visit("moveSpeed", _settings.moveSpeed);
        visitor.Visit("launchSpeed", _settings.launchSpeed);
        visitor.Visit("launchMode", _settings.launchMode);
        visitor.Visit("waitTime", _settings.waitTime);
    }

    uint16_t TrackSwitchSetSettingsAction::GetActionFlags() const
    {
        return GameAction::GetActionFlags() | Flags::AllowWhilePaused;
    }

    void TrackSwitchSetSettingsAction::Serialise(DataSerialiser& stream)
    {
        GameAction::Serialise(stream);
        stream << DS_TAG(_rideIndex) << DS_TAG(_loc) << DS_TAG(_settings.length) << DS_TAG(_settings.width)
               << DS_TAG(_settings.moveSpeed) << DS_TAG(_settings.launchSpeed) << DS_TAG(_settings.launchMode)
               << DS_TAG(_settings.waitTime);
    }

    static uint8_t getColour(const TrackSwitch& trackSwitch)
    {
        const auto* trackElement = trackSwitchGetElement(trackSwitch.origin, TrackElemType::switchTrack);
        return trackElement != nullptr ? trackElement->getColourScheme() : 0;
    }

    Result TrackSwitchSetSettingsAction::Query(GameState_t& gameState, Park::ParkData& park) const
    {
        const auto* ride = GetRide(_rideIndex);
        if (ride == nullptr)
        {
            LOG_ERROR("Ride not found for rideIndex %d", _rideIndex.ToUnderlying());
            return Result(Status::invalidParameters, STR_CANT_CHANGE_THIS, STR_ERR_RIDE_NOT_FOUND);
        }

        const auto* trackSwitch = trackSwitchFind(*ride, _loc);
        if (trackSwitch == nullptr)
        {
            LOG_ERROR("Track switch not found at x = %d, y = %d, z = %d", _loc.x, _loc.y, _loc.z);
            return Result(Status::invalidParameters, STR_CANT_CHANGE_THIS, STR_ERR_TRACK_ELEMENT_NOT_FOUND);
        }

        if (!_settings.isValid() || _settings.launchSpeed > kMaximumTrackSpeed)
        {
            LOG_WARNING("Invalid track switch settings, length = %d, width = %d", _settings.length, _settings.width);
            return Result(Status::invalidParameters, STR_CANT_CHANGE_THIS, STR_ERR_VALUE_OUT_OF_RANGE);
        }

        if (ride->status != RideStatus::closed && ride->status != RideStatus::simulating)
            return Result(Status::disallowed, STR_CANT_CHANGE_THIS, STR_MUST_BE_CLOSED_FIRST);

        if (trackSwitch->settings.hasSameSizeAs(_settings))
        {
            auto res = Result();
            res.position = _loc;
            res.expenditure = ExpenditureType::rideConstruction;
            return res;
        }

        TrackSwitch newSwitch;
        newSwitch.origin = trackSwitch->origin;
        newSwitch.settings = _settings;
        for (const auto& location : newSwitch.getTileLocations())
        {
            if (!LocationValid(location))
                return Result(Status::invalidParameters, STR_CANT_CHANGE_THIS, STR_OFF_EDGE_OF_MAP);
        }
        if (!MapCheckCapacityAndReorganise(newSwitch.origin, newSwitch.getTileLocations().size()))
            return Result(Status::noFreeElements, STR_CANT_CHANGE_THIS, STR_TILE_ELEMENT_LIMIT_REACHED);

        auto res = queryTrackSwitchPieces(gameState, *ride, newSwitch, trackSwitch, getColour(*trackSwitch), GetFlags());
        if (res.error != Status::ok)
            res.errorTitle = STR_CANT_CHANGE_THIS;
        return res;
    }

    Result TrackSwitchSetSettingsAction::Execute(GameState_t& gameState, Park::ParkData& park) const
    {
        // The refund for tiles that are no longer needed is ignored, so changing the size back and forth never makes money.
        auto res = Query(gameState, park);
        if (res.error != Status::ok)
            return res;

        auto* ride = GetRide(_rideIndex);
        auto* trackSwitch = trackSwitchFind(*ride, _loc);
        if (trackSwitch->settings.hasSameSizeAs(_settings))
        {
            trackSwitch->settings = _settings;
            InvalidateTestResults(*ride);
            return res;
        }

        const auto oldSwitch = *trackSwitch;
        const auto colour = getColour(oldSwitch);
        std::erase_if(ride->trackSwitches, [&oldSwitch](const TrackSwitch& other) { return other.origin == oldSwitch.origin; });
        removeTrackSwitchPieces(gameState, oldSwitch, GetFlags());

        TrackSwitch newSwitch;
        newSwitch.origin = oldSwitch.origin;
        newSwitch.settings = _settings;
        const auto placeRes = placeTrackSwitchPieces(gameState, *ride, newSwitch, colour, GetFlags());
        if (placeRes.error != Status::ok)
        {
            placeTrackSwitchPieces(gameState, *ride, oldSwitch, colour, GetFlags());
            ride->trackSwitches.push_back(oldSwitch);
            return placeRes;
        }

        ride->trackSwitches.push_back(newSwitch);
        InvalidateTestResults(*ride);
        ride->updateMaxVehicles();
        return res;
    }
} // namespace OpenRCT2::GameActions
