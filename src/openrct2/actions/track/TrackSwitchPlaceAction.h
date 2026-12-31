/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#pragma once

#include "../../ride/TrackSwitch.h"
#include "../GameAction.hpp"

namespace OpenRCT2::GameActions
{
    class TrackSwitchPlaceAction final : public GameActionBase<GameCommand::placeTrackSwitch>
    {
    private:
        RideId _rideIndex{ RideId::GetNull() };
        CoordsXYZD _origin;
        TrackSwitchSettings _settings;
        uint8_t _colour{};

    public:
        TrackSwitchPlaceAction() = default;
        TrackSwitchPlaceAction(RideId rideIndex, const CoordsXYZD& origin, const TrackSwitchSettings& settings, uint8_t colour);

        void AcceptParameters(GameActionParameterVisitor&) final;

        uint16_t GetActionFlags() const final;

        void Serialise(DataSerialiser& stream) override;
        Result Query(GameState_t& gameState, Park::ParkData& park) const override;
        Result Execute(GameState_t& gameState, Park::ParkData& park) const override;
    };
} // namespace OpenRCT2::GameActions
