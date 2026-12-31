/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "TrackSwitch.h"

#include "../Game.h"
#include "../GameState.h"
#include "../audio/Audio.h"
#include "../entity/EntityRegistry.h"
#include "../world/Map.h"
#include "../world/TileElementsView.h"
#include "../world/tile_element/TrackElement.h"
#include "Ride.h"
#include "RideData.h"
#include "RideEntry.h"
#include "Vehicle.h"
#include "ted/TrackElemType.h"

#include <algorithm>
#include <cstdlib>
#include <utility>

namespace OpenRCT2
{
    constexpr int32_t kFlatTrackStepDistance = 0x220C;

    static RideId _ghostRide = RideId::GetNull();
    static TrackSwitch _ghostSwitch;

    bool TrackSwitchSettings::isValid() const
    {
        return length >= kMinLength && length <= kMaxLength && width != 0 && std::abs(width) <= kMaxWidth
            && moveSpeed >= kMinMoveSpeed && moveSpeed <= kMaxMoveSpeed && launchMode < TrackSwitchLaunchMode::count
            && waitTime <= kMaxWaitTime;
    }

    bool TrackSwitchSettings::hasSameSizeAs(const TrackSwitchSettings& other) const
    {
        return length == other.length && width == other.width;
    }

    uint8_t TrackSwitch::getNumColumns() const
    {
        return std::abs(settings.width) + 1;
    }

    static Direction getMoveDirection(const TrackSwitch& trackSwitch)
    {
        return (trackSwitch.origin.direction + (trackSwitch.settings.width > 0 ? 1 : 3)) & 3;
    }

    CoordsXYZD TrackSwitch::getTileLocation(uint8_t row, uint8_t column) const
    {
        const auto forwards = CoordsDirectionDelta[origin.direction];
        const auto sideways = CoordsDirectionDelta[getMoveDirection(*this)];
        return { origin.x + forwards.x * row + sideways.x * column, origin.y + forwards.y * row + sideways.y * column, origin.z,
                 origin.direction };
    }

    std::optional<TrackSwitch::Tile> TrackSwitch::getTile(const CoordsXYZ& location) const
    {
        if (location.z != origin.z)
            return std::nullopt;

        const auto forwards = CoordsDirectionDelta[origin.direction];
        const auto sideways = CoordsDirectionDelta[getMoveDirection(*this)];
        const auto delta = CoordsXY{ location } - origin;
        const auto row = (delta.x * forwards.x + delta.y * forwards.y) / (kCoordsXYStep * kCoordsXYStep);
        const auto column = (delta.x * sideways.x + delta.y * sideways.y) / (kCoordsXYStep * kCoordsXYStep);
        if (row < 0 || row >= settings.length || column < 0 || column >= getNumColumns())
            return std::nullopt;

        const auto tile = Tile{ static_cast<uint8_t>(row), static_cast<uint8_t>(column) };
        if (CoordsXY{ getTileLocation(tile.row, tile.column) } != CoordsXY{ location })
            return std::nullopt;
        return tile;
    }

    TrackElemType TrackSwitch::getTrackTypeForTile(const Tile& tile) const
    {
        const bool isInLane = tile.column == 0 || tile.column == getNumColumns() - 1;
        if (!isInLane)
            return TrackElemType::switchTrackRails;
        return tile.row == settings.length - 1 ? TrackElemType::switchTrackBooster : TrackElemType::switchTrack;
    }

    std::vector<CoordsXYZD> TrackSwitch::getTileLocations() const
    {
        std::vector<CoordsXYZD> locations;
        locations.reserve(settings.length * getNumColumns());
        for (uint8_t column = 0; column < getNumColumns(); column++)
        {
            for (uint8_t row = 0; row < settings.length; row++)
                locations.push_back(getTileLocation(row, column));
        }
        return locations;
    }

    CoordsXYZD TrackSwitch::getStart(TrackSwitchLane lane) const
    {
        return getTileLocation(0, lane == TrackSwitchLane::home ? 0 : getNumColumns() - 1);
    }

    CoordsXYZD TrackSwitch::getEnd(TrackSwitchLane lane) const
    {
        return getTileLocation(settings.length - 1, lane == TrackSwitchLane::home ? 0 : getNumColumns() - 1);
    }

    bool TrackSwitch::isInLane(const CoordsXYZ& location, TrackSwitchLane lane) const
    {
        const auto tile = getTile(location);
        return tile.has_value() && tile->column == (lane == TrackSwitchLane::home ? 0 : getNumColumns() - 1);
    }

    CoordsXY TrackSwitch::getLaneOffset() const
    {
        return CoordsXY{ getStart(TrackSwitchLane::away) } - origin;
    }

    bool TrackSwitch::isLaneConnected(TrackSwitchLane lane) const
    {
        if (lane == TrackSwitchLane::away)
            return state == TrackSwitchState::away;
        return state == TrackSwitchState::home || state == TrackSwitchState::waiting;
    }

