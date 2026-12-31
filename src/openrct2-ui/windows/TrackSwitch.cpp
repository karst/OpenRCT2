/*****************************************************************************
 * Copyright (c) 2014-2026 OpenRCT2 developers
 *
 * For a complete list of all authors, please refer to contributors.md
 * Interested in contributing? Visit https://github.com/OpenRCT2/OpenRCT2
 *
 * OpenRCT2 is licensed under the GNU General Public License version 3.
 *****************************************************************************/

#include <algorithm>
#include <cstdlib>
#include <openrct2-ui/interface/Dropdown.h>
#include <openrct2-ui/interface/Widget.h>
#include <openrct2-ui/interface/Window.h>
#include <openrct2-ui/windows/Windows.h>
#include <openrct2/GameState.h>
#include <openrct2/SpriteIds.h>
#include <openrct2/actions/GameActionRunner.h>
#include <openrct2/actions/track/TrackSwitchSetSettingsAction.h>
#include <openrct2/drawing/Drawing.h>
#include <openrct2/localisation/Formatting.h>
#include <openrct2/ride/Ride.h>
#include <openrct2/ride/RideConstruction.h>
#include <openrct2/ride/RideData.h>
#include <openrct2/ride/Track.h>
#include <openrct2/ride/TrackIteration.h>
#include <openrct2/ride/TrackSwitch.h>
#include <openrct2/ui/WindowManager.h>

namespace OpenRCT2::Ui::Windows
{
    static constexpr StringId kWindowTitle = STR_TRACK_SWITCH;
    static constexpr ScreenSize kWindowSize = { 260, 183 };
    static constexpr uint8_t kMinLaunchSpeed = 2;
    static constexpr uint8_t kLaunchSpeedStep = 2;

    enum WindowTrackSwitchWidgetIdx : WidgetIndex
    {
        WIDX_BACKGROUND,
        WIDX_TITLE,
        WIDX_CLOSE,
        WIDX_LENGTH_LABEL,
        WIDX_LENGTH,
        WIDX_LENGTH_INCREASE,
        WIDX_LENGTH_DECREASE,
        WIDX_WIDTH_LABEL,
        WIDX_WIDTH,
        WIDX_WIDTH_INCREASE,
        WIDX_WIDTH_DECREASE,
        WIDX_DIRECTION_LABEL,
        WIDX_DIRECTION_LEFT,
        WIDX_DIRECTION_RIGHT,
        WIDX_WAIT_TIME_LABEL,
        WIDX_WAIT_TIME,
        WIDX_WAIT_TIME_INCREASE,
        WIDX_WAIT_TIME_DECREASE,
        WIDX_MOVE_SPEED_LABEL,
        WIDX_MOVE_SPEED,
        WIDX_MOVE_SPEED_INCREASE,
        WIDX_MOVE_SPEED_DECREASE,
        WIDX_LAUNCH_SPEED_LABEL,
        WIDX_LAUNCH_SPEED,
        WIDX_LAUNCH_SPEED_INCREASE,
        WIDX_LAUNCH_SPEED_DECREASE,
        WIDX_LAUNCH_MODE,
        WIDX_LAUNCH_MODE_DROPDOWN,
        WIDX_BUILD_BEHIND,
        WIDX_MINIMUM_LENGTH_LABEL,
    };

    static constexpr StringId kLaunchModeStrings[] = {
        STR_TRACK_SWITCH_LAUNCH_FORWARDS,
        STR_TRACK_SWITCH_LAUNCH_SWING,
        STR_TRACK_SWITCH_LAUNCH_BACKWARDS,
    };
    static_assert(std::size(kLaunchModeStrings) == EnumValue(TrackSwitchLaunchMode::count));

