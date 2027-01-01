/*****************************************************************************
 * Copyright (c) 2014-2027 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#pragma once

#include "../../localisation/StringIds.h"
#include "TrackElementDescriptor.h"

namespace OpenRCT2::TrackMetadata
{
    using PS = PaintSegment;

    static constexpr SequenceDescriptor kLeftCorkscrewUpSeq0 = {
        .clearance = { 0, 0, 0, 16, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b1010,
        .flags = { SequenceFlag::hasHeightMarker },
        .metalSupports = { MetalSupportPlace::centre },
        .blockedSegments = { {
            { PS::top, PS::centre, PS::topLeft, PS::topRight, PS::bottomLeft },                            // narrow
            { PS::top, PS::right, PS::bottom, PS::centre, PS::topRight, PS::bottomLeft, PS::bottomRight }, // inverted
            kSegmentsUnimplemented,                                                                        // wide
        } },
    };

    static constexpr SequenceDescriptor kLeftCorkscrewUpSeq1 = {
        .clearance = { -32, 0, 24, 32, { 0b0111, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = { {
            kSegmentsAll,           // narrow
            kSegmentsAll,           // inverted
            kSegmentsUnimplemented, // wide
        } },
    };

    static constexpr SequenceDescriptor kLeftCorkscrewUpSeq2 = {
        .clearance = { -32, -32, 48, 16, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0101,
        .flags = { SequenceFlag::hasHeightMarker },
        .metalSupports = { MetalSupportPlace::centre },
        .invertSegmentBlocking = true,
        .blockedSegments = { {
            { PS::bottom, PS::centre, PS::topLeft, PS::bottomLeft, PS::bottomRight },                   // narrow
            { PS::top, PS::right, PS::bottom, PS::centre, PS::topLeft, PS::topRight, PS::bottomRight }, // inverted
            kSegmentsUnimplemented,                                                                     // wide
        } },
    };

    static constexpr SequenceDescriptor kLeftFlyerCorkscrewUpSeq0 = {
        .clearance = { 0, 0, 0, 16, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b1010,
        .flags = { SequenceFlag::hasHeightMarker },
        .blockedSegments = kLeftCorkscrewUpSeq0.blockedSegments,
    };

    static constexpr SequenceDescriptor kLeftFlyerCorkscrewUpSeq1 = {
        .clearance = { -32, 0, 24, 32, { 0b0111, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = kLeftCorkscrewUpSeq1.blockedSegments,
    };

    static constexpr SequenceDescriptor kLeftFlyerCorkscrewUpSeq2 = {
        .clearance = { -32, -32, 48, 16, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0101,
        .flags = { SequenceFlag::hasHeightMarker },
        .invertSegmentBlocking = true,
        .blockedSegments = kLeftCorkscrewUpSeq2.blockedSegments,
    };

    static constexpr SequenceDescriptor kLeftFlyerCorkscrewDownSeq0 = {
        .clearance = { 0, 0, 0, 16, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b1010,
        .flags = { SequenceFlag::hasHeightMarker },
        .blockedSegments = { {
            kSegmentsUnimplemented,                                             // narrow
            { PS::top, PS::centre, PS::topLeft, PS::topRight, PS::bottomLeft }, // inverted
            kSegmentsUnimplemented,                                             // wide
        } },
    };

    static constexpr SequenceDescriptor kLeftFlyerCorkscrewDownSeq1 = {
        .clearance = { -32, 0, -24, 32, { 0b0111, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = { {
            kSegmentsUnimplemented, // narrow
            kSegmentsAll,           // inverted
            kSegmentsUnimplemented, // wide
        } },
    };

    static constexpr SequenceDescriptor kLeftFlyerCorkscrewDownSeq2 = {
        .clearance = { -32, -32, -48, 16, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0101,
        .flags = { SequenceFlag::hasHeightMarker },
        .invertSegmentBlocking = true,
        .blockedSegments = { {
            kSegmentsUnimplemented,                                                   // narrow
            { PS::bottom, PS::centre, PS::topLeft, PS::bottomLeft, PS::bottomRight }, // inverted
            kSegmentsUnimplemented,                                                   // wide
        } },
    };

    static constexpr SequenceDescriptor kLeftLargeCorkscrewUpSeq0 = {
        .clearance = { 0, 0, 0, 16, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b1010,
        .flags = { SequenceFlag::hasHeightMarker },
        .blockedSegments = { {
            { PS::top, PS::centre, PS::topLeft, PS::topRight, PS::bottomLeft }, // narrow
            kSegmentsUnimplemented,                                             // inverted
            kSegmentsUnimplemented,                                             // wide
        } },
    };

    static constexpr SequenceDescriptor kLeftLargeCorkscrewUpSeq1 = {
        .clearance = { -32, 0, 8, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0010,
        .blockedSegments = { {
            { PS::top, PS::left, PS::centre, PS::topLeft, PS::topRight, PS::bottomLeft }, // narrow
            kSegmentsUnimplemented,                                                       // inverted
            kSegmentsUnimplemented,                                                       // wide
        } },
    };

    static constexpr SequenceDescriptor kLeftLargeCorkscrewUpSeq2 = {
        .clearance = { -64, 0, 32, 24, { 0b0111, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = { {
            { PS::left, PS::centre, PS::topLeft, PS::bottomLeft }, // narrow
            kSegmentsUnimplemented,                                // inverted
            kSegmentsUnimplemented,                                // wide
        } },
    };

    static constexpr SequenceDescriptor kLeftLargeCorkscrewUpSeq3 = {
        .clearance = { -32, -32, 32, 24, { 0b1000, 0 }, {} },
        .allowedWallEdges = 0b1100,
        .blockedSegments = { {
            kSegmentsNone,          // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
    };

    static constexpr SequenceDescriptor kLeftLargeCorkscrewUpSeq4 = {
        .clearance = { -64, -32, 48, 40, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0001,
        .invertSegmentBlocking = true,
        .blockedSegments = { {
            { PS::left, PS::bottom, PS::centre, PS::topLeft, PS::bottomLeft, PS::bottomRight }, // narrow
            kSegmentsUnimplemented,                                                             // inverted
            kSegmentsUnimplemented,                                                             // wide
        } },
    };

    static constexpr SequenceDescriptor kLeftLargeCorkscrewUpSeq5 = {
        .clearance = { -64, -64, 72, 24, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0101,
        .flags = { SequenceFlag::hasHeightMarker },
        .invertSegmentBlocking = true,
        .blockedSegments = { {
            { PS::left, PS::bottom, PS::centre, PS::topLeft, PS::bottomLeft, PS::bottomRight }, // narrow
            kSegmentsUnimplemented,                                                             // inverted
            kSegmentsUnimplemented,                                                             // wide
        } },
    };

    constexpr auto kTEDLeftCorkscrewUp = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_LEFT,
        .coordinates = { 0, 3, 0, 80, -32, -32 },
        .pieceLength = 55,
        .curveChain = { TrackElemType::rightCorkscrewDown, TrackCurve::none },
        .priceModifier = 229376,
        .mirrorElement = TrackElemType::rightCorkscrewUp,
        .flags = { TrackElementFlag::up, TrackElementFlag::normalToInversion, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrew, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown, TrackRoll::none, 0 },
        .verticalFactor = EvaluatorConst<52>,
        .lateralFactor = EvaluatorConst<70>,
        .sequenceData = { 3, { kLeftCorkscrewUpSeq0, kLeftCorkscrewUpSeq1, kLeftCorkscrewUpSeq2 } },
    };

    constexpr auto kTEDRightCorkscrewUp = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_RIGHT,
        .coordinates = { 0, 1, 0, 80, -32, 32 },
        .pieceLength = 55,
        .curveChain = { TrackElemType::leftCorkscrewDown, TrackCurve::none },
        .priceModifier = 229376,
        .mirrorElement = TrackElemType::leftCorkscrewUp,
        .flags = { TrackElementFlag::up, TrackElementFlag::normalToInversion, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrew, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown, TrackRoll::none, 0 },
        .verticalFactor = EvaluatorConst<52>,
        .lateralFactor = EvaluatorConst<-70>,
        .sequenceData = kTEDLeftCorkscrewUp.sequenceData.flipXAxis(),
    };

    constexpr auto kTEDLeftCorkscrewDown = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_LEFT,
        .coordinates = { 0, 3, 0, -80, -32, -32 },
        .pieceLength = 55,
        .curveChain = { TrackCurve::none, TrackElemType::rightCorkscrewUp },
        .priceModifier = 229376,
        .mirrorElement = TrackElemType::rightCorkscrewDown,
        .flags = { TrackElementFlag::down, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrew, TrackPitch::none, TrackPitch::none, TrackRoll::none, TrackRoll::upsideDown,
                        -32 },
        .verticalFactor = EvaluatorConst<52>,
        .lateralFactor = EvaluatorConst<-70>,
        .sequenceData = kTEDRightCorkscrewUp.sequenceData.rotate(1).offset({ -32, -32, -80 }).reverse({ 2, 1, 0 }),
    };

    constexpr auto kTEDRightCorkscrewDown = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_RIGHT,
        .coordinates = { 0, 1, 0, -80, -32, 32 },
        .pieceLength = 55,
        .curveChain = { TrackCurve::none, TrackElemType::leftCorkscrewUp },
        .priceModifier = 229376,
        .mirrorElement = TrackElemType::leftCorkscrewDown,
        .flags = { TrackElementFlag::down, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrew, TrackPitch::none, TrackPitch::none, TrackRoll::none, TrackRoll::upsideDown,
                        -32 },
        .verticalFactor = EvaluatorConst<52>,
        .lateralFactor = EvaluatorConst<70>,
        .sequenceData = kTEDLeftCorkscrewDown.sequenceData.flipXAxis(),
    };

    constexpr auto kTEDLeftFlyerCorkscrewUp = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_LEFT,
        .coordinates = { 0, 3, 0, 48, -32, -32 },
        .pieceLength = 64,
        .curveChain = { TrackCurve::none, TrackCurve::none },
        .priceModifier = 229376,
        .mirrorElement = TrackElemType::rightFlyerCorkscrewUp,
        .flags = { TrackElementFlag::up, TrackElementFlag::normalToInversion, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrewUninverted, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown,
                        TrackRoll::none, 0 },
        .verticalFactor = EvaluatorConst<52>,
        .lateralFactor = EvaluatorConst<70>,
        .sequenceData = { 3, { kLeftFlyerCorkscrewUpSeq0, kLeftFlyerCorkscrewUpSeq1, kLeftFlyerCorkscrewUpSeq2 } },
    };

    constexpr auto kTEDRightFlyerCorkscrewUp = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_RIGHT,
        .coordinates = { 0, 1, 0, 48, -32, 32 },
        .pieceLength = 64,
        .curveChain = { TrackCurve::none, TrackCurve::none },
        .priceModifier = 229376,
        .mirrorElement = TrackElemType::leftFlyerCorkscrewUp,
        .flags = { TrackElementFlag::up, TrackElementFlag::normalToInversion, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrewUninverted, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown,
                        TrackRoll::none, 0 },
        .verticalFactor = EvaluatorConst<52>,
        .lateralFactor = EvaluatorConst<-70>,
        .sequenceData = kTEDLeftFlyerCorkscrewUp.sequenceData.flipXAxis(),
    };

    constexpr auto kTEDLeftFlyerCorkscrewDown = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_LEFT,
        .coordinates = { 0, 3, 0, -48, -32, -32 },
        .pieceLength = 64,
        .curveChain = { TrackCurve::none, TrackCurve::none },
        .priceModifier = 229376,
        .mirrorElement = TrackElemType::rightFlyerCorkscrewDown,
        .flags = { TrackElementFlag::down, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrewInverted, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown,
                        TrackRoll::none, -32 },
        .verticalFactor = EvaluatorConst<52>,
        .lateralFactor = EvaluatorConst<-70>,
        .sequenceData = { 3, { kLeftFlyerCorkscrewDownSeq0, kLeftFlyerCorkscrewDownSeq1, kLeftFlyerCorkscrewDownSeq2 } },
    };

    constexpr auto kTEDRightFlyerCorkscrewDown = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_RIGHT,
        .coordinates = { 0, 1, 0, -48, -32, 32 },
        .pieceLength = 64,
        .curveChain = { TrackCurve::none, TrackCurve::none },
        .priceModifier = 229376,
        .mirrorElement = TrackElemType::leftFlyerCorkscrewDown,
        .flags = { TrackElementFlag::down, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrewInverted, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown,
                        TrackRoll::none, -32 },
        .verticalFactor = EvaluatorConst<52>,
        .lateralFactor = EvaluatorConst<70>,
        .sequenceData = kTEDLeftFlyerCorkscrewDown.sequenceData.flipXAxis(),
    };

    constexpr auto kTEDLeftLargeCorkscrewUp = TrackElementDescriptor{
        .description = STR_LARGE_HALF_CORKSCREW_LEFT,
        .coordinates = { 0, 3, 0, 112, -64, -64 },
        .pieceLength = 96,
        .curveChain = { TrackElemType::rightLargeCorkscrewDown, TrackCurve::none },
        .priceModifier = 360448,
        .mirrorElement = TrackElemType::rightLargeCorkscrewUp,
        .flags = { TrackElementFlag::up, TrackElementFlag::normalToInversion, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrewLarge, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown, TrackRoll::none,
                        32 },
        .verticalFactor = EvaluatorConst<89>,
        .lateralFactor = EvaluatorConst<117>,
        .sequenceData = { 6,
                          { kLeftLargeCorkscrewUpSeq0, kLeftLargeCorkscrewUpSeq1, kLeftLargeCorkscrewUpSeq2,
                            kLeftLargeCorkscrewUpSeq3, kLeftLargeCorkscrewUpSeq4, kLeftLargeCorkscrewUpSeq5 } },
    };

    constexpr auto kTEDRightLargeCorkscrewUp = TrackElementDescriptor{
        .description = STR_LARGE_HALF_CORKSCREW_RIGHT,
        .coordinates = { 0, 1, 0, 112, -64, 64 },
        .pieceLength = 96,
        .curveChain = { TrackElemType::leftLargeCorkscrewDown, TrackCurve::none },
        .priceModifier = 360448,
        .mirrorElement = TrackElemType::leftLargeCorkscrewUp,
        .flags = { TrackElementFlag::up, TrackElementFlag::normalToInversion, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrewLarge, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown, TrackRoll::none,
                        32 },
        .verticalFactor = EvaluatorConst<89>,
        .lateralFactor = EvaluatorConst<-117>,
        .sequenceData = kTEDLeftLargeCorkscrewUp.sequenceData.flipXAxis(),
    };

    constexpr auto kTEDLeftLargeCorkscrewDown = TrackElementDescriptor{
        .description = STR_LARGE_HALF_CORKSCREW_LEFT,
        .coordinates = { 0, 3, 0, -112, -64, -64 },
        .pieceLength = 96,
        .curveChain = { TrackCurve::none, TrackElemType::rightLargeCorkscrewUp },
        .priceModifier = 360448,
        .mirrorElement = TrackElemType::rightLargeCorkscrewDown,
        .flags = { TrackElementFlag::down, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrewLarge, TrackPitch::none, TrackPitch::none, TrackRoll::none, TrackRoll::upsideDown,
                        -32 },
        .verticalFactor = EvaluatorConst<89>,
        .lateralFactor = EvaluatorConst<-117>,
        .sequenceData = kTEDRightLargeCorkscrewUp.sequenceData.rotate(1)
                            .offset({ -64, -64, -112 })
                            .reverse({ 5, 4, 3, 2, 1, 0 }),
    };

    constexpr auto kTEDRightLargeCorkscrewDown = TrackElementDescriptor{
        .description = STR_LARGE_HALF_CORKSCREW_RIGHT,
        .coordinates = { 0, 1, 0, -112, -64, 64 },
        .pieceLength = 96,
        .curveChain = { TrackCurve::none, TrackElemType::leftLargeCorkscrewUp },
        .priceModifier = 360448,
        .mirrorElement = TrackElemType::leftLargeCorkscrewDown,
        .flags = { TrackElementFlag::down, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::corkscrewLarge, TrackPitch::none, TrackPitch::none, TrackRoll::none, TrackRoll::upsideDown,
                        -32 },
        .verticalFactor = EvaluatorConst<89>,
        .lateralFactor = EvaluatorConst<117>,
        .sequenceData = kTEDLeftLargeCorkscrewDown.sequenceData.flipXAxis(),
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewUpSeq0 = {
        .clearance = { 0, 0, 0, 0, { 0b1101, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .flags = { SequenceFlag::hasHeightMarker },
        .metalSupports = { MetalSupportPlace::rightCorner },
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                // inverted
            kSegmentsUnimplemented,                                                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewUpSeq0.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewUpSeq1 = {
        .clearance = { -32, 0, 0, 0, { 0b0001, 0 }, {} },
        .allowedWallEdges = 0b1001,
        .blockedSegments = { {
            { PS::right, PS::bottomRight, PS::bottom, PS::bottomLeft }, // narrow
            kSegmentsUnimplemented,                                     // inverted
            kSegmentsUnimplemented,                                     // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewUpSeq1.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewUpSeq2 = {
        .clearance = { 0, 32, 0, 0, { 0b0100, 0 }, {} },
        .allowedWallEdges = 0b0110,
        .blockedSegments = { {
            { PS::top },            // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewUpSeq2.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewUpSeq3 = {
        .clearance = { -32, 32, 0, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0010,
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::bottomLeft, PS::left, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                  // inverted
            kSegmentsUnimplemented,                                                                  // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewUpSeq3.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewUpSeq4 = {
        .clearance = { -64, 32, 16, 56, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b1010,
        .metalSupports = { MetalSupportPlace::bottomCorner },
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::bottomRight, PS::bottom, PS::bottomLeft, PS::left, PS::topLeft,
              PS::centre },         // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewUpSeq4.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewUpSeq5 = {
        .clearance = { -96, 32, 56, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0010,
        .metalSupports = { MetalSupportPlace::topCorner },
        .blockedSegments = { {
            { PS::top, PS::bottom, PS::bottomLeft, PS::left, PS::topLeft }, // narrow
            kSegmentsUnimplemented,                                         // inverted
            kSegmentsUnimplemented,                                         // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewUpSeq5.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewUpSeq6 = {
        .clearance = { -128, 32, 80, 8, { 0b0010, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = { {
            { PS::left },           // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewUpSeq6.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewUpSeq7 = {
        .clearance = { -96, 0, 80, 8, { 0b1000, 0 }, {} },
        .allowedWallEdges = 0b1100,
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottom }, // narrow
            kSegmentsUnimplemented,                                   // inverted
            kSegmentsUnimplemented,                                   // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewUpSeq7.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewUpSeq8 = {
        .clearance = { -128, 0, 80, 8, { 0b1011, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .flags = { SequenceFlag::hasHeightMarker },
        .blockedSegments = { {
            { PS::topRight, PS::bottomRight, PS::bottom, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                 // inverted
            kSegmentsUnimplemented,                                                                 // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewUpSeq8.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewUpSeq0 = {
        .clearance = { 0, 0, 0, 0, { 0b1101, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .flags = { SequenceFlag::hasHeightMarker },
        .metalSupports = { MetalSupportPlace::rightCorner },
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                // inverted
            kSegmentsUnimplemented,                                                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewUpSeq0.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewUpSeq1 = {
        .clearance = { 0, 32, 0, 0, { 0b0100, 0 }, {} },
        .allowedWallEdges = 0b0110,
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::topLeft }, // narrow
            kSegmentsUnimplemented,                            // inverted
            kSegmentsUnimplemented,                            // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewUpSeq1.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewUpSeq2 = {
        .clearance = { -32, 0, 0, 0, { 0b0001, 0 }, {} },
        .allowedWallEdges = 0b1001,
        .blockedSegments = { {
            { PS::bottom },         // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewUpSeq2.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewUpSeq3 = {
        .clearance = { -32, 32, 0, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0001,
        .blockedSegments = { {
            { PS::right, PS::bottomRight, PS::bottom, PS::bottomLeft, PS::left, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                        // inverted
            kSegmentsUnimplemented,                                                                        // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewUpSeq3.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewUpSeq4 = {
        .clearance = { -32, 64, 16, 56, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0101,
        .metalSupports = { MetalSupportPlace::topCorner },
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::bottomRight, PS::bottom, PS::bottomLeft, PS::left, PS::topLeft,
              PS::centre },         // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewUpSeq4.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewUpSeq5 = {
        .clearance = { -32, 96, 56, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0001,
        .metalSupports = { MetalSupportPlace::bottomCorner },
        .blockedSegments = { {
            { PS::top, PS::bottom, PS::bottomLeft, PS::left, PS::topLeft }, // narrow
            kSegmentsUnimplemented,                                         // inverted
            kSegmentsUnimplemented,                                         // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewUpSeq5.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewUpSeq6 = {
        .clearance = { -32, 128, 80, 8, { 0b0010, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = { {
            { PS::left },           // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewUpSeq6.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewUpSeq7 = {
        .clearance = { 0, 96, 80, 8, { 0b1000, 0 }, {} },
        .allowedWallEdges = 0b1100,
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::bottomRight }, // narrow
            kSegmentsUnimplemented,                                // inverted
            kSegmentsUnimplemented,                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewUpSeq7.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewUpSeq8 = {
        .clearance = { 0, 128, 80, 8, { 0b1110, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .flags = { SequenceFlag::hasHeightMarker },
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                              // inverted
            kSegmentsUnimplemented,                                                              // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewUpSeq8.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewDownSeq0 = {
        .clearance = { 0, 0, 80, 8, { 0b1000, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                // inverted
            kSegmentsUnimplemented,                                                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewDownSeq0.clearance, 0, false),
        .reversedTrackSequence = 8,
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewDownSeq1 = {
        .clearance = { -32, 0, 80, 8, { 0b0001, 0 }, {} },
        .allowedWallEdges = 0b1001,
        .blockedSegments = { {
            { PS::right, PS::bottomRight, PS::bottom, PS::bottomLeft }, // narrow
            kSegmentsUnimplemented,                                     // inverted
            kSegmentsUnimplemented,                                     // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewDownSeq1.clearance, 0, false),
        .reversedTrackSequence = 7,
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewDownSeq2 = {
        .clearance = { 0, 32, 80, 8, { 0b0100, 0 }, {} },
        .allowedWallEdges = 0b0110,
        .blockedSegments = { {
            { PS::top },            // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewDownSeq2.clearance, 0, false),
        .reversedTrackSequence = 6,
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewDownSeq3 = {
        .clearance = { -32, 32, 56, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0010,
        .metalSupports = { MetalSupportPlace::leftCorner },
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::left, PS::topLeft }, // narrow
            kSegmentsUnimplemented,                                      // inverted
            kSegmentsUnimplemented,                                      // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewDownSeq3.clearance, 0, false),
        .reversedTrackSequence = 5,
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewDownSeq4 = {
        .clearance = { -64, 32, 16, 56, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b1010,
        .metalSupports = { MetalSupportPlace::rightCorner },
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::bottomRight, PS::bottom, PS::bottomLeft, PS::left, PS::topLeft,
              PS::centre },         // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewDownSeq4.clearance, 0, false),
        .reversedTrackSequence = 4,
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewDownSeq5 = {
        .clearance = { -96, 32, 0, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0010,
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::bottom, PS::bottomLeft, PS::left, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                   // inverted
            kSegmentsUnimplemented,                                                                   // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewDownSeq5.clearance, 0, true),
        .reversedTrackSequence = 3,
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewDownSeq6 = {
        .clearance = { -128, 32, 0, 0, { 0b0010, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = { {
            { PS::left },           // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewDownSeq6.clearance, 0, true),
        .reversedTrackSequence = 2,
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewDownSeq7 = {
        .clearance = { -96, 0, 0, 0, { 0b1000, 0 }, {} },
        .allowedWallEdges = 0b1100,
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottom }, // narrow
            kSegmentsUnimplemented,                                   // inverted
            kSegmentsUnimplemented,                                   // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewDownSeq7.clearance, 0, true),
        .reversedTrackSequence = 1,
    };

    static constexpr SequenceDescriptor kDiagLeftLargeCorkscrewDownSeq8 = {
        .clearance = { -128, 0, 0, 0, { 0b0001, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .metalSupports = { MetalSupportPlace::bottomCorner },
        .blockedSegments = { {
            { PS::topRight, PS::bottomRight, PS::bottom, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                 // inverted
            kSegmentsUnimplemented,                                                                 // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftLargeCorkscrewDownSeq8.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewDownSeq0 = {
        .clearance = { 0, 0, 80, 8, { 0b1000, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                // inverted
            kSegmentsUnimplemented,                                                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewDownSeq0.clearance, 0, false),
        .reversedTrackSequence = 8,
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewDownSeq1 = {
        .clearance = { 0, 32, 80, 8, { 0b0100, 0 }, {} },
        .allowedWallEdges = 0b0110,
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::topLeft }, // narrow
            kSegmentsUnimplemented,                            // inverted
            kSegmentsUnimplemented,                            // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewDownSeq1.clearance, 0, false),
        .reversedTrackSequence = 7,
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewDownSeq2 = {
        .clearance = { -32, 0, 80, 8, { 0b0001, 0 }, {} },
        .allowedWallEdges = 0b1001,
        .blockedSegments = { {
            { PS::bottom },         // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewDownSeq2.clearance, 0, false),
        .reversedTrackSequence = 6,
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewDownSeq3 = {
        .clearance = { -32, 32, 56, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0001,
        .metalSupports = { MetalSupportPlace::leftCorner },
        .blockedSegments = { {
            { PS::right, PS::bottomRight, PS::bottom, PS::bottomLeft, PS::left }, // narrow
            kSegmentsUnimplemented,                                               // inverted
            kSegmentsUnimplemented,                                               // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewDownSeq3.clearance, 0, false),
        .reversedTrackSequence = 5,
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewDownSeq4 = {
        .clearance = { -32, 64, 16, 56, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0101,
        .metalSupports = { MetalSupportPlace::rightCorner },
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::bottomRight, PS::bottom, PS::bottomLeft, PS::left, PS::topLeft,
              PS::centre },         // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewDownSeq4.clearance, 0, false),
        .reversedTrackSequence = 4,
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewDownSeq5 = {
        .clearance = { -32, 96, 0, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0001,
        .blockedSegments = { {
            { PS::top, PS::bottomRight, PS::bottom, PS::bottomLeft, PS::left, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                      // inverted
            kSegmentsUnimplemented,                                                                      // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewDownSeq5.clearance, 0, true),
        .reversedTrackSequence = 3,
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewDownSeq6 = {
        .clearance = { -32, 128, 0, 0, { 0b0010, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = { {
            { PS::left },           // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewDownSeq6.clearance, 0, true),
        .reversedTrackSequence = 2,
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewDownSeq7 = {
        .clearance = { 0, 96, 0, 0, { 0b1000, 0 }, {} },
        .allowedWallEdges = 0b1100,
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::bottomRight }, // narrow
            kSegmentsUnimplemented,                                // inverted
            kSegmentsUnimplemented,                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewDownSeq7.clearance, 0, true),
        .reversedTrackSequence = 1,
    };

    static constexpr SequenceDescriptor kDiagRightLargeCorkscrewDownSeq8 = {
        .clearance = { 0, 128, 0, 0, { 0b0100, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .metalSupports = { MetalSupportPlace::topCorner },
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                              // inverted
            kSegmentsUnimplemented,                                                              // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightLargeCorkscrewDownSeq8.clearance, 0, true),
    };

    constexpr auto kTEDDiagLeftLargeCorkscrewUp = TrackElementDescriptor{
        .description = STR_LARGE_HALF_CORKSCREW_LEFT,
        .coordinates = { 4, 7, 0, 112, -128, 0 },
        .pieceLength = 96,
        .curveChain = { TrackElemType::diagRightLargeCorkscrewDown, TrackCurve::none },
        .priceModifier = 425984,
        .mirrorElement = TrackElemType::diagRightLargeCorkscrewUp,
        .flags = { TrackElementFlag::up, TrackElementFlag::normalToInversion, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::diagCorkscrewLarge, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown,
                        TrackRoll::none, 32 },
        .verticalFactor = EvaluatorConst<101>,
        .lateralFactor = EvaluatorConst<132>,
        .sequenceData = { 9,
                          { kDiagLeftLargeCorkscrewUpSeq0, kDiagLeftLargeCorkscrewUpSeq1, kDiagLeftLargeCorkscrewUpSeq2,
                            kDiagLeftLargeCorkscrewUpSeq3, kDiagLeftLargeCorkscrewUpSeq4, kDiagLeftLargeCorkscrewUpSeq5,
                            kDiagLeftLargeCorkscrewUpSeq6, kDiagLeftLargeCorkscrewUpSeq7, kDiagLeftLargeCorkscrewUpSeq8 } }
    };

    constexpr auto kTEDDiagRightLargeCorkscrewUp = TrackElementDescriptor{
        .description = STR_LARGE_HALF_CORKSCREW_RIGHT,
        .coordinates = { 4, 5, 0, 112, 0, 128 },
        .pieceLength = 96,
        .curveChain = { TrackElemType::diagLeftLargeCorkscrewDown, TrackCurve::none },
        .priceModifier = 425984,
        .mirrorElement = TrackElemType::diagLeftLargeCorkscrewUp,
        .flags = { TrackElementFlag::up, TrackElementFlag::normalToInversion, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::diagCorkscrewLarge, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown,
                        TrackRoll::none, 32 },
        .verticalFactor = EvaluatorConst<101>,
        .lateralFactor = EvaluatorConst<-132>,
        .sequenceData = { 9,
                          { kDiagRightLargeCorkscrewUpSeq0, kDiagRightLargeCorkscrewUpSeq1, kDiagRightLargeCorkscrewUpSeq2,
                            kDiagRightLargeCorkscrewUpSeq3, kDiagRightLargeCorkscrewUpSeq4, kDiagRightLargeCorkscrewUpSeq5,
                            kDiagRightLargeCorkscrewUpSeq6, kDiagRightLargeCorkscrewUpSeq7, kDiagRightLargeCorkscrewUpSeq8 } }
    };

    constexpr auto kTEDDiagLeftLargeCorkscrewDown = TrackElementDescriptor{
        .description = STR_LARGE_HALF_CORKSCREW_LEFT,
        .coordinates = { 4, 7, 112, 0, -128, 0 },
        .pieceLength = 96,
        .curveChain = { TrackCurve::none, TrackElemType::diagRightLargeCorkscrewUp },
        .priceModifier = 425984,
        .mirrorElement = TrackElemType::diagRightLargeCorkscrewDown,
        .flags = { TrackElementFlag::down, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::diagCorkscrewLarge, TrackPitch::none, TrackPitch::none, TrackRoll::none,
                        TrackRoll::upsideDown, -32 },
        .verticalFactor = EvaluatorConst<101>,
        .lateralFactor = EvaluatorConst<-132>,
        .reversedRotationOffset = 1,
        .sequenceData = { 9,
                          { kDiagLeftLargeCorkscrewDownSeq0, kDiagLeftLargeCorkscrewDownSeq1, kDiagLeftLargeCorkscrewDownSeq2,
                            kDiagLeftLargeCorkscrewDownSeq3, kDiagLeftLargeCorkscrewDownSeq4, kDiagLeftLargeCorkscrewDownSeq5,
                            kDiagLeftLargeCorkscrewDownSeq6, kDiagLeftLargeCorkscrewDownSeq7,
                            kDiagLeftLargeCorkscrewDownSeq8 } }
    };

    constexpr auto kTEDDiagRightLargeCorkscrewDown = TrackElementDescriptor{
        .description = STR_LARGE_HALF_CORKSCREW_RIGHT,
        .coordinates = { 4, 5, 112, 0, 0, 128 },
        .pieceLength = 96,
        .curveChain = { TrackCurve::none, TrackElemType::diagLeftLargeCorkscrewUp },
        .priceModifier = 425984,
        .mirrorElement = TrackElemType::diagLeftLargeCorkscrewDown,
        .flags = { TrackElementFlag::down, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::diagCorkscrewLarge, TrackPitch::none, TrackPitch::none, TrackRoll::none,
                        TrackRoll::upsideDown, -32 },
        .verticalFactor = EvaluatorConst<101>,
        .lateralFactor = EvaluatorConst<132>,
        .reversedRotationOffset = 3,
        .sequenceData = { 9,
                          { kDiagRightLargeCorkscrewDownSeq0, kDiagRightLargeCorkscrewDownSeq1,
                            kDiagRightLargeCorkscrewDownSeq2, kDiagRightLargeCorkscrewDownSeq3,
                            kDiagRightLargeCorkscrewDownSeq4, kDiagRightLargeCorkscrewDownSeq5,
                            kDiagRightLargeCorkscrewDownSeq6, kDiagRightLargeCorkscrewDownSeq7,
                            kDiagRightLargeCorkscrewDownSeq8 } }
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewUpSeq0 = {
        .clearance = { 0, 0, 0, 0, { 0b1101, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .flags = { SequenceFlag::hasHeightMarker },
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                // inverted
            kSegmentsUnimplemented,                                                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewUpSeq0.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewUpSeq1 = {
        .clearance = { -32, 0, 0, 0, { 0b0011, 0 }, {} },
        .allowedWallEdges = 0b1000,
        .blockedSegments = { {
            { PS::right, PS::bottomRight, PS::bottom, PS::bottomLeft }, // narrow
            kSegmentsUnimplemented,                                     // inverted
            kSegmentsUnimplemented,                                     // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewUpSeq1.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewUpSeq2 = {
        .clearance = { 0, 32, 0, 0, { 0b0100, 0 }, {} },
        .allowedWallEdges = 0b0110,
        .blockedSegments = { {
            { PS::top },            // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewUpSeq2.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewUpSeq3 = {
        .clearance = { -32, 32, 0, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0010,
        .metalSupports = { MetalSupportPlace::leftCorner },
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::bottomLeft, PS::left, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                       // inverted
            kSegmentsUnimplemented,                                                       // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewUpSeq3.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewUpSeq4 = {
        .clearance = { -64, 32, 24, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0010,
        .metalSupports = { MetalSupportPlace::topCorner },
        .blockedSegments = { {
            { PS::top, PS::left, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                         // inverted
            kSegmentsUnimplemented,                         // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewUpSeq4.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewUpSeq5 = {
        .clearance = { -96, 32, 48, 8, { 0b0011, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = { {
            { PS::left },           // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewUpSeq5.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewUpSeq6 = {
        .clearance = { -64, 0, 48, 8, { 0b1000, 0 }, {} },
        .allowedWallEdges = 0b1000,
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottom }, // narrow
            kSegmentsUnimplemented,                                   // inverted
            kSegmentsUnimplemented,                                   // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewUpSeq6.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewUpSeq7 = {
        .clearance = { -96, 0, 48, 8, { 0b1011, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .flags = { SequenceFlag::hasHeightMarker },
        .blockedSegments = { {
            { PS::topRight, PS::bottomRight, PS::bottom, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                 // inverted
            kSegmentsUnimplemented,                                                                 // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewUpSeq7.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewUpSeq0 = {
        .clearance = { 0, 0, 0, 0, { 0b1101, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .flags = { SequenceFlag::hasHeightMarker },
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                // inverted
            kSegmentsUnimplemented,                                                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewUpSeq0.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewUpSeq1 = {
        .clearance = { 0, 32, 0, 0, { 0b0110, 0 }, {} },
        .allowedWallEdges = 0b0100,
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::topLeft }, // narrow
            kSegmentsUnimplemented,                            // inverted
            kSegmentsUnimplemented,                            // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewUpSeq1.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewUpSeq2 = {
        .clearance = { -32, 0, 0, 0, { 0b0001, 0 }, {} },
        .allowedWallEdges = 0b1001,
        .blockedSegments = { {
            { PS::bottom },         // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewUpSeq2.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewUpSeq3 = {
        .clearance = { -32, 32, 0, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0001,
        .metalSupports = { MetalSupportPlace::leftCorner },
        .blockedSegments = { {
            { PS::bottomRight, PS::bottom, PS::bottomLeft, PS::left, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                             // inverted
            kSegmentsUnimplemented,                                                             // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewUpSeq3.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewUpSeq4 = {
        .clearance = { -32, 64, 24, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0001,
        .metalSupports = { MetalSupportPlace::bottomCorner },
        .blockedSegments = { {
            { PS::bottom, PS::bottomLeft, PS::left, PS::centre }, // narrow
            kSegmentsUnimplemented,                               // inverted
            kSegmentsUnimplemented,                               // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewUpSeq4.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewUpSeq5 = {
        .clearance = { -32, 96, 48, 8, { 0b0110, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = { {
            { PS::left },           // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewUpSeq5.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewUpSeq6 = {
        .clearance = { 0, 64, 48, 8, { 0b1000, 0 }, {} },
        .allowedWallEdges = 0b0100,
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::bottomRight }, // narrow
            kSegmentsUnimplemented,                                // inverted
            kSegmentsUnimplemented,                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewUpSeq6.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewUpSeq7 = {
        .clearance = { 0, 96, 48, 8, { 0b1110, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .flags = { SequenceFlag::hasHeightMarker },
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                              // inverted
            kSegmentsUnimplemented,                                                              // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewUpSeq7.clearance, 0, false),
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewDownSeq0 = {
        .clearance = { 0, 0, 48, 8, { 0b1000, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                // inverted
            kSegmentsUnimplemented,                                                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewDownSeq0.clearance, 0, false),
        .reversedTrackSequence = 7,
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewDownSeq1 = {
        .clearance = { -32, 0, 48, 8, { 0b0001, 0 }, {} },
        .allowedWallEdges = 0b1000,
        .blockedSegments = { {
            { PS::right, PS::bottomRight, PS::bottom, PS::bottomLeft }, // narrow
            kSegmentsUnimplemented,                                     // inverted
            kSegmentsUnimplemented,                                     // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewDownSeq1.clearance, 0, false),
        .reversedTrackSequence = 6,
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewDownSeq2 = {
        .clearance = { 0, 32, 48, 8, { 0b1100, 0 }, {} },
        .allowedWallEdges = 0b0110,
        .blockedSegments = { {
            { PS::top },            // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewDownSeq2.clearance, 0, false),
        .reversedTrackSequence = 5,
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewDownSeq3 = {
        .clearance = { -32, 32, 24, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0010,
        .metalSupports = { MetalSupportPlace::leftCorner },
        .blockedSegments = { {
            { PS::top, PS::left, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                         // inverted
            kSegmentsUnimplemented,                         // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewDownSeq3.clearance, 0, false),
        .reversedTrackSequence = 4,
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewDownSeq4 = {
        .clearance = { -64, 32, 0, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0010,
        .metalSupports = { MetalSupportPlace::topCorner },
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::bottomLeft, PS::left, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                       // inverted
            kSegmentsUnimplemented,                                                       // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewDownSeq4.clearance, 0, true),
        .reversedTrackSequence = 3,
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewDownSeq5 = {
        .clearance = { -96, 32, 0, 0, { 0b0010, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = { {
            { PS::left },           // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewDownSeq5.clearance, 0, true),
        .reversedTrackSequence = 2,
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewDownSeq6 = {
        .clearance = { -64, 0, 0, 0, { 0b1100, 0 }, {} },
        .allowedWallEdges = 0b1000,
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottom }, // narrow
            kSegmentsUnimplemented,                                   // inverted
            kSegmentsUnimplemented,                                   // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewDownSeq6.clearance, 0, true),
        .reversedTrackSequence = 1,
    };

    static constexpr SequenceDescriptor kDiagLeftCorkscrewDownSeq7 = {
        .clearance = { -96, 0, 0, 0, { 0b0001, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .blockedSegments = { {
            { PS::topRight, PS::bottomRight, PS::bottom, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                 // inverted
            kSegmentsUnimplemented,                                                                 // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagLeftCorkscrewDownSeq7.clearance, 0, true),
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewDownSeq0 = {
        .clearance = { 0, 0, 48, 8, { 0b1000, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .blockedSegments = { {
            { PS::topRight, PS::right, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                                // inverted
            kSegmentsUnimplemented,                                                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewDownSeq0.clearance, 0, false),
        .reversedTrackSequence = 7,
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewDownSeq1 = {
        .clearance = { 0, 32, 48, 8, { 0b0100, 0 }, {} },
        .allowedWallEdges = 0b0100,
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::topLeft }, // narrow
            kSegmentsUnimplemented,                            // inverted
            kSegmentsUnimplemented,                            // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewDownSeq1.clearance, 0, false),
        .reversedTrackSequence = 6,
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewDownSeq2 = {
        .clearance = { -32, 0, 48, 8, { 0b1001, 0 }, {} },
        .allowedWallEdges = 0b1001,
        .blockedSegments = { {
            { PS::bottom },         // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewDownSeq2.clearance, 0, false),
        .reversedTrackSequence = 5,
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewDownSeq3 = {
        .clearance = { -32, 32, 24, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0001,
        .metalSupports = { MetalSupportPlace::leftCorner },
        .blockedSegments = { {
            { PS::bottom, PS::bottomLeft, PS::left, PS::centre }, // narrow
            kSegmentsUnimplemented,                               // inverted
            kSegmentsUnimplemented,                               // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewDownSeq3.clearance, 0, false),
        .reversedTrackSequence = 4,
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewDownSeq4 = {
        .clearance = { -32, 64, 0, 32, { 0b1111, 0 }, {} },
        .allowedWallEdges = 0b0001,
        .metalSupports = { MetalSupportPlace::bottomCorner },
        .blockedSegments = { {
            { PS::bottomRight, PS::bottom, PS::bottomLeft, PS::left, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                             // inverted
            kSegmentsUnimplemented,                                                             // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewDownSeq4.clearance, 0, true),
        .reversedTrackSequence = 3,
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewDownSeq5 = {
        .clearance = { -32, 96, 0, 0, { 0b0010, 0 }, {} },
        .allowedWallEdges = 0b0011,
        .blockedSegments = { {
            { PS::left },           // narrow
            kSegmentsUnimplemented, // inverted
            kSegmentsUnimplemented, // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewDownSeq5.clearance, 0, true),
        .reversedTrackSequence = 2,
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewDownSeq6 = {
        .clearance = { 0, 64, 0, 0, { 0b1001, 0 }, {} },
        .allowedWallEdges = 0b0100,
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::right, PS::bottomRight }, // narrow
            kSegmentsUnimplemented,                                // inverted
            kSegmentsUnimplemented,                                // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewDownSeq6.clearance, 0, true),
        .reversedTrackSequence = 1,
    };

    static constexpr SequenceDescriptor kDiagRightCorkscrewDownSeq7 = {
        .clearance = { 0, 96, 0, 0, { 0b0100, 0 }, {} },
        .allowedWallEdges = 0b0000,
        .blockedSegments = { {
            { PS::top, PS::topRight, PS::bottomRight, PS::bottomLeft, PS::topLeft, PS::centre }, // narrow
            kSegmentsUnimplemented,                                                              // inverted
            kSegmentsUnimplemented,                                                              // wide
        } },
        .generalSupportHeight = calculateGeneralSupportHeight(kDiagRightCorkscrewDownSeq7.clearance, 0, true),
    };

    constexpr auto kTEDDiagLeftCorkscrewUp = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_LEFT,
        .coordinates = { 4, 7, 0, 80, -96, 0 },
        .pieceLength = 96,
        .curveChain = { TrackElemType::diagRightCorkscrewDown, TrackCurve::none },
        .priceModifier = 294912,
        .mirrorElement = TrackElemType::diagRightCorkscrewUp,
        .flags = { TrackElementFlag::up, TrackElementFlag::normalToInversion, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::diagCorkscrew, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown, TrackRoll::none,
                        32 },
        .verticalFactor = EvaluatorConst<74>,
        .lateralFactor = EvaluatorConst<99>,
        .sequenceData = { 8,
                          { kDiagLeftCorkscrewUpSeq0, kDiagLeftCorkscrewUpSeq1, kDiagLeftCorkscrewUpSeq2,
                            kDiagLeftCorkscrewUpSeq3, kDiagLeftCorkscrewUpSeq4, kDiagLeftCorkscrewUpSeq5,
                            kDiagLeftCorkscrewUpSeq6, kDiagLeftCorkscrewUpSeq7 } }
    };

    constexpr auto kTEDDiagRightCorkscrewUp = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_RIGHT,
        .coordinates = { 4, 5, 0, 80, 0, 96 },
        .pieceLength = 96,
        .curveChain = { TrackElemType::diagLeftCorkscrewDown, TrackCurve::none },
        .priceModifier = 294912,
        .mirrorElement = TrackElemType::diagLeftCorkscrewUp,
        .flags = { TrackElementFlag::up, TrackElementFlag::normalToInversion, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::diagCorkscrew, TrackPitch::none, TrackPitch::none, TrackRoll::upsideDown, TrackRoll::none,
                        32 },
        .verticalFactor = EvaluatorConst<74>,
        .lateralFactor = EvaluatorConst<-99>,
        .sequenceData = { 8,
                          { kDiagRightCorkscrewUpSeq0, kDiagRightCorkscrewUpSeq1, kDiagRightCorkscrewUpSeq2,
                            kDiagRightCorkscrewUpSeq3, kDiagRightCorkscrewUpSeq4, kDiagRightCorkscrewUpSeq5,
                            kDiagRightCorkscrewUpSeq6, kDiagRightCorkscrewUpSeq7 } }
    };

    constexpr auto kTEDDiagLeftCorkscrewDown = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_LEFT,
        .coordinates = { 4, 7, 80, 0, -96, 0 },
        .pieceLength = 96,
        .curveChain = { TrackCurve::none, TrackElemType::diagRightCorkscrewUp },
        .priceModifier = 294912,
        .mirrorElement = TrackElemType::diagRightCorkscrewDown,
        .flags = { TrackElementFlag::down, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::diagCorkscrew, TrackPitch::none, TrackPitch::none, TrackRoll::none, TrackRoll::upsideDown,
                        -32 },
        .verticalFactor = EvaluatorConst<74>,
        .lateralFactor = EvaluatorConst<-99>,
        .reversedRotationOffset = 1,
        .sequenceData = { 8,
                          { kDiagLeftCorkscrewDownSeq0, kDiagLeftCorkscrewDownSeq1, kDiagLeftCorkscrewDownSeq2,
                            kDiagLeftCorkscrewDownSeq3, kDiagLeftCorkscrewDownSeq4, kDiagLeftCorkscrewDownSeq5,
                            kDiagLeftCorkscrewDownSeq6, kDiagLeftCorkscrewDownSeq7 } }
    };

    constexpr auto kTEDDiagRightCorkscrewDown = TrackElementDescriptor{
        .description = STR_HALF_CORKSCREW_RIGHT,
        .coordinates = { 4, 5, 80, 0, 0, 96 },
        .pieceLength = 96,
        .curveChain = { TrackCurve::none, TrackElemType::diagLeftCorkscrewUp },
        .priceModifier = 294912,
        .mirrorElement = TrackElemType::diagLeftCorkscrewDown,
        .flags = { TrackElementFlag::down, TrackElementFlag::inversionToNormal },
        .definition = { TrackGroup::diagCorkscrew, TrackPitch::none, TrackPitch::none, TrackRoll::none, TrackRoll::upsideDown,
                        -32 },
        .verticalFactor = EvaluatorConst<74>,
        .lateralFactor = EvaluatorConst<99>,
        .reversedRotationOffset = 3,
        .sequenceData = { 8,
                          { kDiagRightCorkscrewDownSeq0, kDiagRightCorkscrewDownSeq1, kDiagRightCorkscrewDownSeq2,
                            kDiagRightCorkscrewDownSeq3, kDiagRightCorkscrewDownSeq4, kDiagRightCorkscrewDownSeq5,
                            kDiagRightCorkscrewDownSeq6, kDiagRightCorkscrewDownSeq7 } }
    };

} // namespace OpenRCT2::TrackMetadata
