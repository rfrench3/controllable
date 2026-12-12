/*!
    \qmlsingletontype SDL
    \nativetype SDL_GAMEPAD
    \inqmlmodule io.github.rfrench3.controllable
    \brief Exposes SDL3 gamepad button enumerations to QML.

    \c SDL is a singleton that mirrors \c SDL_GamepadButton values from SDL3 so they can be
    referenced directly in QML signal handlers and conversion helpers such as
    \l{GamepadKeys::fromSdl()}.

    \qml
    Connections {
        target: Gamepad
        function onButtonPressed(button) {
            if (button === SDL.SOUTH)
                console.log("South button pressed")
        }
    }
    \endqml

    \sa GamepadKeys, GamepadSupport
*/

/*!
    \qmlenum SDL::BUTTON

    Mirrors the SDL3 \c SDL_GamepadButton enumeration.

    \value SOUTH Bottom face button (for example, Xbox A / PlayStation Cross).
    \value EAST Right face button (for example, Xbox B / PlayStation Circle).
    \value WEST Left face button (for example, Xbox X / PlayStation Square).
    \value NORTH Top face button (for example, Xbox Y / PlayStation Triangle).
    \value DPAD_UP Directional pad up.
    \value DPAD_DOWN Directional pad down.
    \value DPAD_LEFT Directional pad left.
    \value DPAD_RIGHT Directional pad right.
    \value LEFT_PADDLE1 Upper left rear paddle.
    \value LEFT_PADDLE2 Lower left rear paddle.
    \value RIGHT_PADDLE1 Upper right rear paddle.
    \value RIGHT_PADDLE2 Lower right rear paddle.
    \value RIGHT_SHOULDER Right shoulder button (RB / R1).
    \value RIGHT_STICK Right thumbstick press (R3).
    \value LEFT_SHOULDER Left shoulder button (LB / L1).
    \value LEFT_STICK Left thumbstick press (L3).
    \value BACK Back / Select / View button.
    \value COUNT Total number of defined SDL gamepad buttons.
    \value MISC1 Additional miscellaneous button 1 (for example, Share / Capture).
    \value MISC2 Additional miscellaneous button 2.
    \value MISC3 Additional miscellaneous button 3.
    \value MISC4 Additional miscellaneous button 4.
    \value MISC5 Additional miscellaneous button 5.
    \value MISC6 Additional miscellaneous button 6.
    \value GUIDE Guide / Home / PlayStation button.
    \value INVALID Invalid or unmapped button.
*/

/*!
    \qmlsingletontype GamepadKeys
    \nativetype GAMEPAD_KEYS
    \inqmlmodule io.github.rfrench3.controllable
    \brief Maps semantic gamepad actions to Qt keyboard keys and SDL3 buttons.

    \c GamepadKeys defines semantic gamepad actions bound to \c Qt::Key codes and provides
    conversion helpers between \l SDL buttons, semantic keys, and portable shortcut strings.

    \qml
    Shortcut {
        sequence: GamepadKeys.toString(GamepadKeys.BACK)
        onActivated: closeDialog()
    }
    \endqml

    \sa SDL, GamepadSupport, KeyNav
*/

/*!
    \qmlenum GamepadKeys::BUTTON

    Semantic gamepad actions mapped to underlying \c Qt::Key values.

    \value NONE Unmapped action (\c Qt.Key_unknown).
    \value PRIMARY Primary confirm action (\c Qt.Key_Space).
    \value SECONDARY Secondary action (\c Qt.Key_X).
    \value TERTIARY Tertiary action (\c Qt.Key_C).
    \value BACK Back / cancel action (\c Qt.Key_Escape).
    \value LEFT_BUMPER Left bumper action (\c Qt.Key_BracketLeft).
    \value RIGHT_BUMPER Right bumper action (\c Qt.Key_BracketRight).
    \value UP Directional up (\c Qt.Key_Up).
    \value DOWN Directional down (\c Qt.Key_Down).
    \value LEFT Directional left (\c Qt.Key_Left).
    \value RIGHT Directional right (\c Qt.Key_Right).
*/

/*!
    \qmlmethod enumeration GamepadKeys::fromSdl(enumeration sdl_button)

    Converts an \l{SDL::BUTTON}{SDL.BUTTON} value \a sdl_button to its corresponding
    \l{GamepadKeys::BUTTON}{GamepadKeys.BUTTON} value.

    Returns \c GamepadKeys.NONE if \a sdl_button has no semantic mapping.
*/

/*!
    \qmlmethod enumeration GamepadKeys::toSdl(enumeration button)

    Converts a \l{GamepadKeys::BUTTON}{GamepadKeys.BUTTON} value \a button to its corresponding
    \l{SDL::BUTTON}{SDL.BUTTON} value.

    Returns \c SDL.INVALID for \c GamepadKeys.NONE or unrecognized values.
*/

/*!
    \qmlmethod string GamepadKeys::toString(enumeration button)

    Returns a portable \c QKeySequence string representation of \a button, suitable for use
    with QML \c Shortcut sequences.

    Returns an empty string when \a button is \c GamepadKeys.NONE.
*/