    // clang-format off
    static constexpr auto kTrackSwitchWidgets = makeWidgets(
        makeWindowShim(kWindowTitle, kWindowSize),
        makeWidget                ({  5,  20}, {145, 12}, WidgetType::label,        WindowColour::secondary, STR_TRACK_SWITCH_LENGTH                                         ),
        makeHoldableSpinnerWidgets({155,  19}, {100, 14}, WidgetType::spinner,      WindowColour::secondary, kStringIdEmpty, STR_TRACK_SWITCH_LENGTH_TIP             ),
        makeWidget                ({  5,  37}, {145, 12}, WidgetType::label,        WindowColour::secondary, STR_TRACK_SWITCH_WIDTH                                          ),
        makeHoldableSpinnerWidgets({155,  36}, {100, 14}, WidgetType::spinner,      WindowColour::secondary, kStringIdEmpty, STR_TRACK_SWITCH_WIDTH_TIP              ),
        makeWidget                ({  5,  54}, {145, 12}, WidgetType::label,        WindowColour::secondary, STR_TRACK_SWITCH_DIRECTION                                      ),
        makeWidget                ({155,  53}, { 49, 14}, WidgetType::button,       WindowColour::secondary, STR_TRACK_SWITCH_DIRECTION_LEFT                                 ),
        makeWidget                ({206,  53}, { 49, 14}, WidgetType::button,       WindowColour::secondary, STR_TRACK_SWITCH_DIRECTION_RIGHT                                ),
        makeWidget                ({  5,  71}, {145, 12}, WidgetType::label,        WindowColour::secondary, STR_TRACK_SWITCH_WAIT_TIME                                      ),
        makeHoldableSpinnerWidgets({155,  70}, {100, 14}, WidgetType::spinner,      WindowColour::secondary, kStringIdEmpty, STR_TRACK_SWITCH_WAIT_TIME_TIP          ),
        makeWidget                ({  5,  88}, {145, 12}, WidgetType::label,        WindowColour::secondary, STR_TRACK_SWITCH_MOVE_SPEED                                     ),
        makeHoldableSpinnerWidgets({155,  87}, {100, 14}, WidgetType::spinner,      WindowColour::secondary                                                              ),
        makeWidget                ({  5, 105}, {145, 12}, WidgetType::label,        WindowColour::secondary, STR_TRACK_SWITCH_LAUNCH_SPEED                                   ),
        makeHoldableSpinnerWidgets({155, 104}, {100, 14}, WidgetType::spinner,      WindowColour::secondary                                                              ),
        makeWidget                ({  5, 123}, {250, 14}, WidgetType::dropdownMenu, WindowColour::secondary                                                              ),
        makeWidget                ({243, 124}, { 11, 12}, WidgetType::button,       WindowColour::secondary, STR_DROPDOWN_GLYPH                                              ),
        makeWidget                ({  5, 143}, {250, 14}, WidgetType::button,       WindowColour::secondary, STR_TRACK_SWITCH_BUILD_BEHIND, STR_TRACK_SWITCH_BUILD_BEHIND_TIP),
        makeWidget                ({  5, 164}, {250, 12}, WidgetType::label,        WindowColour::secondary                                                              )
    );
    // clang-format on

    class TrackSwitchWindow final : public Window
    {
    private:
        u8string _lengthText{};
        u8string _widthText{};
        u8string _waitTimeText{};
        u8string _moveSpeedText{};
        u8string _launchSpeedText{};
        u8string _minimumLengthText{};

    public:
        void onOpen() override
        {
            setWidgets(kTrackSwitchWidgets);
            WindowInitScrollWidgets(*this);
        }

        void onUpdate() override
        {
            if (GetWindowManager()->FindByClass(WindowClass::rideConstruction) == nullptr)
                close();
        }

        void onMouseUp(WidgetIndex widgetIndex) override
        {
            auto settings = _currentTrackSwitchSettings;
            switch (widgetIndex)
            {
                case WIDX_CLOSE:
                    close();
                    return;
                case WIDX_DIRECTION_LEFT:
                    settings.width = -std::abs(settings.width);
                    applySettings(settings);
                    break;
                case WIDX_DIRECTION_RIGHT:
                    settings.width = std::abs(settings.width);
                    applySettings(settings);
                    break;
                case WIDX_BUILD_BEHIND:
                    RideSelectBehindTrackSwitch(_currentTrackBegin);
                    break;
            }
        }

