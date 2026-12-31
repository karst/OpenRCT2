/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include <gtest/gtest.h>
#include <map>
#include <memory>
#include <openrct2/Cheats.h>
#include <openrct2/Context.h>
#include <openrct2/Game.h>
#include <openrct2/GameState.h>
#include <openrct2/OpenRCT2.h>
#include <openrct2/ParkImporter.h>
#include <openrct2/actions/GameActionRunner.h>
#include <openrct2/actions/ResultWithMessage.h>
#include <openrct2/actions/ride/RideCreateAction.h>
#include <openrct2/actions/ride/RideEntranceExitPlaceAction.h>
#include <openrct2/actions/ride/RideSetSettingAction.h>
#include <openrct2/actions/ride/RideSetStatusAction.h>
#include <openrct2/actions/ride/RideSetVehicleAction.h>
#include <openrct2/actions/track/TrackPlaceAction.h>
#include <openrct2/actions/track/TrackRemoveAction.h>
#include <openrct2/actions/track/TrackSwitchPlaceAction.h>
#include <openrct2/actions/track/TrackSwitchSetSettingsAction.h>
#include <openrct2/core/MemoryStream.h>
#include <openrct2/entity/EntityRegistry.h>
#include <openrct2/localisation/StringIds.h>
#include <openrct2/object/ObjectManager.h>
#include <openrct2/park/ParkFile.h>
#include <openrct2/ride/Ride.h>
#include <openrct2/ride/RideConstruction.h>
#include <openrct2/ride/TrackData.h>
#include <openrct2/ride/TrackDesign.h>
#include <openrct2/ride/TrackIteration.h>
#include <openrct2/ride/TrackSwitch.h>
#include <openrct2/ride/Vehicle.h>
#include <openrct2/ride/ted/TrackElementDescriptor.h>
#include <openrct2/world/Map.h>
#include <openrct2/world/tile_element/TrackElement.h>
#include <set>

using namespace OpenRCT2;

/**
 * Builds a circuit in which the station leads to a track switch that moves two tiles to the right. The away lane is connected
 * to the launch track in front of it, and to a spike behind it.
 */
class TrackSwitchTests : public testing::TestWithParam<Direction>
{
protected:
    static constexpr int32_t kTrackZ = 14 * kCoordsZStep;

    std::unique_ptr<IContext> _context;
    RideId _rideId = RideId::GetNull();
    CoordsXYZ _location;
    Direction _direction{};
    TrackElemType _approachTrack = TrackElemType::flat;

    void SetUp() override
    {
        gOpenRCT2Headless = true;
        gOpenRCT2NoGraphics = true;

        _context = CreateContext();
        ASSERT_TRUE(_context->Initialise());

        auto& gameState = getGameState();
        gameStateInitAll(gameState, { 128, 128 });
        gameState.cheats.sandboxMode = true;
        gameState.cheats.disableAllBreakdowns = true;
        gameState.park.flags.set(ParkFlag::noMoney);
        gGameSpeed = 1;

        auto& objectManager = _context->GetObjectManager();
        objectManager.LoadObject("rct2.station.plain");
        auto* rideObject = objectManager.LoadObject("openrct2.ride.modern_twister");
        if (rideObject == nullptr)
            GTEST_SKIP() << "Ride object is not installed";

        auto action = GameActions::RideCreateAction(
            RIDE_TYPE_LSM_LAUNCHED_ROLLER_COASTER, objectManager.GetLoadedObjectEntryIndex(rideObject), 0, 0, 0,
            RideInspection::never);
        ASSERT_EQ(GameActions::ExecuteNested(&action, gameState).error, GameActions::Status::ok);
        _rideId = getNewestRide();
    }

    static RideId getNewestRide()
    {
        for (size_t i = 0; i < getGameState().rides.size(); i++)
        {
            if (GetRide(RideId::FromUnderlying(i)) != nullptr)
                return RideId::FromUnderlying(i);
        }
        return RideId::GetNull();
    }

