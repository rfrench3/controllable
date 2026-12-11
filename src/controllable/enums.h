// SPDX-FileCopyrightText: 2026 Robert French <frenchrobertm@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

// Register relevant SDL3 enums with Qt

#pragma once

#include <QKeySequence>
#include <SDL3/SDL_gamepad.h>
#include <qnamespace.h>
#include <qobject.h>
#include <qqml.h>
#include <qqmlintegration.h>
#include <qtmetamacros.h>

class SDL_GAMEPAD : public QObject
{
    Q_OBJECT;
    QML_NAMED_ELEMENT(SDL);
    QML_SINGLETON;

public:
    enum class BUTTON {
        SOUTH = SDL_GAMEPAD_BUTTON_SOUTH,
        EAST = SDL_GAMEPAD_BUTTON_EAST,
        WEST = SDL_GAMEPAD_BUTTON_WEST,
        NORTH = SDL_GAMEPAD_BUTTON_NORTH,

        DPAD_UP = SDL_GAMEPAD_BUTTON_DPAD_UP,
        DPAD_DOWN = SDL_GAMEPAD_BUTTON_DPAD_DOWN,
        DPAD_LEFT = SDL_GAMEPAD_BUTTON_DPAD_LEFT,
        DPAD_RIGHT = SDL_GAMEPAD_BUTTON_DPAD_RIGHT,
        LEFT_PADDLE1 = SDL_GAMEPAD_BUTTON_LEFT_PADDLE1,
        LEFT_PADDLE2 = SDL_GAMEPAD_BUTTON_LEFT_PADDLE2,
        RIGHT_PADDLE1 = SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1,
        RIGHT_PADDLE2 = SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2,
        RIGHT_SHOULDER = SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,
        RIGHT_STICK = SDL_GAMEPAD_BUTTON_RIGHT_STICK,
        LEFT_SHOULDER = SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,
        LEFT_STICK = SDL_GAMEPAD_BUTTON_LEFT_STICK,
        BACK = SDL_GAMEPAD_BUTTON_BACK,
        COUNT = SDL_GAMEPAD_BUTTON_COUNT,
        MISC1 = SDL_GAMEPAD_BUTTON_MISC1,
        MISC2 = SDL_GAMEPAD_BUTTON_MISC2,
        MISC3 = SDL_GAMEPAD_BUTTON_MISC3,
        MISC4 = SDL_GAMEPAD_BUTTON_MISC4,
        MISC5 = SDL_GAMEPAD_BUTTON_MISC5,
        MISC6 = SDL_GAMEPAD_BUTTON_MISC6,
        GUIDE = SDL_GAMEPAD_BUTTON_GUIDE,
        INVALID = SDL_GAMEPAD_BUTTON_INVALID
    };
    Q_ENUM(BUTTON)
};

// Bind gamepad buttons to keyboard keys
class GAMEPAD_KEYS : public QObject
{
    Q_OBJECT;
    QML_NAMED_ELEMENT(GamepadKeys);
    QML_SINGLETON;

public:
    enum class BUTTON {
        NONE = Qt::Key_unknown,
        PRIMARY = Qt::Key_Space,
        SECONDARY = Qt::Key_X,
        TERTIARY = Qt::Key_C,
        BACK = Qt::Key_Escape,
        LEFT_BUMPER = Qt::Key_BracketLeft,
        RIGHT_BUMPER = Qt::Key_BracketRight,
        UP = Qt::Key_Up,
        DOWN = Qt::Key_Down,
        LEFT = Qt::Key_Left,
        RIGHT = Qt::Key_Right
    };
    Q_ENUM(BUTTON)

    // TODO: support remapping actions (may come from Plasma Bigscreen)
    Q_INVOKABLE static BUTTON fromSdl(SDL_GAMEPAD::BUTTON sdl_button)
    {
        switch (sdl_button) {
        case SDL_GAMEPAD::BUTTON::NORTH:
            return BUTTON::TERTIARY;
        case SDL_GAMEPAD::BUTTON::SOUTH:
            return BUTTON::PRIMARY;
        case SDL_GAMEPAD::BUTTON::EAST:
            return BUTTON::BACK;
        case SDL_GAMEPAD::BUTTON::WEST:
            return BUTTON::SECONDARY;
        case SDL_GAMEPAD::BUTTON::DPAD_UP:
            return BUTTON::UP;
        case SDL_GAMEPAD::BUTTON::DPAD_DOWN:
            return BUTTON::DOWN;
        case SDL_GAMEPAD::BUTTON::DPAD_LEFT:
            return BUTTON::LEFT;
        case SDL_GAMEPAD::BUTTON::DPAD_RIGHT:
            return BUTTON::RIGHT;
        case SDL_GAMEPAD::BUTTON::LEFT_SHOULDER:
            return BUTTON::LEFT_BUMPER;
        case SDL_GAMEPAD::BUTTON::RIGHT_SHOULDER:
            return BUTTON::RIGHT_BUMPER;
        default:
            return BUTTON::NONE;
        }
    }

    // TODO: support remapping actions (may come from Plasma Bigscreen)
    Q_INVOKABLE static SDL_GAMEPAD::BUTTON toSdl(BUTTON button)
    {
        switch (button) {
        case BUTTON::TERTIARY:
            return SDL_GAMEPAD::BUTTON::NORTH;
        case BUTTON::PRIMARY:
            return SDL_GAMEPAD::BUTTON::SOUTH;
        case BUTTON::BACK:
            return SDL_GAMEPAD::BUTTON::EAST;
        case BUTTON::SECONDARY:
            return SDL_GAMEPAD::BUTTON::WEST;
        case BUTTON::UP:
            return SDL_GAMEPAD::BUTTON::DPAD_UP;
        case BUTTON::DOWN:
            return SDL_GAMEPAD::BUTTON::DPAD_DOWN;
        case BUTTON::LEFT:
            return SDL_GAMEPAD::BUTTON::DPAD_LEFT;
        case BUTTON::RIGHT:
            return SDL_GAMEPAD::BUTTON::DPAD_RIGHT;
        case BUTTON::LEFT_BUMPER:
            return SDL_GAMEPAD::BUTTON::LEFT_SHOULDER;
        case BUTTON::RIGHT_BUMPER:
            return SDL_GAMEPAD::BUTTON::RIGHT_SHOULDER;
        case BUTTON::NONE:
        default:
            return SDL_GAMEPAD::BUTTON::INVALID;
        }
    }

    // for use with Shortcut sequences
    Q_INVOKABLE static QString toString(BUTTON button)
    {
        if (button == BUTTON::NONE)
            return {};

        return QKeySequence(static_cast<Qt::Key>(button)).toString(QKeySequence::PortableText);
    }
};
