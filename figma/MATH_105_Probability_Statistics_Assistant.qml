import QtQuick
import QtQuick.Shapes

Rectangle {
    id: mATH_105_Probability_Statistics_Assistant

    height: 800
    width: 1280

    clip: true
    color: "#282828"

    Image {
        id: window_title_bar

        anchors.left: parent.left
        anchors.top: parent.top

        clip: true
        source: Qt.resolvedUrl("assets/window_title_bar.svg")

        Rectangle {
            id: window_identity

            height: 21
            width: 346

            anchors.left: parent.left
            anchors.leftMargin: 12
            anchors.top: parent.top
            anchors.topMargin: 6.50

            clip: true
            color: "transparent"

            Text {
                id: application_symbol

                height: 21
                width: 11

                anchors.left: parent.left
                anchors.top: parent.top

                color: "#83a598"
                font.family: "JetBrains Mono"
                font.pixelSize: 16
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                text: qsTr("Σ")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
            }
            Text {
                id: window_title

                height: 13
                width: 225

                anchors.left: parent.left
                anchors.leftMargin: 18
                anchors.top: parent.top
                anchors.topMargin: 4

                color: "#bdae93"
                font.family: "Inter"
                font.pixelSize: 11
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                text: qsTr("MATH 105 Probability & Statistics Assistant")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
            }
            Text {
                id: document

                height: 13
                width: 97

                anchors.left: parent.left
                anchors.leftMargin: 250
                anchors.top: parent.top
                anchors.topMargin: 4

                color: "#928374"
                font.family: "Inter"
                font.pixelSize: 11
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                text: qsTr("— lab_04.math105")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
            }
        }
        Rectangle {
            id: window_controls

            height: 12
            width: 82

            anchors.left: parent.left
            anchors.leftMargin: 1186
            anchors.top: parent.top
            anchors.topMargin: 11

            clip: true
            color: "transparent"

            Rectangle {
                id: minus

                height: 12
                width: 12

                anchors.left: parent.left
                anchors.top: parent.top

                clip: true
                color: "transparent"

                Shape {
                    id: _vector

                    height: 0
                    width: 7

                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: parent.height * 0.5
                    anchors.left: parent.left
                    anchors.leftMargin: parent.width * 0.208333
                    anchors.right: parent.right
                    anchors.rightMargin: parent.width * 0.208267
                    anchors.top: parent.top
                    anchors.topMargin: parent.height * 0.5

                    ShapePath {
                        id: _vector_ShapePath0

                        fillColor: "#00000000"
                        strokeColor: "#bdae93"
                        strokeWidth: 1

                        PathSvg {
                            id: _vector_ShapePath0_PathSvg0

                            path: "M 0 0 L 7.000800132751464 0"
                        }
                    }
                }
            }
            Rectangle {
                id: square

                height: 10
                width: 10

                anchors.left: parent.left
                anchors.leftMargin: 36
                anchors.top: parent.top
                anchors.topMargin: 1

                clip: true
                color: "transparent"

                Shape {
                    id: _vector_1

                    height: 7.50
                    width: 7.50

                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: parent.height * 0.125
                    anchors.left: parent.left
                    anchors.leftMargin: parent.width * 0.125
                    anchors.right: parent.right
                    anchors.rightMargin: parent.width * 0.125
                    anchors.top: parent.top
                    anchors.topMargin: parent.height * 0.125

                    ShapePath {
                        id: _vector_1_ShapePath0

                        fillColor: "#00000000"
                        strokeColor: "#bdae93"
                        strokeWidth: 1

                        PathSvg {
                            id: _vector_1_ShapePath0_PathSvg0

                            path: "M 0.8333333333333334 0 L 6.666666666666667 0 C 7.126903980970383 0 7.5 0.3730960190296173 7.5 0.8333333333333334 L 7.5 6.666666666666667 C 7.5 7.126903980970383 7.126903980970383 7.5 6.666666666666667 7.5 L 0.8333333333333334 7.5 C 0.3730960190296173 7.5 0 7.126903980970383 0 6.666666666666667 L 0 0.8333333333333334 C 0 0.3730960190296173 0.3730960190296173 0 0.8333333333333334 0 Z"
                        }
                    }
                }
            }
            Rectangle {
                id: _x

                height: 12
                width: 12

                anchors.left: parent.left
                anchors.leftMargin: 70
                anchors.top: parent.top

                clip: true
                color: "transparent"

                Shape {
                    id: _vector_2

                    height: 6
                    width: 6

                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: parent.height * 0.25
                    anchors.left: parent.left
                    anchors.leftMargin: parent.width * 0.25
                    anchors.right: parent.right
                    anchors.rightMargin: parent.width * 0.25
                    anchors.top: parent.top
                    anchors.topMargin: parent.height * 0.25

                    ShapePath {
                        id: _vector_2_ShapePath0

                        fillColor: "#00000000"
                        strokeColor: "#bdae93"
                        strokeWidth: 1

                        PathSvg {
                            id: _vector_2_ShapePath0_PathSvg0

                            path: "M 6 0 L 0 6 M 0 0 L 6 6"
                        }
                    }
                }
            }
        }
    }
    Image {
        id: menu_bar

        anchors.left: parent.left
        anchors.top: parent.top
        anchors.topMargin: 34

        clip: true
        source: Qt.resolvedUrl("assets/menu_bar.svg")

        Text {
            id: menu

            height: 13
            width: 20

            anchors.left: parent.left
            anchors.leftMargin: 12
            anchors.top: parent.top
            anchors.topMargin: 6.50

            color: "#bdae93"
            font.family: "Inter"
            font.pixelSize: 11
            font.weight: Font.Normal
            horizontalAlignment: Text.AlignLeft
            text: qsTr("File")
            textFormat: Text.PlainText
            verticalAlignment: Text.AlignTop
        }
        Text {
            id: menu_1

            height: 13
            width: 22

            anchors.left: parent.left
            anchors.leftMargin: 53
            anchors.top: parent.top
            anchors.topMargin: 6.50

            color: "#bdae93"
            font.family: "Inter"
            font.pixelSize: 11
            font.weight: Font.Normal
            horizontalAlignment: Text.AlignLeft
            text: qsTr("Edit")
            textFormat: Text.PlainText
            verticalAlignment: Text.AlignTop
        }
        Text {
            id: menu_2

            height: 13
            width: 26

            anchors.left: parent.left
            anchors.leftMargin: 96
            anchors.top: parent.top
            anchors.topMargin: 6.50

            color: "#bdae93"
            font.family: "Inter"
            font.pixelSize: 11
            font.weight: Font.Normal
            horizontalAlignment: Text.AlignLeft
            text: qsTr("Data")
            textFormat: Text.PlainText
            verticalAlignment: Text.AlignTop
        }
        Text {
            id: menu_3

            height: 13
            width: 44

            anchors.left: parent.left
            anchors.leftMargin: 143
            anchors.top: parent.top
            anchors.topMargin: 6.50

            color: "#bdae93"
            font.family: "Inter"
            font.pixelSize: 11
            font.weight: Font.Normal
            horizontalAlignment: Text.AlignLeft
            text: qsTr("Analysis")
            textFormat: Text.PlainText
            verticalAlignment: Text.AlignTop
        }
        Text {
            id: menu_4

            height: 13
            width: 27

            anchors.left: parent.left
            anchors.leftMargin: 208
            anchors.top: parent.top
            anchors.topMargin: 6.50

            color: "#bdae93"
            font.family: "Inter"
            font.pixelSize: 11
            font.weight: Font.Normal
            horizontalAlignment: Text.AlignLeft
            text: qsTr("View")
            textFormat: Text.PlainText
            verticalAlignment: Text.AlignTop
        }
        Text {
            id: menu_5

            height: 13
            width: 25

            anchors.left: parent.left
            anchors.leftMargin: 256
            anchors.top: parent.top
            anchors.topMargin: 6.50

            color: "#bdae93"
            font.family: "Inter"
            font.pixelSize: 11
            font.weight: Font.Normal
            horizontalAlignment: Text.AlignLeft
            text: qsTr("Help")
            textFormat: Text.PlainText
            verticalAlignment: Text.AlignTop
        }
    }
    Rectangle {
        id: application_workspace

        height: 714
        width: 1280

        anchors.left: parent.left
        anchors.top: parent.top
        anchors.topMargin: 60

        clip: true
        color: "transparent"

        Image {
            id: navigation_sidebar

            anchors.left: parent.left
            anchors.top: parent.top

            clip: true
            source: Qt.resolvedUrl("assets/navigation_sidebar.svg")

            Rectangle {
                id: application_identity

                height: 50
                width: 194

                anchors.left: parent.left
                anchors.leftMargin: 12
                anchors.top: parent.top
                anchors.topMargin: 12

                clip: true
                color: "transparent"

                Rectangle {
                    id: app_mark

                    height: 32
                    width: 28

                    anchors.left: parent.left
                    anchors.leftMargin: 4
                    anchors.top: parent.top
                    anchors.topMargin: 9

                    border.color: "#458588"
                    border.width: 1
                    clip: true
                    color: "#20333b"
                    radius: 4

                    Text {
                        id: sigma

                        height: 26
                        width: 13

                        anchors.left: parent.left
                        anchors.leftMargin: 8
                        anchors.top: parent.top
                        anchors.topMargin: 3

                        color: "#83a598"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 20
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Σ")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: brand

                    height: 34
                    width: 117

                    anchors.left: parent.left
                    anchors.leftMargin: 41
                    anchors.top: parent.top
                    anchors.topMargin: 8

                    clip: true
                    color: "transparent"

                    Text {
                        id: app_title

                        height: 18
                        width: 118

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#ebdbb2"
                        font.family: "Inter"
                        font.pixelSize: 15
                        font.weight: Font.DemiBold
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("MATH 105 Stats")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: edition

                        height: 12
                        width: 94

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 22

                        color: "#928374"
                        font.family: "JetBrains Mono"
                        font.letterSpacing: 0.09
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("DESKTOP ASSISTANT")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
            }
            Rectangle {
                id: modules

                height: 344
                width: 194

                anchors.left: parent.left
                anchors.leftMargin: 12
                anchors.top: parent.top
                anchors.topMargin: 82

                clip: true
                color: "transparent"

                Text {
                    id: section_label

                    height: 12
                    width: 196

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#928374"
                    font.family: "JetBrains Mono"
                    font.letterSpacing: 0.09
                    font.pixelSize: 9
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("WORKSPACE")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                    wrapMode: Text.Wrap
                }
                Rectangle {
                    id: navigation_item

                    height: 40
                    width: 194

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 16

                    border.color: "#00000000"
                    clip: true
                    color: "#00000000"
                    radius: 4

                    Rectangle {
                        id: layout_dashboard

                        height: 16
                        width: 16

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 12

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_3

                            height: 12
                            width: 12

                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: parent.height * 0.125
                            anchors.left: parent.left
                            anchors.leftMargin: parent.width * 0.125
                            anchors.right: parent.right
                            anchors.rightMargin: parent.width * 0.125
                            anchors.top: parent.top
                            anchors.topMargin: parent.height * 0.125

                            ShapePath {
                                id: _vector_3_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#928374"
                                strokeWidth: 1.50

                                PathSvg {
                                    id: _vector_3_ShapePath0_PathSvg0

                                    path: "M 0.6666666666666666 0 L 4 0 C 4.368189811706543 0 4.666666666666666 0.29847681522369385 4.666666666666666 0.6666666666666666 L 4.666666666666666 5.333333333333333 C 4.666666666666666 5.7015234629313145 4.368189811706543 6 4 6 L 0.6666666666666666 6 C 0.29847681522369385 6 0 5.7015234629313145 0 5.333333333333333 L 0 0.6666666666666666 C 0 0.29847681522369385 0.29847681522369385 0 0.6666666666666666 0 Z M 8 0 L 11.333333333333332 0 C 11.701523145039875 0 12 0.29847681522369385 12 0.6666666666666666 L 12 2.6666666666666665 C 12 3.0348564783732095 11.701523145039875 3.333333333333333 11.333333333333332 3.333333333333333 L 8 3.333333333333333 C 7.631810148557027 3.333333333333333 7.333333333333333 3.0348564783732095 7.333333333333333 2.6666666666666665 L 7.333333333333333 0.6666666666666666 C 7.333333333333333 0.29847681522369385 7.631810148557027 0 8 0 Z M 8 6 L 11.333333333333332 6 C 11.701523145039875 6 12 6.298476815223693 12 6.666666666666666 L 12 11.333333333333332 C 12 11.701523462931315 11.701523145039875 12 11.333333333333332 12 L 8 12 C 7.631810148557027 12 7.333333333333333 11.701523462931315 7.333333333333333 11.333333333333332 L 7.333333333333333 6.666666666666666 C 7.333333333333333 6.298476815223693 7.631810148557027 6 8 6 Z M 0.6666666666666666 8.666666666666666 L 4 8.666666666666666 C 4.368189811706543 8.666666666666666 4.666666666666666 8.96514348189036 4.666666666666666 9.333333333333332 L 4.666666666666666 11.333333333333332 C 4.666666666666666 11.701523145039875 4.368189811706543 12 4 12 L 0.6666666666666666 12 C 0.29847681522369385 12 0 11.701523145039875 0 11.333333333333332 L 0 9.333333333333332 C 0 8.96514348189036 0.29847681522369385 8.666666666666666 0.6666666666666666 8.666666666666666 Z"
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: module_label

                        height: 13
                        width: 151

                        anchors.left: parent.left
                        anchors.leftMargin: 34
                        anchors.top: parent.top
                        anchors.topMargin: 13.50

                        clip: true
                        color: "transparent"

                        Text {
                            id: name

                            height: 13
                            width: 152

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Dashboard & Recent Runs")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                    }
                }
                Rectangle {
                    id: navigation_item_1

                    height: 40
                    width: 194

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 60

                    border.color: "#00000000"
                    clip: true
                    color: "#00000000"
                    radius: 4

                    Rectangle {
                        id: chart_no_axes_column

                        height: 16
                        width: 16

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 12

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_4

                            height: 12
                            width: 9.33

                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: parent.height * 0.125
                            anchors.left: parent.left
                            anchors.leftMargin: parent.width * 0.208125
                            anchors.right: parent.right
                            anchors.rightMargin: parent.width * 0.208475
                            anchors.top: parent.top
                            anchors.topMargin: parent.height * 0.125

                            ShapePath {
                                id: _vector_4_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#928374"
                                strokeWidth: 1.50

                                PathSvg {
                                    id: _vector_4_ShapePath0_PathSvg0

                                    path: "M 0 12 L 0 8 M 4.667200088500977 12 L 4.667200088500977 0 M 9.334400177001953 12 L 9.334400177001953 4"
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: module_label_1

                        height: 13
                        width: 151

                        anchors.left: parent.left
                        anchors.leftMargin: 34
                        anchors.top: parent.top
                        anchors.topMargin: 13.50

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_1

                            height: 13
                            width: 152

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Descriptive Statistics")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                    }
                }
                Rectangle {
                    id: navigation_item_2

                    height: 48
                    width: 194

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 104

                    border.color: "#458588"
                    border.width: 1
                    clip: true
                    color: "#344547"
                    radius: 4

                    Rectangle {
                        id: activity

                        height: 16
                        width: 16

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 16

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_5

                            height: 13.33
                            width: 13.33

                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: parent.height * 0.083475
                            anchors.left: parent.left
                            anchors.leftMargin: parent.width * 0.083125
                            anchors.right: parent.right
                            anchors.rightMargin: parent.width * 0.083475
                            anchors.top: parent.top
                            anchors.topMargin: parent.height * 0.083125

                            ShapePath {
                                id: _vector_5_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#83a598"
                                strokeWidth: 1.50

                                PathSvg {
                                    id: _vector_5_ShapePath0_PathSvg0

                                    path: "M 13.334400177001953 6.667200088500977 L 11.68093486025391 6.667200088500977 C 11.389557249450638 6.666576819764782 11.105994969299394 6.761411197515787 10.873616749561915 6.937199895704361 C 10.641238529824436 7.112988593892935 10.472836510992261 7.36005455335499 10.394165039706422 7.640611326855469 L 8.827372764575193 13.214390371942136 C 8.817274680239635 13.249012376442787 8.79621953122063 13.279425931482143 8.767367862045285 13.301064685226446 C 8.73851619286994 13.32270343897075 8.703424702141383 13.334400177001953 8.667360115051268 13.334400177001953 C 8.631295527961154 13.334400177001953 8.5962040372326 13.32270343897075 8.567352368057254 13.301064685226446 C 8.538500698881908 13.279425931482143 8.517445549862904 13.249012376442787 8.507347465527346 13.214390371942136 L 4.827052711474607 0.12000964610137999 C 4.81695462713905 0.08538764160072887 4.795899478120045 0.05497472239512149 4.767047808944699 0.03333596865081745 C 4.738196139769352 0.01169721490651341 4.703104649040799 1.480415809607333e-16 4.667040061950684 0 C 4.630975474860569 1.480415809607333e-16 4.595883984132015 0.01169721490651341 4.567032314956668 0.03333596865081745 C 4.538180645781321 0.05497472239512149 4.517125496762317 0.08538764160072887 4.507027412426759 0.12000964610137999 L 2.940235137295531 5.6937888501464835 C 2.861872154661725 5.973247518893197 2.6944694975891252 6.219508274391774 2.463439622925125 6.395187231649288 C 2.2324097482611247 6.570866188906803 1.9503691374892866 6.666369582048843 1.6601326694366434 6.667200088500977 L 0 6.667200088500977"
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: module_label_2

                        height: 28
                        width: 151

                        anchors.left: parent.left
                        anchors.leftMargin: 34
                        anchors.top: parent.top
                        anchors.topMargin: 10

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_2

                            height: 13
                            width: 152

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Probability Distributions")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                        Text {
                            id: description

                            height: 11
                            width: 152

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 17

                            color: "#83a598"
                            font.family: "Inter"
                            font.pixelSize: 9
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Normal · Binomial · Poisson")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                    }
                }
                Rectangle {
                    id: navigation_item_3

                    height: 48
                    width: 194

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 156

                    border.color: "#00000000"
                    clip: true
                    color: "#00000000"
                    radius: 4

                    Rectangle {
                        id: git_compare_arrows

                        height: 16
                        width: 16

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 16

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_6

                            height: 12
                            width: 13.33

                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: parent.height * 0.125
                            anchors.left: parent.left
                            anchors.leftMargin: parent.width * 0.083125
                            anchors.right: parent.right
                            anchors.rightMargin: parent.width * 0.083475
                            anchors.top: parent.top
                            anchors.topMargin: parent.height * 0.125

                            ShapePath {
                                id: _vector_6_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#928374"
                                strokeWidth: 1.50

                                PathSvg {
                                    id: _vector_6_ShapePath0_PathSvg0

                                    path: "M 2.000160026550293 4 C 3.1048178418880523 4 4.000320053100586 3.104569435119629 4.000320053100586 2 C 4.000320053100586 0.8954304854075115 3.1048178418880523 0 2.000160026550293 0 C 0.8955021317333147 0 0 0.8954304854075115 0 2 C 0 3.104569435119629 0.8955021317333147 4 2.000160026550293 4 Z M 2.000160026550293 4 L 2.000160026550293 8.666666666666666 C 2.0001600265502932 9.020288666089375 2.1406469965748043 9.359426955382029 2.390715502086732 9.60947545369466 C 2.6407840075986595 9.859523952007292 2.9799497503734416 10 3.3336000442504883 10 L 6.667200088500977 10 M 6.667200088500977 10 L 4.667040061950684 8 M 6.667200088500977 10 L 4.667040061950684 12 M 6.667200088500977 2 L 10.000800132751465 2 C 10.354450426628512 2.0000000000000004 10.693615851486419 2.1404757301012673 10.943684356998347 2.3905242284138994 C 11.193752862510275 2.6405727267265315 11.33424015045166 2.979711333910624 11.33424015045166 3.333333333333333 L 11.33424015045166 8 M 6.667200088500977 2 L 8.667360115051268 4 M 6.667200088500977 2 L 8.667360115051268 0 M 11.33424015045166 8 C 10.229582255634682 8 9.334080123901368 8.89543048540751 9.334080123901368 10 C 9.334080123901368 11.104569435119629 10.229582255634682 12 11.33424015045166 12 C 12.438897965789419 12 13.334400177001953 11.104569435119629 13.334400177001953 10 C 13.334400177001953 8.89543048540751 12.438897965789419 8 11.33424015045166 8 Z"
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: module_label_3

                        height: 28
                        width: 151

                        anchors.left: parent.left
                        anchors.leftMargin: 34
                        anchors.top: parent.top
                        anchors.topMargin: 10

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_3

                            height: 13
                            width: 152

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Hypothesis Testing")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                        Text {
                            id: description_1

                            height: 11
                            width: 152

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 17

                            color: "#928374"
                            font.family: "Inter"
                            font.pixelSize: 9
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Z / T-Tests")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                    }
                }
                Rectangle {
                    id: navigation_item_4

                    height: 48
                    width: 194

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 208

                    border.color: "#00000000"
                    clip: true
                    color: "#00000000"
                    radius: 4

                    Rectangle {
                        id: chart_scatter

                        height: 16
                        width: 16

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 16

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_7

                            height: 12
                            width: 12

                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: parent.height * 0.125
                            anchors.left: parent.left
                            anchors.leftMargin: parent.width * 0.125
                            anchors.right: parent.right
                            anchors.rightMargin: parent.width * 0.125
                            anchors.top: parent.top
                            anchors.topMargin: parent.height * 0.125

                            ShapePath {
                                id: _vector_7_ShapePath0

                                fillColor: "#928374"
                                strokeColor: "#928374"
                                strokeWidth: 1.50

                                PathSvg {
                                    id: _vector_7_ShapePath0_PathSvg0

                                    path: "M 0 0 L 0 10.666666666666666 C 2.9605947323337506e-16 11.020288666089375 0.14047573010126752 11.359426955382029 0.3905242284138997 11.60947545369466 C 0.640572726726532 11.859523952007292 0.9797113339106241 12 1.3333333333333333 12 L 12 12 M 3.333333333333333 3 C 3.333333333333333 3.1840949058532715 3.1840949058532715 3.333333333333333 3 3.333333333333333 C 2.8159050742785134 3.333333333333333 2.6666666666666665 3.1840949058532715 2.6666666666666665 3 C 2.6666666666666665 2.8159050742785134 2.8159050742785134 2.6666666666666665 3 2.6666666666666665 C 3.1840949058532715 2.6666666666666665 3.333333333333333 2.8159050742785134 3.333333333333333 3 Z M 10.666666666666666 1.6666666666666665 C 10.666666666666666 1.850761572519938 10.517428239186604 2 10.333333333333332 2 C 10.149238407611845 2 10 1.850761572519938 10 1.6666666666666665 C 10 1.4825717409451802 10.149238407611845 1.3333333333333333 10.333333333333332 1.3333333333333333 C 10.517428239186604 1.3333333333333333 10.666666666666666 1.4825717409451802 10.666666666666666 1.6666666666666665 Z M 6 5.666666666666666 C 6 5.850761572519938 5.850761572519938 6 5.666666666666666 6 C 5.48257174094518 6 5.333333333333333 5.850761572519938 5.333333333333333 5.666666666666666 C 5.333333333333333 5.48257174094518 5.48257174094518 5.333333333333333 5.666666666666666 5.333333333333333 C 5.850761572519938 5.333333333333333 6 5.48257174094518 6 5.666666666666666 Z M 3.333333333333333 9 C 3.333333333333333 9.184094905853271 3.1840949058532715 9.333333333333332 3 9.333333333333332 C 2.8159050742785134 9.333333333333332 2.6666666666666665 9.184094905853271 2.6666666666666665 9 C 2.6666666666666665 8.815905074278513 2.8159050742785134 8.666666666666666 3 8.666666666666666 C 3.1840949058532715 8.666666666666666 3.333333333333333 8.815905074278513 3.333333333333333 9 Z M 10 7.666666666666666 C 10 7.850761572519938 9.850761572519938 8 9.666666666666666 8 C 9.482571740945179 8 9.333333333333332 7.850761572519938 9.333333333333332 7.666666666666666 C 9.333333333333332 7.48257174094518 9.482571740945179 7.333333333333333 9.666666666666666 7.333333333333333 C 9.850761572519938 7.333333333333333 10 7.48257174094518 10 7.666666666666666 Z"
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: module_label_4

                        height: 28
                        width: 151

                        anchors.left: parent.left
                        anchors.leftMargin: 34
                        anchors.top: parent.top
                        anchors.topMargin: 10

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_4

                            height: 13
                            width: 152

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Linear Regression")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                        Text {
                            id: description_2

                            height: 11
                            width: 152

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 17

                            color: "#928374"
                            font.family: "Inter"
                            font.pixelSize: 9
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("& Scatter Plots")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                    }
                }
                Rectangle {
                    id: navigation_item_5

                    height: 40
                    width: 194

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 260

                    border.color: "#00000000"
                    clip: true
                    color: "#00000000"
                    radius: 4

                    Rectangle {
                        id: book_open

                        height: 16
                        width: 16

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 12

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_8

                            height: 12
                            width: 13.33

                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: parent.height * 0.125
                            anchors.left: parent.left
                            anchors.leftMargin: parent.width * 0.083125
                            anchors.right: parent.right
                            anchors.rightMargin: parent.width * 0.083475
                            anchors.top: parent.top
                            anchors.topMargin: parent.height * 0.125

                            ShapePath {
                                id: _vector_8_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#928374"
                                strokeWidth: 1.50

                                PathSvg {
                                    id: _vector_8_ShapePath0_PathSvg0

                                    path: "M 6.667200088500977 2.6666666666666665 L 6.667200088500977 12 M 6.667200088500977 2.6666666666666665 C 6.667200088500976 1.9594226678212483 6.386226148451954 1.281145453453064 5.886089137428098 0.7810484568277994 C 5.385952126404243 0.28095146020253503 4.707620640854679 2.9605947323337506e-16 4.000320053100586 0 L 0.6667200088500976 0 C 0.4898948619115743 2.9605947323337506e-16 0.3203119905241834 0.07023786505063376 0.19527773776821958 0.19526211420694986 C 0.07024348501225575 0.320286363363266 0 0.4898556669553121 0 0.6666666666666666 L 0 9.333333333333332 C 4.441247428821999e-16 9.510144333044687 0.07024348501225575 9.67971411347389 0.19527773776821958 9.804738362630207 C 0.3203119905241834 9.929762611786524 0.4898948619115743 10 0.6667200088500976 10 L 4.667040061950684 10 C 5.197515482896449 10.000000000000002 5.706264265951961 10.210713426272074 6.081367034154755 10.585786183675129 C 6.456469802357549 10.960858941078184 6.667200088500977 11.469567020734152 6.667200088500977 12 M 6.667200088500977 2.6666666666666665 C 6.667200088500977 1.9594226678212483 6.9481740285499995 1.281145453453064 7.448311039573855 0.7810484568277994 C 7.94844805059771 0.28095146020253503 8.626779536147273 8.881784197001252e-16 9.334080123901368 0 L 12.667680168151856 0 C 12.844505315090379 2.9605947323337506e-16 13.014088663353082 0.07023786505063376 13.139122916109045 0.19526211420694986 C 13.264157168865008 0.320286363363266 13.334400177001953 0.4898556669553121 13.334400177001953 0.6666666666666666 L 13.334400177001953 9.333333333333332 C 13.334400177001953 9.510144333044687 13.264157168865008 9.67971411347389 13.139122916109045 9.804738362630207 C 13.014088663353082 9.929762611786524 12.844505315090379 10 12.667680168151856 10 L 8.667360115051268 10 C 8.136884694105502 10.000000000000002 7.628135911049992 10.210713426272074 7.253033142847198 10.585786183675129 C 6.8779303746444045 10.960858941078184 6.667200088500977 11.469567020734152 6.667200088500977 12"
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: module_label_5

                        height: 13
                        width: 151

                        anchors.left: parent.left
                        anchors.leftMargin: 34
                        anchors.top: parent.top
                        anchors.topMargin: 13.50

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_5

                            height: 13
                            width: 152

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Formulas & Notes")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                    }
                }
                Rectangle {
                    id: navigation_item_6

                    height: 40
                    width: 194

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 304

                    border.color: "#00000000"
                    clip: true
                    color: "#00000000"
                    radius: 4

                    Rectangle {
                        id: file_output

                        height: 16
                        width: 16

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 12

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_9

                            height: 13.33
                            width: 12

                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: parent.height * 0.083475
                            anchors.left: parent.left
                            anchors.leftMargin: parent.width * 0.083125
                            anchors.right: parent.right
                            anchors.rightMargin: parent.width * 0.166875
                            anchors.top: parent.top
                            anchors.topMargin: parent.height * 0.083125

                            ShapePath {
                                id: _vector_9_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#928374"
                                strokeWidth: 1.50

                                PathSvg {
                                    id: _vector_9_ShapePath0_PathSvg0

                                    path: "M 1.483999259101334 12.6176759322297 C 1.5967635300896834 12.83386403345351 1.766642715764484 13.014991927428236 1.9751603973556529 13.141358581208909 C 2.183678078946822 13.267725234989582 2.422850873321587 13.334493000020215 2.6666655363864744 13.334400177001953 L 10.666662145545898 13.334400177001953 C 11.020283995084128 13.334400177001953 11.359422140631297 13.193912942652194 11.609470532959605 12.943844532533793 C 11.859518925287913 12.693776122415393 11.999994913739135 12.354610826938778 11.999994913739135 12.000960667968561 L 11.999994913739135 4.000323295851467 M 11.999994913739135 4.000323295851467 C 12.000513009393144 3.7890461143215903 11.959188021633139 3.5797581379156207 11.878405304630999 3.3845366664260217 C 11.797622587628858 3.1893151949364227 11.678982056148504 3.012025778163671 11.529328863640313 2.862899493836012 L 9.137329679137471 0.4707090149480264 C 8.988215332257871 0.3210438418541314 8.810940107370966 0.20239301773536622 8.615734263214847 0.12160383361917222 C 8.420528419058728 0.04081464950297821 8.211256878108182 -0.0005133248970451659 7.999996609159423 0.000004812233455593395 M 11.999994913739135 4.000323295851467 L 8.666662993256042 4.0003185271001716 C 8.489852068486925 4.0003185271001716 8.32028299571334 3.9300749099252914 8.195258799549187 3.8050407048660917 C 8.070234603385034 3.680006499806892 7.999996609159423 3.5104238520685844 7.999996609159423 3.3335987725834757 L 7.999996609159423 0.000004812233455593395 M 7.999996609159423 0.000004812233455593395 L 2.6666655363864744 0.000004812233455593395 C 2.313043686848243 0.000004812233455889478 1.9739052234097698 0.14049172492389594 1.723856831081462 0.3905601350422956 C 1.473808438753154 0.6406285451606952 1.3333327681932383 0.9797941188144689 1.3333327681932372 1.3334442777846862 L 1.3333327681932372 3.418276853511699 M 1.9999991522898557 6.000477790650256 L 0 8.000637054200343 M 0 8.000637054200343 L 1.9999991522898557 10.000796317750428 M 0 8.000637054200343 L 6.666663840966186 8.000637054200343"
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: module_label_6

                        height: 13
                        width: 151

                        anchors.left: parent.left
                        anchors.leftMargin: 34
                        anchors.top: parent.top
                        anchors.topMargin: 13.50

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_6

                            height: 13
                            width: 152

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Export (CSV/Excel)")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                    }
                }
            }
            Rectangle {
                id: recent_runs

                height: 94
                width: 194

                anchors.left: parent.left
                anchors.leftMargin: 12
                anchors.top: parent.top
                anchors.topMargin: 446

                clip: true
                color: "transparent"

                Rectangle {
                    id: heading

                    height: 12
                    width: 182

                    anchors.left: parent.left
                    anchors.leftMargin: 6
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Text {
                        id: section_label_1

                        height: 12
                        width: 62

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#928374"
                        font.family: "JetBrains Mono"
                        font.letterSpacing: 0.09
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("RECENT RUNS")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: count

                        height: 12
                        width: 12

                        anchors.left: parent.left
                        anchors.leftMargin: 171
                        anchors.top: parent.top

                        color: "#928374"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("02")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: recent_run

                    height: 29
                    width: 182

                    anchors.left: parent.left
                    anchors.leftMargin: 6
                    anchors.top: parent.top
                    anchors.topMargin: 24

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: run_indicator

                        height: 4
                        width: 4

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#83a598"
                        radius: 1
                    }
                    Rectangle {
                        id: run_details

                        height: 29
                        width: 170

                        anchors.left: parent.left
                        anchors.leftMargin: 12
                        anchors.top: parent.top

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_7

                            height: 13
                            width: 171

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Normal · Z-test")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                        Text {
                            id: timestamp

                            height: 12
                            width: 66

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 17

                            color: "#928374"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 9
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Today, 14:32")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                }
                Rectangle {
                    id: recent_run_1

                    height: 29
                    width: 182

                    anchors.left: parent.left
                    anchors.leftMargin: 6
                    anchors.top: parent.top
                    anchors.topMargin: 65

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: run_indicator_1

                        height: 4
                        width: 4

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#928374"
                        radius: 1
                    }
                    Rectangle {
                        id: run_details_1

                        height: 29
                        width: 170

                        anchors.left: parent.left
                        anchors.leftMargin: 12
                        anchors.top: parent.top

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_8

                            height: 13
                            width: 171

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#928374"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Descriptive summary")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                        Text {
                            id: timestamp_1

                            height: 12
                            width: 66

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 17

                            color: "#928374"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 9
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Today, 14:18")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                }
            }
            Rectangle {
                id: flexible_space

                height: 74
                width: 194

                anchors.left: parent.left
                anchors.leftMargin: 12
                anchors.top: parent.top
                anchors.topMargin: 560

                clip: true
                color: "transparent"
            }
            Rectangle {
                id: local_session

                height: 48
                width: 194

                anchors.left: parent.left
                anchors.leftMargin: 12
                anchors.top: parent.top
                anchors.topMargin: 654

                border.color: "#504945"
                border.width: 1
                clip: true
                color: "#242424"
                radius: 4

                Rectangle {
                    id: hard_drive

                    height: 15
                    width: 15

                    anchors.left: parent.left
                    anchors.leftMargin: 10
                    anchors.top: parent.top
                    anchors.topMargin: 16.50

                    clip: true
                    color: "transparent"

                    Shape {
                        id: _vector_10

                        height: 10
                        width: 12.50

                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: parent.height * 0.166733
                        anchors.left: parent.left
                        anchors.leftMargin: parent.width * 0.083333
                        anchors.right: parent.right
                        anchors.rightMargin: parent.width * 0.083267
                        anchors.top: parent.top
                        anchors.topMargin: parent.height * 0.166667

                        ShapePath {
                            id: _vector_10_ShapePath0

                            fillColor: "#00000000"
                            strokeColor: "#83a598"
                            strokeWidth: 1.50

                            PathSvg {
                                id: _vector_10_ShapePath0_PathSvg0

                                path: "M 5.000400161743164 7.499249696731567 L 5.006650805007939 7.499249696731567 M 12.467065956543955 5.007433574355673 L 0.03357202257029712 5.007433574355673 M 2.500200080871582 7.499249696731567 L 2.506450724136357 7.499249696731567 M 0.13251053752364894 4.735151036223897 C 0.0453853978219385 4.908955077705558 0.00001302088044229611 5.100683292396754 0 5.295094956365119 L 0 8.749124646186829 C 2.7757796959533086e-16 9.080612105177874 0.13170653690988132 9.398522444318873 0.3661457652985291 9.632919459961272 C 0.6005849936871769 9.86731647560367 0.9185528836028054 9.99899959564209 1.250100040435791 9.99899959564209 L 11.250900363922119 9.99899959564209 C 11.582447520755105 9.99899959564209 11.900415112623657 9.86731647560367 12.134854341012305 9.632919459961272 C 12.369293569400954 9.398522444318873 12.50100040435791 9.080612105177874 12.50100040435791 8.749124646186829 L 12.50100040435791 5.295094956365119 C 12.500987383477469 5.100683292396754 12.45561500653597 4.908955077705558 12.36848986683426 4.735151036223897 L 10.344577357730849 0.6936806803858246 C 10.241083221172296 0.4854435749343562 10.081541350717321 0.31020083989619884 9.883888377699531 0.1876559857536222 C 9.68623540468174 0.06511113161104554 9.458309566682754 0.00012338909653555538 9.225738441478732 0 L 3.275261962879176 0 C 3.0426908376751554 0.00012338909653555538 2.814765297723244 0.06511113161104554 2.6171123247054537 0.1876559857536222 C 2.4194593516876637 0.31020083989619884 2.2599165870914626 0.4854435749343562 2.1564224505329093 0.6936806803858246 L 0.13251053752364894 4.735151036223897 Z"
                            }
                        }
                    }
                }
                Rectangle {
                    id: session_details

                    height: 28
                    width: 80

                    anchors.left: parent.left
                    anchors.leftMargin: 34
                    anchors.top: parent.top
                    anchors.topMargin: 10

                    clip: true
                    color: "transparent"

                    Text {
                        id: session

                        height: 12
                        width: 81

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#bdae93"
                        font.family: "Inter"
                        font.pixelSize: 10
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Local workspace")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: file

                        height: 12
                        width: 77

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 16

                        color: "#928374"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("lab_04.math105")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
            }
        }
        Rectangle {
            id: normal_distribution_workspace

            height: 714
            width: 1062

            anchors.left: parent.left
            anchors.leftMargin: 218
            anchors.top: parent.top

            clip: true
            color: "transparent"

            Rectangle {
                id: analysis_toolbar

                height: 78
                width: 1062

                anchors.left: parent.left
                anchors.top: parent.top

                clip: true
                color: "transparent"

                Rectangle {
                    id: analysis_identity

                    height: 46
                    width: 296

                    anchors.left: parent.left
                    anchors.leftMargin: 16
                    anchors.top: parent.top
                    anchors.topMargin: 16

                    clip: true
                    color: "transparent"

                    Text {
                        id: location

                        height: 12
                        width: 186

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#928374"
                        font.family: "JetBrains Mono"
                        font.letterSpacing: 0.07
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("PROBABILITY DISTRIBUTIONS / NORMAL")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Rectangle {
                        id: title_and_status

                        height: 27
                        width: 296

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 19

                        clip: true
                        color: "transparent"

                        Text {
                            id: title

                            height: 27
                            width: 208

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.letterSpacing: -0.11
                            font.pixelSize: 22
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Normal Distribution")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                        Rectangle {
                            id: status_badge

                            height: 20
                            width: 77

                            anchors.left: parent.left
                            anchors.leftMargin: 219
                            anchors.top: parent.top
                            anchors.topMargin: 3.50

                            border.color: "#504945"
                            border.width: 1
                            clip: true
                            color: "#282828"
                            radius: 4

                            Rectangle {
                                id: indicator

                                height: 4
                                width: 4

                                anchors.left: parent.left
                                anchors.leftMargin: 7
                                anchors.top: parent.top
                                anchors.topMargin: 8

                                color: "#b8bb26"
                                radius: 1
                            }
                            Text {
                                id: status

                                height: 12
                                width: 55

                                anchors.left: parent.left
                                anchors.leftMargin: 16
                                anchors.top: parent.top
                                anchors.topMargin: 4

                                color: "#b8bb26"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Medium
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("CALCULATED")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                    }
                }
                Rectangle {
                    id: analysis_actions

                    height: 34
                    width: 190

                    anchors.left: parent.left
                    anchors.leftMargin: 856
                    anchors.top: parent.top
                    anchors.topMargin: 22

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: button

                        height: 34
                        width: 97

                        anchors.left: parent.left
                        anchors.top: parent.top

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#3c3836"
                        radius: 4

                        Rectangle {
                            id: save

                            height: 14
                            width: 14

                            anchors.left: parent.left
                            anchors.leftMargin: 12
                            anchors.top: parent.top
                            anchors.topMargin: 10

                            clip: true
                            color: "transparent"

                            Shape {
                                id: _vector_11

                                height: 10.50
                                width: 10.50

                                anchors.bottom: parent.bottom
                                anchors.bottomMargin: parent.height * 0.125
                                anchors.left: parent.left
                                anchors.leftMargin: parent.width * 0.125
                                anchors.right: parent.right
                                anchors.rightMargin: parent.width * 0.125
                                anchors.top: parent.top
                                anchors.topMargin: parent.height * 0.125

                                ShapePath {
                                    id: _vector_11_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#ebdbb2"
                                    strokeWidth: 1.60

                                    PathSvg {
                                        id: _vector_11_ShapePath0_PathSvg0

                                        path: "M 8.166666666666668 10.5 L 8.166666666666668 6.416666666666667 C 8.166666666666668 6.261957041919231 8.105208951979876 6.113584040353696 7.9958127339680996 6.004187822341919 C 7.886416515956323 5.894791604330142 7.7380429580807695 5.833333333333334 7.583333333333334 5.833333333333334 L 2.916666666666667 5.833333333333334 C 2.761957041919232 5.833333333333334 2.6135840403536954 5.894791604330142 2.504187822341919 6.004187822341919 C 2.3947916043301425 6.113584040353696 2.3333333333333335 6.261957041919231 2.3333333333333335 6.416666666666667 L 2.3333333333333335 10.5 M 2.3333333333333335 0 L 2.3333333333333335 2.3333333333333335 C 2.3333333333333335 2.4880429580807686 2.3947916043301425 2.6364159596463046 2.504187822341919 2.745812177658081 C 2.6135840403536954 2.8552083956698575 2.761957041919232 2.916666666666667 2.916666666666667 2.916666666666667 L 7 2.916666666666667 M 7.116666555404664 0 C 7.4243973692258205 0.004383222588027517 7.717931360006332 0.13018330683310828 7.933333555857341 0.34999994436899823 L 10.149999777475994 2.5666667222976685 C 10.369816415011885 2.7820689181486764 10.495616777411973 3.07560263077418 10.5 3.383333444595337 L 10.5 9.333333333333334 C 10.5 9.642752582828205 10.377083458006384 9.939498585959276 10.15829102198283 10.15829102198283 C 9.939498585959276 10.377083458006384 9.642752582828205 10.5 9.333333333333334 10.5 L 1.1666666666666667 10.5 C 0.8572474171717962 10.5 0.5605011358857155 10.377083458006384 0.3417086998621623 10.15829102198283 C 0.12291626383860907 9.939498585959276 2.590520390792032e-16 9.642752582828205 0 9.333333333333334 L 0 1.1666666666666667 C 0 0.8572474171717962 0.12291626383860907 0.5605011358857155 0.3417086998621623 0.3417086998621623 C 0.5605011358857155 0.12291626383860907 0.8572474171717962 2.590520390792032e-16 1.1666666666666667 0 L 7.116666555404664 0 Z"
                                    }
                                }
                            }
                        }
                        Text {
                            id: label

                            height: 15
                            width: 52

                            anchors.left: parent.left
                            anchors.leftMargin: 34
                            anchors.top: parent.top
                            anchors.topMargin: 9.50

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 12
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Save run")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Rectangle {
                        id: button_1

                        height: 34
                        width: 85

                        anchors.left: parent.left
                        anchors.leftMargin: 105
                        anchors.top: parent.top

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#3c3836"
                        radius: 4

                        Rectangle {
                            id: download

                            height: 14
                            width: 14

                            anchors.left: parent.left
                            anchors.leftMargin: 12
                            anchors.top: parent.top
                            anchors.topMargin: 10

                            clip: true
                            color: "transparent"

                            Shape {
                                id: _vector_12

                                height: 10.50
                                width: 10.50

                                anchors.bottom: parent.bottom
                                anchors.bottomMargin: parent.height * 0.125
                                anchors.left: parent.left
                                anchors.leftMargin: parent.width * 0.125
                                anchors.right: parent.right
                                anchors.rightMargin: parent.width * 0.125
                                anchors.top: parent.top
                                anchors.topMargin: parent.height * 0.125

                                ShapePath {
                                    id: _vector_12_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#ebdbb2"
                                    strokeWidth: 1.60

                                    PathSvg {
                                        id: _vector_12_ShapePath0_PathSvg0

                                        path: "M 5.25 7 L 5.25 0 M 5.25 7 L 2.3333333333333335 4.083333333333334 M 5.25 7 L 8.166666666666668 4.083333333333334 M 10.5 7 L 10.5 9.333333333333334 C 10.5 9.642752582828205 10.377083458006384 9.939498585959276 10.15829102198283 10.15829102198283 C 9.939498585959276 10.377083458006384 9.642752582828205 10.5 9.333333333333334 10.5 L 1.1666666666666667 10.5 C 0.8572474171717962 10.5 0.5605011358857155 10.377083458006384 0.3417086998621623 10.15829102198283 C 0.12291626383860907 9.939498585959276 2.590520390792032e-16 9.642752582828205 0 9.333333333333334 L 0 7"
                                    }
                                }
                            }
                        }
                        Text {
                            id: label_1

                            height: 15
                            width: 40

                            anchors.left: parent.left
                            anchors.leftMargin: 34
                            anchors.top: parent.top
                            anchors.topMargin: 9.50

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 12
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Export")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                }
            }
            Rectangle {
                id: analysis_panels

                height: 636
                width: 1062

                anchors.left: parent.left
                anchors.top: parent.top
                anchors.topMargin: 78

                clip: true
                color: "transparent"

                Rectangle {
                    id: data_and_parameters

                    height: 620
                    width: 244

                    anchors.left: parent.left
                    anchors.leftMargin: 16
                    anchors.top: parent.top

                    border.color: "#504945"
                    border.width: 1
                    clip: true
                    color: "#3c3836"
                    radius: 6

                    Rectangle {
                        id: panel_heading

                        height: 16
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 14

                        clip: true
                        color: "transparent"

                        Text {
                            id: title_1

                            height: 16
                            width: 118

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 13
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Data & parameters")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                        Rectangle {
                            id: sliders_horizontal

                            height: 14
                            width: 14

                            anchors.left: parent.left
                            anchors.leftMargin: 202
                            anchors.top: parent.top
                            anchors.topMargin: 1

                            clip: true
                            color: "transparent"

                            Shape {
                                id: _vector_13

                                height: 10.50
                                width: 10.50

                                anchors.bottom: parent.bottom
                                anchors.bottomMargin: parent.height * 0.125
                                anchors.left: parent.left
                                anchors.leftMargin: parent.width * 0.125
                                anchors.right: parent.right
                                anchors.rightMargin: parent.width * 0.125
                                anchors.top: parent.top
                                anchors.topMargin: parent.height * 0.125

                                ShapePath {
                                    id: _vector_13_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#928374"
                                    strokeWidth: 1.50

                                    PathSvg {
                                        id: _vector_13_ShapePath0_PathSvg0

                                        path: "M 4.083333333333334 1.1666666666666667 L 0 1.1666666666666667 M 5.25 9.333333333333334 L 0 9.333333333333334 M 6.416666666666667 0 L 6.416666666666667 2.3333333333333335 M 7.583333333333334 8.166666666666668 L 7.583333333333334 10.5 M 10.5 5.25 L 5.25 5.25 M 10.5 9.333333333333334 L 7.583333333333334 9.333333333333334 M 10.5 1.1666666666666667 L 6.416666666666667 1.1666666666666667 M 2.916666666666667 4.083333333333334 L 2.916666666666667 6.416666666666667 M 2.916666666666667 5.25 L 0 5.25"
                                    }
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: dataset_source

                        height: 44
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 42

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#282828"
                        radius: 4

                        Rectangle {
                            id: file_spreadsheet

                            height: 20
                            width: 17

                            anchors.left: parent.left
                            anchors.leftMargin: 9
                            anchors.top: parent.top
                            anchors.topMargin: 12

                            clip: true
                            color: "transparent"

                            Shape {
                                id: _vector_14

                                height: 16.67
                                width: 11.33

                                anchors.bottom: parent.bottom
                                anchors.bottomMargin: parent.height * 0.0831
                                anchors.left: parent.left
                                anchors.leftMargin: parent.width * 0.166471
                                anchors.right: parent.right
                                anchors.rightMargin: parent.width * 0.166929
                                anchors.top: parent.top
                                anchors.topMargin: parent.height * 0.0835

                                ShapePath {
                                    id: _vector_14_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#83a598"
                                    strokeWidth: 1.50

                                    PathSvg {
                                        id: _vector_14_ShapePath0_PathSvg0

                                        path: "M 7.082623342842259 0.000002627287648448766 L 1.4165246685684518 0.000002627287648448766 C 1.040838954420377 0.00000262728764881887 0.6805403020652177 0.1756113017367995 0.4148904024164623 0.48819685612088387 C 0.14924050276770695 0.8007824105049682 0 1.2247394341784683 0 1.6668021919149807 L 0 15.001199658737109 C 9.435949811965284e-16 15.44326241647362 0.14924050276770695 15.867219092425627 0.4148904024164623 16.17980464680971 C 0.6805403020652177 16.492390201193796 1.040838954420377 16.667999267578125 1.4165246685684518 16.667999267578125 L 9.915672679979163 16.667999267578125 C 10.291358394127238 16.667999267578125 10.651656708756597 16.492390201193796 10.917306608405353 16.17980464680971 C 11.182956508054108 15.867219092425627 11.332197348547615 15.44326241647362 11.332197348547615 15.001199658737109 L 11.332197348547615 5.000401608295012 M 7.082623342842259 0.000002627287648448766 C 7.306826751478438 -0.00042495377521299167 7.52888724770587 0.05134192942562506 7.736016717508002 0.1523221330210012 C 7.943146187310133 0.25330233661637735 8.131252544384708 0.4015008093805613 8.289502695486572 0.5883829693797887 L 10.830747486187676 3.5786216659411747 C 10.989994023381211 3.764891935458045 11.116299023628864 3.986441531121607 11.202367446091866 4.230474686889971 C 11.288435868554869 4.474507842658334 11.332562164515045 4.736188311372936 11.332197348547615 5.000401608295012 M 7.082623342842259 0.000002627287648448766 L 7.082623342842259 4.166999022102543 C 7.082623342842259 4.388030400970798 7.157243763089012 4.600008738946801 7.290068712913389 4.756301516138843 C 7.422893662737767 4.912594293330885 7.603042820052448 5.0003988265230515 7.790885677126485 5.0003988265230515 L 11.332197348547615 5.000401608295012 M 2.8330493371369037 9.167397848625594 L 4.249574005705355 9.167397848625594 M 7.082623342842259 9.167397848625594 L 8.49914801141071 9.167397848625594 M 2.8330493371369037 12.500997066307628 L 4.249574005705355 12.500997066307628 M 7.082623342842259 12.500997066307628 L 8.49914801141071 12.500997066307628"
                                    }
                                }
                            }
                        }
                        Rectangle {
                            id: dataset_details

                            height: 28
                            width: 150

                            anchors.left: parent.left
                            anchors.leftMargin: 34
                            anchors.top: parent.top
                            anchors.topMargin: 8

                            clip: true
                            color: "transparent"

                            Text {
                                id: filename

                                height: 13
                                width: 97

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#ebdbb2"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("lab04_scores.csv")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: metadata

                                height: 11
                                width: 117

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 17

                                color: "#928374"
                                font.family: "Inter"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("25 values · scores in points")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                        Rectangle {
                            id: folder_open

                            height: 15
                            width: 15

                            anchors.left: parent.left
                            anchors.leftMargin: 192
                            anchors.top: parent.top
                            anchors.topMargin: 14.50

                            clip: true
                            color: "transparent"

                            Shape {
                                id: _vector_15

                                height: 10.63
                                width: 12.50

                                anchors.bottom: parent.bottom
                                anchors.bottomMargin: parent.height * 0.166327
                                anchors.left: parent.left
                                anchors.leftMargin: parent.width * 0.083333
                                anchors.right: parent.right
                                anchors.rightMargin: parent.width * 0.083187
                                anchors.top: parent.top
                                anchors.topMargin: parent.height * 0.125333

                                ShapePath {
                                    id: _vector_15_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#bdae93"
                                    strokeWidth: 1.50

                                    PathSvg {
                                        id: _vector_15_ShapePath0_PathSvg0

                                        path: "M 2.5 6.875059892149393 L 3.4375 5.062560211910095 C 3.5394201055169106 4.86014767158776 3.6944505386054516 4.689250797066041 3.886006474494934 4.568152222661882 C 4.077562410384417 4.447053648257723 4.298436418175697 4.3803094620093335 4.5249998569488525 4.37506000434544 L 11.25 4.37506000434544 M 11.25 4.37506000434544 C 11.440957188606262 4.374724957826457 11.629452798515558 4.418144865985171 11.80101990699768 4.50198689760546 C 11.972587015479803 4.585828929225748 12.12266456335783 4.7078640601953605 12.239733934402466 4.858726641040734 C 12.356803305447102 5.009589221886108 12.437752133700997 5.185268009205488 12.476367950439453 5.372280237378026 C 12.51498376717791 5.5592924655505636 12.510239998809993 5.752666241295128 12.46250033378601 5.937559934222911 L 11.499999761581421 9.68755976592884 C 11.430363664403558 9.957285411823495 11.272625178098679 10.196020182851552 11.05182409286499 10.365867149542346 C 10.831023007631302 10.535714116233141 10.559813901782036 10.626938995793035 10.281250476837158 10.625059127808901 L 1.25 10.625059127808901 C 0.9184793755412102 10.625059127808901 0.6005369313061237 10.49336283872606 0.366116464138031 10.258942382078388 C 0.13169599696993828 10.024521925430715 2.7755575615628914e-16 9.706580389534015 0 9.375059779953347 L 0 1.250059995578893 C -1.3877787807814457e-16 0.9185393859982245 0.13169599696993828 0.6005969932847934 0.366116464138031 0.3661765366371205 C 0.6005369313061237 0.13175607998944766 0.9184793755412102 0.00006008452786361293 1.25 0.000060084527863335375 L 3.6875000596046448 0.000060084527863335375 C 3.896554112434387 -0.001989516987876947 4.1027832962572575 0.04842790557664259 4.287312030792236 0.1466976412860285 C 4.471840765327215 0.2449673769954144 4.6287748869508505 0.3879505594312228 4.743750095367432 0.5625601232903491 L 5.249999761581421 1.3125599331693496 C 5.363818304613233 1.4853912484107616 5.518765989691019 1.6272605318444169 5.700938105583191 1.7254371166740703 C 5.883110221475363 1.8236137015037237 6.086807008832693 1.8750258916343907 6.293749809265137 1.8750599675298811 L 10 1.8750599675298811 C 10.33152062445879 1.8750599675298816 10.649462770670652 2.006755958589511 10.883883237838745 2.241176415237184 C 11.118303705006838 2.475596871884857 11.25 2.7935394508627946 11.25 3.125060060443463 L 11.25 4.37506000434544 Z"
                                    }
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: input_mode

                        height: 28
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 98

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#242424"
                        radius: 4

                        Rectangle {
                            id: mode_tab

                            height: 24
                            width: 105

                            anchors.left: parent.left
                            anchors.leftMargin: 2
                            anchors.top: parent.top
                            anchors.topMargin: 2

                            clip: true
                            color: "#504945"
                            radius: 3

                            Text {
                                id: label_2

                                height: 12
                                width: 73

                                anchors.left: parent.left
                                anchors.leftMargin: 16.50
                                anchors.top: parent.top
                                anchors.topMargin: 6

                                color: "#ebdbb2"
                                font.family: "Inter"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Summary input")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                        Rectangle {
                            id: mode_tab_1

                            height: 24
                            width: 105

                            anchors.left: parent.left
                            anchors.leftMargin: 109
                            anchors.top: parent.top
                            anchors.topMargin: 2

                            clip: true
                            color: "#00000000"
                            radius: 3

                            Text {
                                id: label_3

                                height: 12
                                width: 46

                                anchors.left: parent.left
                                anchors.leftMargin: 30
                                anchors.top: parent.top
                                anchors.topMargin: 6

                                color: "#928374"
                                font.family: "Inter"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Raw data")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                    }
                    Rectangle {
                        id: input_field

                        height: 51
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 138

                        clip: true
                        color: "transparent"

                        Text {
                            id: label_4

                            height: 13
                            width: 217

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Distribution")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                        Rectangle {
                            id: control

                            height: 32
                            width: 216

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 19

                            border.color: "#504945"
                            border.width: 1
                            clip: true
                            color: "#242424"
                            radius: 4

                            Text {
                                id: value

                                height: 15
                                width: 106

                                anchors.left: parent.left
                                anchors.leftMargin: 10
                                anchors.top: parent.top
                                anchors.topMargin: 8.50

                                color: "#ebdbb2"
                                font.family: "Inter"
                                font.pixelSize: 12
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Normal (Gaussian)")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Rectangle {
                                id: chevron_down

                                height: 13
                                width: 13

                                anchors.left: parent.left
                                anchors.leftMargin: 193
                                anchors.top: parent.top
                                anchors.topMargin: 9.50

                                clip: true
                                color: "transparent"

                                Shape {
                                    id: _vector_16

                                    height: 3.25
                                    width: 6.50

                                    anchors.bottom: parent.bottom
                                    anchors.bottomMargin: parent.height * 0.374615
                                    anchors.left: parent.left
                                    anchors.leftMargin: parent.width * 0.25
                                    anchors.right: parent.right
                                    anchors.rightMargin: parent.width * 0.25
                                    anchors.top: parent.top
                                    anchors.topMargin: parent.height * 0.375385

                                    ShapePath {
                                        id: _vector_16_ShapePath0

                                        fillColor: "#00000000"
                                        strokeColor: "#bdae93"
                                        strokeWidth: 1.50

                                        PathSvg {
                                            id: _vector_16_ShapePath0_PathSvg0

                                            path: "M 0 0 L 3.25 3.25 L 6.5 0"
                                        }
                                    }
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: sample_parameters

                        height: 51
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 201

                        clip: true
                        color: "transparent"

                        Rectangle {
                            id: input_field_1

                            height: 51
                            width: 103

                            anchors.left: parent.left
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_5

                                height: 13
                                width: 104

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Sample mean x̄")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_1

                                height: 32
                                width: 103

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 19

                                border.color: "#83a598"
                                border.width: 1
                                clip: true
                                color: "#242424"
                                radius: 4

                                Text {
                                    id: value_1

                                    height: 16
                                    width: 37

                                    anchors.left: parent.left
                                    anchors.leftMargin: 10
                                    anchors.top: parent.top
                                    anchors.topMargin: 8

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 12
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("52.00")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                        }
                        Rectangle {
                            id: input_field_2

                            height: 51
                            width: 103

                            anchors.left: parent.left
                            anchors.leftMargin: 113
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_6

                                height: 13
                                width: 104

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Sample size n")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_2

                                height: 32
                                width: 103

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 19

                                border.color: "#504945"
                                border.width: 1
                                clip: true
                                color: "#242424"
                                radius: 4

                                Text {
                                    id: value_2

                                    height: 16
                                    width: 16

                                    anchors.left: parent.left
                                    anchors.leftMargin: 10
                                    anchors.top: parent.top
                                    anchors.topMargin: 8

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 12
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("25")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: population_parameters

                        height: 51
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 264

                        clip: true
                        color: "transparent"

                        Rectangle {
                            id: input_field_3

                            height: 51
                            width: 103

                            anchors.left: parent.left
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_7

                                height: 13
                                width: 104

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Known σ")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_3

                                height: 32
                                width: 103

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 19

                                border.color: "#504945"
                                border.width: 1
                                clip: true
                                color: "#242424"
                                radius: 4

                                Text {
                                    id: value_3

                                    height: 16
                                    width: 37

                                    anchors.left: parent.left
                                    anchors.leftMargin: 10
                                    anchors.top: parent.top
                                    anchors.topMargin: 8

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 12
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("10.00")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                        }
                        Rectangle {
                            id: input_field_4

                            height: 51
                            width: 103

                            anchors.left: parent.left
                            anchors.leftMargin: 113
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_8

                                height: 13
                                width: 104

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Null mean μ₀")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_4

                                height: 32
                                width: 103

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 19

                                border.color: "#504945"
                                border.width: 1
                                clip: true
                                color: "#242424"
                                radius: 4

                                Text {
                                    id: value_4

                                    height: 16
                                    width: 37

                                    anchors.left: parent.left
                                    anchors.leftMargin: 10
                                    anchors.top: parent.top
                                    anchors.topMargin: 8

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 12
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("50.00")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: confidence_parameters

                        height: 51
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 327

                        clip: true
                        color: "transparent"

                        Rectangle {
                            id: input_field_5

                            height: 51
                            width: 103

                            anchors.left: parent.left
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_9

                                height: 13
                                width: 104

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Confidence")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_5

                                height: 32
                                width: 103

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 19

                                border.color: "#504945"
                                border.width: 1
                                clip: true
                                color: "#242424"
                                radius: 4

                                Text {
                                    id: value_5

                                    height: 15
                                    width: 26

                                    anchors.left: parent.left
                                    anchors.leftMargin: 10
                                    anchors.top: parent.top
                                    anchors.topMargin: 8.50

                                    color: "#ebdbb2"
                                    font.family: "Inter"
                                    font.pixelSize: 12
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("95%")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                                Rectangle {
                                    id: chevron_down_1

                                    height: 13
                                    width: 13

                                    anchors.left: parent.left
                                    anchors.leftMargin: 80
                                    anchors.top: parent.top
                                    anchors.topMargin: 9.50

                                    clip: true
                                    color: "transparent"

                                    Shape {
                                        id: _vector_17

                                        height: 3.25
                                        width: 6.50

                                        anchors.bottom: parent.bottom
                                        anchors.bottomMargin: parent.height * 0.374615
                                        anchors.left: parent.left
                                        anchors.leftMargin: parent.width * 0.25
                                        anchors.right: parent.right
                                        anchors.rightMargin: parent.width * 0.25
                                        anchors.top: parent.top
                                        anchors.topMargin: parent.height * 0.375385

                                        ShapePath {
                                            id: _vector_17_ShapePath0

                                            fillColor: "#00000000"
                                            strokeColor: "#bdae93"
                                            strokeWidth: 1.50

                                            PathSvg {
                                                id: _vector_17_ShapePath0_PathSvg0

                                                path: "M 0 0 L 3.25 3.25 L 6.5 0"
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        Rectangle {
                            id: input_field_6

                            height: 51
                            width: 103

                            anchors.left: parent.left
                            anchors.leftMargin: 113
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_10

                                height: 13
                                width: 104

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Significance α")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_6

                                height: 32
                                width: 103

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 19

                                border.color: "#504945"
                                border.width: 1
                                clip: true
                                color: "#242424"
                                radius: 4

                                Text {
                                    id: value_6

                                    height: 16
                                    width: 30

                                    anchors.left: parent.left
                                    anchors.leftMargin: 10
                                    anchors.top: parent.top
                                    anchors.topMargin: 8

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 12
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("0.05")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                        }
                    }
                    Rectangle {
                        id: test_direction

                        height: 28
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 390

                        clip: true
                        color: "transparent"

                        Rectangle {
                            id: selected_checkbox

                            height: 13
                            width: 13

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 7.50

                            border.color: "#83a598"
                            border.width: 1
                            clip: true
                            color: "#458588"
                            radius: 2

                            Rectangle {
                                id: check

                                height: 9
                                width: 9

                                anchors.left: parent.left
                                anchors.leftMargin: 2
                                anchors.top: parent.top
                                anchors.topMargin: 2

                                clip: true
                                color: "transparent"

                                Shape {
                                    id: _vector_18

                                    height: 4.12
                                    width: 6

                                    anchors.bottom: parent.bottom
                                    anchors.bottomMargin: parent.height * 0.2917
                                    anchors.left: parent.left
                                    anchors.leftMargin: parent.width * 0.166667
                                    anchors.right: parent.right
                                    anchors.rightMargin: parent.width * 0.166733
                                    anchors.top: parent.top
                                    anchors.topMargin: parent.height * 0.25

                                    ShapePath {
                                        id: _vector_18_ShapePath0

                                        fillColor: "#00000000"
                                        strokeColor: "#fbf1c7"
                                        strokeWidth: 2

                                        PathSvg {
                                            id: _vector_18_ShapePath0_PathSvg0

                                            path: "M 5.9994001388549805 0 L 1.8748125433921814 4.12470006942749 L 0 2.249836401505904"
                                        }
                                    }
                                }
                            }
                        }
                        Text {
                            id: label_11

                            height: 13
                            width: 123

                            anchors.left: parent.left
                            anchors.leftMargin: 20
                            anchors.top: parent.top
                            anchors.topMargin: 7.50

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Two-tailed test (μ ≠ μ₀)")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Rectangle {
                        id: divider

                        height: 1
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 430

                        color: "#504945"
                    }
                    Rectangle {
                        id: button_2

                        height: 34
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 443

                        border.color: "#83a598"
                        border.width: 1
                        clip: true
                        color: "#458588"
                        radius: 4

                        Rectangle {
                            id: calculator

                            height: 14
                            width: 14

                            anchors.left: parent.left
                            anchors.leftMargin: 39
                            anchors.top: parent.top
                            anchors.topMargin: 10

                            clip: true
                            color: "transparent"

                            Shape {
                                id: _vector_19

                                height: 11.67
                                width: 9.33

                                anchors.bottom: parent.bottom
                                anchors.bottomMargin: parent.height * 0.083029
                                anchors.left: parent.left
                                anchors.leftMargin: parent.width * 0.166429
                                anchors.right: parent.right
                                anchors.rightMargin: parent.width * 0.166971
                                anchors.top: parent.top
                                anchors.topMargin: parent.height * 0.083571

                                ShapePath {
                                    id: _vector_19_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#fbf1c7"
                                    strokeWidth: 1.60

                                    PathSvg {
                                        id: _vector_19_ShapePath0_PathSvg0

                                        path: "M 2.333099842071533 2.3335201263427736 L 6.9992995262146 2.3335201263427736 M 6.9992995262146 7.000560379028321 L 6.9992995262146 9.334080505371094 M 6.9992995262146 4.667040252685547 L 7.005132409320822 4.667040252685547 M 4.666199684143066 4.667040252685547 L 4.672032567249289 4.667040252685547 M 2.333099842071533 4.667040252685547 L 2.338932725177756 4.667040252685547 M 4.666199684143066 7.000560379028321 L 4.672032567249289 7.000560379028321 M 2.333099842071533 7.000560379028321 L 2.338932725177756 7.000560379028321 M 4.666199684143066 9.334080505371094 L 4.672032567249289 9.334080505371094 M 2.333099842071533 9.334080505371094 L 2.338932725177756 9.334080505371094 M 1.1665499210357666 0 L 8.165849447250366 0 C 8.810117140909028 0 9.332399368286133 0.522376241678387 9.332399368286133 1.1667600631713868 L 9.332399368286133 10.50084056854248 C 9.332399368286133 11.145224876845715 8.810117140909028 11.667600631713867 8.165849447250366 11.667600631713867 L 1.1665499210357666 11.667600631713867 C 0.5222821578453107 11.667600631713867 0 11.145224876845715 0 10.50084056854248 L 0 1.1667600631713868 C 0 0.522376241678387 0.5222821578453107 0 1.1665499210357666 0 Z"
                                    }
                                }
                            }
                        }
                        Text {
                            id: label_12

                            height: 15
                            width: 117

                            anchors.left: parent.left
                            anchors.leftMargin: 61
                            anchors.top: parent.top
                            anchors.topMargin: 9.50

                            color: "#fbf1c7"
                            font.family: "Inter"
                            font.pixelSize: 12
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Calculate & Analyze")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Rectangle {
                        id: control_shortcuts

                        height: 12
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 489

                        clip: true
                        color: "transparent"

                        Text {
                            id: reset

                            height: 12
                            width: 85

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#83a598"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Reset parameters")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                        Text {
                            id: keyboard_shortcut

                            height: 12
                            width: 66

                            anchors.left: parent.left
                            anchors.leftMargin: 151
                            anchors.top: parent.top

                            color: "#928374"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 9
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Ctrl + Enter")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Text {
                        id: input_note

                        height: 28
                        width: 217

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 513

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        lineHeight: 13.50
                        lineHeightMode: Text.FixedHeight
                        text: qsTr("Illustrative dataset. Population σ is assumed known; summary values are editable.")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                    Image {
                        id: dataset_validation

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 553

                        clip: true
                        source: Qt.resolvedUrl("assets/dataset_validation.svg")

                        Rectangle {
                            id: data_range

                            height: 13
                            width: 216

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 10

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_13

                                height: 12
                                width: 55

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("DATA RANGE")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: value_7

                                height: 13
                                width: 55

                                anchors.left: parent.left
                                anchors.leftMargin: 162
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("32–72 pts")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                        Rectangle {
                            id: valid_observations

                            height: 12
                            width: 216

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 31

                            clip: true
                            color: "transparent"

                            Rectangle {
                                id: circle_check

                                height: 11
                                width: 11

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 0.50

                                clip: true
                                color: "transparent"

                                Shape {
                                    id: _vector_20

                                    height: 9.17
                                    width: 9.17

                                    anchors.bottom: parent.bottom
                                    anchors.bottomMargin: parent.height * 0.082964
                                    anchors.left: parent.left
                                    anchors.leftMargin: parent.width * 0.083636
                                    anchors.right: parent.right
                                    anchors.rightMargin: parent.width * 0.082964
                                    anchors.top: parent.top
                                    anchors.topMargin: parent.height * 0.083636

                                    ShapePath {
                                        id: _vector_20_ShapePath0

                                        fillColor: "#00000000"
                                        strokeColor: "#83a598"
                                        strokeWidth: 1.50

                                        PathSvg {
                                            id: _vector_20_ShapePath0_PathSvg0

                                            path: "M 3.2085901260375977 4.583700180053711 L 4.12533016204834 5.500440216064453 L 5.958810234069824 3.6669601440429687 M 9.167400360107422 4.583700180053711 C 9.167400360107422 7.115208176509259 7.115208176509259 9.167400360107422 4.583700180053711 9.167400360107422 C 2.05219240216602 9.167400360107422 0 7.115208176509259 0 4.583700180053711 C 0 2.05219240216602 2.05219240216602 0 4.583700180053711 0 C 7.115208176509259 0 9.167400360107422 2.05219240216602 9.167400360107422 4.583700180053711 Z"
                                        }
                                    }
                                }
                            }
                            Text {
                                id: validation_message

                                height: 12
                                width: 130

                                anchors.left: parent.left
                                anchors.leftMargin: 17
                                anchors.top: parent.top

                                color: "#83a598"
                                font.family: "Inter"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("25 of 25 observations valid")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                    }
                }
                Rectangle {
                    id: visualization_and_assumptions

                    height: 620
                    width: 454

                    anchors.left: parent.left
                    anchors.leftMargin: 272
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: distribution_visualization

                        height: 438
                        width: 454

                        anchors.left: parent.left
                        anchors.top: parent.top

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#3c3836"
                        radius: 6

                        Rectangle {
                            id: chart_view_controls

                            height: 28
                            width: 426

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 14

                            clip: true
                            color: "transparent"

                            Rectangle {
                                id: chart_tabs

                                height: 28
                                width: 131

                                anchors.left: parent.left
                                anchors.top: parent.top

                                clip: true
                                color: "transparent"

                                Rectangle {
                                    id: active_chart_tab

                                    height: 28
                                    width: 63

                                    anchors.left: parent.left
                                    anchors.top: parent.top

                                    clip: true
                                    color: "transparent"

                                    Text {
                                        id: label_14

                                        height: 13
                                        width: 64

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#83a598"
                                        font.family: "Inter"
                                        font.pixelSize: 11
                                        font.weight: Font.DemiBold
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("Distribution")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                    Rectangle {
                                        id: active_indicator

                                        height: 2
                                        width: 63

                                        anchors.left: parent.left
                                        anchors.top: parent.top
                                        anchors.topMargin: 26

                                        color: "#83a598"
                                    }
                                }
                                Text {
                                    id: data_table_tab

                                    height: 13
                                    width: 55

                                    anchors.left: parent.left
                                    anchors.leftMargin: 77
                                    anchors.top: parent.top
                                    anchors.topMargin: 7.50

                                    color: "#928374"
                                    font.family: "Inter"
                                    font.pixelSize: 11
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("Data table")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                            Rectangle {
                                id: chart_actions

                                height: 14
                                width: 40

                                anchors.left: parent.left
                                anchors.leftMargin: 386
                                anchors.top: parent.top
                                anchors.topMargin: 7

                                clip: true
                                color: "transparent"

                                Rectangle {
                                    id: zoom_in

                                    height: 14
                                    width: 14

                                    anchors.left: parent.left
                                    anchors.top: parent.top

                                    clip: true
                                    color: "transparent"

                                    Shape {
                                        id: _vector_21

                                        height: 10.50
                                        width: 10.50

                                        anchors.bottom: parent.bottom
                                        anchors.bottomMargin: parent.height * 0.124984
                                        anchors.left: parent.left
                                        anchors.leftMargin: parent.width * 0.125
                                        anchors.right: parent.right
                                        anchors.rightMargin: parent.width * 0.124984
                                        anchors.top: parent.top
                                        anchors.topMargin: parent.height * 0.125

                                        ShapePath {
                                            id: _vector_21_ShapePath0

                                            fillColor: "#00000000"
                                            strokeColor: "#928374"
                                            strokeWidth: 1.50

                                            PathSvg {
                                                id: _vector_21_ShapePath0_PathSvg0

                                                path: "M 10.500227928161621 10.500227928161621 L 7.9627277440486655 7.9627277440486655 M 4.666666596025659 2.916666622516037 L 4.666666596025659 6.416666569535281 M 2.916666622516037 4.666666596025659 L 6.416666569535281 4.666666596025659 M 9.333333192051319 4.666666596025659 C 9.333333192051319 7.2439952389575115 7.2439952389575115 9.333333192051319 4.666666596025659 9.333333192051319 C 2.0893376749388026 9.333333192051319 0 7.2439952389575115 0 4.666666596025659 C 0 2.0893376749388026 2.0893376749388026 0 4.666666596025659 0 C 7.2439952389575115 0 9.333333192051319 2.0893376749388026 9.333333192051319 4.666666596025659 Z"
                                            }
                                        }
                                    }
                                }
                                Rectangle {
                                    id: maximize

                                    height: 14
                                    width: 14

                                    anchors.left: parent.left
                                    anchors.leftMargin: 26
                                    anchors.top: parent.top

                                    clip: true
                                    color: "transparent"

                                    Shape {
                                        id: _vector_22

                                        height: 10.50
                                        width: 10.50

                                        anchors.bottom: parent.bottom
                                        anchors.bottomMargin: parent.height * 0.125
                                        anchors.left: parent.left
                                        anchors.leftMargin: parent.width * 0.125
                                        anchors.right: parent.right
                                        anchors.rightMargin: parent.width * 0.125
                                        anchors.top: parent.top
                                        anchors.topMargin: parent.height * 0.125

                                        ShapePath {
                                            id: _vector_22_ShapePath0

                                            fillColor: "#00000000"
                                            strokeColor: "#928374"
                                            strokeWidth: 1.50

                                            PathSvg {
                                                id: _vector_22_ShapePath0_PathSvg0

                                                path: "M 2.916666666666667 0 L 1.1666666666666667 0 C 0.8572474171717962 2.590520390792032e-16 0.5605011358857155 0.12291626383860907 0.3417086998621623 0.3417086998621623 C 0.12291626383860907 0.5605011358857155 2.590520390792032e-16 0.8572474171717962 0 1.1666666666666667 L 0 2.916666666666667 M 10.5 2.916666666666667 L 10.5 1.1666666666666667 C 10.5 0.8572474171717962 10.377083458006384 0.5605011358857155 10.15829102198283 0.3417086998621623 C 9.939498585959276 0.12291626383860907 9.642752582828205 2.590520390792032e-16 9.333333333333334 0 L 7.583333333333334 0 M 0 7.583333333333334 L 0 9.333333333333334 C 2.590520390792032e-16 9.642752582828205 0.12291626383860907 9.939498585959276 0.3417086998621623 10.15829102198283 C 0.5605011358857155 10.377083458006384 0.8572474171717962 10.5 1.1666666666666667 10.5 L 2.916666666666667 10.5 M 7.583333333333334 10.5 L 9.333333333333334 10.5 C 9.642752582828205 10.5 9.939498585959276 10.377083458006384 10.15829102198283 10.15829102198283 C 10.377083458006384 9.939498585959276 10.5 9.642752582828205 10.5 9.333333333333334 L 10.5 7.583333333333334"
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        Rectangle {
                            id: chart_heading

                            height: 34
                            width: 426

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 52

                            clip: true
                            color: "transparent"

                            Text {
                                id: title_2

                                height: 16
                                width: 162

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#ebdbb2"
                                font.family: "Inter"
                                font.pixelSize: 13
                                font.weight: Font.DemiBold
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Null sampling distribution")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: model

                                height: 13
                                width: 199

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 21

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("X̄ ~ N(50, 2²)   •   σ / √n = 2.00")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                        Rectangle {
                            id: normal_distribution_chart

                            height: 252
                            width: 424

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 96

                            border.color: "#504945"
                            border.width: 1
                            clip: true
                            color: "#252a2b"
                            radius: 4

                            Text {
                                id: sample_mean_axis_title

                                height: 12
                                width: 169

                                anchors.left: parent.left
                                anchors.leftMargin: 142
                                anchors.top: parent.top
                                anchors.topMargin: 235

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignHCenter
                                text: qsTr("Sample mean x̄ (points)")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Text {
                                id: upper_tail_annotation

                                height: 12
                                width: 18

                                anchors.left: parent.left
                                anchors.leftMargin: 303
                                anchors.top: parent.top
                                anchors.topMargin: 185

                                color: "#83a598"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("p/2")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: lower_tail_annotation

                                height: 12
                                width: 18

                                anchors.left: parent.left
                                anchors.leftMargin: 124
                                anchors.top: parent.top
                                anchors.topMargin: 185

                                color: "#83a598"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("p/2")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: null_mean_annotation

                                height: 12
                                width: 39

                                anchors.left: parent.left
                                anchors.leftMargin: 195
                                anchors.top: parent.top
                                anchors.topMargin: 8

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("μ₀ = 50")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Rectangle {
                                id: observed_mean_callout

                                height: 23
                                width: 50

                                anchors.left: parent.left
                                anchors.leftMargin: 278
                                anchors.top: parent.top
                                anchors.topMargin: 58

                                border.color: "#458588"
                                border.width: 1
                                clip: true
                                color: "#20333b"
                                radius: 4

                                Text {
                                    id: observed_mean

                                    height: 13
                                    width: 37

                                    anchors.left: parent.left
                                    anchors.leftMargin: 7
                                    anchors.top: parent.top
                                    anchors.topMargin: 5

                                    color: "#83a598"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 10
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("x̄ = 52")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                            Shape {
                                id: normal_density_curve

                                height: 180
                                width: 366

                                anchors.left: parent.left
                                anchors.leftMargin: 40
                                anchors.top: parent.top
                                anchors.topMargin: 26

                                ShapePath {
                                    id: normal_density_curve_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#83a598"
                                    strokeWidth: 2.50

                                    PathSvg {
                                        id: normal_density_curve_ShapePath0_PathSvg0

                                        path: "M 0 180 L 3.6600000858306885 179.9799890574963 L 7.320000171661377 179.9499802756792 L 10.979999542236328 179.90997365454862 L 14.640000343322754 179.84994082703756 L 18.299999237060547 179.77992542408987 L 21.959999084472656 179.6898990786385 L 25.6200008392334 179.57986179068342 L 29.280000686645508 179.41980477840752 L 32.939998626708984 179.2297389843145 L 36.599998474121094 178.97965562658723 L 40.2599983215332 178.66955470522572 L 43.91999816894531 178.2894231170397 L 47.58000183105469 177.80926734408882 L 51.2400016784668 177.20906117999266 L 54.900001525878906 176.48881988862797 L 58.560001373291016 175.60853684886422 L 62.220001220703125 174.53817275113065 L 65.87999725341797 173.2677602838674 L 69.54000091552734 171.7472491950001 L 73.19999694824219 169.95664380590185 L 76.86000061035156 167.85595275931885 L 80.5199966430664 165.40513890636697 L 84.18000030517578 162.59418914385594 L 87.83999633789062 159.3631164359051 L 91.5 155.69189457613402 L 95.16000366210938 151.55051478272551 L 98.81999969482422 146.92897921636614 L 102.4800033569336 141.797263831362 L 106.13999938964844 136.15538389158985 L 109.80000305175781 129.9933262938595 L 113.45999908447266 123.34111508386484 L 117.12000274658203 116.20873283704252 L 120.77999877929688 108.64621454159017 L 124.44000244140625 100.69356681863835 L 128.10000610351562 92.4107995998829 L 131.75999450683594 83.88796212659045 L 135.4199981689453 75.21507311227396 L 139.0800018310547 66.4821589023848 L 142.74000549316406 57.8092698880683 L 146.39999389648438 49.306435725341125 L 150.05999755859375 41.11370248397547 L 153.72000122070312 33.34111508386483 L 157.3800048828125 26.128710054858374 L 161.0399932861328 19.59653206414763 L 164.6999969482422 13.844614836420424 L 168.36000061035156 8.982993751647227 L 172.02000427246094 5.111703965504317 L 175.67999267578125 2.2907635186220996 L 179.33999633789062 0.5801933732324007 L 183 0 L 186.66000366210938 0.5801933732324007 L 190.32000732421875 2.2907635186220996 L 193.97999572753906 5.111703965504317 L 197.63999938964844 8.982993751647227 L 201.3000030517578 13.844614836420424 L 204.9600067138672 19.59653206414763 L 208.6199951171875 26.128710054858374 L 212.27999877929688 33.34111508386483 L 215.94000244140625 41.11370248397547 L 219.60000610351562 49.306435725341125 L 223.25999450683594 57.8092698880683 L 226.9199981689453 66.4821589023848 L 230.5800018310547 75.21507311227396 L 234.24000549316406 83.88796212659045 L 237.89999389648438 92.4107995998829 L 241.55999755859375 100.69356681863835 L 245.22000122070312 108.64621454159017 L 248.8800048828125 116.20873283704252 L 252.5399932861328 123.34111508386484 L 256.20001220703125 129.9933262938595 L 259.8599853515625 136.15538389158985 L 263.5199890136719 141.797263831362 L 267.17999267578125 146.92897921636614 L 270.8399963378906 151.55051478272551 L 274.5 155.69189457613402 L 278.1600036621094 159.3631164359051 L 281.82000732421875 162.59418914385594 L 285.4800109863281 165.40513890636697 L 289.1400146484375 167.85595275931885 L 292.79998779296875 169.95664380590185 L 296.4599914550781 171.7472491950001 L 300.1199951171875 173.2677602838674 L 303.7799987792969 174.53817275113065 L 307.44000244140625 175.60853684886422 L 311.1000061035156 176.48881988862797 L 314.760009765625 177.20906117999266 L 318.4200134277344 177.80926734408882 L 322.0799865722656 178.2894231170397 L 325.739990234375 178.66955470522572 L 329.3999938964844 178.97965562658723 L 333.05999755859375 179.2297389843145 L 336.7200012207031 179.41980477840752 L 340.3800048828125 179.57986179068342 L 344.0400085449219 179.6898990786385 L 347.70001220703125 179.77992542408987 L 351.3599853515625 179.84994082703756 L 355.0199890136719 179.90997365454862 L 358.67999267578125 179.9499802756792 L 362.3399963378906 179.9799890574963 L 366 180"
                                    }
                                }
                            }
                            Shape {
                                id: observed_statistic

                                height: 109
                                width: 1

                                anchors.left: parent.left
                                anchors.leftMargin: 268.75
                                anchors.top: parent.top
                                anchors.topMargin: 97

                                ShapePath {
                                    id: observed_statistic_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#83a598"
                                    strokeWidth: 1.50

                                    PathSvg {
                                        id: observed_statistic_ShapePath0_PathSvg0

                                        path: "M 0 0 L 0 109"
                                    }
                                }
                            }
                            Shape {
                                id: mirrored_statistic

                                height: 109
                                width: 1

                                anchors.left: parent.left
                                anchors.leftMargin: 177.25
                                anchors.top: parent.top
                                anchors.topMargin: 97

                                ShapePath {
                                    id: mirrored_statistic_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#458588"
                                    strokeWidth: 1

                                    PathSvg {
                                        id: mirrored_statistic_ShapePath0_PathSvg0

                                        path: "M 0 0 L 0 109"
                                    }
                                }
                            }
                            Shape {
                                id: null_mean_reference

                                height: 180
                                width: 1

                                anchors.left: parent.left
                                anchors.leftMargin: 223
                                anchors.top: parent.top
                                anchors.topMargin: 26

                                ShapePath {
                                    id: null_mean_reference_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#928374"
                                    strokeWidth: 1

                                    PathSvg {
                                        id: null_mean_reference_ShapePath0_PathSvg0

                                        path: "M 0 0 L 0 180"
                                    }
                                }
                            }
                            Shape {
                                id: upper_probability_tail

                                height: 109.18
                                width: 137.25

                                anchors.left: parent.left
                                anchors.leftMargin: 268.75
                                anchors.top: parent.top
                                anchors.topMargin: 96.82

                                ShapePath {
                                    id: upper_probability_tail_ShapePath0

                                    fillColor: "#66458588"
                                    fillRule: ShapePath.WindingFill
                                    joinStyle: ShapePath.MiterJoin
                                    strokeColor: "#00000000"
                                    strokeStyle: ShapePath.SolidLine
                                    strokeWidth: 1

                                    PathSvg {
                                        id: upper_probability_tail_ShapePath0_PathSvg0

                                        path: "M 0 0 L 1.715999960899353 4.0920000076293945 L 3.430999994277954 8.17300033569336 L 5.146999835968018 12.232000350952148 L 6.861999988555908 16.257999420166016 L 8.57800006866455 20.243000030517578 L 10.293999671936035 24.176000595092773 L 12.008999824523926 28.049999237060547 L 13.725000381469727 31.854999542236328 L 15.440999984741211 35.58599853515625 L 17.1560001373291 39.23500061035156 L 18.871999740600586 42.797000885009766 L 20.586999893188477 46.26499938964844 L 22.30299949645996 49.637001037597656 L 24.018999099731445 52.90599822998047 L 25.733999252319336 56.07099914550781 L 27.450000762939453 59.12900161743164 L 29.166000366210938 62.07600021362305 L 30.881000518798828 64.91300201416016 L 32.59700012207031 67.63700103759766 L 34.3129997253418 70.24800109863281 L 36.02799987792969 72.74600219726562 L 37.74399948120117 75.13200378417969 L 39.45899963378906 77.40599822998047 L 41.17499923706055 79.56999969482422 L 42.89099884033203 81.625 L 44.60599899291992 83.5739974975586 L 46.321998596191406 85.41799926757812 L 48.0369987487793 87.16100311279297 L 49.75299835205078 88.80400085449219 L 51.46900177001953 90.35099792480469 L 53.183998107910156 91.80500030517578 L 54.900001525878906 93.16999816894531 L 56.61600112915039 94.4469985961914 L 58.33100128173828 95.64199829101562 L 60.047000885009766 96.75800323486328 L 61.76300048828125 97.7969970703125 L 63.47800064086914 98.76399993896484 L 65.19400024414062 99.66300201416016 L 66.90899658203125 100.49600219726562 L 68.625 101.26699829101562 L 70.34100341796875 101.9800033569336 L 72.05599975585938 102.63700103759766 L 73.77200317382812 103.24299621582031 L 75.48699951171875 103.8010025024414 L 77.2030029296875 104.31300354003906 L 78.91899871826172 104.78199768066406 L 80.63400268554688 105.21199798583984 L 82.3499984741211 105.60399627685547 L 84.06600189208984 105.96199798583984 L 85.78099822998047 106.28900146484375 L 87.49700164794922 106.58599853515625 L 89.21299743652344 106.8550033569336 L 90.9280014038086 107.0999984741211 L 92.64399719238281 107.32099914550781 L 94.35900115966797 107.52100372314453 L 96.07499694824219 107.7020034790039 L 97.79100036621094 107.86399841308594 L 99.50599670410156 108.01100158691406 L 101.22200012207031 108.14199829101562 L 102.93800354003906 108.26000213623047 L 104.65299987792969 108.36599731445312 L 106.36900329589844 108.45999908447266 L 108.08399963378906 108.54399871826172 L 109.80000305175781 108.62000274658203 L 111.51599884033203 108.68599700927734 L 113.23100280761719 108.74600219726562 L 114.9469985961914 108.79900360107422 L 116.66200256347656 108.84500122070312 L 118.37799835205078 108.88700103759766 L 120.09400177001953 108.9229965209961 L 121.80899810791016 108.95500183105469 L 123.5250015258789 108.98400115966797 L 125.24099731445312 109.00900268554688 L 126.95600128173828 109.03099822998047 L 128.6719970703125 109.05000305175781 L 130.38800048828125 109.06700134277344 L 132.10299682617188 109.08100128173828 L 133.81900024414062 109.09400177001953 L 135.53399658203125 109.1050033569336 L 137.25 109.11499786376953 L 137.25 109.1760025024414 L 0 109.1760025024414 L 0 0 Z"
                                    }
                                }
                            }
                            Shape {
                                id: lower_probability_tail

                                height: 109.18
                                width: 137.25

                                anchors.left: parent.left
                                anchors.leftMargin: 40
                                anchors.top: parent.top
                                anchors.topMargin: 96.82

                                ShapePath {
                                    id: lower_probability_tail_ShapePath0

                                    fillColor: "#66458588"
                                    fillRule: ShapePath.WindingFill
                                    joinStyle: ShapePath.MiterJoin
                                    strokeColor: "#00000000"
                                    strokeStyle: ShapePath.SolidLine
                                    strokeWidth: 1

                                    PathSvg {
                                        id: lower_probability_tail_ShapePath0_PathSvg0

                                        path: "M 0 109.11499786376953 L 1.715999960899353 109.1050033569336 L 3.430999994277954 109.09400177001953 L 5.146999835968018 109.08100128173828 L 6.861999988555908 109.06700134277344 L 8.57800006866455 109.05000305175781 L 10.293999671936035 109.03099822998047 L 12.008999824523926 109.00900268554688 L 13.725000381469727 108.98400115966797 L 15.440999984741211 108.95500183105469 L 17.1560001373291 108.9229965209961 L 18.871999740600586 108.88700103759766 L 20.58799934387207 108.84500122070312 L 22.30299949645996 108.79900360107422 L 24.018999099731445 108.74600219726562 L 25.733999252319336 108.68599700927734 L 27.450000762939453 108.62000274658203 L 29.166000366210938 108.54399871826172 L 30.881000518798828 108.45999908447266 L 32.59700012207031 108.36599731445312 L 34.3129997253418 108.26000213623047 L 36.02799987792969 108.14199829101562 L 37.74399948120117 108.01100158691406 L 39.45899963378906 107.86399841308594 L 41.17499923706055 107.7020034790039 L 42.89099884033203 107.52100372314453 L 44.60599899291992 107.32099914550781 L 46.321998596191406 107.0999984741211 L 48.0369987487793 106.8550033569336 L 49.75299835205078 106.58599853515625 L 51.46900177001953 106.28900146484375 L 53.183998107910156 105.96199798583984 L 54.900001525878906 105.60399627685547 L 56.61600112915039 105.21199798583984 L 58.33100128173828 104.78199768066406 L 60.047000885009766 104.31300354003906 L 61.76300048828125 103.8010025024414 L 63.47800064086914 103.24299621582031 L 65.19400024414062 102.63700103759766 L 66.90899658203125 101.9800033569336 L 68.625 101.26699829101562 L 70.34100341796875 100.49600219726562 L 72.05599975585938 99.66300201416016 L 73.77200317382812 98.76399993896484 L 75.48699951171875 97.7969970703125 L 77.2030029296875 96.75800323486328 L 78.91899871826172 95.64199829101562 L 80.63400268554688 94.4469985961914 L 82.3499984741211 93.16999816894531 L 84.06600189208984 91.80500030517578 L 85.78099822998047 90.35099792480469 L 87.49700164794922 88.80400085449219 L 89.21299743652344 87.16100311279297 L 90.9280014038086 85.41799926757812 L 92.64399719238281 83.5739974975586 L 94.35900115966797 81.625 L 96.07499694824219 79.56999969482422 L 97.79100036621094 77.40599822998047 L 99.50599670410156 75.13200378417969 L 101.22200012207031 72.74600219726562 L 102.93800354003906 70.24800109863281 L 104.65299987792969 67.63700103759766 L 106.36900329589844 64.91300201416016 L 108.08399963378906 62.07600021362305 L 109.80000305175781 59.12900161743164 L 111.51599884033203 56.07099914550781 L 113.23100280761719 52.90599822998047 L 114.9469985961914 49.637001037597656 L 116.66200256347656 46.26499938964844 L 118.37799835205078 42.797000885009766 L 120.09400177001953 39.23500061035156 L 121.80899810791016 35.58599853515625 L 123.5250015258789 31.854999542236328 L 125.24099731445312 28.049999237060547 L 126.95600128173828 24.176000595092773 L 128.6719970703125 20.243000030517578 L 130.38800048828125 16.257999420166016 L 132.10299682617188 12.232000350952148 L 133.81900024414062 8.17300033569336 L 135.53399658203125 4.0920000076293945 L 137.25 0 L 137.25 109.1760025024414 L 0 109.1760025024414 L 0 109.11499786376953 Z"
                                    }
                                }
                            }
                            Text {
                                id: sample_mean_tick

                                height: 13
                                width: 23

                                anchors.left: parent.left
                                anchors.leftMargin: 395
                                anchors.top: parent.top
                                anchors.topMargin: 215

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignHCenter
                                text: qsTr("58")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: vertical_gridline

                                height: 180
                                width: 1

                                anchors.left: parent.left
                                anchors.leftMargin: 406
                                anchors.top: parent.top
                                anchors.topMargin: 26

                                color: "#3c4241"
                            }
                            Text {
                                id: sample_mean_tick_1

                                height: 13
                                width: 23

                                anchors.left: parent.left
                                anchors.leftMargin: 303.50
                                anchors.top: parent.top
                                anchors.topMargin: 215

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignHCenter
                                text: qsTr("54")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: vertical_gridline_1

                                height: 180
                                width: 1

                                anchors.left: parent.left
                                anchors.leftMargin: 314.50
                                anchors.top: parent.top
                                anchors.topMargin: 26

                                color: "#3c4241"
                            }
                            Text {
                                id: sample_mean_tick_2

                                height: 13
                                width: 23

                                anchors.left: parent.left
                                anchors.leftMargin: 212
                                anchors.top: parent.top
                                anchors.topMargin: 215

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignHCenter
                                text: qsTr("50")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: vertical_gridline_2

                                height: 180
                                width: 1

                                anchors.left: parent.left
                                anchors.leftMargin: 223
                                anchors.top: parent.top
                                anchors.topMargin: 26

                                color: "#3c4241"
                            }
                            Text {
                                id: sample_mean_tick_3

                                height: 13
                                width: 23

                                anchors.left: parent.left
                                anchors.leftMargin: 120.50
                                anchors.top: parent.top
                                anchors.topMargin: 215

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignHCenter
                                text: qsTr("46")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: vertical_gridline_3

                                height: 180
                                width: 1

                                anchors.left: parent.left
                                anchors.leftMargin: 131.50
                                anchors.top: parent.top
                                anchors.topMargin: 26

                                color: "#3c4241"
                            }
                            Text {
                                id: sample_mean_tick_4

                                height: 13
                                width: 23

                                anchors.left: parent.left
                                anchors.leftMargin: 29
                                anchors.top: parent.top
                                anchors.topMargin: 215

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignHCenter
                                text: qsTr("42")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: vertical_gridline_4

                                height: 180
                                width: 1

                                anchors.left: parent.left
                                anchors.leftMargin: 40
                                anchors.top: parent.top
                                anchors.topMargin: 26

                                color: "#3c4241"
                            }
                            Text {
                                id: density_tick

                                height: 12
                                width: 29

                                anchors.left: parent.left
                                anchors.leftMargin: 7
                                anchors.top: parent.top
                                anchors.topMargin: 21

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignRight
                                text: qsTr("0.20")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: horizontal_gridline

                                height: 1
                                width: 366

                                anchors.left: parent.left
                                anchors.leftMargin: 40
                                anchors.top: parent.top
                                anchors.topMargin: 26

                                color: "#3c4241"
                            }
                            Text {
                                id: density_tick_1

                                height: 12
                                width: 29

                                anchors.left: parent.left
                                anchors.leftMargin: 7
                                anchors.top: parent.top
                                anchors.topMargin: 66

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignRight
                                text: qsTr("0.15")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: horizontal_gridline_1

                                height: 1
                                width: 366

                                anchors.left: parent.left
                                anchors.leftMargin: 40
                                anchors.top: parent.top
                                anchors.topMargin: 71

                                color: "#3c4241"
                            }
                            Text {
                                id: density_tick_2

                                height: 12
                                width: 29

                                anchors.left: parent.left
                                anchors.leftMargin: 7
                                anchors.top: parent.top
                                anchors.topMargin: 111

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignRight
                                text: qsTr("0.10")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: horizontal_gridline_2

                                height: 1
                                width: 366

                                anchors.left: parent.left
                                anchors.leftMargin: 40
                                anchors.top: parent.top
                                anchors.topMargin: 116

                                color: "#3c4241"
                            }
                            Text {
                                id: density_tick_3

                                height: 12
                                width: 29

                                anchors.left: parent.left
                                anchors.leftMargin: 7
                                anchors.top: parent.top
                                anchors.topMargin: 156

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignRight
                                text: qsTr("0.05")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: horizontal_gridline_3

                                height: 1
                                width: 366

                                anchors.left: parent.left
                                anchors.leftMargin: 40
                                anchors.top: parent.top
                                anchors.topMargin: 161

                                color: "#3c4241"
                            }
                            Text {
                                id: density_tick_4

                                height: 12
                                width: 29

                                anchors.left: parent.left
                                anchors.leftMargin: 7
                                anchors.top: parent.top
                                anchors.topMargin: 201

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignRight
                                text: qsTr("0.00")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: horizontal_gridline_4

                                height: 1
                                width: 366

                                anchors.left: parent.left
                                anchors.leftMargin: 40
                                anchors.top: parent.top
                                anchors.topMargin: 206

                                color: "#3c4241"
                            }
                            Text {
                                id: density_axis_title

                                height: 12
                                width: 39

                                anchors.left: parent.left
                                anchors.leftMargin: 9
                                anchors.top: parent.top
                                anchors.topMargin: 7

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Density")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                        Rectangle {
                            id: chart_legend

                            height: 11
                            width: 426

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 358

                            clip: true
                            color: "transparent"

                            Rectangle {
                                id: curve_legend

                                height: 11
                                width: 84

                                anchors.left: parent.left
                                anchors.top: parent.top

                                clip: true
                                color: "transparent"

                                Rectangle {
                                    id: line_sample

                                    height: 2
                                    width: 14

                                    anchors.left: parent.left
                                    anchors.top: parent.top
                                    anchors.topMargin: 4.50

                                    color: "#83a598"
                                }
                                Text {
                                    id: label_15

                                    height: 11
                                    width: 66

                                    anchors.left: parent.left
                                    anchors.leftMargin: 19
                                    anchors.top: parent.top

                                    color: "#bdae93"
                                    font.family: "Inter"
                                    font.pixelSize: 9
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("Normal density")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                            Rectangle {
                                id: tail_legend

                                height: 11
                                width: 117

                                anchors.left: parent.left
                                anchors.leftMargin: 98
                                anchors.top: parent.top

                                clip: true
                                color: "transparent"

                                Rectangle {
                                    id: area_sample

                                    height: 8
                                    width: 10

                                    anchors.left: parent.left
                                    anchors.top: parent.top
                                    anchors.topMargin: 1.50

                                    color: "#458588"
                                    opacity: 0.60
                                }
                                Text {
                                    id: label_16

                                    height: 11
                                    width: 103

                                    anchors.left: parent.left
                                    anchors.leftMargin: 15
                                    anchors.top: parent.top

                                    color: "#bdae93"
                                    font.family: "Inter"
                                    font.pixelSize: 9
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("Two-tailed p-value area")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                        }
                        Rectangle {
                            id: tail_probabilities

                            height: 31
                            width: 426

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 379

                            clip: true
                            color: "#282828"
                            radius: 4

                            Text {
                                id: lower_tail_probability

                                height: 13
                                width: 109

                                anchors.left: parent.left
                                anchors.leftMargin: 9
                                anchors.top: parent.top
                                anchors.topMargin: 9

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("P(X̄ ≤ 48) = 0.1587")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: upper_tail_probability

                                height: 13
                                width: 109

                                anchors.left: parent.left
                                anchors.leftMargin: 309
                                anchors.top: parent.top
                                anchors.topMargin: 9

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("P(X̄ ≥ 52) = 0.1587")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                    }
                    Rectangle {
                        id: analysis_assumptions

                        height: 170
                        width: 454

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 450

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#3c3836"
                        radius: 6

                        Rectangle {
                            id: assumptions_heading

                            height: 15
                            width: 426

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 14

                            clip: true
                            color: "transparent"

                            Text {
                                id: title_3

                                height: 15
                                width: 131

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#ebdbb2"
                                font.family: "Inter"
                                font.pixelSize: 12
                                font.weight: Font.DemiBold
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Model & interpretation")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: test_type

                                height: 12
                                width: 66

                                anchors.left: parent.left
                                anchors.leftMargin: 361
                                anchors.top: parent.top
                                anchors.topMargin: 1.50

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("ONE-SAMPLE Z")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                        Rectangle {
                            id: hypotheses

                            height: 32
                            width: 426

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 41

                            clip: true
                            color: "transparent"

                            Rectangle {
                                id: hypothesis

                                height: 32
                                width: 207

                                anchors.left: parent.left
                                anchors.top: parent.top

                                clip: true
                                color: "#282828"
                                radius: 4

                                Text {
                                    id: expression

                                    height: 16
                                    width: 73

                                    anchors.left: parent.left
                                    anchors.leftMargin: 8
                                    anchors.top: parent.top
                                    anchors.topMargin: 8

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 12
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("H₀: μ = 50")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                            Rectangle {
                                id: hypothesis_1

                                height: 32
                                width: 207

                                anchors.left: parent.left
                                anchors.leftMargin: 219
                                anchors.top: parent.top

                                clip: true
                                color: "#282828"
                                radius: 4

                                Text {
                                    id: expression_1

                                    height: 16
                                    width: 73

                                    anchors.left: parent.left
                                    anchors.leftMargin: 8
                                    anchors.top: parent.top
                                    anchors.topMargin: 8

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 12
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("H₁: μ ≠ 50")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                        }
                        Text {
                            id: assumptions

                            height: 32
                            width: 427

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 85

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            lineHeight: 16
                            lineHeightMode: Text.FixedHeight
                            text: qsTr("Independent random sample from a normal population; known population σ = 10 points. Sample variance s² = 100.")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                        Rectangle {
                            id: interpretation

                            height: 12
                            width: 426

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 129

                            clip: true
                            color: "transparent"

                            Rectangle {
                                id: info

                                height: 12
                                width: 12

                                anchors.left: parent.left
                                anchors.top: parent.top

                                clip: true
                                color: "transparent"

                                Shape {
                                    id: _vector_23

                                    height: 10
                                    width: 10

                                    anchors.bottom: parent.bottom
                                    anchors.bottomMargin: parent.height * 0.083267
                                    anchors.left: parent.left
                                    anchors.leftMargin: parent.width * 0.083333
                                    anchors.right: parent.right
                                    anchors.rightMargin: parent.width * 0.083267
                                    anchors.top: parent.top
                                    anchors.topMargin: parent.height * 0.083333

                                    ShapePath {
                                        id: _vector_23_ShapePath0

                                        fillColor: "#00000000"
                                        strokeColor: "#83a598"
                                        strokeWidth: 1.50

                                        PathSvg {
                                            id: _vector_23_ShapePath0_PathSvg0

                                            path: "M 5.000400066375732 7.000560092926024 L 5.000400066375732 5.000400066375732 M 5.000400066375732 3.000240039825439 L 5.005400580892182 3.000240039825439 M 10.000800132751465 5.000400066375732 C 10.000800132751465 7.762045081595442 7.762045081595442 10.000800132751465 5.000400066375732 10.000800132751465 C 2.238755289593678 10.000800132751465 0 7.762045081595442 0 5.000400066375732 C 0 2.238755289593678 2.238755289593678 0 5.000400066375732 0 C 7.762045081595442 0 10.000800132751465 2.238755289593678 10.000800132751465 5.000400066375732 Z"
                                        }
                                    }
                                }
                            }
                            Text {
                                id: decision

                                height: 12
                                width: 250

                                anchors.left: parent.left
                                anchors.leftMargin: 19
                                anchors.top: parent.top

                                color: "#83a598"
                                font.family: "Inter"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("p > 0.05: insufficient evidence that μ differs from 50.")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                    }
                }
                Rectangle {
                    id: results_and_summary

                    height: 620
                    width: 308

                    anchors.left: parent.left
                    anchors.leftMargin: 738
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: statistical_output

                        height: 438
                        width: 308

                        anchors.left: parent.left
                        anchors.top: parent.top

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#3c3836"
                        radius: 6

                        Rectangle {
                            id: output_heading

                            height: 16
                            width: 284

                            anchors.left: parent.left
                            anchors.leftMargin: 12
                            anchors.top: parent.top
                            anchors.topMargin: 12

                            clip: true
                            color: "transparent"

                            Text {
                                id: title_4

                                height: 16
                                width: 117

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#ebdbb2"
                                font.family: "Inter"
                                font.pixelSize: 13
                                font.weight: Font.DemiBold
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Statistical readout")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Rectangle {
                                id: copy

                                height: 14
                                width: 14

                                anchors.left: parent.left
                                anchors.leftMargin: 270
                                anchors.top: parent.top
                                anchors.topMargin: 1

                                clip: true
                                color: "transparent"

                                Shape {
                                    id: _vector_24

                                    height: 11.67
                                    width: 11.67

                                    anchors.bottom: parent.bottom
                                    anchors.bottomMargin: parent.height * 0.083029
                                    anchors.left: parent.left
                                    anchors.leftMargin: parent.width * 0.083571
                                    anchors.right: parent.right
                                    anchors.rightMargin: parent.width * 0.083029
                                    anchors.top: parent.top
                                    anchors.topMargin: parent.height * 0.083571

                                    ShapePath {
                                        id: _vector_24_ShapePath0

                                        fillColor: "#00000000"
                                        strokeColor: "#928374"
                                        strokeWidth: 1.50

                                        PathSvg {
                                            id: _vector_24_ShapePath0_PathSvg0

                                            path: "M 1.1667600631713868 8.167320442199708 C 0.5250420145182603 8.167320442199708 0 7.642278427681448 0 7.000560379028321 L 0 1.1667600631713868 C 0 0.5250420145182603 0.5250420145182603 0 1.1667600631713868 0 L 7.000560379028321 0 C 7.642278427681448 0 8.167320442199708 0.5250420145182603 8.167320442199708 1.1667600631713868 M 4.667040252685547 3.5002801895141604 L 10.50084056854248 3.5002801895141604 C 11.145224320491161 3.5002801895141604 11.667600631713867 4.022656431192548 11.667600631713867 4.667040252685547 L 11.667600631713867 10.50084056854248 C 11.667600631713867 11.145224320491161 11.145224320491161 11.667600631713867 10.50084056854248 11.667600631713867 L 4.667040252685547 11.667600631713867 C 4.022656431192548 11.667600631713867 3.5002801895141604 11.145224320491161 3.5002801895141604 10.50084056854248 L 3.5002801895141604 4.667040252685547 C 3.5002801895141604 4.022656431192548 4.022656431192548 3.5002801895141604 4.667040252685547 3.5002801895141604 Z"
                                        }
                                    }
                                }
                            }
                        }
                        Image {
                            id: blue_LCD_readout

                            anchors.left: parent.left
                            anchors.leftMargin: 12
                            anchors.top: parent.top
                            anchors.topMargin: 38

                            clip: true
                            source: Qt.resolvedUrl("assets/blue_LCD_readout_1.png")
                        }
                        Rectangle {
                            id: decision_register

                            height: 13
                            width: 284

                            anchors.left: parent.left
                            anchors.leftMargin: 12
                            anchors.top: parent.top
                            anchors.topMargin: 329

                            clip: true
                            color: "transparent"

                            Text {
                                id: decision_label

                                height: 12
                                width: 99

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 0.50

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("DECISION @ α = .05")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: decision_1

                                height: 13
                                width: 103

                                anchors.left: parent.left
                                anchors.leftMargin: 182
                                anchors.top: parent.top

                                color: "#83a598"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("FAIL TO REJECT H₀")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                        Image {
                            id: interval_interpretation

                            anchors.left: parent.left
                            anchors.leftMargin: 12
                            anchors.top: parent.top
                            anchors.topMargin: 352

                            clip: true
                            source: Qt.resolvedUrl("assets/interval_interpretation.svg")

                            Rectangle {
                                id: effect_and_precision

                                height: 34
                                width: 284

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 12

                                clip: true
                                color: "transparent"

                                Rectangle {
                                    id: observed_difference

                                    height: 34
                                    width: 136

                                    anchors.left: parent.left
                                    anchors.top: parent.top

                                    clip: true
                                    color: "transparent"

                                    Text {
                                        id: label_17

                                        height: 11
                                        width: 80

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#928374"
                                        font.family: "Inter"
                                        font.pixelSize: 9
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("Difference from μ₀")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                    Text {
                                        id: value_8

                                        height: 18
                                        width: 77

                                        anchors.left: parent.left
                                        anchors.top: parent.top
                                        anchors.topMargin: 16

                                        color: "#ebdbb2"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 14
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("+2.00 pts")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                }
                                Rectangle {
                                    id: margin_of_error

                                    height: 34
                                    width: 136

                                    anchors.left: parent.left
                                    anchors.leftMargin: 148
                                    anchors.top: parent.top

                                    clip: true
                                    color: "transparent"

                                    Text {
                                        id: label_18

                                        height: 11
                                        width: 65

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#928374"
                                        font.family: "Inter"
                                        font.pixelSize: 9
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("Margin of error")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                    Text {
                                        id: value_9

                                        height: 18
                                        width: 77

                                        anchors.left: parent.left
                                        anchors.top: parent.top
                                        anchors.topMargin: 16

                                        color: "#ebdbb2"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 14
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("±3.92 pts")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                }
                            }
                            Text {
                                id: interval_conclusion

                                height: 12
                                width: 285

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 56

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Null mean 50 lies inside the 95% interval.")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                        }
                    }
                    Rectangle {
                        id: dataset_summary

                        height: 170
                        width: 308

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 450

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#3c3836"
                        radius: 6

                        Rectangle {
                            id: summary_heading

                            height: 15
                            width: 280

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 14

                            clip: true
                            color: "transparent"

                            Text {
                                id: title_5

                                height: 15
                                width: 102

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#ebdbb2"
                                font.family: "Inter"
                                font.pixelSize: 12
                                font.weight: Font.DemiBold
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Sample summary")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: sample_count

                                height: 12
                                width: 34

                                anchors.left: parent.left
                                anchors.leftMargin: 247
                                anchors.top: parent.top
                                anchors.topMargin: 1.50

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("n = 25")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                        Rectangle {
                            id: summary_metrics

                            height: 74
                            width: 280

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 39

                            clip: true
                            color: "transparent"

                            Rectangle {
                                id: summary_metric

                                height: 20
                                width: 280

                                anchors.left: parent.left
                                anchors.top: parent.top

                                clip: true
                                color: "transparent"

                                Rectangle {
                                    id: metric_label

                                    height: 14
                                    width: 41

                                    anchors.left: parent.left
                                    anchors.top: parent.top
                                    anchors.topMargin: 4

                                    clip: true
                                    color: "transparent"

                                    Text {
                                        id: label_19

                                        height: 13
                                        width: 30

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#bdae93"
                                        font.family: "Inter"
                                        font.pixelSize: 11
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("Mean")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                    Text {
                                        id: symbol

                                        height: 13
                                        width: 7

                                        anchors.left: parent.left
                                        anchors.leftMargin: 35
                                        anchors.top: parent.top
                                        anchors.topMargin: 1

                                        color: "#928374"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 10
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("x̄")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                }
                                Text {
                                    id: value_10

                                    height: 20
                                    width: 46

                                    anchors.left: parent.left
                                    anchors.leftMargin: 235
                                    anchors.top: parent.top

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 15
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("52.00")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                            Rectangle {
                                id: summary_metric_1

                                height: 20
                                width: 280

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 27

                                clip: true
                                color: "transparent"

                                Rectangle {
                                    id: metric_label_1

                                    height: 14
                                    width: 63

                                    anchors.left: parent.left
                                    anchors.top: parent.top
                                    anchors.topMargin: 4

                                    clip: true
                                    color: "transparent"

                                    Text {
                                        id: label_20

                                        height: 13
                                        width: 46

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#bdae93"
                                        font.family: "Inter"
                                        font.pixelSize: 11
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("Variance")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                    Text {
                                        id: symbol_1

                                        height: 13
                                        width: 13

                                        anchors.left: parent.left
                                        anchors.leftMargin: 51
                                        anchors.top: parent.top
                                        anchors.topMargin: 1

                                        color: "#928374"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 10
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("s²")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                }
                                Text {
                                    id: value_11

                                    height: 20
                                    width: 55

                                    anchors.left: parent.left
                                    anchors.leftMargin: 226
                                    anchors.top: parent.top

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 15
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("100.00")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                            Rectangle {
                                id: summary_metric_2

                                height: 20
                                width: 280

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 54

                                clip: true
                                color: "transparent"

                                Rectangle {
                                    id: metric_label_2

                                    height: 14
                                    width: 41

                                    anchors.left: parent.left
                                    anchors.top: parent.top
                                    anchors.topMargin: 4

                                    clip: true
                                    color: "transparent"

                                    Text {
                                        id: label_21

                                        height: 13
                                        width: 24

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#bdae93"
                                        font.family: "Inter"
                                        font.pixelSize: 11
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("Sum")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                    Text {
                                        id: symbol_2

                                        height: 13
                                        width: 13

                                        anchors.left: parent.left
                                        anchors.leftMargin: 29
                                        anchors.top: parent.top
                                        anchors.topMargin: 1

                                        color: "#928374"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 10
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("Σx")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                }
                                Text {
                                    id: value_12

                                    height: 20
                                    width: 73

                                    anchors.left: parent.left
                                    anchors.leftMargin: 208
                                    anchors.top: parent.top

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 15
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("1,300.00")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                        }
                        Rectangle {
                            id: divider_1

                            height: 1
                            width: 280

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 123

                            color: "#504945"
                        }
                        Text {
                            id: variance_convention

                            height: 12
                            width: 281

                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.top: parent.top
                            anchors.topMargin: 134

                            color: "#928374"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 9
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("s² = Σ(x − x̄)² / (n − 1) · points²")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                    }
                }
            }
        }
    }
    Image {
        id: status_bar

        anchors.left: parent.left
        anchors.top: parent.top
        anchors.topMargin: 774

        clip: true
        source: Qt.resolvedUrl("assets/status_bar.svg")

        Rectangle {
            id: engine_status

            height: 12
            width: 383

            anchors.left: parent.left
            anchors.leftMargin: 12
            anchors.top: parent.top
            anchors.topMargin: 7

            clip: true
            color: "transparent"

            Rectangle {
                id: ready_indicator

                height: 5
                width: 5

                anchors.left: parent.left
                anchors.top: parent.top
                anchors.topMargin: 3.50

                color: "#83a598"
                radius: 1
            }
            Text {
                id: ready

                height: 12
                width: 28

                anchors.left: parent.left
                anchors.leftMargin: 13
                anchors.top: parent.top

                color: "#bdae93"
                font.family: "JetBrains Mono"
                font.pixelSize: 9
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                text: qsTr("Ready")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
            }
            Text {
                id: status_details

                height: 12
                width: 336

                anchors.left: parent.left
                anchors.leftMargin: 48
                anchors.top: parent.top

                color: "#928374"
                font.family: "JetBrains Mono"
                font.pixelSize: 9
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                text: qsTr("│  25 valid observations  │  0 missing  │  Calculation: 0.8 ms")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
            }
        }
        Text {
            id: engine_version

            height: 12
            width: 223

            anchors.left: parent.left
            anchors.leftMargin: 1046
            anchors.top: parent.top
            anchors.topMargin: 7

            color: "#928374"
            font.family: "JetBrains Mono"
            font.pixelSize: 9
            font.weight: Font.Normal
            horizontalAlignment: Text.AlignLeft
            text: qsTr("DOUBLE PRECISION  •  Qt Charts  •  v1.4.0")
            textFormat: Text.PlainText
            verticalAlignment: Text.AlignTop
        }
    }
}