    Ride& ride()
    {
        return *GetRide(_rideId);
    }

    template<typename TAction, typename... TArgs>
    static GameActions::Result execute(TArgs&&... args)
    {
        auto action = TAction(std::forward<TArgs>(args)...);
        return GameActions::ExecuteNested(&action, getGameState());
    }

    void place(TrackElemType trackType, int32_t count = 1, int32_t speed = 0)
    {
        const auto& ted = TrackMetadata::GetTrackElementDescriptor(trackType);
        for (int32_t i = 0; i < count; i++)
        {
            const auto origin = CoordsXYZD{ _location.x, _location.y, _location.z - ted.coordinates.zBegin, _direction };
            const auto res = execute<GameActions::TrackPlaceAction>(
                _rideId, trackType, RIDE_TYPE_LSM_LAUNCHED_ROLLER_COASTER, origin, speed, 0, 0, SelectedLiftAndInverted{},
                false);
            ASSERT_EQ(res.error, GameActions::Status::ok) << EnumValue(trackType) << ": " << res.getErrorMessage();

            _location += CoordsXY{ ted.coordinates.x, ted.coordinates.y }.rotate(_direction);
            _location.z += ted.coordinates.zEnd - ted.coordinates.zBegin;
            _direction = (_direction + ted.coordinates.rotationEnd) & 3;
            _location += CoordsDirectionDelta[_direction];
        }
    }

    GameActions::Result placeSwitch(const TrackSwitchSettings& settings)
    {
        return execute<GameActions::TrackSwitchPlaceAction>(
            _rideId, CoordsXYZD{ _location, _direction }, settings, static_cast<uint8_t>(0));
    }

    void buildSpike(const TrackSwitch& trackSwitch)
    {
        const auto start = trackSwitch.getStart(TrackSwitchLane::away);
        _direction = start.direction;
        const auto forwards = CoordsDirectionDelta[_direction];
        _location = { start.x - forwards.x * 5, start.y - forwards.y * 5, kTrackZ + 4 * 16 + 8 };
        place(TrackElemType::down25, 4);
        place(TrackElemType::down25ToFlat);
        ASSERT_EQ(_location, CoordsXYZ{ start });
    }

    void buildCircuit(const TrackSwitchSettings& settings, bool withSpike, int32_t boosterSpeed = 24)
    {
        const auto direction = GetParam();
        _direction = direction;
        const auto stationStart = CoordsXYZ{ 64 * 32, 64 * 32, kTrackZ };
        _location = stationStart;
        place(TrackElemType::endStation, 5);
        const auto stationEnd = _location - CoordsXYZ{ CoordsDirectionDelta[direction], 0 };
        place(_approachTrack, 3, 30);

        const auto switchStart = _location;
        ASSERT_EQ(placeSwitch(settings).error, GameActions::Status::ok);
        ASSERT_EQ(ride().trackSwitches.size(), 1u);
        const auto trackSwitch = ride().trackSwitches[0];
        ASSERT_EQ(CoordsXYZ{ trackSwitch.origin }, switchStart);
        if (withSpike)
            buildSpike(trackSwitch);

        _direction = direction;
        _location = trackSwitch.getEnd(TrackSwitchLane::away);
        _location += CoordsDirectionDelta[direction];
        place(TrackElemType::booster, 6, boosterSpeed);
        place(TrackElemType::flatToUp25);
        place(TrackElemType::up25, 2);
        place(TrackElemType::up25ToFlat);
        place(TrackElemType::flatToDown25);
        place(TrackElemType::down25, 2);
        place(TrackElemType::down25ToFlat);
        place(TrackElemType::rightQuarterTurn3Tiles);
        const auto numFlatPieces = std::max(1, 1 - settings.width);
        place(TrackElemType::flat, numFlatPieces);
        place(TrackElemType::rightQuarterTurn3Tiles);

        // Go back until there is room for the last turns behind the station
        const auto forwards = CoordsDirectionDelta[direction];
        const auto distanceTo = [&forwards](const CoordsXY& from, const CoordsXY& to) {
            return ((to.x - from.x) * forwards.x + (to.y - from.y) * forwards.y) / 1024;
        };
        while (distanceTo(_location, stationStart) < 5)
            place(TrackElemType::flat);
        place(TrackElemType::brakes, 1, 8);
        place(TrackElemType::rightQuarterTurn3Tiles);
        place(TrackElemType::flat, numFlatPieces + settings.width);
        place(TrackElemType::rightQuarterTurn3Tiles);
        while (distanceTo(_location, stationStart) > 2)
            place(TrackElemType::flat);
        place(TrackElemType::blockBrakes, 1, 4);
        place(TrackElemType::flat);
        ASSERT_EQ(_location, stationStart);

        const auto stationSide = CoordsDirectionDelta[(direction + 3) & 3];
        const auto entrance = CoordsXY{ stationEnd } + stationSide;
        const auto exit = entrance - forwards;
        const auto station = StationIndex::FromUnderlying(0);
        const Direction entranceDirection = (direction + 1) & 3;
        ASSERT_EQ(
            execute<GameActions::RideEntranceExitPlaceAction>(entrance, entranceDirection, _rideId, station, false).error,
            GameActions::Status::ok);
        ASSERT_EQ(
            execute<GameActions::RideEntranceExitPlaceAction>(exit, entranceDirection, _rideId, station, true).error,
            GameActions::Status::ok);
    }

