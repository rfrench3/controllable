// SPDX-License-Identifier: GPL-2.0-or-later
// SPDX-FileCopyrightText: 2026 Robert French <frenchrobertm@outlook.com>

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

import io.github.rfrench3.controllable as GP

ApplicationWindow {
    visible: true

    GP.GamepadSupport {
        fallbackTarget: root
    }

    // If the focus item is ever the root window, make sure it returns to a place the root Keys.onPressed can see it
    onActiveFocusItemChanged: {
        if (!activeFocusItem || activeFocusItem.parent === null) {
            Qt.callLater(root.focusCurrentPage);
        }
    }

    header: TabBar {
        id: bar
        width: parent.width

        GP.KeyNav.onDown: root.focusCurrentPage()

        Repeater {
            model: root.children

            TabButton {
                required property Item modelData
                required property int index
                text: modelData.title ?? "Page %1".arg(index)
            }
        }
    }

    // Set focus: true on the root Item of the application (this cannot be an ApplicationWindow)
    StackLayout {
        id: root
        anchors.fill: parent
        currentIndex: bar.currentIndex

        function focusCurrentPage(): void {
            const currentTab = root.itemAt(root.currentIndex);
            if (!currentTab)
                return;

            const target = currentTab.nextItemInFocusChain(true);
            if (target && GP.QmlUtils.isDescendentOf(target, currentTab)) {
                target.forceActiveFocus(Qt.TabFocusReason);
                GP.KeyNavigator.ensureVisible(target);
            } else {
                currentTab.forceActiveFocus(Qt.TabFocusReason);
            }
        }

        onCurrentIndexChanged: {
            const active = Window.activeFocusItem as Control;
            if (!active || GP.QmlUtils.isDescendentOf(active, bar))
                return;

            const reason = active.focusReason;
            if (reason === Qt.TabFocusReason || reason === Qt.BacktabFocusReason) {
                focusCurrentPage();
            }
        }

        focus: true

        GP.KeyNav.onBack: Qt.exit(0)
        GP.KeyNav.onLeftBumper: {
            bar.decrementCurrentIndex();
            focusCurrentPage();
        }
        GP.KeyNav.onRightBumper: {
            bar.incrementCurrentIndex();
            focusCurrentPage();
        }
        GP.KeyNav.onDown: focusCurrentPage();

        FocusScope {
            id: discoverTab
            readonly property string title: "Flickable"
            GP.ScrollHandler {
                target: flick
                usePercentageBased: true
            }

            Flickable {
                id: flick
                anchors.fill: parent
                contentWidth: rectangle.width
                contentHeight: rectangle.height

                Rectangle {
                    id: rectangle
                    anchors.fill: parent
                    width: 2000
                    height: 20000
                    gradient: Gradient {
                        GradientStop {
                            position: 0.0
                            color: "lightsteelblue"
                        }
                        GradientStop {
                            position: 1.0
                            color: "blue"
                        }
                    }
                }

                Text {
                    anchors.fill: parent
                    text: "Keyboard/Gamepad Controls:\n%1, esc: exit app\n%2, [: move 1 tab left\n%3, ]: move 1 tab right\ndpad, arrow keys: navigate up, down, left, right\n%4, spacebar: activate selected item\n%5, x: secondary action\n%6, c: tertiary action\nRight stick, mouse/trackpad/etc: scroll active area" //
                    .arg(GP.Labels.back).arg("(LB)").arg("(RB)").arg(GP.Labels.primary).arg(GP.Labels.secondary).arg(GP.Labels.tertiary)
                }
            }
        }
        FocusScope {
            id: homeTab
            readonly property string title: "ListView"
            GP.ScrollHandler {
                target: view.ScrollBar.vertical
            }

            GP.KeyNav.navigator: true

            Layout.fillHeight: true

            ScrollView {
                id: view
                anchors.fill: parent
                ListView {
                    model: 20

                    activeFocusOnTab: true

                    

                    spacing: 16

                    delegate: Button {
                        required property int index
                        text: "Item " + index
                        focusPolicy: Qt.NoFocus
                    }
                }
            }
        }
        FocusScope {
            id: tabThree
            readonly property string title: "Vertical page"
            GP.ScrollHandler {
                target: view3.ScrollBar.vertical
            }

            Layout.fillWidth: true
            Layout.fillHeight: true

            ScrollView {
                id: view3
                anchors.fill: parent
                contentWidth: availableWidth

                ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
                ScrollBar.vertical.policy: ScrollBar.AlwaysOn

                ColumnLayout {

                    GP.KeyNav.navigator: true

                    width: view3.availableWidth

                    Button {
                        text: "button1"
                    }
                    Button {
                        text: "button2"
                    }
                    Label {
                        text: ["Controller labels", GP.Labels.south, GP.Labels.east, GP.Labels.west, GP.Labels.north].join(', ')
                    }
                    Repeater {
                        model: 100
                        delegate: Button {
                            required property int index
                            text: `Button ${index + 3}`
                            enabled: index % 5 !== 0
                        }
                    }
                }
            }
        }
        FocusScope {
            id: tabFour
            readonly property string title: "Horizontal page"
            GP.ScrollHandler {
                target: view4.ScrollBar.horizontal
            }

            Layout.fillHeight: true
            Layout.fillWidth: true

            ScrollView {
                id: view4
                anchors.fill: parent
                contentHeight: availableHeight

                ScrollBar.horizontal.policy: ScrollBar.AlwaysOn
                ScrollBar.vertical.policy: ScrollBar.AlwaysOff

                RowLayout {
                    Keys.onPressed: event => GP.KeyNavigator.navigateEvent(event, Window.activeFocusItem, tabFour)

                    height: view4.availableHeight

                    Button {
                        text: "button1"
                    }
                    Button {
                        text: "button2"
                    }
                    Label {
                        text: ["Controller labels", GP.Labels.south, GP.Labels.east, GP.Labels.west, GP.Labels.north].join(', ')
                    }
                    Repeater {
                        model: 100
                        delegate: Button {
                            required property int index
                            text: `Button ${index + 3}`
                            enabled: index % 5 !== 0
                        }
                    }
                }
            }
        }
        FocusScope {
            id: tab5
            readonly property string title: "Advanced page"
            GP.ScrollHandler {
                target: view5.ScrollBar.vertical
            }

            Layout.fillWidth: true
            Layout.fillHeight: true

            ScrollView {
                id: view5
                anchors.fill: parent
                contentWidth: availableWidth

                ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
                ScrollBar.vertical.policy: ScrollBar.AlwaysOn

                ColumnLayout {
                    id: col5

                    Keys.onPressed: event => GP.KeyNavigator.navigateEvent(event, Window.activeFocusItem, col5)

                    Button {
                        text: "button1"
                    }
                    Button {
                        text: "button2"
                    }
                    Label {
                        text: ["Controller labels", GP.Labels.south, GP.Labels.east, GP.Labels.west, GP.Labels.north].join(', ')
                    }
                    ListView {
                        activeFocusOnTab: true
                        keyNavigationEnabled: false
                        reuseItems: true

                        clip: true
                        Layout.fillWidth: true
                        Layout.preferredHeight: 160

                        model: 50
                        spacing: 8

                        delegate: Button {
                            focusPolicy: Qt.NoTabFocus

                            required property int index
                            text: "Item " + index
                        }
                    }
                    Button {
                        text: "button3"
                    }
                    Button {
                        text: "button4"
                    }
                }
            }
        }
        FocusScope {
            id: testTab
            readonly property string title: "Navigation Test"

            Layout.fillWidth: true
            Layout.fillHeight: true

            GP.ScrollHandler {
                target: scrollView.ScrollBar.vertical
            }

            ScrollView {
                id: scrollView
                anchors.fill: parent
                contentWidth: availableWidth

                ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
                ScrollBar.vertical.policy: ScrollBar.AlwaysOn

                ColumnLayout {
                    id: rootColumn
                    width: scrollView.availableWidth
                    spacing: 20

                    GP.KeyNav.navigator: true

                    Label {
                        text: "1. Root ColumnLayout (Up/Down only; Left/Right should no-op)"
                        font.bold: true
                    }
                    Label {
                        id: shortcutLabel
                        text: "Activate with " + GP.Labels.secondary + (toggle ? " (Active)" : " (Inactive)")

                        property bool toggle: false

                        Shortcut {
                            enabled: testTab.StackLayout.isCurrentItem
                            sequences: [GP.GamepadKeys.toString(GP.GamepadKeys.SECONDARY)]
                            onActivated: shortcutLabel.toggle = !shortcutLabel.toggle
                        }
                    }
                    Label {
                        id: shortcutLabel2
                        text: "Activate with " + GP.Labels.tertiary + (toggle ? " (Active)" : " (Inactive)")

                        property bool toggle: false

                        Shortcut {
                            enabled: testTab.StackLayout.isCurrentItem
                            sequences: [GP.GamepadKeys.toString(GP.GamepadKeys.TERTIARY)]
                            onActivated: shortcutLabel2.toggle = !shortcutLabel2.toggle
                        }
                    }
                    Button { text: "Top Standalone 1" }
                    Button { text: "Top Standalone 2 (Disabled)"; enabled: false }
                    Button { text: "Top Standalone 3" }

                    Label {
                        text: "2. RowLayout inside ColumnLayout (Up/Down should skip sibling buttons)"
                        font.bold: true
                    }
                    Frame {
                        Layout.fillWidth: true
                        RowLayout {
                            anchors.fill: parent
                            spacing: 8
                            Button { text: "Row A - 1" }
                            Button { text: "Row A - 2" }
                            Button { text: "Row A - 3 (Disabled)"; enabled: false }
                            Button { text: "Row A - 4" }
                        }
                    }

                    Label {
                        text: "3. Multi-column Panels (ColumnLayouts inside RowLayout)"
                        font.bold: true
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 16

                        Frame {
                            Layout.fillWidth: true
                            ColumnLayout {
                                anchors.fill: parent
                                Label { text: "Panel Left" }
                                Button { text: "L1"; Layout.fillWidth: true }
                                Button { text: "L2"; Layout.fillWidth: true }
                                Button { text: "L3"; Layout.fillWidth: true }
                            }
                        }

                        Frame {
                            Layout.fillWidth: true
                            ColumnLayout {
                                anchors.fill: parent
                                Label { text: "Panel Middle" }
                                Button { text: "M1"; Layout.fillWidth: true }
                                CheckBox { text: "M2 Check" }
                                Button { text: "M3"; Layout.fillWidth: true }
                            }
                        }

                        Frame {
                            Layout.fillWidth: true
                            ColumnLayout {
                                anchors.fill: parent
                                Label { text: "Panel Right" }
                                Button { text: "R1"; Layout.fillWidth: true }
                                Switch { text: "R2 Switch" }
                                Button { text: "R3"; Layout.fillWidth: true }
                            }
                        }
                    }

                    Label {
                        text: "4. GridLayout (4 cols, disabled cells, columnSpan)"
                        font.bold: true
                    }
                    Frame {
                        Layout.fillWidth: true
                        GridLayout {
                            anchors.fill: parent
                            columns: 4
                            rowSpacing: 8
                            columnSpacing: 8

                            Button { text: "G(0,0)"; Layout.fillWidth: true }
                            Button { text: "G(0,1)"; Layout.fillWidth: true }
                            Button { text: "G(0,2) Disabled"; enabled: false; Layout.fillWidth: true }
                            Button { text: "G(0,3)"; Layout.fillWidth: true }

                            Button { text: "G(1,0-1) Span 2"; Layout.columnSpan: 2; Layout.fillWidth: true }
                            Button { text: "G(1,2)"; Layout.fillWidth: true }
                            Button { text: "G(1,3)"; Layout.fillWidth: true }

                            Repeater {
                                model: 8
                                delegate: Button {
                                    required property int index
                                    text: "G-Auto " + index
                                    enabled: index !== 4
                                    Layout.fillWidth: true
                                }
                            }
                        }
                    }

                    Label {
                        text: "5. Flow Layout (variable-width wrapping)"
                        font.bold: true
                    }
                    Frame {
                        Layout.fillWidth: true
                        Flow {
                            width: parent.width
                            spacing: 8

                            Repeater {
                                model: [
                                    "Short", "Medium Tag", "A Much Longer Wrapping Button",
                                    "Tag 4", "Tag 5", "Another Long Item",
                                    "Tiny", "Tag 8", "Tag 9", "Final Tag"
                                ]
                                delegate: Button {
                                    required property string modelData
                                    text: modelData
                                }
                            }
                        }
                    }

                    Label {
                        text: "6. QtQuick Positioners (Row containing Column + Grid)"
                        font.bold: true
                    }
                    Frame {
                        Layout.fillWidth: true
                        Row {
                            spacing: 24

                            Column {
                                spacing: 6
                                Label { text: "Column" }
                                Button { text: "Pos C1" }
                                Button { text: "Pos C2" }
                                Button { text: "Pos C3" }
                            }

                            Grid {
                                columns: 3
                                spacing: 6
                                Repeater {
                                    model: 9
                                    delegate: Button {
                                        required property int index
                                        text: "Pos G" + index
                                    }
                                }
                            }
                        }
                    }

                    Label {
                        text: "7. Horizontal ListView inside ColumnLayout"
                        font.bold: true
                    }
                    ListView {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 48
                        orientation: ListView.Horizontal
                        spacing: 8
                        clip: true
                        keyNavigationEnabled: false

                        model: 12
                        delegate: Button {
                            required property int index
                            text: "H-Item " + index
                        }
                    }

                    Label {
                        text: "8. Bottom Controls"
                        font.bold: true
                    }
                    Button { text: "Bottom Standalone 1" }
                    Button { text: "Bottom Standalone 2" }
                }
            }
        }
    }
}