    uint16_t TrackSwitch::getMoveDuration() const
    {
        return std::abs(settings.width) * kCoordsXYStep * 8 / settings.moveSpeed;
    }

    int32_t TrackSwitch::getDistanceFromHome() const
    {
        const int64_t distance = std::abs(settings.width) * kCoordsXYStep;
        switch (state)
        {
            case TrackSwitchState::away:
                return distance;
            case TrackSwitchState::movingAway:
            case TrackSwitchState::movingHome:
            {
                // Smoothstep, so the track accelerates and slows down gradually
                const int64_t duration = getMoveDuration();
                const int64_t time = std::min<int64_t>(progress, duration);
                const auto divisor = duration * duration * duration;
                return (distance * time * time * (3 * duration - 2 * time) + divisor / 2) / divisor;
            }
            default:
                return 0;
        }
    }

    CoordsXY TrackSwitch::getOffsetFromHome() const
    {
        return CoordsDirectionDelta[getMoveDirection(*this)] * getDistanceFromHome() / kCoordsXYStep;
    }

    void TrackSwitch::reset()
    {
        state = TrackSwitchState::home;
        progress = 0;
        train = EntityId::GetNull();
        isReleased = false;
    }

    void TrackSwitch::invalidate() const
    {
        for (const auto& location : getTileLocations())
            MapInvalidateTileFull(location);
    }

    TrackElement* trackSwitchGetElement(const CoordsXYZD& location, TrackElemType trackType, bool isGhost)
    {
        for (auto* trackElement : TileElementsView<TrackElement>(location))
        {
            if (trackElement->getBaseZ() == location.z && trackElement->getDirection() == location.direction
                && trackElement->getTrackType() == trackType && trackElement->isGhost() == isGhost)
                return trackElement;
        }
        return nullptr;
    }

    const TrackSwitch* trackSwitchFind(const Ride& ride, const CoordsXYZ& location, bool isGhost)
    {
        if (isGhost)
            return ride.id == _ghostRide && _ghostSwitch.getTile(location).has_value() ? &_ghostSwitch : nullptr;

        for (const auto& trackSwitch : ride.trackSwitches)
        {
            if (trackSwitch.getTile(location).has_value())
                return &trackSwitch;
        }
        return nullptr;
    }

    TrackSwitch* trackSwitchFind(Ride& ride, const CoordsXYZ& location)
    {
        return const_cast<TrackSwitch*>(trackSwitchFind(std::as_const(ride), location));
    }

    void trackSwitchSetGhost(const Ride& ride, const TrackSwitch& trackSwitch)
    {
        _ghostRide = ride.id;
        _ghostSwitch = trackSwitch;
    }

    void trackSwitchClearGhost()
    {
        _ghostRide = RideId::GetNull();
    }

    static Vehicle* getNextCar(const Vehicle& car)
    {
        return getGameState().entities.tryGetEntity<Vehicle>(car.next_vehicle_on_train);
    }

    static void moveTrain(const Ride& ride, const TrackSwitch& trackSwitch, Vehicle& train)
    {
        const auto zOffset = ride.getRideTypeDescriptor().Heights.VehicleZOffset;
        for (auto* car = &train; car != nullptr; car = getNextCar(*car))
        {
            const auto* moveInfo = car->GetMoveInfo();
            const auto location = CoordsXY{ car->TrackLocation } + trackSwitch.getOffsetFromHome();
            car->moveTo({ location.x + moveInfo->x, location.y + moveInfo->y, car->TrackLocation.z + moveInfo->z + zOffset });
        }
    }

    static void moveTrainToAwayLane(const TrackSwitch& trackSwitch, Vehicle& train)
    {
        const auto offset = trackSwitch.getLaneOffset();
        for (auto* car = &train; car != nullptr; car = getNextCar(*car))
            car->TrackLocation += offset;
    }

    static bool isAwayLaneOccupied(const Ride& ride, const TrackSwitch& trackSwitch)
    {
        for (const auto trainId : ride.vehicles)
        {
            for (const auto* car = getGameState().entities.tryGetEntity<Vehicle>(trainId); car != nullptr;
                 car = getNextCar(*car))
            {
                if (trackSwitch.isInLane(car->TrackLocation, TrackSwitchLane::away))
                    return true;
            }
        }
        return false;
    }

    static void openPreviousBlock(const Ride& ride, const TrackSwitch& trackSwitch)
    {
        const auto location = trackSwitch.getEnd(TrackSwitchLane::home);
        auto* trackElement = trackSwitchGetElement(location, TrackElemType::switchTrackBooster);
        if (trackElement != nullptr)
            blockBrakesOpenPreviousSection(ride, location, trackElement->as<TileElement>());
    }

