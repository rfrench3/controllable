// SPDX-FileCopyrightText: 2025-2026 Robert French <frenchrobertm@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import io.github.rfrench3.controllable

/*!
    \qmltype GamepadSupport
    \inqmlmodule io.github.rfrench3.controllable
    \inherits Item
    \brief Translates physical gamepad input into emulated key events for the active window.

    Place \c GamepadSupport as a child of your application's \c Window. While \c enabled, 
    it listens to all connected Gamepads, maps each button press to a keyboard key defined by \l GamepadKeys, 
    and dispatches emulated key events.

    Events are delivered to \c Window.activeFocusItem, or to \l fallbackTarget when no item
    currently holds active focus. Unmapped buttons (\c GamepadKeys.NONE) are ignored.

    \qml
    import io.github.rfrench3.controllable as GP
    
    Kirigami.ApplicationWindow {
        id: root
        visible: true

        GP.GamepadSupport {
            fallbackTarget: root.pageStack
        }

        Item {
            id: mainView
            focus: true
        }
    }
    \endqml

    \sa KeyNav
*/
Item {
    id: root

    /*!
        \brief The item that receives emulated gamepad key events when no item has active focus.

        When \c Window.activeFocusItem is \c null, \c GamepadSupport forwards translated button
        press and release events to this item instead.

        Defaults to \c Window.activeFocusItem.
    */
    property Item fallbackTarget: Window.activeFocusItem

    function __onButtonEvent(button: int, pressed: bool): void {
        const key = GamepadKeys.fromSdl(button);

        if (key === GamepadKeys.NONE)
            return;

        const target = Window.activeFocusItem ? Window.activeFocusItem : fallbackTarget;

        if (pressed)
            KeyEmulator.sendButtonPressed(target, key);
        else
            KeyEmulator.sendButtonReleased(target, key);
    }

    property Connections _conn: Connections {
        target: Gamepad
        enabled: root.enabled

        function onButtonPressed(button: int): void {
            root.__onButtonEvent(button, true);
        }

        function onButtonReleased(button: int): void {
            root.__onButtonEvent(button, false);
        }
    }
}