        void onMouseDown(WidgetIndex widgetIndex) override
        {
            auto settings = _currentTrackSwitchSettings;
            switch (widgetIndex)
            {
                case WIDX_LENGTH_INCREASE:
                    settings.length = std::min<uint8_t>(settings.length + 1, TrackSwitchSettings::kMaxLength);
                    break;
                case WIDX_LENGTH_DECREASE:
                    settings.length = std::max<uint8_t>(settings.length - 1, TrackSwitchSettings::kMinLength);
                    break;
                case WIDX_WIDTH_INCREASE:
                    setWidth(settings, std::abs(settings.width) + 1);
                    break;
                case WIDX_WIDTH_DECREASE:
                    setWidth(settings, std::abs(settings.width) - 1);
                    break;
                case WIDX_WAIT_TIME_INCREASE:
                    settings.waitTime = std::min<uint8_t>(settings.waitTime + 1, TrackSwitchSettings::kMaxWaitTime);
                    break;
                case WIDX_WAIT_TIME_DECREASE:
                    settings.waitTime = std::max(settings.waitTime - 1, 0);
                    break;
                case WIDX_MOVE_SPEED_INCREASE:
                    settings.moveSpeed = std::min<uint8_t>(settings.moveSpeed + 1, TrackSwitchSettings::kMaxMoveSpeed);
                    break;
                case WIDX_MOVE_SPEED_DECREASE:
                    settings.moveSpeed = std::max<uint8_t>(settings.moveSpeed - 1, TrackSwitchSettings::kMinMoveSpeed);
                    break;
                case WIDX_LAUNCH_SPEED_INCREASE:
                    settings.launchSpeed = std::min<uint8_t>(settings.launchSpeed + kLaunchSpeedStep, kMaximumTrackSpeed);
                    break;
                case WIDX_LAUNCH_SPEED_DECREASE:
                    settings.launchSpeed = std::max<uint8_t>(settings.launchSpeed - kLaunchSpeedStep, kMinLaunchSpeed);
                    break;
                case WIDX_LAUNCH_MODE_DROPDOWN:
                    showLaunchModeDropdown();
                    return;
                default:
                    return;
            }
            applySettings(settings);
        }

        void onDropdown(WidgetIndex widgetIndex, int32_t selectedIndex) override
        {
            if (widgetIndex != WIDX_LAUNCH_MODE_DROPDOWN || selectedIndex < 0)
                return;

            auto settings = _currentTrackSwitchSettings;
            settings.launchMode = static_cast<TrackSwitchLaunchMode>(selectedIndex);
            applySettings(settings);
        }

        void onPrepareDraw() override
        {
            const auto& settings = _currentTrackSwitchSettings;
            const auto trackWidth = static_cast<uint16_t>(std::abs(settings.width));

            _lengthText = FormatStringID(STR_COMMA16, static_cast<uint16_t>(settings.length));
            _widthText = FormatStringID(STR_COMMA16, trackWidth);
            _waitTimeText = FormatStringID(STR_FORMAT_SECONDS, static_cast<uint16_t>(settings.waitTime));
            _moveSpeedText = FormatStringID(STR_COMMA16, static_cast<uint16_t>(settings.moveSpeed));
            widgets[WIDX_LENGTH].setString(_lengthText.c_str());
            widgets[WIDX_WIDTH].setString(_widthText.c_str());
            widgets[WIDX_WAIT_TIME].setString(_waitTimeText.c_str());
            widgets[WIDX_MOVE_SPEED].setString(_moveSpeedText.c_str());
            widgets[WIDX_LAUNCH_MODE].text = kLaunchModeStrings[EnumValue(settings.launchMode)];

            setWidgetPressed(WIDX_DIRECTION_LEFT, settings.width < 0);
            setWidgetPressed(WIDX_DIRECTION_RIGHT, settings.width > 0);

            const auto* ride = GetRide(_currentRideIndex);
            if (ride == nullptr)
                return;

            setWidgetDisabled(WIDX_BUILD_BEHIND, !canBuildBehind(*ride));

            const auto launchSpeed = GetUnifiedBoosterSpeed(ride->type, (settings.launchSpeed * 9) >> 2);
            _launchSpeedText = FormatStringID(STR_VELOCITY, static_cast<uint16_t>(launchSpeed));
            widgets[WIDX_LAUNCH_SPEED].setString(_launchSpeedText.c_str());

            _minimumLengthText = FormatStringID(STR_TRACK_SWITCH_MINIMUM_LENGTH, getMinimumLength(*ride));
            widgets[WIDX_MINIMUM_LENGTH_LABEL].setString(_minimumLengthText.c_str());
        }

