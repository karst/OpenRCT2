/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "TrackAttachmentPlaceAction.h"

#include "../../Cheats.h"
#include "../../Diagnostic.h"
#include "../../GameState.h"
#include "../../OpenRCT2.h"
#include "../../localisation/StringIds.h"
#include "../../management/Finance.h"
#include "../../object/ObjectEntryManager.h"
#include "../../object/ObjectLimits.h"
#include "../../ride/RideConstruction.h"
#include "../../world/Map.h"
#include "../../world/tile_element/TrackElement.h"

namespace OpenRCT2::GameActions
{
    TrackAttachmentPlaceAction::TrackAttachmentPlaceAction(
        const CoordsXYZD& loc, TrackElemType trackType, ObjectEntryIndex entryIndex, TrackAttachmentSides sides)
        : _loc(loc)
        , _trackType(trackType)
        , _entryIndex(entryIndex)
        , _sides(sides)
    {
    }

    void TrackAttachmentPlaceAction::AcceptParameters(GameActionParameterVisitor& visitor)
    {
        visitor.Visit(_loc);
        visitor.Visit("trackType", _trackType);
        visitor.Visit("object", _entryIndex);
        visitor.Visit("sides", _sides.holder);
    }

    uint16_t TrackAttachmentPlaceAction::GetActionFlags() const
    {
        return GameAction::GetActionFlags();
    }

    void TrackAttachmentPlaceAction::Serialise(DataSerialiser& stream)
    {
        GameAction::Serialise(stream);

        stream << DS_TAG(_loc) << DS_TAG(_trackType) << DS_TAG(_entryIndex) << DS_TAG(_sides.holder);
    }

    Result TrackAttachmentPlaceAction::Query(GameState_t& gameState, Park::ParkData& park) const
    {
        auto res = Result();
        res.expenditure = ExpenditureType::landscaping;
        res.position = _loc.toTileCentre();

        if (!LocationValid(_loc))
        {
            return Result(Status::invalidParameters, STR_CANT_POSITION_THIS_HERE, STR_OFF_EDGE_OF_MAP);
        }

        if (!(gLegacyScene == LegacyScene::scenarioEditor || gameState.cheats.sandboxMode) && !MapIsLocationOwned(_loc))
        {
            return Result(Status::disallowed, STR_CANT_POSITION_THIS_HERE, STR_LAND_NOT_OWNED_BY_PARK);
        }

        if (_sides.isEmpty() || (_sides.holder & ~kTrackAttachmentSidesAll.holder) != 0)
        {
            return Result(Status::invalidParameters, STR_CANT_POSITION_THIS_HERE, STR_ERR_VALUE_OUT_OF_RANGE);
        }

        const auto* trackElement = MapGetTrackElementAtOfType(_loc, _trackType);
        if (trackElement == nullptr)
        {
            LOG_ERROR("No track element at x = %d, y = %d, z = %d", _loc.x, _loc.y, _loc.z);
            return Result(Status::invalidParameters, STR_CANT_POSITION_THIS_HERE, STR_ERR_TRACK_ELEMENT_NOT_FOUND);
        }

        const auto* attachmentEntry = ObjectEntryManager::GetObjectEntry<TrackAttachmentEntry>(_entryIndex);
        if (_entryIndex >= kMaxTrackAttachmentObjects || attachmentEntry == nullptr)
        {
            LOG_ERROR("Unknown track attachment entry for entryIndex %d", _entryIndex);
            return Result(Status::invalidParameters, STR_CANT_POSITION_THIS_HERE, STR_UNKNOWN_OBJECT_TYPE);
        }

        if (trackElement->isInverted() || attachmentEntry->getPiece(_trackType) == nullptr)
        {
            return Result(Status::invalidParameters, STR_CANT_POSITION_THIS_HERE, STR_NOT_AVAILABLE_FOR_THIS_TRACK_PIECE);
        }

        // No change
        if (trackElement->getAttachmentEntryIndex() == _entryIndex && trackElement->getAttachmentSides() == _sides)
        {
            return res;
        }

        res.cost = attachmentEntry->price;
        return res;
    }

    Result TrackAttachmentPlaceAction::Execute(GameState_t& gameState, Park::ParkData& park) const
    {
        auto res = Query(gameState, park);
        if (res.error != Status::ok)
        {
            return res;
        }

        const uint16_t attachment = _entryIndex | (_sides.holder << 8);
        const auto origin = GetTrackElementOriginAndApplyChanges(
            _loc, _trackType, attachment, nullptr, { TrackElementSetFlag::attachment });
        if (!origin.has_value())
        {
            return Result(Status::unknown, STR_CANT_POSITION_THIS_HERE, STR_ERR_TRACK_BLOCK_NOT_FOUND);
        }

        return res;
    }
} // namespace OpenRCT2::GameActions