    void setTrains(uint16_t numTrains, uint16_t numCars)
    {
        execute<GameActions::RideSetVehicleAction>(_rideId, GameActions::RideSetVehicleType::numCarsPerTrain, numCars);
        execute<GameActions::RideSetVehicleAction>(_rideId, GameActions::RideSetVehicleType::numTrains, numTrains);
        ASSERT_EQ(ride().numTrains, numTrains);
        ASSERT_EQ(ride().numCarsPerTrain, numCars);
    }

    void setMode(RideMode mode)
    {
        ASSERT_EQ(
            execute<GameActions::RideSetSettingAction>(_rideId, GameActions::RideSetSetting::mode, static_cast<uint8_t>(mode))
                .error,
            GameActions::Status::ok);
    }

    GameActions::Result startTesting()
    {
        return execute<GameActions::RideSetStatusAction>(_rideId, RideStatus::testing);
    }

    struct SimulationResult
    {
        int32_t numMoves{};
        int32_t numReversals{};
        std::set<EntityId> trainsMoved;
    };

    /**
     * Runs the ride and checks that the track only moves when it is safe to do so.
     */
    SimulationResult simulate(int32_t numTicks)
    {
        SimulationResult result;
        auto lastState = ride().trackSwitches[0].state;
        std::map<EntityId, CoordsXYZ> lastPositions;
        std::map<EntityId, int32_t> lastVelocities;
        for (int32_t tick = 0; tick < numTicks; tick++)
        {
            gameStateUpdateLogic();
            if (ride().flags.has(RideFlag::crashed))
            {
                ADD_FAILURE() << "Crashed after " << tick << " ticks";
                return result;
            }

            const auto& trackSwitch = ride().trackSwitches[0];
            if (trackSwitch.state != lastState && trackSwitch.state == TrackSwitchState::movingAway)
            {
                result.numMoves++;
                result.trainsMoved.insert(trackSwitch.train);
            }
            lastState = trackSwitch.state;

            if (trackSwitch.state == TrackSwitchState::waiting)
            {
                const auto* train = getGameState().entities.getEntity<Vehicle>(trackSwitch.train);
                EXPECT_EQ(train->TrackLocation, CoordsXYZ{ trackSwitch.getEnd(TrackSwitchLane::home) });
                EXPECT_LE(train->track_progress, kTrackSwitchStopProgress + 2) << "Stopped too late at tick " << tick;
            }

            // The next train may only leave the station when the track is back in its home position
            if (ride().isBlockSectioned() && trackSwitch.state != TrackSwitchState::home)
            {
                const auto stationIndex = StationIndex::FromUnderlying(0);
                EXPECT_TRUE(ride().getOriginElement(stationIndex)->isBrakeClosed()) << "Station opened at tick " << tick;
            }

            for (int32_t i = 0; i < ride().numTrains; i++)
            {
                const auto trainId = ride().vehicles[i];
                const auto* train = getGameState().entities.getEntity<Vehicle>(trainId);
                if (train == nullptr)
                    continue;

                if (lastVelocities[trainId] > 0 && train->velocity < 0)
                    result.numReversals++;
                if (train->velocity != 0)
                    lastVelocities[trainId] = train->velocity;

                for (const auto* car = train; car != nullptr;
                     car = getGameState().entities.getEntity<Vehicle>(car->next_vehicle_on_train))
                {
                    const auto position = car->getLocation();
                    const auto lastPosition = lastPositions.find(car->id);
                    if (lastPosition != lastPositions.end())
                    {
                        const auto distance = std::abs(position.x - lastPosition->second.x)
                            + std::abs(position.y - lastPosition->second.y);
                        EXPECT_LT(distance, 32) << "Car jumped at tick " << tick;
                    }
                    lastPositions[car->id] = position;

                    if (car->TrackLocation.isNull())
                        continue;
                    const auto isHome = trackSwitch.isInLane(car->TrackLocation, TrackSwitchLane::home);
                    const auto isAway = trackSwitch.isInLane(car->TrackLocation, TrackSwitchLane::away);
                    if (isAway)
                    {
                        EXPECT_EQ(trackSwitch.state, TrackSwitchState::away);
                    }
                    if (isHome)
                    {
                        EXPECT_NE(trackSwitch.state, TrackSwitchState::away);
                        EXPECT_NE(trackSwitch.state, TrackSwitchState::movingHome);
                    }
                    if (testing::Test::HasFailure())
                        return result;
                }
            }
        }
        return result;
    }
};

