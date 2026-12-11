// SPDX-FileCopyrightText: 2025-2026 Robert French <frenchrobertm@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import io.github.rfrench3.controllable

// Place as a child of the application window
Item {
    id: root

    // When there is no active item to target, send inputs here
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
