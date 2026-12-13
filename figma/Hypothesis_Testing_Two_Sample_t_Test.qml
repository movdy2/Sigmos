import QtQuick
import QtQuick.Shapes

Rectangle {
    id: hypothesis_Testing_Two_Sample_t_Test

    height: 800
    width: 1280

    clip: true
    color: "#282828"

    Image {
        id: window_title_bar

        anchors.left: parent.left
        anchors.top: parent.top

        clip: true
        source: Qt.resolvedUrl("assets/window_title_bar_2.svg")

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
        source: Qt.resolvedUrl("assets/menu_bar_2.svg")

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
            source: Qt.resolvedUrl("assets/navigation_sidebar_2.svg")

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

                    border.color: "#00000000"
                    clip: true
                    color: "#00000000"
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
                                strokeColor: "#928374"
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

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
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

                            color: "#928374"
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

                    border.color: "#458588"
                    border.width: 1
                    clip: true
                    color: "#344547"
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
                                strokeColor: "#83a598"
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

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.DemiBold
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

                            color: "#83a598"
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
                            text: qsTr("Two-sample t · Welch")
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
                            text: qsTr("Today, 14:40")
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

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("One-sample t-test")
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
                            text: qsTr("Today, 14:36")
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
            id: hypothesis_testing_workspace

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
                    width: 292

                    anchors.left: parent.left
                    anchors.leftMargin: 16
                    anchors.top: parent.top
                    anchors.topMargin: 16

                    clip: true
                    color: "transparent"

                    Text {
                        id: location

                        height: 12
                        width: 208

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#928374"
                        font.family: "JetBrains Mono"
                        font.letterSpacing: 0.07
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("HYPOTHESIS TESTING / TWO-SAMPLE T-TEST")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Rectangle {
                        id: title_and_status

                        height: 27
                        width: 292

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 19

                        clip: true
                        color: "transparent"

                        Text {
                            id: title

                            height: 27
                            width: 204

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.letterSpacing: -0.11
                            font.pixelSize: 22
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Two-Sample t-Test")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                        Rectangle {
                            id: status_badge

                            height: 20
                            width: 77

                            anchors.left: parent.left
                            anchors.leftMargin: 215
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
                    id: test_mode_switch

                    height: 28
                    width: 326

                    anchors.left: parent.left
                    anchors.leftMargin: 419
                    anchors.top: parent.top
                    anchors.topMargin: 25

                    border.color: "#504945"
                    border.width: 1
                    clip: true
                    color: "#242424"
                    radius: 4

                    Rectangle {
                        id: test_mode

                        height: 24
                        width: 105.33

                        anchors.left: parent.left
                        anchors.leftMargin: 2
                        anchors.top: parent.top
                        anchors.topMargin: 2

                        clip: true
                        color: "transparent"
                        radius: 3

                        Text {
                            id: label

                            height: 12
                            width: 69

                            anchors.left: parent.left
                            anchors.leftMargin: 18.67
                            anchors.top: parent.top
                            anchors.topMargin: 6

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("One-Sample Z")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Rectangle {
                        id: test_mode_1

                        height: 24
                        width: 105.33

                        anchors.left: parent.left
                        anchors.leftMargin: 109.33
                        anchors.top: parent.top
                        anchors.topMargin: 2

                        clip: true
                        color: "transparent"
                        radius: 3

                        Text {
                            id: label_1

                            height: 12
                            width: 67

                            anchors.left: parent.left
                            anchors.leftMargin: 19.67
                            anchors.top: parent.top
                            anchors.topMargin: 6

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("One-Sample t")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Rectangle {
                        id: selected_test_mode

                        height: 24
                        width: 107.33

                        anchors.left: parent.left
                        anchors.leftMargin: 216.67
                        anchors.top: parent.top
                        anchors.topMargin: 2

                        border.color: "#458588"
                        border.width: 1
                        clip: true
                        color: "#344547"
                        radius: 3

                        Text {
                            id: label_2

                            height: 12
                            width: 69

                            anchors.left: parent.left
                            anchors.leftMargin: 19.67
                            anchors.top: parent.top
                            anchors.topMargin: 6

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Two-Sample t")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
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
                            id: label_3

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
                            id: label_4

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
                                width: 139

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#ebdbb2"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Two independent samples")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: metadata

                                height: 11
                                width: 113

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 17

                                color: "#928374"
                                font.family: "Inter"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("A: 25 values · B: 20 values")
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
                                id: label_5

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
                                id: label_6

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
                            id: label_7

                            height: 13
                            width: 217

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Test method")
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
                                width: 151

                                anchors.left: parent.left
                                anchors.leftMargin: 10
                                anchors.top: parent.top
                                anchors.topMargin: 8.50

                                color: "#ebdbb2"
                                font.family: "Inter"
                                font.pixelSize: 12
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Welch (unequal variances)")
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
                        id: sample_A_inputs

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
                            width: 66.67

                            anchors.left: parent.left
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_8

                                height: 13
                                width: 68

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("A mean x̄")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_1

                                height: 32
                                width: 66.67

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
                            width: 66.67

                            anchors.left: parent.left
                            anchors.leftMargin: 74.67
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_9

                                height: 13
                                width: 68

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("A SD s")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_2

                                height: 32
                                width: 66.67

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
                            id: input_field_3

                            height: 51
                            width: 66.67

                            anchors.left: parent.left
                            anchors.leftMargin: 149.33
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_10

                                height: 13
                                width: 68

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("A size n")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_3

                                height: 32
                                width: 66.67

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
                        id: sample_B_inputs

                        height: 51
                        width: 216

                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.top: parent.top
                        anchors.topMargin: 264

                        clip: true
                        color: "transparent"

                        Rectangle {
                            id: input_field_4

                            height: 51
                            width: 66.67

                            anchors.left: parent.left
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_11

                                height: 13
                                width: 68

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("B mean x̄")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_4

                                height: 32
                                width: 66.67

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
                                    text: qsTr("45.00")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                        }
                        Rectangle {
                            id: input_field_5

                            height: 51
                            width: 66.67

                            anchors.left: parent.left
                            anchors.leftMargin: 74.67
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_12

                                height: 13
                                width: 68

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("B SD s")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_5

                                height: 32
                                width: 66.67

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
                                    text: qsTr("8.00")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                        }
                        Rectangle {
                            id: input_field_6

                            height: 51
                            width: 66.67

                            anchors.left: parent.left
                            anchors.leftMargin: 149.33
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_13

                                height: 13
                                width: 68

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "Inter"
                                font.pixelSize: 11
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("B size n")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
                            }
                            Rectangle {
                                id: control_6

                                height: 32
                                width: 66.67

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
                                    text: qsTr("20")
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
                            id: input_field_7

                            height: 51
                            width: 103

                            anchors.left: parent.left
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_14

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
                                id: control_7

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
                                    id: value_7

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
                            id: input_field_8

                            height: 51
                            width: 103

                            anchors.left: parent.left
                            anchors.leftMargin: 113
                            anchors.top: parent.top

                            clip: true
                            color: "transparent"

                            Text {
                                id: label_15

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
                                id: control_8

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
                                    id: value_8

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
                            id: label_16

                            height: 13
                            width: 133

                            anchors.left: parent.left
                            anchors.leftMargin: 20
                            anchors.top: parent.top
                            anchors.topMargin: 7.50

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 11
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Two-tailed test (μA ≠ μB)")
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
                            id: label_17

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
                        text: qsTr("Illustrative group summaries in points. Welch’s test does not assume equal population variances.")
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
                        source: Qt.resolvedUrl("assets/dataset_validation_2.svg")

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
                                id: label_18

                                height: 12
                                width: 72

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("SAMPLE COUNTS")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: value_9

                                height: 13
                                width: 43

                                anchors.left: parent.left
                                anchors.leftMargin: 174
                                anchors.top: parent.top

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("25 / 20")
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
                                width: 139

                                anchors.left: parent.left
                                anchors.leftMargin: 17
                                anchors.top: parent.top

                                color: "#83a598"
                                font.family: "Inter"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Both sample summaries valid")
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
                                        id: label_19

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
                                width: 229

                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.topMargin: 21

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("T ~ t(df = 42.9988)   •   Welch’s test")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                        }
                        Rectangle {
                            id: student_s_t_distribution_chart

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
                                id: t_axis_tick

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
                                text: qsTr("4")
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
                                id: t_axis_tick_1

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
                                text: qsTr("2")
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
                                id: t_axis_tick_2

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
                                text: qsTr("0")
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
                                id: t_axis_tick_3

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
                                text: qsTr("−2")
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
                                id: t_axis_tick_4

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
                                text: qsTr("−4")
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
                                text: qsTr("0.40")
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
                                text: qsTr("0.30")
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
                                text: qsTr("0.20")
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
                                text: qsTr("0.10")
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
                            Shape {
                                id: lower_probability_tail

                                height: 7.04
                                width: 63.65

                                anchors.left: parent.left
                                anchors.leftMargin: 40
                                anchors.top: parent.top
                                anchors.topMargin: 198.96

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

                                        path: "M 0 6.874000072479248 L 2.2730000019073486 6.8470001220703125 L 4.546000003814697 6.815999984741211 L 6.820000171661377 6.78000020980835 L 9.093000411987305 6.738999843597412 L 11.366000175476074 6.691999912261963 L 13.638999938964844 6.638000011444092 L 15.911999702453613 6.576000213623047 L 18.18600082397461 6.505000114440918 L 20.458999633789062 6.423999786376953 L 22.73200035095215 6.330999851226807 L 25.0049991607666 6.22599983215332 L 27.27899932861328 6.105999946594238 L 29.552000045776367 5.968999862670898 L 31.825000762939453 5.814000129699707 L 34.097999572753906 5.638999938964844 L 36.37099838256836 5.440999984741211 L 38.64500045776367 5.216000080108643 L 40.917999267578125 4.964000225067139 L 43.191001892089844 4.678999900817871 L 45.4640007019043 4.359000205993652 L 47.73699951171875 3.999000072479248 L 50.01100158691406 3.5969998836517334 L 52.284000396728516 3.1459999084472656 L 54.55699920654297 2.6429998874664307 L 56.83000183105469 2.0829999446868896 L 59.10300064086914 1.4589999914169312 L 61.37699890136719 0.7670000195503235 L 63.650001525878906 0 L 63.650001525878906 7.044000148773193 L 0 7.044000148773193 L 0 6.874000072479248 Z"
                                    }
                                }
                            }
                            Shape {
                                id: upper_probability_tail

                                height: 7.04
                                width: 63.65

                                anchors.left: parent.left
                                anchors.leftMargin: 342.35
                                anchors.top: parent.top
                                anchors.topMargin: 198.96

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

                                        path: "M 0 0 L 2.2730000019073486 0.7670000195503235 L 4.546000003814697 1.4589999914169312 L 6.820000171661377 2.0829999446868896 L 9.093000411987305 2.6429998874664307 L 11.366000175476074 3.1459999084472656 L 13.638999938964844 3.5969998836517334 L 15.911999702453613 3.999000072479248 L 18.18600082397461 4.359000205993652 L 20.458999633789062 4.678999900817871 L 22.73200035095215 4.964000225067139 L 25.0049991607666 5.216000080108643 L 27.27899932861328 5.440999984741211 L 29.552000045776367 5.638999938964844 L 31.825000762939453 5.814000129699707 L 34.097999572753906 5.968999862670898 L 36.37099838256836 6.105999946594238 L 38.64500045776367 6.22599983215332 L 40.917999267578125 6.330999851226807 L 43.191001892089844 6.423999786376953 L 45.4640007019043 6.505000114440918 L 47.73699951171875 6.576000213623047 L 50.01100158691406 6.638000011444092 L 52.284000396728516 6.691999912261963 L 54.55699920654297 6.738999843597412 L 56.83000183105469 6.78000020980835 L 59.10300064086914 6.815999984741211 L 61.37699890136719 6.8470001220703125 L 63.650001525878906 6.874000072479248 L 63.650001525878906 7.044000148773193 L 0 7.044000148773193 L 0 0 Z"
                                    }
                                }
                            }
                            Shape {
                                id: null_mean_reference

                                height: 180
                                width: 0

                                anchors.left: parent.left
                                anchors.leftMargin: 223
                                anchors.top: parent.top
                                anchors.topMargin: 26

                                ShapePath {
                                    id: null_mean_reference_ShapePath0

                                    fillColor: "#00000000"
                                    fillRule: ShapePath.WindingFill
                                    strokeColor: "#928374"
                                    strokeWidth: 1

                                    PathSvg {
                                        id: null_mean_reference_ShapePath0_PathSvg0

                                        path: "M 0 0 L 0 180"
                                    }
                                }
                            }
                            Shape {
                                id: mirrored_t_marker

                                height: 32
                                width: 0

                                anchors.left: parent.left
                                anchors.leftMargin: 103.65
                                anchors.top: parent.top
                                anchors.topMargin: 174

                                ShapePath {
                                    id: mirrored_t_marker_ShapePath0

                                    fillColor: "#00000000"
                                    fillRule: ShapePath.WindingFill
                                    strokeColor: "#458588"
                                    strokeWidth: 1

                                    PathSvg {
                                        id: mirrored_t_marker_ShapePath0_PathSvg0

                                        path: "M 0 0 L 0 32"
                                    }
                                }
                            }
                            Shape {
                                id: observed_t_marker

                                height: 32
                                width: 0

                                anchors.left: parent.left
                                anchors.leftMargin: 342.35
                                anchors.top: parent.top
                                anchors.topMargin: 174

                                ShapePath {
                                    id: observed_t_marker_ShapePath0

                                    fillColor: "#00000000"
                                    fillRule: ShapePath.WindingFill
                                    strokeColor: "#83a598"
                                    strokeWidth: 1.50

                                    PathSvg {
                                        id: observed_t_marker_ShapePath0_PathSvg0

                                        path: "M 0 0 L 0 32"
                                    }
                                }
                            }
                            Shape {
                                id: student_s_t_density_curve

                                height: 178.31
                                width: 366

                                anchors.left: parent.left
                                anchors.leftMargin: 40
                                anchors.top: parent.top
                                anchors.topMargin: 27.52

                                ShapePath {
                                    id: student_s_t_density_curve_ShapePath0

                                    fillColor: "#00000000"
                                    fillRule: ShapePath.WindingFill
                                    strokeColor: "#83a598"
                                    strokeWidth: 2.50

                                    PathSvg {
                                        id: student_s_t_density_curve_ShapePath0_PathSvg0

                                        path: "M 0 178.31399536132812 L 2.2869999408721924 178.28700256347656 L 4.574999809265137 178.2550048828125 L 6.861999988555908 178.218994140625 L 9.149999618530273 178.17799377441406 L 11.437999725341797 178.1300048828125 L 13.725000381469727 178.0749969482422 L 16.01300048828125 178.01199340820312 L 18.299999237060547 177.9409942626953 L 20.58799934387207 177.85800170898438 L 22.875 177.76499938964844 L 25.16200065612793 177.65699768066406 L 27.450000762939453 177.53599548339844 L 29.73699951171875 177.39700317382812 L 32.025001525878906 177.24000549316406 L 34.3129997253418 177.06100463867188 L 36.599998474121094 176.85899353027344 L 38.88800048828125 176.63099670410156 L 41.17499923706055 176.3730010986328 L 43.4630012512207 176.08200073242188 L 45.75 175.7550048828125 L 48.0369987487793 175.38800048828125 L 50.32500076293945 174.9770050048828 L 52.61199951171875 174.51600646972656 L 54.900001525878906 174.0019989013672 L 57.1879997253418 173.4290008544922 L 59.474998474121094 172.79100036621094 L 61.76300048828125 172.08200073242188 L 64.05000305175781 171.29600524902344 L 66.33799743652344 170.427001953125 L 68.625 169.46800231933594 L 70.91200256347656 168.41200256347656 L 73.19999694824219 167.25 L 75.48699951171875 165.9759979248047 L 77.7750015258789 164.58200073242188 L 80.06300354003906 163.05999755859375 L 82.3499984741211 161.4029998779297 L 84.63800048828125 159.6020050048828 L 86.92500305175781 157.64999389648438 L 89.21299743652344 155.53900146484375 L 91.5 153.26300048828125 L 93.78700256347656 150.81500244140625 L 96.07499694824219 148.18899536132812 L 98.36299896240234 145.3800048828125 L 100.6500015258789 142.38299560546875 L 102.93800354003906 139.19500732421875 L 105.2249984741211 135.81500244140625 L 107.51200103759766 132.24000549316406 L 109.80000305175781 128.47300720214844 L 112.08799743652344 124.51399993896484 L 114.375 120.36699676513672 L 116.66200256347656 116.03900146484375 L 118.94999694824219 111.53700256347656 L 121.23799896240234 106.87100219726562 L 123.5250015258789 102.0510025024414 L 125.81300354003906 97.09300231933594 L 128.10000610351562 92.01200103759766 L 130.38699340820312 86.82499694824219 L 132.6750030517578 81.55500030517578 L 134.96299743652344 76.22200012207031 L 137.25 70.8499984741211 L 139.53700256347656 65.46700286865234 L 141.8249969482422 60.099998474121094 L 144.11300659179688 54.7760009765625 L 146.39999389648438 49.52799987792969 L 148.68800354003906 44.3849983215332 L 150.97500610351562 39.380001068115234 L 153.26199340820312 34.54499816894531 L 155.5500030517578 29.90999984741211 L 157.83799743652344 25.509000778198242 L 160.125 21.371000289916992 L 162.41200256347656 17.527000427246094 L 164.6999969482422 14.003999710083008 L 166.98800659179688 10.82800006866455 L 169.27499389648438 8.02400016784668 L 171.56300354003906 5.61299991607666 L 173.85000610351562 3.614000082015991 L 176.13800048828125 2.0420000553131104 L 178.4250030517578 0.9110000133514404 L 180.71299743652344 0.2280000001192093 L 183 0 L 185.28700256347656 0.2280000001192093 L 187.5749969482422 0.9110000133514404 L 189.86300659179688 2.0420000553131104 L 192.14999389648438 3.614000082015991 L 194.43800354003906 5.61299991607666 L 196.72500610351562 8.02400016784668 L 199.01199340820312 10.82800006866455 L 201.3000030517578 14.003999710083008 L 203.58799743652344 17.527000427246094 L 205.875 21.371000289916992 L 208.16200256347656 25.509000778198242 L 210.4499969482422 29.90999984741211 L 212.73800659179688 34.54499816894531 L 215.02499389648438 39.380001068115234 L 217.31300354003906 44.3849983215332 L 219.60000610351562 49.52799987792969 L 221.88699340820312 54.7760009765625 L 224.1750030517578 60.099998474121094 L 226.46200561523438 65.46700286865234 L 228.75 70.8499984741211 L 231.03799438476562 76.22200012207031 L 233.3249969482422 81.55500030517578 L 235.61300659179688 86.82499694824219 L 237.89999389648438 92.01200103759766 L 240.18800354003906 97.09300231933594 L 242.47500610351562 102.0510025024414 L 244.76199340820312 106.87100219726562 L 247.0500030517578 111.53700256347656 L 249.33700561523438 116.03900146484375 L 251.625 120.36699676513672 L 253.91299438476562 124.51399993896484 L 256.20001220703125 128.47300720214844 L 258.4880065917969 132.24000549316406 L 260.7749938964844 135.81500244140625 L 263.06298828125 139.19500732421875 L 265.3500061035156 142.38299560546875 L 267.6369934082031 145.3800048828125 L 269.92498779296875 148.18899536132812 L 272.2120056152344 150.81500244140625 L 274.5 153.26300048828125 L 276.7879943847656 155.53900146484375 L 279.07501220703125 157.64999389648438 L 281.3630065917969 159.6020050048828 L 283.6499938964844 161.4029998779297 L 285.93798828125 163.05999755859375 L 288.2250061035156 164.58200073242188 L 290.5119934082031 165.9759979248047 L 292.79998779296875 167.25 L 295.0870056152344 168.41200256347656 L 297.375 169.46800231933594 L 299.6629943847656 170.427001953125 L 301.95001220703125 171.29600524902344 L 304.2380065917969 172.08200073242188 L 306.5249938964844 172.79100036621094 L 308.81298828125 173.4290008544922 L 311.1000061035156 174.0019989013672 L 313.3869934082031 174.51600646972656 L 315.67498779296875 174.9770050048828 L 317.9620056152344 175.38800048828125 L 320.25 175.7550048828125 L 322.5379943847656 176.08200073242188 L 324.82501220703125 176.3730010986328 L 327.1130065917969 176.63099670410156 L 329.3999938964844 176.85899353027344 L 331.68798828125 177.06100463867188 L 333.9750061035156 177.24000549316406 L 336.2619934082031 177.39700317382812 L 338.54998779296875 177.53599548339844 L 340.8370056152344 177.65699768066406 L 343.125 177.76499938964844 L 345.4129943847656 177.85800170898438 L 347.70001220703125 177.9409942626953 L 349.9880065917969 178.01199340820312 L 352.2749938964844 178.0749969482422 L 354.56298828125 178.1300048828125 L 356.8500061035156 178.17799377441406 L 359.1369934082031 178.218994140625 L 361.42498779296875 178.2550048828125 L 363.7120056152344 178.28700256347656 L 366 178.31399536132812"
                                    }
                                }
                            }
                            Rectangle {
                                id: observed_t_callout

                                height: 23
                                width: 74

                                anchors.left: parent.left
                                anchors.leftMargin: 321
                                anchors.top: parent.top
                                anchors.topMargin: 147

                                border.color: "#458588"
                                border.width: 1
                                clip: true
                                color: "#20333b"
                                radius: 4

                                Text {
                                    id: observed_t_value

                                    height: 13
                                    width: 61

                                    anchors.left: parent.left
                                    anchors.leftMargin: 7
                                    anchors.top: parent.top
                                    anchors.topMargin: 5

                                    color: "#83a598"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 10
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("t = 2.6087")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                            Text {
                                id: null_reference_label

                                height: 12
                                width: 28

                                anchors.left: parent.left
                                anchors.leftMargin: 209.50
                                anchors.top: parent.top
                                anchors.topMargin: 8

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("t = 0")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: lower_tail_annotation

                                height: 12
                                width: 18

                                anchors.left: parent.left
                                anchors.leftMargin: 77
                                anchors.top: parent.top
                                anchors.topMargin: 184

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
                                id: upper_tail_annotation

                                height: 12
                                width: 18

                                anchors.left: parent.left
                                anchors.leftMargin: 351
                                anchors.top: parent.top
                                anchors.topMargin: 184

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
                                id: test_statistic_axis_title

                                height: 12
                                width: 169

                                anchors.left: parent.left
                                anchors.leftMargin: 139
                                anchors.top: parent.top
                                anchors.topMargin: 235

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignHCenter
                                text: qsTr("t statistic")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                                wrapMode: Text.Wrap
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
                                width: 99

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
                                    id: label_20

                                    height: 11
                                    width: 81

                                    anchors.left: parent.left
                                    anchors.leftMargin: 19
                                    anchors.top: parent.top

                                    color: "#bdae93"
                                    font.family: "Inter"
                                    font.pixelSize: 9
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("Student’s t density")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                }
                            }
                            Rectangle {
                                id: tail_legend

                                height: 11
                                width: 117

                                anchors.left: parent.left
                                anchors.leftMargin: 113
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
                                    id: label_21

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
                                width: 139

                                anchors.left: parent.left
                                anchors.leftMargin: 9
                                anchors.top: parent.top
                                anchors.topMargin: 9

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("P(T ≤ −2.6087) = 0.0062")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Text {
                                id: upper_tail_probability

                                height: 13
                                width: 133

                                anchors.left: parent.left
                                anchors.leftMargin: 285
                                anchors.top: parent.top
                                anchors.topMargin: 9

                                color: "#bdae93"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("P(T ≥ 2.6087) = 0.0062")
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
                                width: 109

                                anchors.left: parent.left
                                anchors.leftMargin: 318
                                anchors.top: parent.top
                                anchors.topMargin: 1.50

                                color: "#928374"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 9
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("TWO-SAMPLE T · WELCH")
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
                                    width: 109

                                    anchors.left: parent.left
                                    anchors.leftMargin: 8
                                    anchors.top: parent.top
                                    anchors.topMargin: 8

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 12
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("H₀: μA − μB = 0")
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
                                    width: 109

                                    anchors.left: parent.left
                                    anchors.leftMargin: 8
                                    anchors.top: parent.top
                                    anchors.topMargin: 8

                                    color: "#ebdbb2"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 12
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignLeft
                                    text: qsTr("H₁: μA − μB ≠ 0")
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
                            text: qsTr("Independent random samples from approximately normal populations. Welch’s method allows unequal variances.")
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
                                width: 246

                                anchors.left: parent.left
                                anchors.leftMargin: 19
                                anchors.top: parent.top

                                color: "#83a598"
                                font.family: "Inter"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("p < 0.05: evidence that the population means differ.")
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
                            id: lCD_calculation_register

                            anchors.left: parent.left
                            anchors.leftMargin: 12
                            anchors.top: parent.top
                            anchors.topMargin: 38

                            clip: true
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
                                width: 55

                                anchors.left: parent.left
                                anchors.leftMargin: 230
                                anchors.top: parent.top

                                color: "#83a598"
                                font.family: "JetBrains Mono"
                                font.pixelSize: 10
                                font.weight: Font.Normal
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("REJECT H₀")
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
                            source: Qt.resolvedUrl("assets/interval_interpretation_2.svg")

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
                                        id: label_22

                                        height: 11
                                        width: 103

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#928374"
                                        font.family: "Inter"
                                        font.pixelSize: 9
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("Mean difference (A − B)")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                    Text {
                                        id: value_10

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
                                        text: qsTr("+7.00 pts")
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
                                        id: label_23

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
                                        id: value_11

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
                                        text: qsTr("±5.41 pts")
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
                                text: qsTr("Zero lies outside the 95% interval.")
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
                                width: 112

                                anchors.left: parent.left
                                anchors.top: parent.top

                                color: "#ebdbb2"
                                font.family: "Inter"
                                font.pixelSize: 12
                                font.weight: Font.DemiBold
                                horizontalAlignment: Text.AlignLeft
                                text: qsTr("Sample summaries")
                                textFormat: Text.PlainText
                                verticalAlignment: Text.AlignTop
                            }
                            Rectangle {
                                id: sample_columns

                                height: 12
                                width: 124

                                anchors.left: parent.left
                                anchors.leftMargin: 156
                                anchors.top: parent.top
                                anchors.topMargin: 1.50

                                clip: true
                                color: "transparent"

                                Text {
                                    id: sample_count

                                    height: 12
                                    width: 59

                                    anchors.left: parent.left
                                    anchors.top: parent.top

                                    color: "#928374"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 9
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignRight
                                    text: qsTr("SAMPLE A")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                    wrapMode: Text.Wrap
                                }
                                Text {
                                    id: sample_count_1

                                    height: 12
                                    width: 59

                                    anchors.left: parent.left
                                    anchors.leftMargin: 66
                                    anchors.top: parent.top

                                    color: "#928374"
                                    font.family: "JetBrains Mono"
                                    font.pixelSize: 9
                                    font.weight: Font.Normal
                                    horizontalAlignment: Text.AlignRight
                                    text: qsTr("SAMPLE B")
                                    textFormat: Text.PlainText
                                    verticalAlignment: Text.AlignTop
                                    wrapMode: Text.Wrap
                                }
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

                                    color: "transparent"

                                    Text {
                                        id: label_24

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
                                Rectangle {
                                    id: means_by_sample

                                    height: 20
                                    width: 124

                                    anchors.left: parent.left
                                    anchors.leftMargin: 156
                                    anchors.top: parent.top

                                    clip: true
                                    color: "transparent"

                                    Text {
                                        id: value_12

                                        height: 20
                                        width: 59

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#ebdbb2"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 15
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignRight
                                        text: qsTr("52.00")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                        wrapMode: Text.Wrap
                                    }
                                    Text {
                                        id: value_13

                                        height: 20
                                        width: 59

                                        anchors.left: parent.left
                                        anchors.leftMargin: 66
                                        anchors.top: parent.top

                                        color: "#ebdbb2"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 15
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignRight
                                        text: qsTr("45.00")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                        wrapMode: Text.Wrap
                                    }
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
                                    width: 84

                                    anchors.left: parent.left
                                    anchors.top: parent.top
                                    anchors.topMargin: 4

                                    clip: true
                                    color: "transparent"

                                    Text {
                                        id: label_25

                                        height: 13
                                        width: 73

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#bdae93"
                                        font.family: "Inter"
                                        font.pixelSize: 11
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("Std. deviation")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                    Text {
                                        id: symbol_1

                                        height: 13
                                        width: 7

                                        anchors.left: parent.left
                                        anchors.leftMargin: 78
                                        anchors.top: parent.top
                                        anchors.topMargin: 1

                                        color: "#928374"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 10
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("s")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                }
                                Rectangle {
                                    id: standard_deviations_by_sample

                                    height: 20
                                    width: 124

                                    anchors.left: parent.left
                                    anchors.leftMargin: 156
                                    anchors.top: parent.top

                                    clip: true
                                    color: "transparent"

                                    Text {
                                        id: value_14

                                        height: 20
                                        width: 59

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#ebdbb2"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 15
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignRight
                                        text: qsTr("10.00")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                        wrapMode: Text.Wrap
                                    }
                                    Text {
                                        id: value_15

                                        height: 20
                                        width: 59

                                        anchors.left: parent.left
                                        anchors.leftMargin: 66
                                        anchors.top: parent.top

                                        color: "#ebdbb2"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 15
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignRight
                                        text: qsTr("8.00")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                        wrapMode: Text.Wrap
                                    }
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
                                    width: 75

                                    anchors.left: parent.left
                                    anchors.top: parent.top
                                    anchors.topMargin: 4

                                    clip: true
                                    color: "transparent"

                                    Text {
                                        id: label_26

                                        height: 13
                                        width: 64

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#bdae93"
                                        font.family: "Inter"
                                        font.pixelSize: 11
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("Sample size")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                    Text {
                                        id: symbol_2

                                        height: 13
                                        width: 7

                                        anchors.left: parent.left
                                        anchors.leftMargin: 69
                                        anchors.top: parent.top
                                        anchors.topMargin: 1

                                        color: "#928374"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 10
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignLeft
                                        text: qsTr("n")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                    }
                                }
                                Rectangle {
                                    id: sizes_by_sample

                                    height: 20
                                    width: 124

                                    anchors.left: parent.left
                                    anchors.leftMargin: 156
                                    anchors.top: parent.top

                                    clip: true
                                    color: "transparent"

                                    Text {
                                        id: value_16

                                        height: 20
                                        width: 59

                                        anchors.left: parent.left
                                        anchors.top: parent.top

                                        color: "#ebdbb2"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 15
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignRight
                                        text: qsTr("25")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                        wrapMode: Text.Wrap
                                    }
                                    Text {
                                        id: value_17

                                        height: 20
                                        width: 59

                                        anchors.left: parent.left
                                        anchors.leftMargin: 66
                                        anchors.top: parent.top

                                        color: "#ebdbb2"
                                        font.family: "JetBrains Mono"
                                        font.pixelSize: 15
                                        font.weight: Font.Normal
                                        horizontalAlignment: Text.AlignRight
                                        text: qsTr("20")
                                        textFormat: Text.PlainText
                                        verticalAlignment: Text.AlignTop
                                        wrapMode: Text.Wrap
                                    }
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
                            text: qsTr("Welch–Satterthwaite df = 42.9988")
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
        source: Qt.resolvedUrl("assets/status_bar_2.svg")

        Rectangle {
            id: engine_status

            height: 12
            width: 399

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
                width: 352

                anchors.left: parent.left
                anchors.leftMargin: 48
                anchors.top: parent.top

                color: "#928374"
                font.family: "JetBrains Mono"
                font.pixelSize: 9
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                text: qsTr("│  2 valid sample summaries  │  0 missing  │  Calculation: 0.9 ms")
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