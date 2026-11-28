import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Dialogs
import QtQuick.Layouts
import VisualInspector

ApplicationWindow {
    id: root
    property alias document: doc
    property url initialFile
    property string hoverText

    width: 1000
    height: 700
    minimumWidth: 480
    minimumHeight: 320
    visible: true
    title: doc.fileName ? doc.fileName + " - Visual Inspector" : "Visual Inspector"
    color: "#15191e"

    Component.onCompleted: if (initialFile.toString() !== "") doc.open(initialFile)

    ImageDocument { id: doc }

    FileDialog {
        id: fileDialog
        title: "Open image"
        nameFilters: ["Images (*.png *.jpg *.jpeg *.bmp *.pgm *.ppm)", "All files (*)"]
        onAccepted: doc.open(selectedFile)
    }

    Shortcut { sequences: [StandardKey.Open]; onActivated: fileDialog.open() }
    Shortcut { sequence: "F"; onActivated: canvas.fit() }

    component BarButton: Button {
        id: control
        padding: 8
        leftPadding: 14
        rightPadding: 14
        contentItem: Text {
            text: control.text
            color: control.enabled ? "#e8edf2" : "#66717d"
            font.pixelSize: 13
        }
        background: Rectangle {
            radius: 5
            color: control.down ? "#3a4653" : control.hovered ? "#323c47" : "#29323b"
            border.color: control.visualFocus ? "#4da3ff" : "transparent"
        }
    }

    header: Rectangle {
        implicitHeight: 48
        color: "#1d2329"
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 12
            anchors.rightMargin: 12
            spacing: 8
            BarButton { text: "Open…"; onClicked: fileDialog.open() }
            BarButton { text: "Fit"; enabled: doc.status === ImageDocument.Ready; onClicked: canvas.fit() }
            Text {
                Layout.fillWidth: true
                Layout.leftMargin: 8
                text: doc.fileName
                color: "#e8edf2"
                elide: Text.ElideMiddle
                font.pixelSize: 14
            }
            Text {
                visible: doc.status === ImageDocument.Ready
                text: Math.round(canvas.zoom * 100) + "%"
                color: "#9aa7b4"
                font.pixelSize: 13
            }
        }
    }

    ImageCanvas {
        id: canvas
        anchors.fill: parent
        document: doc

        MouseArea {
            property point last
            anchors.fill: parent
            hoverEnabled: true
            cursorShape: pressed ? Qt.ClosedHandCursor : Qt.ArrowCursor
            onPressed: mouse => last = Qt.point(mouse.x, mouse.y)
            onPositionChanged: mouse => {
                if (pressed) {
                    canvas.panBy(Qt.point(mouse.x - last.x, mouse.y - last.y))
                    last = Qt.point(mouse.x, mouse.y)
                }
                const p = canvas.imagePoint(Qt.point(mouse.x, mouse.y))
                root.hoverText = doc.pixelText(p.x, p.y)
            }
            onExited: root.hoverText = ""
            onDoubleClicked: canvas.fit()
            onWheel: wheel => canvas.zoomAt(Qt.point(wheel.x, wheel.y), Math.pow(1.0015, wheel.angleDelta.y))
        }
    }

    Text {
        anchors.centerIn: parent
        width: parent.width - 48
        horizontalAlignment: Text.AlignHCenter
        wrapMode: Text.Wrap
        visible: doc.status !== ImageDocument.Ready
        color: doc.status === ImageDocument.Error ? "#ff8a80" : "#9aa7b4"
        font.pixelSize: 16
        text: doc.status === ImageDocument.Error ? doc.errorString
            : doc.status === ImageDocument.Loading ? "Loading…"
            : "Open an image or drop one here"
    }

    DropArea {
        anchors.fill: parent
        onDropped: drop => { if (drop.hasUrls) doc.open(drop.urls[0]) }
    }

    footer: Rectangle {
        implicitHeight: 30
        color: "#1d2329"
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 12
            anchors.rightMargin: 12
            Text {
                Layout.fillWidth: true
                visible: doc.status === ImageDocument.Ready
                text: doc.formatName + "   " + doc.imageSize.width + " × " + doc.imageSize.height
                    + "   loaded in " + doc.loadMilliseconds.toFixed(1) + " ms"
                color: "#9aa7b4"
                font.pixelSize: 12
                elide: Text.ElideRight
            }
            Text { text: root.hoverText; color: "#e8edf2"; font.pixelSize: 12 }
        }
    }
}
