// SPDX-FileCopyrightText: 2026 Robert French <frenchrobertm@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

#include <QQmlEngine>

#include "controllers.h"
#include "enums.h"
#include "key-nav.h"

using namespace Qt::StringLiterals;

/*!
    \qmltype KeyNav
    \inqmlmodule io.github.rfrench3.controllable
    \brief Provides gamepad-style key handling and directional focus navigation via attached properties.

    KeyNav installs an event filter on the attached \c Item to intercept key press events.
    If you set \l navigator to \c true, arrow keys will move focus throughout the \l scope
    similarly to a GTK application. This allows for navigation through the interface that is
    smooth on a keyboard and controllers.

    \qml
    import io.github.rfrench3.controllable as GP

    Kirigami.Page {
        GP.KeyNav.navigator: true

        GP.KeyNav.onSecondary: openDrawer()
        GP.KeyNav.onBack: closeMenu()

        //...
    }
    \endqml

    \note KeyNav is uncreatable and can only be used as an attached type.
*/

/*!
    \qmlattachedproperty bool KeyNav::navigator

    Whether arrow key presses should trigger automatic directional focus navigation
    through the \c KeyNavigator singleton.

    Defaults to \c false.
*/

/*!
    \qmlattachedproperty Item KeyNav::scope

    The root \c Item that bounds automatic focus navigation when \l navigator is \c true.

    Defaults to the item that \c KeyNav is attached to.
*/

/*!
    \qmlattachedsignal KeyNav::preNav()

    Emitted immediately before \c KeyNavigator attempts to handle a navigation key press.
    Only emitted when \l navigator is \c true and the key was not already consumed by a
    connected gamepad action signal.
*/

/*!
    \qmlattachedsignal KeyNav::postNav()

    Emitted immediately after \c KeyNavigator successfully handles a navigation key press.
*/

/*!
    \qmlattachedsignal KeyNav::primary()

    Emitted when the \c PRIMARY gamepad button key is pressed.
    Connecting to this signal consumes the key event.
*/

/*!
    \qmlattachedsignal KeyNav::secondary()

    Emitted when the \c SECONDARY gamepad button key is pressed.
    Connecting to this signal consumes the key event.
*/

/*!
    \qmlattachedsignal KeyNav::tertiary()

    Emitted when the \c TERTIARY gamepad button key is pressed.
    Connecting to this signal consumes the key event.
*/

/*!
    \qmlattachedsignal KeyNav::back()

    Emitted when the \c BACK gamepad button key is pressed.
    Connecting to this signal consumes the key event.
*/

/*!
    \qmlattachedsignal KeyNav::leftBumper()

    Emitted when the \c LEFT_BUMPER gamepad button key is pressed.
    Connecting to this signal consumes the key event.
*/

/*!
    \qmlattachedsignal KeyNav::rightBumper()

    Emitted when the \c RIGHT_BUMPER gamepad button key is pressed.
    Connecting to this signal consumes the key event.
*/

/*!
    \qmlattachedsignal KeyNav::up()

    Emitted when the \c UP directional key is pressed.
    Connecting to this signal consumes the key event and prevents automatic navigation
    for that press.
*/

/*!
    \qmlattachedsignal KeyNav::down()

    Emitted when the \c DOWN directional key is pressed.
    Connecting to this signal consumes the key event and prevents automatic navigation
    for that press.
*/

/*!
    \qmlattachedsignal KeyNav::left()

    Emitted when the \c LEFT directional key is pressed.
    Connecting to this signal consumes the key event and prevents automatic navigation
    for that press.
*/

/*!
    \qmlattachedsignal KeyNav::right()

    Emitted when the \c RIGHT directional key is pressed.
    Connecting to this signal consumes the key event and prevents automatic navigation
    for that press.
*/

/*!
    \qmlattachedsignal KeyNav::pressed(int button)

    Emitted for every intercepted key press (excluding those with \c Qt.ControlModifier)
    before gamepad action signals or automatic navigation are evaluated.

    \a button is the Qt key code from the underlying \c QKeyEvent. Connecting to this
    signal does not consume the event.
*/

bool KeyNavAttached::eventFilter(QObject *watched, QEvent *event)
{
    Q_UNUSED(watched)

    if (event->type() != QEvent::KeyPress || !m_item || !m_item->window())
        return false;

    auto *keyEvent = static_cast<QKeyEvent *>(event);
    if (keyEvent->modifiers() & Qt::ControlModifier)
        return false;

    const int key = keyEvent->key();

    if (isSignalConnected(QMetaMethod::fromSignal(&KeyNavAttached::pressed)))
        Q_EMIT pressed(key);

    if (handleGamepadKeys(key)) {
        keyEvent->accept();
        return true;
    }

    if (m_navigator && handleNavigation(key)) {
        keyEvent->accept();
        return true;
    }

    return false;
}

bool KeyNavAttached::handleGamepadKeys(int key)
{
    auto tryEmit = [this](auto signal) -> bool {
        if (!isSignalConnected(QMetaMethod::fromSignal(signal)))
            return false;
        Q_EMIT std::invoke(signal, this);

        if (Gamepad::instance()->getState() != Gamepad::State::Controller)
            Gamepad::instance()->setState(Gamepad::State::Keyboard);
        return true;
    };

    using Btn = GAMEPAD_KEYS::BUTTON;

    switch (static_cast<Btn>(key)) {
    case Btn::PRIMARY:
        return tryEmit(&KeyNavAttached::primary);
    case Btn::SECONDARY:
        return tryEmit(&KeyNavAttached::secondary);
    case Btn::TERTIARY:
        return tryEmit(&KeyNavAttached::tertiary);
    case Btn::BACK:
        return tryEmit(&KeyNavAttached::back);
    case Btn::LEFT_BUMPER:
        return tryEmit(&KeyNavAttached::leftBumper);
    case Btn::RIGHT_BUMPER:
        return tryEmit(&KeyNavAttached::rightBumper);
    case Btn::UP:
        return tryEmit(&KeyNavAttached::up);
    case Btn::DOWN:
        return tryEmit(&KeyNavAttached::down);
    case Btn::LEFT:
        return tryEmit(&KeyNavAttached::left);
    case Btn::RIGHT:
        return tryEmit(&KeyNavAttached::right);
    default:
        return false;
    }
}

bool KeyNavAttached::handleNavigation(int key)
{
    QQmlEngine *engine = qmlEngine(m_item);
    if (!engine)
        return false;

    // Handle navigation in QML because it involves items which need private headers for C++, like ListView
    QObject *navEngine = engine->singletonInstance<QObject *>(u"io.github.rfrench3.controllable"_s, u"KeyNavigator"_s);
    if (!navEngine)
        return false;

    QQuickItem *fromItem = m_item->window()->activeFocusItem();
    if (!fromItem)
        fromItem = m_item;

    Q_EMIT preNav();

    bool handled = false;
    QMetaObject::invokeMethod(navEngine, "navigate", qReturnArg(handled), key, fromItem, QVariant::fromValue(m_scope));

    if (handled)
        Q_EMIT postNav();

    return handled;
}
