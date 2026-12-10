// SPDX-FileCopyrightText: 2026 Robert French <frenchrobertm@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <QKeyEvent>
#include <QMetaMethod>
#include <QObject>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>

// Allows KeyNav to be used through attached properties/signals
class KeyNavAttached : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool navigator READ navigator WRITE setNavigator NOTIFY navigatorChanged)
    Q_PROPERTY(QQuickItem *scope READ scope WRITE setScope NOTIFY scopeChanged)

public:
    explicit KeyNavAttached(QObject *attachee)
        : QObject(attachee)
        , m_item(qobject_cast<QQuickItem *>(attachee))
        , m_scope(m_item)
    {
        if (m_item)
            m_item->installEventFilter(this);
    }

    bool navigator() const
    {
        return m_navigator;
    }
    void setNavigator(bool enabled)
    {
        if (m_navigator == enabled)
            return;
        m_navigator = enabled;
        Q_EMIT navigatorChanged();
    }

    QQuickItem *scope() const
    {
        return m_scope;
    }
    void setScope(QQuickItem *scope)
    {
        if (m_scope == scope)
            return;
        m_scope = scope;
        Q_EMIT scopeChanged();
    }

Q_SIGNALS:
    void navigatorChanged();
    void scopeChanged();

    void preNav();
    void postNav();

    void primary();
    void secondary();
    void tertiary();
    void back();
    void leftBumper();
    void rightBumper();
    void up();
    void down();
    void left();
    void right();

    void pressed(int button);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    bool handleGamepadKeys(int key);
    bool handleNavigation(int key);

    QQuickItem *m_item = nullptr;
    QQuickItem *m_scope = nullptr;
    bool m_navigator = false;
};

class KeyNav : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("KeyNav is only available via attached properties")
    QML_ATTACHED(KeyNavAttached)

public:
    static KeyNavAttached *qmlAttachedProperties(QObject *object)
    {
        return new KeyNavAttached(object);
    }
};