INSTANTIATE_TEST_SUITE_P(AllDirections, TrackSwitchTests, testing::Values(0, 1, 2, 3));

TEST_P(TrackSwitchTests, TilesAndLanes)
{
    for (const int8_t width : { -3, 2 })
    {
        TrackSwitch trackSwitch;
        trackSwitch.origin = { 640, 640, kTrackZ, GetParam() };
        trackSwitch.settings.length = 5;
        trackSwitch.settings.width = width;
        const auto locations = trackSwitch.getTileLocations();
        ASSERT_EQ(locations.size(), 5u * (std::abs(width) + 1u));
        for (const auto& location : locations)
        {
            const auto tile = trackSwitch.getTile(location);
            ASSERT_TRUE(tile.has_value());
            EXPECT_EQ(trackSwitch.getTileLocation(tile->row, tile->column), location);
        }
        EXPECT_FALSE(trackSwitch.getTile({ 640, 640, kTrackZ + 16 }).has_value());
        EXPECT_FALSE(trackSwitch.getTile(trackSwitch.origin - CoordsXYZ{ CoordsDirectionDelta[GetParam()], 0 }).has_value());

        int32_t lastDistance = 0;
        trackSwitch.state = TrackSwitchState::movingAway;
        for (trackSwitch.progress = 0; trackSwitch.progress <= trackSwitch.getMoveDuration(); trackSwitch.progress++)
        {
            const auto distance = trackSwitch.getDistanceFromHome();
            EXPECT_GE(distance, lastDistance);
            EXPECT_LE(distance - lastDistance, 8);
            lastDistance = distance;
        }
        EXPECT_EQ(lastDistance, std::abs(width) * 32);
        EXPECT_EQ(trackSwitch.getOffsetFromHome(), trackSwitch.getLaneOffset());
    }
}