    private:
        static bool canBuildBehind(const Ride& ride)
        {
            if (_rideConstructionState != RideConstructionState::selected)
                return false;

            const auto* trackSwitch = trackSwitchFind(ride, _currentTrackBegin);
            if (trackSwitch == nullptr)
                return false;

            const auto start = trackSwitch->getStart(TrackSwitchLane::away);
            TrackBeginEnd trackBeginEnd;
            return !trackBlockGetPreviousFromZero(start, ride, start.direction, &trackBeginEnd);
        }

        static uint16_t getMinimumLength(const Ride& ride)
        {
            const auto trainLength = trackSwitchGetTrainLength(ride);
            TrackSwitchSettings settings;
            settings.length = TrackSwitchSettings::kMinLength;
            while (settings.length < TrackSwitchSettings::kMaxLength && trackSwitchGetMaxTrainLength(settings) < trainLength)
                settings.length++;
            return settings.length;
        }

        static void setWidth(TrackSwitchSettings& settings, int32_t newWidth)
        {
            newWidth = std::clamp<int32_t>(newWidth, 1, TrackSwitchSettings::kMaxWidth);
            settings.width = settings.width < 0 ? -newWidth : newWidth;
        }

        void showLaunchModeDropdown()
        {
            const auto& widget = widgets[WIDX_LAUNCH_MODE];
            for (size_t i = 0; i < std::size(kLaunchModeStrings); i++)
                gDropdown.items[i] = Dropdown::MenuLabel(kLaunchModeStrings[i]);

            WindowDropdownShowTextCustomWidth(
                { windowPos.x + widget.left, windowPos.y + widget.top }, widget.height(), colours[1], 0,
                { Dropdown::Flag::autoClose }, std::size(kLaunchModeStrings), widget.width() - 4);
            gDropdown.items[EnumValue(_currentTrackSwitchSettings.launchMode)].setChecked(true);
        }

        void applySettings(const TrackSwitchSettings& settings)
        {
            RideConstructionInvalidateCurrentTrack();
            if (_rideConstructionState == RideConstructionState::selected)
            {
                auto action = GameActions::TrackSwitchSetSettingsAction(_currentRideIndex, _currentTrackBegin, settings);
                action.SetCallback([](const GameActions::GameAction*, const GameActions::Result*) {
                    WindowRideConstructionUpdateActiveElementsImpl();
                });
                GameActions::Execute(&action, getGameState());
            }
            else
            {
                _currentTrackSwitchSettings = settings;
                WindowRideConstructionUpdateActiveElementsImpl();
            }
            invalidate();
        }
    };

    WindowBase* TrackSwitchOpen()
    {
        auto* windowMgr = GetWindowManager();
        auto* window = windowMgr->FindByClass(WindowClass::trackSwitch);
        if (window != nullptr)
            return window;

        ScreenCoordsXY position = { 0, 29 };
        const auto* constructionWindow = windowMgr->FindByClass(WindowClass::rideConstruction);
        if (constructionWindow != nullptr)
        {
            position = constructionWindow->windowPos;
            position.x += constructionWindow->width;
        }
        return windowMgr->Create<TrackSwitchWindow>(WindowClass::trackSwitch, position, kWindowSize, {});
    }
} // namespace OpenRCT2::Ui::Windows
