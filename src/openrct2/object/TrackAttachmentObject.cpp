/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "TrackAttachmentObject.h"

#include "../core/EnumMap.hpp"
#include "../core/Guard.hpp"
#include "../core/Json.hpp"
#include "../drawing/Drawing.h"
#include "../interface/Cursors.h"
#include "../interface/ScreenCoords.hpp"
#include "../localisation/Language.h"
#include "../ride/Track.h"
#include "../ride/TrackData.h"
#include "../ride/ted/TrackElemType.h"
#include "../ride/ted/TrackElementDescriptor.h"

#include <algorithm>

namespace OpenRCT2
{
    static const EnumMap<TrackElemType> kPieceNames = {
        { "flat", TrackElemType::flat },
        { "up25", TrackElemType::up25 },
        { "flatToUp25", TrackElemType::flatToUp25 },
        { "up25ToFlat", TrackElemType::up25ToFlat },
        { "down25", TrackElemType::down25 },
        { "flatToDown25", TrackElemType::flatToDown25 },
        { "down25ToFlat", TrackElemType::down25ToFlat },
        { "leftQuarterTurn5Tiles", TrackElemType::leftQuarterTurn5Tiles },
        { "rightQuarterTurn5Tiles", TrackElemType::rightQuarterTurn5Tiles },
        { "sBendLeft", TrackElemType::sBendLeft },
        { "sBendRight", TrackElemType::sBendRight },
        { "leftQuarterTurn3Tiles", TrackElemType::leftQuarterTurn3Tiles },
        { "rightQuarterTurn3Tiles", TrackElemType::rightQuarterTurn3Tiles },
        { "leftQuarterTurn1Tile", TrackElemType::leftQuarterTurn1Tile },
        { "rightQuarterTurn1Tile", TrackElemType::rightQuarterTurn1Tile },
        { "leftEighthToDiag", TrackElemType::leftEighthToDiag },
        { "rightEighthToDiag", TrackElemType::rightEighthToDiag },
        { "leftEighthToOrthogonal", TrackElemType::leftEighthToOrthogonal },
        { "rightEighthToOrthogonal", TrackElemType::rightEighthToOrthogonal },
        { "diagFlat", TrackElemType::diagFlat },
    };

    static TrackElemType GetEquivalentPiece(TrackElemType trackType)
    {
        switch (trackType)
        {
            case TrackElemType::brakes:
            case TrackElemType::blockBrakes:
            case TrackElemType::booster:
                return TrackElemType::flat;
            case TrackElemType::diagBrakes:
            case TrackElemType::diagBlockBrakes:
            case TrackElemType::diagBooster:
                return TrackElemType::diagFlat;
            case TrackElemType::poweredLift:
                return TrackElemType::up25;
            default:
                return uncoverTrackType(trackType);
        }
    }

    const TrackAttachmentPiece* TrackAttachmentEntry::getPiece(TrackElemType trackType) const
    {
        const auto equivalentType = GetEquivalentPiece(trackType);
        const auto it = std::find_if(pieces.begin(), pieces.end(), [equivalentType](const TrackAttachmentPiece& piece) {
            return piece.trackType == equivalentType;
        });
        return it != pieces.end() ? &*it : nullptr;
    }

    void TrackAttachmentObject::Load()
    {
        GetStringTable().Sort();
        _legacyType.name = LanguageAllocateObjectString(GetName());
        _legacyType.image = LoadImages();

        _legacyType.scenery_tab_id = kObjectEntryIndexNull;
    }

    void TrackAttachmentObject::Unload()
    {
        LanguageFreeObjectString(_legacyType.name);
        UnloadImages();

        _legacyType.name = 0;
        _legacyType.image = 0;
    }

    void TrackAttachmentObject::DrawPreview(Drawing::RenderTarget& rt, int32_t width, int32_t height) const
    {
        const auto imageId = ImageId(_legacyType.image + kPreviewImage, Drawing::Colour::bordeauxRed, Drawing::Colour::yellow);
        GfxDrawSprite(rt, imageId, ScreenCoordsXY{ width / 2, height / 2 });
    }

    void TrackAttachmentObject::ReadPieces(IReadObjectContext* context, json_t& jPieces)
    {
        uint32_t nextSprite = 0;
        for (auto& jPiece : jPieces)
        {
            const auto it = kPieceNames.find(Json::GetString(jPiece));
            if (it == kPieceNames.end())
            {
                context->LogError(ObjectError::invalidProperty, "Unknown track piece.");
                return;
            }

            const auto& ted = TrackMetadata::GetTrackElementDescriptor(it->second);
            const auto numSequences = ted.sequenceData.numSequences;
            _legacyType.pieces.push_back({ it->second, numSequences, nextSprite });
            nextSprite += numSequences * kNumOrthogonalDirections * kNumTrackAttachmentSides;
        }
    }

    void TrackAttachmentObject::ReadBoundBoxes(IReadObjectContext* context, json_t& jBoundBoxes)
    {
        for (auto& jBoundBox : jBoundBoxes)
        {
            if (!jBoundBox.is_array() || jBoundBox.size() != 6)
            {
                context->LogError(ObjectError::invalidProperty, "Bounding boxes must have six numbers.");
                return;
            }

            _legacyType.boundBoxes.push_back(
                { { Json::GetNumber<int32_t>(jBoundBox[0]), Json::GetNumber<int32_t>(jBoundBox[1]),
                    Json::GetNumber<int32_t>(jBoundBox[2]) },
                  { Json::GetNumber<int32_t>(jBoundBox[3]), Json::GetNumber<int32_t>(jBoundBox[4]),
                    Json::GetNumber<int32_t>(jBoundBox[5]) } });
        }

        size_t numSprites = 0;
        for (const auto& piece : _legacyType.pieces)
        {
            numSprites += piece.numSequences * kNumOrthogonalDirections * kNumTrackAttachmentSides;
        }
        if (_legacyType.boundBoxes.size() != numSprites)
        {
            context->LogError(ObjectError::invalidProperty, "Number of bounding boxes does not match the track pieces.");
        }
    }

    void TrackAttachmentObject::ReadJson(IReadObjectContext* context, json_t& root)
    {
        Guard::Assert(root.is_object(), "TrackAttachmentObject::ReadJson expects parameter root to be object");

        json_t properties = root["properties"];
        if (properties.is_object())
        {
            _legacyType.tool_id = Cursor::FromString(Json::GetString(properties["cursor"]), CursorID::fenceDown);
            _legacyType.price = Json::GetNumber<money64>(properties["price"]);

            SetPrimarySceneryGroup(ObjectEntryDescriptor(Json::GetString(properties["sceneryGroup"])));

            ReadPieces(context, properties["trackPieces"]);
            ReadBoundBoxes(context, properties["boundBoxes"]);
        }

        PopulateTablesFromJson(context, root);
    }
} // namespace OpenRCT2
