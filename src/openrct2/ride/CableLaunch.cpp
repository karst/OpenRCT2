/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include "CableLaunch.h"

#include "../GameState.h"
#include "../entity/EntityRegistry.h"
#include "../world/Map.h"
#include "../world/tile_element/TileElement.h"
#include "../world/tile_element/TrackElement.h"
#include "Ride.h"
#include "RideData.h"
#include "TrackIteration.h"
#include "Vehicle.h"
#include "ted/TrackElemType.h"

#include <algorithm>

using namespace OpenRCT2;

static constexpr uint8_t kCatchCarStoppedFlag = 0x80;
static constexpr uint8_t kCatchCarTimerMask = 0x7F;
static constexpr int32_t kCatchCarReturnVelocity = -300000;

void Vehicle::CableLaunchUpdate()
{
    switch (status)
    {
        case Status::movingToEndOfStation:
            CableLaunchUpdateMovingToEndOfStation();
            break;
        case Status::waitingForPassengers:
            // Stays in this state until a train puts it into next state
            break;
        case Status::waitingToDepart:
            CableLaunchUpdateWaitingToDepart();
            break;
        case Status::departing:
            CableLaunchUpdateDeparting();
            break;
        case Status::travelling:
            CableLaunchUpdateTravelling();
            break;
        case Status::arriving:
            CableLaunchUpdateArriving();
            break;
        default:
            break;
    }
}

void Vehicle::CableLaunchUpdateMovingToEndOfStation()
{
    // Wait a few seconds before returning
    if (sub_state != 0 && sub_state != kCatchCarTimerMask)
    {
        sub_state++;
        return;
    }

    if (velocity >= kCatchCarReturnVelocity)
    {
        acceleration = -2932;
    }
    else
    {
        velocity -= velocity / 16;
        acceleration = 0;
    }

    if (CableLiftUpdateTrackMotion() & VEHICLE_UPDATE_MOTION_TRACK_FLAG_VEHICLE_AT_STATION)
        SetState(Status::arriving);
}

static int32_t getDistanceBehindLaunchStart(const Vehicle& catchCar)
{
    int32_t distance = -catchCar.track_progress;

    auto* trackElement = MapGetTrackElementAtOfTypeSeq(catchCar.TrackLocation, catchCar.GetTrackType(), 0);
    if (trackElement == nullptr)
        return distance;

    TrackCircuitIterator it;
    trackCircuitIteratorBegin(&it, { catchCar.TrackLocation, trackElement->as<TileElement>() });
    while (!trackElement->hasCableLift())
    {
        distance += VehicleGetMoveInfoSize(
            catchCar.TrackSubposition, trackElement->getTrackType(), trackElement->getDirection());
        if (!trackCircuitIteratorNext(&it))
            break;

        trackElement = it.current.element->asTrack();
    }

    return distance;
}

void Vehicle::CableLaunchUpdateArriving()
{
    const auto* curRide = GetRide();
    const auto waitDistance = curRide->getCableLaunchAttachmentOffset()
        - curRide->getRideTypeDescriptor().CatchCarParameters.WaitPosition;
    const auto distanceLeft = waitDistance - getDistanceBehindLaunchStart(*this);

    if (velocity < -50000 && distanceLeft < 32)
    {
        acceleration = 10000;
    }

    const bool isAtEndOfTrack = CableLiftUpdateTrackMotion() & VEHICLE_UPDATE_MOTION_TRACK_FLAG_5;

    if (isAtEndOfTrack || getDistanceBehindLaunchStart(*this) >= waitDistance)
    {
        velocity = 0;
        acceleration = 0;
        SetState(Status::waitingForPassengers, sub_state);
    }
}

static CableLaunchFinState getNextFinState(CableLaunchFinState state)
{
    switch (state)
    {
        case CableLaunchFinState::raising0:
            return CableLaunchFinState::raising1;
        case CableLaunchFinState::raising1:
            return CableLaunchFinState::raising2;
        case CableLaunchFinState::raising2:
            return CableLaunchFinState::raising3;
        case CableLaunchFinState::raising3:
            return CableLaunchFinState::raised;
        case CableLaunchFinState::lowering0:
            return CableLaunchFinState::lowering1;
        case CableLaunchFinState::lowering1:
            return CableLaunchFinState::lowering2;
        case CableLaunchFinState::lowering2:
            return CableLaunchFinState::lowered;
        default:
            return state;
    }
}

static void CableLaunchUpdateFinStateForTile(const CoordsXY& loc, TrackElement& trackElement, bool startLowering)
{
    const auto state = trackElement.getCableLaunchFinState();
    if (state == CableLaunchFinState::none)
        return;

    const auto newState = startLowering ? CableLaunchFinState::lowering0 : getNextFinState(state);
    if (newState != state)
    {
        trackElement.setCableLaunchFinState(newState);
        MapInvalidateElement(loc, trackElement.as<TileElement>());
    }
}

