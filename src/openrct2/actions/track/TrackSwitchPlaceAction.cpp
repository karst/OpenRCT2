/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "TrackSwitchPlaceAction.h"

#include "../../Cheats.h"
#include "../../Diagnostic.h"
#include "../../GameState.h"
#include "../../localisation/StringIds.h"
#include "../../management/Finance.h"
#include "../../ride/Ride.h"
#include "../../ride/RideData.h"
#include "../../ride/Track.h"
#include "../../ride/ted/TrackElemType.h"
#include "../../world/Map.h"
#include "../GameActionRunner.h"
#include "../ride/RideSetSettingAction.h"
#include "TrackPlaceAction.h"
#include "TrackSwitchPieces.h"

namespace OpenRCT2::GameActions
{
    TrackSwitchPlaceAction::TrackSwitchPlaceAction(
        RideId rideIndex, const CoordsXYZD& origin, const TrackSwitchSettings& settings, uint8_t colour)
        : _rideIndex(rideIndex)
        , _origin(origin)
        , _settings(settings)
        , _colour(colour)
    {
        _origin.direction &= 3;
    }

    void TrackSwitchPlaceAction::AcceptParameters(GameActionParameterVisitor& visitor)
    {
        visitor.Visit("ride", _rideIndex);
        visitor.Visit(_origin);
        visitor.Visit("length", _settings.length);
        visitor.Visit("width", _settings.width);
        visitor.Visit("moveSpeed", _settings.moveSpeed);
        visitor.Visit("launchSpeed", _settings.launchSpeed);
        visitor.Visit("launchMode", _settings.launchMode);
        visitor.Visit("waitTime", _settings.waitTime);
        visitor.Visit("colour", _colour);
    }

    uint16_t TrackSwitchPlaceAction::GetActionFlags() const
    {
        return GameAction::GetActionFlags();
    }

    void TrackSwitchPlaceAction::Serialise(DataSerialiser& stream)
    {
        GameAction::Serialise(stream);
        stream << DS_TAG(_rideIndex) << DS_TAG(_origin) << DS_TAG(_settings.length) << DS_TAG(_settings.width)
               << DS_TAG(_settings.moveSpeed) << DS_TAG(_settings.launchSpeed) << DS_TAG(_settings.launchMode)
               << DS_TAG(_settings.waitTime) << DS_TAG(_colour);
    }

    Result TrackSwitchPlaceAction::Query(GameState_t& gameState, Park::ParkData& park) const
    {
        const auto* ride = GetRide(_rideIndex);
        if (ride == nullptr)
        {
            LOG_ERROR("Ride not found for rideIndex %d", _rideIndex.ToUnderlying());
            return Result(Status::invalidParameters, STR_RIDE_CONSTRUCTION_CANT_CONSTRUCT_THIS_HERE, STR_ERR_RIDE_NOT_FOUND);
        }

        if (!_settings.isValid())
        {
            LOG_WARNING("Invalid track switch settings, length = %d, width = %d", _settings.length, _settings.width);
            return Result(
                Status::invalidParameters, STR_RIDE_CONSTRUCTION_CANT_CONSTRUCT_THIS_HERE, STR_ERR_VALUE_OUT_OF_RANGE);
        }

        if (_settings.launchSpeed > kMaximumTrackSpeed)
        {
            return Result(Status::invalidParameters, STR_RIDE_CONSTRUCTION_CANT_CONSTRUCT_THIS_HERE, STR_SPEED_TOO_HIGH);
        }

        TrackSwitch trackSwitch;
        trackSwitch.origin = _origin;
        trackSwitch.settings = _settings;
        const auto locations = trackSwitch.getTileLocations();

        for (const auto& location : locations)
        {
            if (!LocationValid(location))
                return Result(Status::invalidParameters, STR_RIDE_CONSTRUCTION_CANT_CONSTRUCT_THIS_HERE, STR_OFF_EDGE_OF_MAP);
        }

        if (!MapCheckCapacityAndReorganise(_origin, locations.size()))
        {
            return Result(
                Status::noFreeElements, STR_RIDE_CONSTRUCTION_CANT_CONSTRUCT_THIS_HERE, STR_TILE_ELEMENT_LIMIT_REACHED);
        }

        return queryTrackSwitchPieces(gameState, *ride, trackSwitch, nullptr, _colour, GetFlags());
    }

    Result TrackSwitchPlaceAction::Execute(GameState_t& gameState, Park::ParkData& park) const
    {
        auto* ride = GetRide(_rideIndex);
        if (ride == nullptr)
        {
            LOG_ERROR("Ride not found for rideIndex %d", _rideIndex.ToUnderlying());
            return Result(Status::invalidParameters, STR_RIDE_CONSTRUCTION_CANT_CONSTRUCT_THIS_HERE, STR_ERR_RIDE_NOT_FOUND);
        }

        TrackSwitch trackSwitch;
        trackSwitch.origin = _origin;
        trackSwitch.settings = _settings;

        auto res = placeTrackSwitchPieces(gameState, *ride, trackSwitch, _colour, GetFlags());
        if (res.error != Status::ok)
            return res;

        if (GetFlags().has(CommandFlag::ghost))
        {
            trackSwitchSetGhost(*ride, trackSwitch);
            return res;
        }

        ride->trackSwitches.push_back(trackSwitch);
        ride->numBlockBrakes++;
        InvalidateTestResults(*ride);

        const auto newMode = RideModeGetBlockSectionedCounterpart(ride->mode);
        if (ride->mode != newMode
            && (ride->getRideTypeDescriptor().SupportsRideMode(newMode) || gameState.cheats.showAllOperatingModes))
        {
            ride->windowInvalidateFlags.set(RideInvalidateFlag::operatingSettings);
            auto rideSetSetting = RideSetSettingAction(ride->id, RideSetSetting::mode, static_cast<uint8_t>(newMode));
            ExecuteNested(&rideSetSetting, gameState);
        }
        ride->updateMaxVehicles();

        return res;
    }
} // namespace OpenRCT2::GameActions