    static void update(Ride& ride, TrackSwitch& trackSwitch)
    {
        switch (trackSwitch.state)
        {
            case TrackSwitchState::home:
            case TrackSwitchState::count:
                return;
            case TrackSwitchState::waiting:
                if (++trackSwitch.progress >= trackSwitch.settings.waitTime * kGameUpdateFPS)
                {
                    trackSwitch.state = TrackSwitchState::movingAway;
                    trackSwitch.progress = 0;
                    Audio::Play3D(Audio::SoundId::blockBrakeRelease, trackSwitch.getEnd(TrackSwitchLane::home));
                }
                return;
            case TrackSwitchState::movingAway:
            {
                auto* train = getGameState().entities.tryGetEntity<Vehicle>(trackSwitch.train);
                if (train == nullptr)
                {
                    trackSwitch.reset();
                    trackSwitch.invalidate();
                    return;
                }
                trackSwitch.progress++;
                moveTrain(ride, trackSwitch, *train);
                if (trackSwitch.progress >= trackSwitch.getMoveDuration())
                {
                    moveTrainToAwayLane(trackSwitch, *train);
                    trackSwitch.state = TrackSwitchState::away;
                    Audio::Play3D(Audio::SoundId::blockBrakeClose, trackSwitch.getEnd(TrackSwitchLane::away));
                }
                break;
            }
            case TrackSwitchState::away:
                if (!trackSwitch.isReleased || isAwayLaneOccupied(ride, trackSwitch))
                    return;
                trackSwitch.isReleased = false;
                trackSwitch.state = TrackSwitchState::movingHome;
                trackSwitch.progress = trackSwitch.getMoveDuration();
                Audio::Play3D(Audio::SoundId::blockBrakeRelease, trackSwitch.getEnd(TrackSwitchLane::away));
                break;
            case TrackSwitchState::movingHome:
                trackSwitch.progress--;
                if (trackSwitch.progress == 0)
                {
                    trackSwitch.reset();
                    openPreviousBlock(ride, trackSwitch);
                }
                break;
        }
        trackSwitch.invalidate();
    }

    void trackSwitchUpdateAll(Ride& ride)
    {
        for (auto& trackSwitch : ride.trackSwitches)
            update(ride, trackSwitch);
    }

    void trackSwitchResetAll(Ride& ride)
    {
        for (auto& trackSwitch : ride.trackSwitches)
        {
            trackSwitch.reset();
            trackSwitch.invalidate();
        }
    }

    void trackSwitchTrainStopped(TrackSwitch& trackSwitch, EntityId train)
    {
        if (trackSwitch.state != TrackSwitchState::home)
            return;

        trackSwitch.state = TrackSwitchState::waiting;
        trackSwitch.progress = 0;
        trackSwitch.train = train;
    }

    void trackSwitchSkipToAway(TrackSwitch& trackSwitch, EntityId trainId)
    {
        auto* train = getGameState().entities.tryGetEntity<Vehicle>(trainId);
        const auto* ride = train == nullptr ? nullptr : train->GetRide();
        if (ride == nullptr)
            return;

        trackSwitch.state = TrackSwitchState::away;
        moveTrain(*ride, trackSwitch, *train);
        moveTrainToAwayLane(trackSwitch, *train);
    }

    void trackSwitchReleaseBlock(Ride& ride, const CoordsXYZ& location, bool skipMovement)
    {
        auto* trackSwitch = trackSwitchFind(ride, location);
        if (trackSwitch == nullptr)
            return;

        const auto end = trackSwitch->getEnd(TrackSwitchLane::home);
        auto* trackElement = trackSwitchGetElement(end, TrackElemType::switchTrackBooster);
        if (trackElement != nullptr)
            trackElement->setBrakeClosed(true);

        if (skipMovement)
        {
            trackSwitch->reset();
            openPreviousBlock(ride, *trackSwitch);
        }
        else
        {
            trackSwitch->isReleased = true;
        }
    }

    int32_t trackSwitchGetMaxTrainLength(const TrackSwitchSettings& settings)
    {
        return ((settings.length - 1) * kCoordsXYStep + kTrackSwitchStopProgress) * kFlatTrackStepDistance;
    }

    int32_t trackSwitchGetTrainLength(const Ride& ride)
    {
        const auto* rideEntry = ride.getRideEntry();
        if (rideEntry == nullptr)
            return 0;

        // Track locations refer to the middle of a car, so the front half of the first car does not count.
        int32_t length = 0;
        for (int32_t i = 0; i < ride.numCarsPerTrain; i++)
        {
            const auto& carEntry = rideEntry->Cars[RideEntryGetVehicleAtPosition(ride.subtype, ride.numCarsPerTrain, i)];
            length += i == 0 ? carEntry.spacing / 2 : carEntry.spacing;
        }
        return length;
    }
} // namespace OpenRCT2
