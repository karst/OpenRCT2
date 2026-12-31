/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "TrackSetBrakeModeAction.h"

#include "../../Diagnostic.h"
#include "../../management/Finance.h"
#include "../../ride/RideConstruction.h"
#include "../../ride/Track.h"
#include "../../ride/ted/TrackElemType.h"
#include "../../world/Map.h"
#include "../../world/tile_element/TrackElement.h"

namespace OpenRCT2::GameActions
{
    TrackSetBrakeModeAction::TrackSetBrakeModeAction(const CoordsXYZ& loc, TrackElemType trackType, uint8_t brakeMode)
        : _loc(loc)
        , _trackType(trackType)
        , _brakeMode(brakeMode)
    {
    }

    void TrackSetBrakeModeAction::AcceptParameters(GameActionParameterVisitor& visitor)
    {
        visitor.Visit(_loc);
        visitor.Visit("trackType", _trackType);
        visitor.Visit("brakeMode", _brakeMode);
    }

    uint16_t TrackSetBrakeModeAction::GetActionFlags() const
    {
        return GameAction::GetActionFlags() | Flags::AllowWhilePaused;
    }

    void TrackSetBrakeModeAction::Serialise(DataSerialiser& stream)
    {
        GameAction::Serialise(stream);
        stream << DS_TAG(_loc) << DS_TAG(_trackType) << DS_TAG(_brakeMode);
    }

    Result TrackSetBrakeModeAction::Query(GameState_t& gameState, Park::ParkData& park) const
    {
        return QueryExecute(false);
    }

    Result TrackSetBrakeModeAction::Execute(GameState_t& gameState, Park::ParkData& park) const
    {
        return QueryExecute(true);
    }

    Result TrackSetBrakeModeAction::QueryExecute(bool isExecuting) const
    {
        auto res = Result();

        res.position = _loc;
        res.position.x += 16;
        res.position.y += 16;
        res.expenditure = ExpenditureType::rideConstruction;

        if (!LocationValid(_loc))
        {
            return Result(Status::invalidParameters, STR_CANT_CHANGE_THIS, STR_OFF_EDGE_OF_MAP);
        }

        TrackElement* trackElement = MapGetTrackElementAtOfType(_loc, _trackType);
        if (trackElement == nullptr)
        {
            LOG_ERROR("Track element of type %u not found at x = %d, y = %d, z = %d", _trackType, _loc.x, _loc.y, _loc.z);
            return Result(Status::invalidParameters, STR_ERR_INVALID_PARAMETER, STR_ERR_TILE_ELEMENT_NOT_FOUND);
        }

        if (!trackTypeIsBooster(_trackType))
        {
            LOG_WARNING("Track element of type %u does not have a booster mode", _trackType);
            return Result(Status::invalidParameters, STR_CANT_CHANGE_THIS, STR_ERR_INVALID_PARAMETER);
        }

        const auto maxMode = _trackType == TrackElemType::blockBooster ? kBrakeBoosterMaxMode
                                                                       : EnumValue(BoosterMode::count) - 1;
        if (_brakeMode > maxMode)
        {
            LOG_WARNING("Invalid booster mode for track, mode = %d", _brakeMode);
            return Result(Status::invalidParameters, STR_CANT_CHANGE_THIS, STR_ERR_VALUE_OUT_OF_RANGE);
        }

        if (isExecuting)
        {
            GetTrackElementOriginAndApplyChanges(
                { _loc, trackElement->getDirection() }, trackElement->getTrackType(), _brakeMode, nullptr,
                { TrackElementSetFlag::brakeBoosterMode });
        }
        return res;
    }
} // namespace OpenRCT2::GameActions