TEST_P(TrackSwitchTests, CircuitIgnoresSpike)
{
    buildCircuit({}, true);
    ASSERT_FALSE(HasFatalFailure());
    ASSERT_EQ(ride().mode, RideMode::continuousCircuitBlockSectioned);

    CoordsXYE station, gap;
    ASSERT_TRUE(RideTryGetOriginElement(ride(), &station));
    EXPECT_FALSE(findTrackGap(ride(), station, &gap));

    // Following the circuit in both directions visits the same pieces
    std::multiset<TileElement*> forwards, backwards;
    TrackCircuitIterator it;
    trackCircuitIteratorBegin(&it, station);
    while (trackCircuitIteratorNext(&it))
        forwards.insert(it.current.element);
    EXPECT_TRUE(it.looped);

    const auto* trackSwitch = &ride().trackSwitches[0];
    CoordsXYZ location = trackSwitch->getEnd(TrackSwitchLane::away);
    location += CoordsDirectionDelta[GetParam()];
    auto* next = MapGetTrackElementAt(location);
    ASSERT_NE(next, nullptr);
    auto* block = trackGetPreviousBlock(location, next->as<TileElement>());
    ASSERT_NE(block, nullptr);
    EXPECT_EQ(block->getTrackType(), TrackElemType::switchTrackBooster);
    EXPECT_EQ(location, CoordsXYZ{ trackSwitch->getEnd(TrackSwitchLane::home) });
    block = trackGetPreviousBlock(location, block->as<TileElement>());
    ASSERT_NE(block, nullptr);
    EXPECT_EQ(block->getTrackType(), TrackElemType::endStation);
}

TEST_P(TrackSwitchTests, ForwardsBlockSectioned)
{
    buildCircuit({}, false);
    ASSERT_FALSE(HasFatalFailure());
    setTrains(2, 4);
    const auto res = startTesting();
    ASSERT_EQ(res.error, GameActions::Status::ok) << res.getErrorMessage();
    const auto result = simulate(20000);
    EXPECT_GE(result.numMoves, 6);
    EXPECT_EQ(result.trainsMoved.size(), 2u);
}

TEST_P(TrackSwitchTests, BackwardsIntoSpike)
{
    TrackSwitchSettings settings;
    settings.launchMode = TrackSwitchLaunchMode::backwards;
    settings.launchSpeed = 10;
    buildCircuit(settings, true);
    ASSERT_FALSE(HasFatalFailure());
    setTrains(2, 4);
    const auto res = startTesting();
    ASSERT_EQ(res.error, GameActions::Status::ok) << res.getErrorMessage();
    const auto result = simulate(20000);
    EXPECT_GE(result.numMoves, 6);
    EXPECT_GE(result.numReversals, 6);
    EXPECT_EQ(result.trainsMoved.size(), 2u);
}

TEST_P(TrackSwitchTests, StopsFastTrains)
{
    _approachTrack = TrackElemType::booster;
    buildCircuit({}, false);
    ASSERT_FALSE(HasFatalFailure());
    setTrains(2, 4);
    ASSERT_EQ(startTesting().error, GameActions::Status::ok);
    EXPECT_GE(simulate(10000).numMoves, 3);
}

TEST_P(TrackSwitchTests, OtherSizes)
{
    TrackSwitchSettings settings;
    settings.length = 5 + GetParam();
    settings.width = std::array{ -3, 1, 4, -2 }[GetParam()];
    settings.moveSpeed = std::array{ 1, 10, 3, 7 }[GetParam()];
    settings.waitTime = GetParam();
    settings.launchMode = static_cast<TrackSwitchLaunchMode>(GetParam() % 3);
    settings.launchSpeed = settings.launchMode == TrackSwitchLaunchMode::forwards ? 30 : 10;
    buildCircuit(settings, true);
    ASSERT_FALSE(HasFatalFailure());
    setTrains(2, 4);
    const auto res = startTesting();
    ASSERT_EQ(res.error, GameActions::Status::ok) << res.getErrorMessage();
    EXPECT_GE(simulate(30000).numMoves, 4);
}

