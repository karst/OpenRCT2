/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#pragma once

#include "../GameAction.hpp"

namespace OpenRCT2
{
    enum class TrackElemType : uint16_t;
}

namespace OpenRCT2::GameActions
{
    class TrackAttachmentRemoveAction final : public GameActionBase<GameCommand::removeTrackAttachment>
    {
    private:
        CoordsXYZD _loc;
        TrackElemType _trackType{};

    public:
        TrackAttachmentRemoveAction() = default;
        TrackAttachmentRemoveAction(const CoordsXYZD& loc, TrackElemType trackType);

        void AcceptParameters(GameActionParameterVisitor&) final;

        uint16_t GetActionFlags() const override;

        void Serialise(DataSerialiser& stream) override;
        Result Query(GameState_t& gameState, Park::ParkData& park) const override;
        Result Execute(GameState_t& gameState, Park::ParkData& park) const override;
    };
} // namespace OpenRCT2::GameActions
