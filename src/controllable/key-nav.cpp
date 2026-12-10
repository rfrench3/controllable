// SPDX-FileCopyrightText: 2026 Robert French <frenchrobertm@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

#include <QQmlEngine>

#include "controllers.h"
#include "enums.h"
#include "key-nav.h"

using namespace Qt::StringLiterals;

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
