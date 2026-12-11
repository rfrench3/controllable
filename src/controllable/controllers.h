// SPDX-FileCopyrightText: 2025-2026 Robert French <frenchrobertm@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QQuickItem>
#include <QString>
#include <QTimer>
#include <SDL3/SDL.h>
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_joystick.h>
#include <SDL3/SDL_oldnames.h>
#include <cstdint>
#include <map>
#include <qobject.h>
#include <qobjectdefs.h>
#include <qqmlintegration.h>
#include <qtclasshelpermacros.h>
#include <qtmetamacros.h>
#include <qtypes.h>

#include "config.h"

using namespace Qt::StringLiterals;

constexpr int POLLING_RATE = 1000 / 60;
constexpr int NO_CONTROLLER = 0;

using std::map;

// Emulate keyboard and mouse inputs
namespace InputEmulator
{
bool isEmulating();

// construct this before emulating a keyboard input so Gamepad knows where it came from
struct ScopedEmulation {
    ScopedEmulation();
    ~ScopedEmulation();
};

// Deprecated, use KeyEmulator instead
void sendButtonPressed(QQuickItem *item, Qt::Key key);
// Deprecated, use KeyEmulator instead
void sendButtonReleased(QQuickItem *item, Qt::Key key);
// Deprecated, use KeyEmulator instead
void sendMousePressed(QQuickItem *item);
// Deprecated, use KeyEmulator instead
void sendMouseReleased(QQuickItem *item);
};

struct RepeatState {
    bool upHeld = false;
    bool downHeld = false;
    bool leftHeld = false;
    bool rightHeld = false;
    qint64 upNextFire = 0;
    qint64 downNextFire = 0;
    qint64 leftNextFire = 0;
    qint64 rightNextFire = 0;
};

// If a double is returned for an axis value, it ranges from -1 to 1.
class Gamepad : public QObject
{
    Q_OBJECT;
    QML_ELEMENT;
    QML_SINGLETON;
    Q_DISABLE_COPY_MOVE(Gamepad);
    Gamepad(QObject *parent = nullptr);

public:
    static Gamepad *instance()
    {
        static Gamepad *s_instance = new Gamepad();
        return s_instance;
    }

    static Gamepad *create(QQmlEngine *qmlEngine, QJSEngine *jsEngine)
    {
        Q_UNUSED(jsEngine);
        Gamepad *instancePtr = instance();
        qmlEngine->setObjectOwnership(instancePtr, QQmlEngine::CppOwnership);
        return instancePtr;
    }

private:
    Q_PROPERTY(int pollingRate READ getPollingRate CONSTANT)
    Q_PROPERTY(double deadzone READ getDeadzone CONSTANT)

    // deprecated: use state === Controller instead
    Q_PROPERTY(bool gamepadActive READ isGamepadActive NOTIFY gamepadActiveChanged)

    Q_PROPERTY(State state READ getState WRITE setState NOTIFY stateChanged)

    Q_PROPERTY(double leftX READ getLeftX NOTIFY leftXChanged)
    Q_PROPERTY(double leftY READ getLeftY NOTIFY leftYChanged)
    Q_PROPERTY(double rightX READ getRightX NOTIFY rightXChanged)
    Q_PROPERTY(double rightY READ getRightY NOTIFY rightYChanged)
    Q_PROPERTY(double leftTrigger READ getLeftTrigger NOTIFY leftTriggerChanged)
    Q_PROPERTY(double rightTrigger READ getRightTrigger NOTIFY rightTriggerChanged)

    double getAxisValue(SDL_GamepadAxis axis) const;

    // wrapper for the signals of each "get axis"
    void axisValueChanged(SDL_GamepadAxis axis);
    void setPollController(bool windowActiveState);

    void pollSDL();
    bool polling_active = false;
    QTimer *m_timer;

    // used for left stick DPad emulation
    double leftY_prev = 0.0;
    double leftX_prev = 0.0;

    // Allows the user to hold dpad/stick up or down to rapidly navigate up/down
    map<SDL_JoystickID, RepeatState> m_repeatStates;
    void processRepeats();
    void updateRepeatState(SDL_JoystickID id, uint8_t btn, bool pressed);

public:
    enum class State {
        Inactive,
        Controller,
        Keyboard
    };
    Q_ENUM(State)

private:
    State m_state = State::Inactive;

    QPointF m_lastMousePos;
    static constexpr qreal MOUSE_MOVE_THRESHOLD = 12.0; // px to ignore tiny bumps

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

public:
    bool isGamepadActive() const
    {
        return m_state == State::Controller;
    }
    Q_SIGNAL void gamepadActiveChanged();

    State getState() const
    {
        return m_state;
    }
    Q_SIGNAL void stateChanged();
    void setState(State next);

    // axis value functions
    double getLeftX() const
    {
        return getAxisValue(SDL_GAMEPAD_AXIS_LEFTX);
    }
    Q_SIGNAL void leftXChanged();
    double getLeftY() const
    {
        return getAxisValue(SDL_GAMEPAD_AXIS_LEFTY);
    }
    Q_SIGNAL void leftYChanged();
    double getRightX() const
    {
        return getAxisValue(SDL_GAMEPAD_AXIS_RIGHTX);
    }
    Q_SIGNAL void rightXChanged();
    double getRightY() const
    {
        return getAxisValue(SDL_GAMEPAD_AXIS_RIGHTY);
    }
    Q_SIGNAL void rightYChanged();
    double getLeftTrigger() const
    {
        return getAxisValue(SDL_GAMEPAD_AXIS_LEFT_TRIGGER);
    }
    Q_SIGNAL void leftTriggerChanged();
    double getRightTrigger() const
    {
        return getAxisValue(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
    }
    Q_SIGNAL void rightTriggerChanged();

public:
    ~Gamepad()
    {
        SDL_Quit();
    }

    // keeps track of the controller to read axis values from
    SDL_JoystickID m_focusedJoystick = NO_CONTROLLER;

    void setFocusedController(SDL_JoystickID which);
    void handleGamepadAdded(SDL_JoystickID which);
    void handleGamepadRemoved(SDL_JoystickID which);
    void axisEmulateDpad(double axisPrev, double axisNow, SDL_GamepadButton negButton, SDL_GamepadButton posButton);

    const double DEADZONE = 0.2;

    int getPollingRate() const
    {
        return POLLING_RATE;
    }

    double getDeadzone() const
    {
        return DEADZONE;
    }

    Q_SIGNAL void buttonEvent(uint8_t button, bool pressed);

    Q_SIGNAL void buttonPressed(int button);
    Q_SIGNAL void buttonReleased(int button);

    Q_INVOKABLE void sendButtonPressed(QQuickItem *item, Qt::Key key)
    {
        InputEmulator::sendButtonPressed(item, key);
    };
    Q_INVOKABLE void sendButtonReleased(QQuickItem *item, Qt::Key key)
    {
        InputEmulator::sendButtonReleased(item, key);
    };

    Q_INVOKABLE void sendMousePressed(QQuickItem *item)
    {
        InputEmulator::sendMousePressed(item);
    };
    Q_INVOKABLE void sendMouseReleased(QQuickItem *item)
    {
        InputEmulator::sendMouseReleased(item);
    };
};
