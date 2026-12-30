/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#pragma once

#include <cstdint>

namespace OpenRCT2
{
    // Stored in the brake/booster speed bits of the track elements that make up the launch.
    enum class CableLaunchFinState : uint8_t
    {
        lowered,
        raising0,
        raising1,
        raising2,
        raising3,
        raised,
        lowering0,
        lowering1,
        lowering2,
        none,
    };
    constexpr uint8_t kCableLaunchFinStateMask = 0b00001111;
    constexpr uint8_t kCableLaunchBrakeSectionMask = 0b00010000;
    constexpr uint8_t kCableLaunchTrainSectionMask = 0b00100000;
    constexpr int32_t kCableLaunchProgressDistance = 8716;
} // namespace OpenRCT2