static void CableLaunchUpdateFinState(const Ride& ride, bool startLowering)
{
    auto* launchElement = MapGetTrackElementAt(ride.cableLiftLoc);
    if (launchElement == nullptr)
        return;

    CableLaunchUpdateFinStateForTile(ride.cableLiftLoc, *launchElement, startLowering);

    const auto rotation = launchElement->getDirection();
    CoordsXYZD secondTileLoc = { ride.cableLiftLoc, rotation };
    secondTileLoc += CoordsXY{ -kCoordsXYStep, 0 }.rotate(rotation);
    auto* secondTile = MapGetTrackElementAtOfTypeSeq(secondTileLoc, launchElement->getTrackType(), 1);
    if (secondTile != nullptr)
        CableLaunchUpdateFinStateForTile(secondTileLoc, *secondTile, startLowering);

    TrackCircuitIterator it;
    trackCircuitIteratorBegin(&it, { ride.cableLiftLoc, launchElement->as<TileElement>() });
    while (trackCircuitIteratorPrevious(&it))
    {
        auto* trackElement = it.current.element->asTrack();
        if (!trackElement->hasCableLift() || trackElement->getTrackType() != TrackElemType::flat)
            break;

        CableLaunchUpdateFinStateForTile(it.current, *trackElement, startLowering);
    }
}

void Vehicle::CableLaunchUpdateWaitingToDepart()
{
    if (sub_state % 8 == 0)
    {
        CableLaunchUpdateFinState(*GetRide(), sub_state == 0);
    }
    sub_state++;

    if (sub_state < 40)
        return;

    velocity = 0;
    acceleration = 0;
    SetState(Status::departing);
}

void Vehicle::CableLaunchUpdateDeparting()
{
    sub_state++;
    if (sub_state < 16)
        return;

    auto* passengerVehicle = getGameState().entities.getEntity<Vehicle>(cable_lift_target);
    if (passengerVehicle == nullptr)
        return;

    SetState(Status::travelling);
    passengerVehicle->flags.set(VehicleFlag::launchBlockNotCleared);
    passengerVehicle->SetState(Status::travellingCableLift, passengerVehicle->sub_state);
}

static void raiseFinsBehindTrain(const Vehicle& rearCar)
{
    auto* trackElement = MapGetTrackElementAtOfTypeSeq(rearCar.TrackLocation, rearCar.GetTrackType(), 0);
    if (trackElement == nullptr)
        return;

    if (rearCar.GetTrackType() == TrackElemType::cableLaunch && rearCar.track_progress > 32
        && trackElement->getCableLaunchFinState() == CableLaunchFinState::lowered)
    {
        trackElement->setCableLaunchFinState(CableLaunchFinState::raising0);
    }

    TrackBeginEnd previous;
    if (!trackBlockGetPrevious({ rearCar.TrackLocation, trackElement->as<TileElement>() }, &previous)
        || previous.begin_element == nullptr)
        return;

    auto* previousElement = previous.begin_element->asTrack();
    if (previousElement->hasCableLift() && previousElement->getCableLaunchFinState() == CableLaunchFinState::lowered)
    {
        previousElement->setCableLaunchFinState(CableLaunchFinState::raising0);
    }
}

void Vehicle::CableLaunchUpdateTravelling()
{
    auto* passengerVehicle = getGameState().entities.getEntity<Vehicle>(cable_lift_target);
    if (passengerVehicle == nullptr)
        return;

    // Until the catch car has stopped, sub_state only times the fins. After that, it times how long the car has been stopped.
    if (sub_state % 4 == 0)
    {
        CableLaunchUpdateFinState(*GetRide(), false);
        if (!(sub_state & kCatchCarStoppedFlag))
            sub_state = 0;
    }
    if ((sub_state & kCatchCarTimerMask) != kCatchCarTimerMask)
        sub_state++;

    raiseFinsBehindTrain(*passengerVehicle->TrainTail());

    if (sub_state & kCatchCarStoppedFlag)
    {
        if ((sub_state & kCatchCarTimerMask) > 32)
            SetState(Status::movingToEndOfStation, sub_state & kCatchCarTimerMask);
        return;
    }

    if (passengerVehicle->status == Status::travellingCableLift)
    {
        velocity = passengerVehicle->velocity;
        acceleration = 0;
    }
    else
    {
        velocity -= std::min(velocity / 8, 127500);
        if (velocity < 16)
        {
            velocity = 0;
            acceleration = 0;
            sub_state |= kCatchCarStoppedFlag;
        }
    }

    if (passengerVehicle->flags.has(VehicleFlag::trainIsBroken))
        return;

    // Stop the catch car if it reaches the end of the launch track
    if (CableLiftUpdateTrackMotion() & VEHICLE_UPDATE_MOTION_TRACK_FLAG_1)
    {
        velocity = 0;
        acceleration = 0;
        sub_state |= kCatchCarStoppedFlag;
    }
}
