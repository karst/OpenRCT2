/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#pragma once

#include "../core/FlagHolder.hpp"
#include "../core/Money.hpp"
#include "../localisation/StringIdType.h"
#include "../world/Location.hpp"
#include "ObjectTypes.h"

#include <vector>

enum class CursorID : uint8_t;

namespace OpenRCT2
{
    enum class TrackElemType : uint16_t;

    enum class TrackAttachmentSide : uint8_t
    {
        left,
        right,
    };
    using TrackAttachmentSides = FlagHolder<uint8_t, TrackAttachmentSide>;

    constexpr uint8_t kNumTrackAttachmentSides = 2;
    constexpr TrackAttachmentSides kTrackAttachmentSidesAll = { TrackAttachmentSide::left, TrackAttachmentSide::right };

    struct TrackAttachmentPiece
    {
        TrackElemType trackType;
        uint8_t numSequences;
        uint32_t firstSprite;
    };

    struct TrackAttachmentBoundBox
    {
        CoordsXYZ offset;
        CoordsXYZ length;
    };

    struct TrackAttachmentEntry
    {
        static constexpr auto kObjectType = ObjectType::trackAttachments;

        StringId name;
        uint32_t image;
        CursorID tool_id;
        money64 price;
        ObjectEntryIndex scenery_tab_id;
        std::vector<TrackAttachmentPiece> pieces;
        std::vector<TrackAttachmentBoundBox> boundBoxes;

        const TrackAttachmentPiece* getPiece(TrackElemType trackType) const;
    };
} // namespace OpenRCT2