TEST_P(TrackSwitchTests, SwingLaunch)
{
    // Too slow for the hill at first, so the train rolls back through the switch into the spike
    TrackSwitchSettings settings;
    settings.launchMode = TrackSwitchLaunchMode::swing;
    settings.launchSpeed = 10;
    buildCircuit(settings, true, 8);
    ASSERT_FALSE(HasFatalFailure());
    setTrains(2, 4);
    const auto res = startTesting();
    ASSERT_EQ(res.error, GameActions::Status::ok) << res.getErrorMessage();
    const auto result = simulate(20000);
    EXPECT_GE(result.numMoves, 4);
    EXPECT_GE(result.numReversals, 4);
}

TEST_P(TrackSwitchTests, ContinuousCircuit)
{
    buildCircuit({}, true);
    ASSERT_FALSE(HasFatalFailure());
    setTrains(2, 4);
    setMode(RideMode::continuousCircuit);
    EXPECT_EQ(ride().numTrains, 1);

    const auto res = startTesting();
    ASSERT_EQ(res.error, GameActions::Status::ok) << res.getErrorMessage();
    EXPECT_GE(simulate(15000).numMoves, 4);
}

TEST_P(TrackSwitchTests, TrainTooLong)
{
    TrackSwitchSettings settings;
    settings.length = 2;
    buildCircuit(settings, false);
    ASSERT_FALSE(HasFatalFailure());
    setTrains(1, 6);
    const auto res = startTesting();
    EXPECT_NE(res.error, GameActions::Status::ok);
    EXPECT_EQ(std::get<StringId>(res.errorMessage), STR_TRAIN_TOO_LONG_FOR_TRACK_SWITCH);
}

TEST_P(TrackSwitchTests, SaveWhileMoving)
{
    buildCircuit({}, true);
    ASSERT_FALSE(HasFatalFailure());
    setTrains(2, 4);
    ASSERT_EQ(startTesting().error, GameActions::Status::ok);
    for (int32_t i = 0; i < 20000; i++)
    {
        gameStateUpdateLogic();
        const auto& trackSwitch = ride().trackSwitches[0];
        if (trackSwitch.state == TrackSwitchState::movingAway && trackSwitch.progress == 20)
            break;
    }
    const auto expected = ride().trackSwitches[0];
    ASSERT_EQ(expected.state, TrackSwitchState::movingAway);

    MemoryStream stream;
    ParkFileExporter exporter;
    exporter.Export(getGameState(), stream, kParkFileSaveCompressionLevel);
    stream.SetPosition(0);

    auto importer = ParkImporter::CreateParkFile(_context->GetObjectRepository());
    const auto loadResult = importer->LoadFromStream(&stream, false);
    _context->GetObjectManager().LoadObjects(loadResult.RequiredObjects);
    importer->Import(getGameState());

    ASSERT_EQ(ride().trackSwitches.size(), 1u);
    const auto& actual = ride().trackSwitches[0];
    EXPECT_EQ(actual.origin, expected.origin);
    EXPECT_EQ(actual.settings.width, expected.settings.width);
    EXPECT_EQ(actual.state, expected.state);
    EXPECT_EQ(actual.progress, expected.progress);
    EXPECT_EQ(actual.train, expected.train);
    EXPECT_GE(simulate(10000).numMoves, 2);
}

TEST_P(TrackSwitchTests, TrackDesignIsRejected)
{
    buildCircuit({}, false);
    ASSERT_FALSE(HasFatalFailure());
    TrackDesign trackDesign;
    TrackDesignState state;
    const auto result = trackDesign.CreateTrackDesign(state, ride());
    EXPECT_FALSE(result.Successful);
    EXPECT_EQ(result.Message, STR_TRACK_SWITCH_UNSUPPORTED_TRACK_DESIGN);
}

