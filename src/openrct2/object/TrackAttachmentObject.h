/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#pragma once

#include "SceneryObject.h"
#include "TrackAttachmentEntry.h"

namespace OpenRCT2
{
    class TrackAttachmentObject final : public SceneryObject
    {
    private:
        TrackAttachmentEntry _legacyType = {};

        void ReadPieces(IReadObjectContext* context, json_t& jPieces);
        void ReadBoundBoxes(IReadObjectContext* context, json_t& jBoundBoxes);

    public:
        static constexpr ObjectType kObjectType = ObjectType::trackAttachments;
        static constexpr uint32_t kPreviewImage = 0;
        static constexpr uint32_t kSpritesStart = 1;

        void* GetLegacyData() override
        {
            return &_legacyType;
        }

        void ReadJson(IReadObjectContext* context, json_t& root) override;
        void Load() override;
        void Unload() override;

        void DrawPreview(Drawing::RenderTarget& rt, int32_t width, int32_t height) const override;
    };
} // namespace OpenRCT2
