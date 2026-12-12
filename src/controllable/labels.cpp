// SPDX-FileCopyrightText: 2025-2026 Robert French <frenchrobertm@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

#include "labels.h"
#include <QCoreApplication>
#include <QGuiApplication>
#include <QKeyEvent>
#include <qcoreapplication.h>

using namespace Qt::Literals::StringLiterals;

void Labels::changeLabels(SDL_JoystickID which)
{
    // Only change labels when necessary
    if (which == m_focusedJoystick)
        return;
    else
        m_focusedJoystick = which;

    SDL_Gamepad *temp = SDL_GetGamepadFromID(which);

    if (temp) {
        south = getLabelForButton(temp, SDL_GAMEPAD_BUTTON_SOUTH);
        east = getLabelForButton(temp, SDL_GAMEPAD_BUTTON_EAST);
        west = getLabelForButton(temp, SDL_GAMEPAD_BUTTON_WEST);
        north = getLabelForButton(temp, SDL_GAMEPAD_BUTTON_NORTH);
        spacer = u" "_s;
        spacer_large = u"   "_s;
    } else {
        south = u""_s;
        east = u""_s;
        west = u""_s;
        north = u""_s;
        spacer = u""_s;
        spacer_large = u""_s;
    }

    Q_EMIT labelsChanged();
}

QString Labels::getLabelForButton(SDL_Gamepad *gamepad, SDL_GamepadButton button)
{
    // Ask SDL what is written on this physical button
    SDL_GamepadButtonLabel label = SDL_GetGamepadButtonLabel(gamepad, button);

    switch (label) {
    case SDL_GAMEPAD_BUTTON_LABEL_A:
        return u"Ⓐ"_s;
    case SDL_GAMEPAD_BUTTON_LABEL_B:
        return u"Ⓑ"_s;
    case SDL_GAMEPAD_BUTTON_LABEL_X:
        return u"Ⓧ"_s;
    case SDL_GAMEPAD_BUTTON_LABEL_Y:
        return u"Ⓨ"_s;
    case SDL_GAMEPAD_BUTTON_LABEL_CROSS:
        return u"✕"_s;
    case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE:
        return u"○"_s;
    case SDL_GAMEPAD_BUTTON_LABEL_SQUARE:
        return u"▢"_s;
    case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE:
        return u"△"_s;
    default: { // Unknown, just show the enum value for the button

        const int idx = static_cast<int>(button);
        if (idx >= 0 && idx < 20) {
            // ①②③④⑤⑥⑦⑧⑨⑩⑪⑫⑬⑭⑮⑯⑰⑱⑲⑳
            return QString(QChar(static_cast<char16_t>(u'①' + idx)));
        }
        return u"(B%1)"_s.arg(idx);
    }
    }
}

/*!
    \qmlsingletontype Labels
    \nativetype Labels
    \inqmlmodule io.github.rfrench3.controllable
    \brief Provides Unicode button prompt glyphs for the active gamepad.

    \c Labels queries SDL3 for the physical face-button markings of the currently active
    gamepad and exposes them as Unicode strings (for example, Ⓐ Ⓑ Ⓧ Ⓨ or
    ✕ ○ ▢ △, falling back to circled numbers ①–⑳ or (B<n>) for
    unrecognized labels).

    Prefer the semantic properties (\l primary, \l secondary, \l tertiary, \l back);
    the directional properties (\l south, \l west, \l north, \l east) remain for
    compatibility, and it is likely the semantic properties will become rebindable in the future.
    When no gamepad is active, all label and spacer properties become
    empty strings so prompts collapse cleanly in UI text.

    \qml
    import org.kde.kirigami as Kirigami
    import io.github.rfrench3.controllable as GP

    Kirigami.Page {

        KeyNav.onSecondary: secondaryBtn.click()
        Button {
            id: secondaryBtn
            text: GP.Labels.secondary + GP.Labels.spacer + i18n("Activated by the secondary action")
        }
    }
    \endqml

    \sa GamepadKeys, GamepadSupport, KeyNav
*/

/*!
    \qmlproperty string Labels::primary

    The Unicode label for the primary confirm button (\c SDL_GAMEPAD_BUTTON_SOUTH).
*/

/*!
    \qmlproperty string Labels::back

    The Unicode label for the back / cancel button (\c SDL_GAMEPAD_BUTTON_EAST).
*/

/*!
    \qmlproperty string Labels::secondary

    The Unicode label for the secondary action button (\c SDL_GAMEPAD_BUTTON_WEST).
*/

/*!
    \qmlproperty string Labels::tertiary

    The Unicode label for the tertiary action button (\c SDL_GAMEPAD_BUTTON_NORTH).
*/

/*!
    \qmlproperty string Labels::south

    Compatibility alias for \l primary. Prefer \l primary in new code.
*/

/*!
    \qmlproperty string Labels::east

    Compatibility alias for \l back. Prefer \l back in new code.
*/

/*!
    \qmlproperty string Labels::west

    Compatibility alias for \l secondary. Prefer \l secondary in new code.
*/

/*!
    \qmlproperty string Labels::north

    Compatibility alias for \l tertiary. Prefer \l tertiary in new code.
*/

/*!
    \qmlproperty string Labels::spacer

    A single space (\c " ") for separating a button glyph from adjacent label text.
*/

/*!
    \qmlproperty string Labels::spacer_large

    Three spaces (\c "   ") for wider separation between a button glyph and adjacent UI text.
*/

/*!
    \qmlsignal Labels::labelsChanged()

    Emitted whenever the active gamepad changes and the button label and spacer
    properties are updated.
*/
