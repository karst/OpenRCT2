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
    class TrackSwitchSetSettingsAction final : public GameActionBase<GameCommand::setTrackSwitchSettings>
    {
    private:
        RideId _rideIndex{ RideId::GetNull() };
        CoordsXYZ _loc;
        TrackSwitchSettings _settings;

    public:
        TrackSwitchSetSettingsAction() = default;
        TrackSwitchSetSettingsAction(RideId rideIndex, const CoordsXYZ& loc, const TrackSwitchSettings& settings);

        void AcceptParameters(GameActionParameterVisitor&) final;

        uint16_t GetActionFlags() const final;

        void Serialise(DataSerialiser& stream) override;
        Result Query(GameState_t& gameState, Park::ParkData& park) const override;
        Result Execute(GameState_t& gameState, Park::ParkData& park) const override;
    };
} // namespace OpenRCT2::GameActions
