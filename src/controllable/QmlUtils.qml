// SPDX-FileCopyrightText: 2026 Robert French <frenchrobertm@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

pragma Singleton
import QtQuick

/*!
\qmlsingletontype QmlUtils
\inqmlmodule io.github.rfrench3.controllable
\brief Utility functions for traversing and inspecting QML item trees.
*/
QtObject {
    id: root

    /*!
        \qmlmethod Item QmlUtils::getParentOfType(Item item, var type, bool includeCurrent = false)

        Returns the first ancestor of \a item that is an instance of \a type,
        or \c null if no matching ancestor is found.

        The search starts at \a item's parent, so \a item itself is not
        returned even if it is an instance of \a type. Set \a includeCurrent 
        to \c true to start at \a item itself.
    */
    function getParentOfType(item: Item, type: var, includeCurrent = false): Item {
        if (includeCurrent && item instanceof type)
            return item;
        if (item.parent)
            return getParentOfType(item.parent, type, true);
        return null;
    }

    /*!
        \qmlmethod bool QmlUtils::isDescendentOf(Item item, Item possible_parent)

        Returns \c true if \a item is a descendant of \a possible_parent in the
        visual item hierarchy; otherwise returns \c false.

        Returns \c false if \a item is \c null.
    */
    function isDescendentOf(item: Item, possible_parent: Item): bool {
        if (item === null)
            return false;
        if (item.parent === possible_parent)
            return true;
        return isDescendentOf(item.parent, possible_parent);
    }
}