TEST_P(TrackSwitchTests, ResizeAndRemove)
{
    _location = { 64 * 32, 64 * 32, kTrackZ };
    _direction = GetParam();
    const auto countPieces = [] {
        int32_t numPieces = 0;
        TileElementIterator it;
        TileElementIteratorBegin(&it);
        while (TileElementIteratorNext(&it))
        {
            if (it.element->getType() == TileElementType::track)
                numPieces++;
        }
        return numPieces;
    };

    TrackSwitchSettings settings;
    ASSERT_EQ(placeSwitch(settings).error, GameActions::Status::ok);
    EXPECT_EQ(countPieces(), 6 * 3);
    EXPECT_EQ(ride().numBlockBrakes, 1);

    // Overlaps the old position
    settings.length = 8;
    settings.width = -4;
    ASSERT_EQ(execute<GameActions::TrackSwitchSetSettingsAction>(_rideId, _location, settings).error, GameActions::Status::ok);
    EXPECT_EQ(countPieces(), 8 * 5);
    EXPECT_EQ(ride().trackSwitches.size(), 1u);

    settings.length = 100;
    EXPECT_NE(execute<GameActions::TrackSwitchSetSettingsAction>(_rideId, _location, settings).error, GameActions::Status::ok);
    EXPECT_EQ(countPieces(), 8 * 5);

    // Removing any piece removes the whole switch
    const auto end = ride().trackSwitches[0].getEnd(TrackSwitchLane::away);
    ASSERT_EQ(
        execute<GameActions::TrackRemoveAction>(TrackElemType::switchTrackBooster, 0, end).error, GameActions::Status::ok);
    EXPECT_EQ(countPieces(), 0);
    EXPECT_TRUE(ride().trackSwitches.empty());
    EXPECT_EQ(ride().numBlockBrakes, 0);
}

TEST_P(TrackSwitchTests, SelectNeighbours)
{
    _location = { 64 * 32, 64 * 32, kTrackZ };
    _direction = GetParam();
    ASSERT_EQ(placeSwitch({}).error, GameActions::Status::ok);
    const auto trackSwitch = ride().trackSwitches[0];
    const auto forwards = CoordsDirectionDelta[GetParam()];

    const auto select = [&](const CoordsXYZD& location, TrackElemType trackType) {
        _currentRideIndex = _rideId;
        _rideConstructionState = RideConstructionState::selected;
        _currentTrackBegin = location;
        _currentTrackPieceDirection = location.direction;
        _currentTrackPieceType = trackType;
    };

    for (const auto lane : { TrackSwitchLane::home, TrackSwitchLane::away })
    {
        select(trackSwitch.getEnd(lane), TrackElemType::switchTrackBooster);
        RideSelectPreviousSection();
        EXPECT_EQ(_rideConstructionState, RideConstructionState::back);
        EXPECT_EQ(CoordsXY{ _currentTrackBegin }, CoordsXY{ trackSwitch.origin } - forwards);

        select(trackSwitch.getStart(lane), TrackElemType::switchTrack);
        RideSelectNextSection();
        EXPECT_EQ(_rideConstructionState, RideConstructionState::front);
        EXPECT_EQ(CoordsXY{ _currentTrackBegin }, CoordsXY{ trackSwitch.getEnd(TrackSwitchLane::away) } + forwards);
    }

    _currentRideIndex = _rideId;
    ASSERT_TRUE(RideSelectBehindTrackSwitch(trackSwitch.origin));
    EXPECT_EQ(_rideConstructionState, RideConstructionState::back);
    EXPECT_EQ(CoordsXY{ _currentTrackBegin }, CoordsXY{ trackSwitch.getStart(TrackSwitchLane::away) } - forwards);
}
