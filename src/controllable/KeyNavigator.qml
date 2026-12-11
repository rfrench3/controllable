// SPDX-FileCopyrightText: 2026 Robert French <frenchrobertm@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

pragma Singleton
pragma ComponentBehavior: Bound

import QtQuick
import io.github.rfrench3.controllable

// Handles moving between elements within a given parent item using only the arrow keys. Prefer the attachable KeyNav type.
Item {
    id: root

    property int scrollMargin: 18
    property int scrollDuration: 200

    ParallelAnimation {
        id: scrollAnim
        property Flickable targetFlickable
        property real targetX
        property real targetY

        NumberAnimation {
            target: scrollAnim.targetFlickable
            property: "contentX"
            to: scrollAnim.targetX
            duration: root.scrollDuration
            easing.type: Easing.OutCubic
        }

        NumberAnimation {
            target: scrollAnim.targetFlickable
            property: "contentY"
            to: scrollAnim.targetY
            duration: root.scrollDuration
            easing.type: Easing.OutCubic
        }
    }

    // If KeyNavigator is activated and it isn't caused by a controller, enter Keyboard mode
    function __setState(): void {
        if (Gamepad.state === Gamepad.State.Controller)
            return;
        Gamepad.state = Gamepad.State.Keyboard
    }

    function navigateEvent(event: KeyEvent, fromItem: Item, maxParent = null): bool {
        if (fromItem === null || event === null)
            return false;

        if (event.modifiers & Qt.ControlModifier)
            return false;

        const res = navigate(event.key, fromItem, maxParent);
        event.accepted = res;
        return res;
    }

    function navigate(direction: int, fromItem: Item, maxParent = null): bool {
        __setState();
        if (fromItem === null)
            return false;

        if (navigateListView(direction, fromItem))
            return true;

        const isHorizontal = direction === GamepadKeys.LEFT || direction === GamepadKeys.RIGHT;
        const isVertical = direction === GamepadKeys.UP || direction === GamepadKeys.DOWN;
        if (!isHorizontal && !isVertical)
            return false;

        const targetItem = __findSpatialTarget(fromItem, direction, maxParent);
        if (!targetItem)
            return false;

        const forward = direction === GamepadKeys.DOWN || direction === GamepadKeys.RIGHT;
        targetItem.forceActiveFocus(forward ? Qt.TabFocusReason : Qt.BacktabFocusReason);
        ensureVisible(targetItem);
        return true;
    }
    
    function __isClippedByListView(item: Item, stopAt: Item): bool {
        let p = item.parent;
        while (p && p !== stopAt) {
            if (p instanceof ListView && p.clip) {
                const tl = item.mapToItem(p, 0, 0);
                const br = item.mapToItem(p, item.width, item.height);
                if (br.x <= 0 || tl.x >= p.width || br.y <= 0 || tl.y >= p.height)
                    return true;
            }
            p = p.parent;
        }
        return false;
    }

    function __findSpatialTarget(fromItem: Item, direction: int, maxParent: Item): Item {
        let coordSpace = maxParent;
        if (!coordSpace) {
            coordSpace = fromItem;
            while (coordSpace.parent)
                coordSpace = coordSpace.parent;
        }

        const fromTL = fromItem.mapToItem(coordSpace, 0, 0);
        const fromBR = fromItem.mapToItem(coordSpace, fromItem.width, fromItem.height);
        const aLeft = fromTL.x, aRight = fromBR.x;
        const aTop = fromTL.y, aBottom = fromBR.y;
        const aCenterX = (aLeft + aRight) / 2;
        const aCenterY = (aTop + aBottom) / 2;

        const eps = 1;
        const isHorizontal = direction === GamepadKeys.LEFT || direction === GamepadKeys.RIGHT;

        let best = null;
        let bestScore = Infinity;

        let next = fromItem.nextItemInFocusChain(true);
        for (let i = 0; i < 2048 && next && next !== fromItem; i++) {
            if (next.visible && next.enabled && next.width > 0 && next.height > 0
                    && (maxParent === null || QmlUtils.isDescendentOf(next, maxParent))
                    && !__isClippedByListView(next, coordSpace)) {

                const tl = next.mapToItem(coordSpace, 0, 0);
                const br = next.mapToItem(coordSpace, next.width, next.height);
                const bLeft = tl.x, bRight = br.x;
                const bTop = tl.y, bBottom = br.y;

                let score = Infinity;

                if (isHorizontal) {
                    const overlapsY = bBottom > aTop + eps && bTop < aBottom - eps;
                    const inDir = direction === GamepadKeys.RIGHT
                        ? (bLeft >= aRight - eps)
                        : (bRight <= aLeft + eps);

                    if (overlapsY && inDir) {
                        const primaryGap = Math.max(0, direction === GamepadKeys.RIGHT ? bLeft - aRight : aLeft - bRight);
                        const centerDiffY = Math.abs((bTop + bBottom) / 2 - aCenterY);
                        score = primaryGap + centerDiffY * 0.5;
                    }
                } else {
                    const inDir = direction === GamepadKeys.DOWN
                        ? (bTop >= aBottom - eps)
                        : (bBottom <= aTop + eps);

                    if (inDir) {
                        const primaryGap = Math.max(0, direction === GamepadKeys.DOWN ? bTop - aBottom : aTop - bBottom);
                        const perpGap = Math.max(0, Math.max(aLeft - bRight, bLeft - aRight));
                        const centerDiffX = Math.abs((bLeft + bRight) / 2 - aCenterX);
                        score = primaryGap + perpGap * 2 + centerDiffX * 0.01;
                    }
                }

                if (score < bestScore) {
                    bestScore = score;
                    best = next;
                }
            }
            next = next.nextItemInFocusChain(true);
        }

        return best;
    }

    // FIXME: make sure list view delegate is properly highlighted
    function navigateListView(direction: int, fromItem: Item): bool {
        // Walk up to find an enclosing ListView and its direct delegate child
        let delegateItem = fromItem as Item;
        let listView = null as ListView;

        while (delegateItem !== null && delegateItem.parent !== null) {
            if (delegateItem.parent.parent instanceof ListView) {
                const candidate = delegateItem.parent.parent as ListView;
                if (delegateItem.parent === candidate.contentItem) {
                    listView = candidate;
                    break;
                }
            }
            delegateItem = delegateItem.parent;
        }

        if (listView === null)
            return false;

        const isVertical = listView.orientation === ListView.Vertical;
        let delta = 0;
        let reason = Qt.TabFocusReason;

        if (isVertical && direction === GamepadKeys.UP) {
            delta = -1;
            reason = Qt.BacktabFocusReason;
        } else if (isVertical && direction === GamepadKeys.DOWN) {
            delta = 1;
        } else if (!isVertical && direction === GamepadKeys.LEFT) {
            delta = -1;
            reason = Qt.BacktabFocusReason;
        } else if (!isVertical && direction === GamepadKeys.RIGHT) {
            delta = 1;
        } else {
            return false;
        }

        // Resolve the delegate's model index from its position inside contentItem
        const currentIdx = listView.indexAt(delegateItem.x + delegateItem.width / 2, delegateItem.y + delegateItem.height / 2);
        const nextIdx = currentIdx + delta;

        if (currentIdx < 0 || nextIdx < 0 || nextIdx >= listView.count)
            return false; // At list boundary: let caller fall back or exit the ListView

        // Grab the next delegate, forcing instantiation if it was culled
        let targetItem = listView.itemAtIndex(nextIdx);
        if (targetItem === null) {
            listView.positionViewAtIndex(nextIdx, ListView.Contain);
            targetItem = listView.itemAtIndex(nextIdx);
        }

        if (targetItem === null)
            return false;

        targetItem.forceActiveFocus(reason);
        ensureVisible(targetItem);
        return true;
    }

    function ensureVisible(item: Item): void {
        if (item === null)
            return;

        const margin = root.scrollMargin;
        let parent = item.parent;

        while (parent !== null) {
            if (parent instanceof Flickable) {
                const flickable = parent as Flickable;
                const pos = item.mapToItem(flickable.contentItem, 0, 0);

                let targetX = flickable.contentX;
                let targetY = flickable.contentY;

                // Vertical scrolling
                if (flickable.contentHeight > flickable.height) {
                    const maxY = flickable.originY + flickable.contentHeight - flickable.height;

                    if (pos.y - margin < targetY) {
                        targetY = pos.y - margin;
                    } else if (pos.y + item.height + margin > targetY + flickable.height) {
                        targetY = pos.y + item.height + margin - flickable.height;
                    }

                    targetY = Math.max(flickable.originY, Math.min(targetY, maxY));
                }

                // Horizontal scrolling
                if (flickable.contentWidth > flickable.width) {
                    const maxX = flickable.originX + flickable.contentWidth - flickable.width;

                    if (pos.x - margin < targetX) {
                        targetX = pos.x - margin;
                    } else if (pos.x + item.width + margin > targetX + flickable.width) {
                        targetX = pos.x + item.width + margin - flickable.width;
                    }

                    targetX = Math.max(flickable.originX, Math.min(targetX, maxX));
                }

                if (targetX !== flickable.contentX || targetY !== flickable.contentY) {
                    scrollAnim.stop();
                    scrollAnim.targetFlickable = flickable;
                    scrollAnim.targetX = targetX;
                    scrollAnim.targetY = targetY;
                    scrollAnim.start();
                    break;
                }
            }

            parent = parent.parent;
        }
    }
}
