/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#pragma once

#include "../Identifiers.h"
#include "../world/Location.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace OpenRCT2
{
    struct Ride;
    struct TileElement;
    struct TrackElement;

    enum class TrackElemType : uint16_t;

    enum class TrackSwitchLaunchMode : uint8_t
    {
        forwards,
        // Boosts trains that roll back over the switch as well
        swing,
        backwards,
        count,
    };

    enum class TrackSwitchState : uint8_t
    {
        home,
        waiting,
        movingAway,
        away,
        movingHome,
        count,
    };

    // The track is always connected to the previous piece in the home lane, and to the next piece in the away lane.
    enum class TrackSwitchLane : uint8_t
    {
        home,
        away,
    };

    struct TrackSwitchSettings
    {
        static constexpr uint8_t kMinLength = 2;
        static constexpr uint8_t kMaxLength = 20;
        static constexpr int8_t kMaxWidth = 10;
        static constexpr uint8_t kMinMoveSpeed = 1;
        static constexpr uint8_t kMaxMoveSpeed = 10;
        static constexpr uint8_t kMaxWaitTime = 60;

        // In tiles, including the block booster at the end
        uint8_t length = 6;
        // In tiles, positive when the track moves to the right
        int8_t width = 2;
        uint8_t moveSpeed = 4;
        uint8_t launchSpeed = 30;
        TrackSwitchLaunchMode launchMode = TrackSwitchLaunchMode::forwards;
        // Time between the train stopping and the track starting to move, in seconds
        uint8_t waitTime = 1;

        bool isValid() const;
        bool hasSameSizeAs(const TrackSwitchSettings& other) const;
    };

    struct TrackSwitch
    {
        // First piece of the home lane
        CoordsXYZD origin;
        TrackSwitchSettings settings;
        TrackSwitchState state = TrackSwitchState::home;
        // Number of ticks spent waiting or moving. Counts down while moving home.
        uint16_t progress = 0;
        // The train that is waiting for the track to be in position
        EntityId train = EntityId::GetNull();
        // Set when the block has been cleared, but the track has not started to move home yet
        bool isReleased = false;

        struct Tile
        {
            uint8_t row;
            uint8_t column;
        };

        uint8_t getNumColumns() const;
        CoordsXYZD getTileLocation(uint8_t row, uint8_t column) const;
        std::optional<Tile> getTile(const CoordsXYZ& location) const;
        TrackElemType getTrackTypeForTile(const Tile& tile) const;
        std::vector<CoordsXYZD> getTileLocations() const;

        CoordsXYZD getStart(TrackSwitchLane lane) const;
        CoordsXYZD getEnd(TrackSwitchLane lane) const;
        bool isInLane(const CoordsXYZ& location, TrackSwitchLane lane) const;
        CoordsXY getLaneOffset() const;
        // Whether there is currently track in the lane that a train can enter or leave
        bool isLaneConnected(TrackSwitchLane lane) const;

        uint16_t getMoveDuration() const;
        // Distance between the track and the home lane in coordinate units, always positive
        int32_t getDistanceFromHome() const;
        CoordsXY getOffsetFromHome() const;

        void reset();
        void invalidate() const;
    };

    // Position of the first car on the last tile when the train is waiting
    constexpr uint8_t kTrackSwitchStopProgress = 20;

    TrackElement* trackSwitchGetElement(const CoordsXYZD& location, TrackElemType trackType, bool isGhost = false);
    const TrackSwitch* trackSwitchFind(const Ride& ride, const CoordsXYZ& location, bool isGhost = false);
    TrackSwitch* trackSwitchFind(Ride& ride, const CoordsXYZ& location);
    // Only used for drawing, so ghosts do not affect the state of the ride
    void trackSwitchSetGhost(const Ride& ride, const TrackSwitch& trackSwitch);
    void trackSwitchClearGhost();

    void trackSwitchUpdateAll(Ride& ride);
    void trackSwitchResetAll(Ride& ride);
    void trackSwitchTrainStopped(TrackSwitch& trackSwitch, EntityId train);
    void trackSwitchSkipToAway(TrackSwitch& trackSwitch, EntityId train);
    void trackSwitchReleaseBlock(Ride& ride, const CoordsXYZ& location, bool skipMovement);

    int32_t trackSwitchGetMaxTrainLength(const TrackSwitchSettings& settings);
    int32_t trackSwitchGetTrainLength(const Ride& ride);
} // namespace OpenRCT2
