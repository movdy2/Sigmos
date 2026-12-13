import QtQuick
import QtQuick.Shapes

Rectangle {
    id: blue_Gruvbox_Component_Style_Guide

    height: 1213
    width: 1280

    clip: true
    color: "#282828"

    Rectangle {
        id: style_guide_header

        height: 62
        width: 1216

        anchors.left: parent.left
        anchors.leftMargin: 32
        anchors.top: parent.top
        anchors.topMargin: 32

        clip: true
        color: "transparent"

        Rectangle {
            id: guide_identity

            height: 51
            width: 428

            anchors.left: parent.left
            anchors.top: parent.top
            anchors.topMargin: 5.50

            clip: true
            color: "transparent"

            Rectangle {
                id: application_mark

                height: 48
                width: 48

                anchors.left: parent.left
                anchors.top: parent.top
                anchors.topMargin: 1.50

                border.color: "#458588"
                border.width: 1
                clip: true
                color: "#20333b"
                radius: 6

                Text {
                    id: sigma

                    height: 40
                    width: 19

                    anchors.left: parent.left
                    anchors.leftMargin: 15
                    anchors.top: parent.top
                    anchors.topMargin: 4

                    color: "#83a598"
                    font.family: "JetBrains Mono"
                    font.pixelSize: 30
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("Σ")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
            }
            Rectangle {
                id: guide_title

                height: 51
                width: 364

                anchors.left: parent.left
                anchors.leftMargin: 64
                anchors.top: parent.top

                clip: true
                color: "transparent"

                Text {
                    id: title

                    height: 31
                    width: 331

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#ebdbb2"
                    font.family: "Inter"
                    font.letterSpacing: -0.18
                    font.pixelSize: 26
                    font.weight: Font.DemiBold
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("Blue Gruvbox / Desktop UI")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
                Text {
                    id: description

                    height: 13
                    width: 365

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 38

                    color: "#bdae93"
                    font.family: "Inter"
                    font.pixelSize: 11
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("MATH 105 Probability & Statistics Assistant · Component & style guide")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
            }
        }
        Rectangle {
            id: guide_metadata

            height: 31
            width: 211

            anchors.left: parent.left
            anchors.leftMargin: 1005
            anchors.top: parent.top
            anchors.topMargin: 15.50

            clip: true
            color: "transparent"

            Text {
                id: version

                height: 13
                width: 151

                anchors.left: parent.left
                anchors.leftMargin: 61
                anchors.top: parent.top

                color: "#83a598"
                font.family: "JetBrains Mono"
                font.pixelSize: 10
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                text: qsTr("UI SPECIFICATION  /  v1.0")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
            }
            Text {
                id: scope

                height: 12
                width: 212

                anchors.left: parent.left
                anchors.top: parent.top
                anchors.topMargin: 19

                color: "#928374"
                font.family: "JetBrains Mono"
                font.pixelSize: 9
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                text: qsTr("C++ / Qt Widgets · 1280 × 800 workspace")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
            }
        }
    }
    Rectangle {
        id: blue_Gruvbox_palette

        height: 129
        width: 1216

        anchors.left: parent.left
        anchors.leftMargin: 32
        anchors.top: parent.top
        anchors.topMargin: 114

        clip: true
        color: "transparent"

        Rectangle {
            id: section_heading

            height: 16
            width: 1216

            anchors.left: parent.left
            anchors.top: parent.top

            clip: true
            color: "transparent"

            Text {
                id: title_1

                height: 16
                width: 111

                anchors.left: parent.left
                anchors.top: parent.top

                color: "#ebdbb2"
                font.family: "Inter"
                font.pixelSize: 13
                font.weight: Font.DemiBold
                horizontalAlignment: Text.AlignLeft
                text: qsTr("01 / Color system")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
            }
            Text {
                id: specification

                height: 12
                width: 104

                anchors.left: parent.left
                anchors.leftMargin: 1113
                anchors.top: parent.top
                anchors.topMargin: 4

                color: "#928374"
                font.family: "JetBrains Mono"
                font.pixelSize: 9
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                text: qsTr("BLUE GRUVBOX · DARK")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
            }
        }
        Rectangle {
            id: color_swatches

            height: 101
            width: 1216

            anchors.left: parent.left
            anchors.top: parent.top
            anchors.topMargin: 28

            clip: true
            color: "transparent"

            Rectangle {
                id: color_swatch

                height: 101
                width: 163.43

                anchors.left: parent.left
                anchors.top: parent.top

                border.color: "#504945"
                border.width: 1
                clip: true
                color: "#3c3836"
                radius: 6

                Rectangle {
                    id: color_sample

                    height: 38
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#282828"
                }
                Rectangle {
                    id: color_details

                    height: 63
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 38

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: color_name

                        height: 12
                        width: 145.43

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 9

                        clip: true
                        color: "transparent"

                        Text {
                            id: name

                            height: 12
                            width: 37

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Canvas")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Text {
                        id: hex_value

                        height: 15
                        width: 48

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 25

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("#282828")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: usage

                        height: 10
                        width: 147

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 44

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 8
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Application background")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                }
            }
            Rectangle {
                id: color_swatch_1

                height: 101
                width: 163.43

                anchors.left: parent.left
                anchors.leftMargin: 175.43
                anchors.top: parent.top

                border.color: "#504945"
                border.width: 1
                clip: true
                color: "#3c3836"
                radius: 6

                Rectangle {
                    id: color_sample_1

                    height: 38
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#3c3836"
                }
                Rectangle {
                    id: color_details_1

                    height: 63
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 38

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: color_name_1

                        height: 12
                        width: 145.43

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 9

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_1

                            height: 12
                            width: 39

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Surface")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Text {
                        id: hex_value_1

                        height: 15
                        width: 48

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 25

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("#3c3836")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: usage_1

                        height: 10
                        width: 147

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 44

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 8
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Cards & panels")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                }
            }
            Rectangle {
                id: color_swatch_2

                height: 101
                width: 163.43

                anchors.left: parent.left
                anchors.leftMargin: 350.86
                anchors.top: parent.top

                border.color: "#504945"
                border.width: 1
                clip: true
                color: "#3c3836"
                radius: 6

                Rectangle {
                    id: color_sample_2

                    height: 38
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#ebdbb2"
                }
                Rectangle {
                    id: color_details_2

                    height: 63
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 38

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: color_name_2

                        height: 12
                        width: 145.43

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 9

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_2

                            height: 12
                            width: 61

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Primary text")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Text {
                        id: hex_value_2

                        height: 15
                        width: 48

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 25

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("#ebdbb2")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: usage_2

                        height: 10
                        width: 147

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 44

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 8
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Titles & numeric values")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                }
            }
            Rectangle {
                id: color_swatch_3

                height: 101
                width: 163.43

                anchors.left: parent.left
                anchors.leftMargin: 526.29
                anchors.top: parent.top

                border.color: "#504945"
                border.width: 1
                clip: true
                color: "#3c3836"
                radius: 6

                Rectangle {
                    id: color_sample_3

                    height: 38
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#504945"
                }
                Rectangle {
                    id: color_details_3

                    height: 63
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 38

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: color_name_3

                        height: 12
                        width: 145.43

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 9

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_3

                            height: 12
                            width: 34

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Border")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Text {
                        id: hex_value_3

                        height: 15
                        width: 48

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 25

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("#504945")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: usage_3

                        height: 10
                        width: 147

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 44

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 8
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Dividers & controls")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                }
            }
            Rectangle {
                id: color_swatch_4

                height: 101
                width: 163.43

                anchors.left: parent.left
                anchors.leftMargin: 701.71
                anchors.top: parent.top

                border.color: "#504945"
                border.width: 1
                clip: true
                color: "#3c3836"
                radius: 6

                Rectangle {
                    id: color_sample_4

                    height: 38
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#458588"
                }
                Rectangle {
                    id: color_details_4

                    height: 63
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 38

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: color_name_4

                        height: 12
                        width: 145.43

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 9

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_4

                            height: 12
                            width: 58

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Blue accent")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Text {
                        id: hex_value_4

                        height: 15
                        width: 48

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 25

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("#458588")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: usage_4

                        height: 10
                        width: 147

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 44

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 8
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Primary actions")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                }
            }
            Rectangle {
                id: color_swatch_5

                height: 101
                width: 163.43

                anchors.left: parent.left
                anchors.leftMargin: 877.14
                anchors.top: parent.top

                border.color: "#504945"
                border.width: 1
                clip: true
                color: "#3c3836"
                radius: 6

                Rectangle {
                    id: color_sample_5

                    height: 38
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#83a598"
                }
                Rectangle {
                    id: color_details_5

                    height: 63
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 38

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: color_name_5

                        height: 12
                        width: 145.43

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 9

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_5

                            height: 12
                            width: 38

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("LCD ink")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Text {
                        id: hex_value_5

                        height: 15
                        width: 48

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 25

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("#83a598")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: usage_5

                        height: 10
                        width: 147

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 44

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 8
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Focus, charts & readouts")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                }
            }
            Rectangle {
                id: color_swatch_6

                height: 101
                width: 163.43

                anchors.left: parent.left
                anchors.leftMargin: 1052.57
                anchors.top: parent.top

                border.color: "#504945"
                border.width: 1
                clip: true
                color: "#3c3836"
                radius: 6

                Rectangle {
                    id: color_sample_6

                    height: 38
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#20333b"
                }
                Rectangle {
                    id: color_details_6

                    height: 63
                    width: 163.43

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 38

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: color_name_6

                        height: 12
                        width: 145.43

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 9

                        clip: true
                        color: "transparent"

                        Text {
                            id: name_6

                            height: 12
                            width: 61

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#ebdbb2"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.DemiBold
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("LCD surface")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Text {
                        id: hex_value_6

                        height: 15
                        width: 48

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 25

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("#20333b")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: usage_6

                        height: 10
                        width: 147

                        anchors.left: parent.left
                        anchors.leftMargin: 9
                        anchors.top: parent.top
                        anchors.topMargin: 44

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 8
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Calculation register")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                }
            }
        }
    }
    Rectangle {
        id: core_control_examples

        height: 278
        width: 1216

        anchors.left: parent.left
        anchors.leftMargin: 32
        anchors.top: parent.top
        anchors.topMargin: 263

        clip: true
        color: "transparent"

        Rectangle {
            id: button_examples

            height: 278
            width: 600

            anchors.left: parent.left
            anchors.top: parent.top

            border.color: "#504945"
            border.width: 1
            clip: true
            color: "#3c3836"
            radius: 6

            Rectangle {
                id: section_heading_1

                height: 16
                width: 560

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 20

                clip: true
                color: "transparent"

                Text {
                    id: title_2

                    height: 16
                    width: 79

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#ebdbb2"
                    font.family: "Inter"
                    font.pixelSize: 13
                    font.weight: Font.DemiBold
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("02 / Buttons")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
                Text {
                    id: specification_1

                    height: 12
                    width: 99

                    anchors.left: parent.left
                    anchors.leftMargin: 462
                    anchors.top: parent.top
                    anchors.topMargin: 4

                    color: "#928374"
                    font.family: "JetBrains Mono"
                    font.pixelSize: 9
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("H 34 · R 4 · PX 12")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
            }
            Rectangle {
                id: state_labels

                height: 12
                width: 560

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 52

                clip: true
                color: "transparent"

                Text {
                    id: _state

                    height: 12
                    width: 181

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#928374"
                    font.family: "JetBrains Mono"
                    font.pixelSize: 9
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("DEFAULT")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                    wrapMode: Text.Wrap
                }
                Text {
                    id: _state_1

                    height: 12
                    width: 181

                    anchors.left: parent.left
                    anchors.leftMargin: 190
                    anchors.top: parent.top

                    color: "#928374"
                    font.family: "JetBrains Mono"
                    font.pixelSize: 9
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("HOVER")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                    wrapMode: Text.Wrap
                }
                Text {
                    id: _state_2

                    height: 12
                    width: 181

                    anchors.left: parent.left
                    anchors.leftMargin: 380
                    anchors.top: parent.top

                    color: "#928374"
                    font.family: "JetBrains Mono"
                    font.pixelSize: 9
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("DISABLED")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                    wrapMode: Text.Wrap
                }
            }
            Rectangle {
                id: primary_buttons

                height: 34
                width: 560

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 80

                clip: true
                color: "transparent"

                Rectangle {
                    id: button

                    height: 34
                    width: 180

                    anchors.left: parent.left
                    anchors.top: parent.top

                    border.color: "#83a598"
                    border.width: 1
                    clip: true
                    color: "#458588"
                    radius: 4

                    Text {
                        id: label

                        height: 15
                        width: 117

                        anchors.left: parent.left
                        anchors.leftMargin: 32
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
                    id: button_1

                    height: 34
                    width: 180

                    anchors.left: parent.left
                    anchors.leftMargin: 190
                    anchors.top: parent.top

                    border.color: "#83a598"
                    border.width: 1
                    clip: true
                    color: "#57999c"
                    radius: 4

                    Text {
                        id: label_1

                        height: 15
                        width: 117

                        anchors.left: parent.left
                        anchors.leftMargin: 32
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
                    id: button_2

                    height: 34
                    width: 180

                    anchors.left: parent.left
                    anchors.leftMargin: 380
                    anchors.top: parent.top

                    border.color: "#504945"
                    border.width: 1
                    clip: true
                    color: "#282828"
                    radius: 4

                    Text {
                        id: label_2

                        height: 15
                        width: 117

                        anchors.left: parent.left
                        anchors.leftMargin: 32
                        anchors.top: parent.top
                        anchors.topMargin: 9.50

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 12
                        font.weight: Font.DemiBold
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Calculate & Analyze")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
            }
            Rectangle {
                id: secondary_buttons

                height: 34
                width: 560

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 130

                clip: true
                color: "transparent"

                Rectangle {
                    id: button_3

                    height: 34
                    width: 180

                    anchors.left: parent.left
                    anchors.top: parent.top

                    border.color: "#504945"
                    border.width: 1
                    clip: true
                    color: "#3c3836"
                    radius: 4

                    Rectangle {
                        id: upload

                        height: 14
                        width: 14

                        anchors.left: parent.left
                        anchors.leftMargin: 45.50
                        anchors.top: parent.top
                        anchors.topMargin: 10

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector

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
                                id: _vector_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#ebdbb2"
                                strokeWidth: 1.60

                                PathSvg {
                                    id: _vector_ShapePath0_PathSvg0

                                    path: "M 5.25 0 L 5.25 7 M 5.25 0 L 8.166666666666668 2.916666666666667 M 5.25 0 L 2.3333333333333335 2.916666666666667 M 10.5 7 L 10.5 9.333333333333334 C 10.5 9.642752582828205 10.377083458006384 9.939498585959276 10.15829102198283 10.15829102198283 C 9.939498585959276 10.377083458006384 9.642752582828205 10.5 9.333333333333334 10.5 L 1.1666666666666667 10.5 C 0.8572474171717962 10.5 0.5605011358857155 10.377083458006384 0.3417086998621623 10.15829102198283 C 0.12291626383860907 9.939498585959276 2.590520390792032e-16 9.642752582828205 0 9.333333333333334 L 0 7"
                                }
                            }
                        }
                    }
                    Text {
                        id: label_3

                        height: 15
                        width: 68

                        anchors.left: parent.left
                        anchors.leftMargin: 67.50
                        anchors.top: parent.top
                        anchors.topMargin: 9.50

                        color: "#ebdbb2"
                        font.family: "Inter"
                        font.pixelSize: 12
                        font.weight: Font.DemiBold
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Import CSV")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: hovered_secondary

                    height: 34
                    width: 180

                    anchors.left: parent.left
                    anchors.leftMargin: 190
                    anchors.top: parent.top

                    border.color: "#83a598"
                    border.width: 1
                    clip: true
                    color: "#504945"
                    radius: 4

                    Rectangle {
                        id: upload_1

                        height: 14
                        width: 14

                        anchors.left: parent.left
                        anchors.leftMargin: 45.50
                        anchors.top: parent.top
                        anchors.topMargin: 10

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_1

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
                                id: _vector_1_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#ebdbb2"
                                strokeWidth: 1.50

                                PathSvg {
                                    id: _vector_1_ShapePath0_PathSvg0

                                    path: "M 5.25 0 L 5.25 7 M 5.25 0 L 8.166666666666668 2.916666666666667 M 5.25 0 L 2.3333333333333335 2.916666666666667 M 10.5 7 L 10.5 9.333333333333334 C 10.5 9.642752582828205 10.377083458006384 9.939498585959276 10.15829102198283 10.15829102198283 C 9.939498585959276 10.377083458006384 9.642752582828205 10.5 9.333333333333334 10.5 L 1.1666666666666667 10.5 C 0.8572474171717962 10.5 0.5605011358857155 10.377083458006384 0.3417086998621623 10.15829102198283 C 0.12291626383860907 9.939498585959276 2.590520390792032e-16 9.642752582828205 0 9.333333333333334 L 0 7"
                                }
                            }
                        }
                    }
                    Text {
                        id: label_4

                        height: 15
                        width: 68

                        anchors.left: parent.left
                        anchors.leftMargin: 67.50
                        anchors.top: parent.top
                        anchors.topMargin: 9.50

                        color: "#ebdbb2"
                        font.family: "Inter"
                        font.pixelSize: 12
                        font.weight: Font.DemiBold
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Import CSV")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: button_4

                    height: 34
                    width: 180

                    anchors.left: parent.left
                    anchors.leftMargin: 380
                    anchors.top: parent.top

                    border.color: "#504945"
                    border.width: 1
                    clip: true
                    color: "#282828"
                    radius: 4

                    Rectangle {
                        id: upload_2

                        height: 14
                        width: 14

                        anchors.left: parent.left
                        anchors.leftMargin: 45.50
                        anchors.top: parent.top
                        anchors.topMargin: 10

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_2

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
                                id: _vector_2_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#928374"
                                strokeWidth: 1.60

                                PathSvg {
                                    id: _vector_2_ShapePath0_PathSvg0

                                    path: "M 5.25 0 L 5.25 7 M 5.25 0 L 8.166666666666668 2.916666666666667 M 5.25 0 L 2.3333333333333335 2.916666666666667 M 10.5 7 L 10.5 9.333333333333334 C 10.5 9.642752582828205 10.377083458006384 9.939498585959276 10.15829102198283 10.15829102198283 C 9.939498585959276 10.377083458006384 9.642752582828205 10.5 9.333333333333334 10.5 L 1.1666666666666667 10.5 C 0.8572474171717962 10.5 0.5605011358857155 10.377083458006384 0.3417086998621623 10.15829102198283 C 0.12291626383860907 9.939498585959276 2.590520390792032e-16 9.642752582828205 0 9.333333333333334 L 0 7"
                                }
                            }
                        }
                    }
                    Text {
                        id: label_5

                        height: 15
                        width: 68

                        anchors.left: parent.left
                        anchors.leftMargin: 67.50
                        anchors.top: parent.top
                        anchors.topMargin: 9.50

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 12
                        font.weight: Font.DemiBold
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Import CSV")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
            }
            Rectangle {
                id: divider

                height: 1
                width: 560

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 180

                color: "#504945"
            }
            Rectangle {
                id: compact_action_examples

                height: 28
                width: 560

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 197

                clip: true
                color: "transparent"

                Rectangle {
                    id: button_5

                    height: 28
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
                        anchors.topMargin: 7

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_3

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
                                id: _vector_3_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#ebdbb2"
                                strokeWidth: 1.60

                                PathSvg {
                                    id: _vector_3_ShapePath0_PathSvg0

                                    path: "M 8.166666666666668 10.5 L 8.166666666666668 6.416666666666667 C 8.166666666666668 6.261957041919231 8.105208951979876 6.113584040353696 7.9958127339680996 6.004187822341919 C 7.886416515956323 5.894791604330142 7.7380429580807695 5.833333333333334 7.583333333333334 5.833333333333334 L 2.916666666666667 5.833333333333334 C 2.761957041919232 5.833333333333334 2.6135840403536954 5.894791604330142 2.504187822341919 6.004187822341919 C 2.3947916043301425 6.113584040353696 2.3333333333333335 6.261957041919231 2.3333333333333335 6.416666666666667 L 2.3333333333333335 10.5 M 2.3333333333333335 0 L 2.3333333333333335 2.3333333333333335 C 2.3333333333333335 2.4880429580807686 2.3947916043301425 2.6364159596463046 2.504187822341919 2.745812177658081 C 2.6135840403536954 2.8552083956698575 2.761957041919232 2.916666666666667 2.916666666666667 2.916666666666667 L 7 2.916666666666667 M 7.116666555404664 0 C 7.4243973692258205 0.004383222588027517 7.717931360006332 0.13018330683310828 7.933333555857341 0.34999994436899823 L 10.149999777475994 2.5666667222976685 C 10.369816415011885 2.7820689181486764 10.495616777411973 3.07560263077418 10.5 3.383333444595337 L 10.5 9.333333333333334 C 10.5 9.642752582828205 10.377083458006384 9.939498585959276 10.15829102198283 10.15829102198283 C 9.939498585959276 10.377083458006384 9.642752582828205 10.5 9.333333333333334 10.5 L 1.1666666666666667 10.5 C 0.8572474171717962 10.5 0.5605011358857155 10.377083458006384 0.3417086998621623 10.15829102198283 C 0.12291626383860907 9.939498585959276 2.590520390792032e-16 9.642752582828205 0 9.333333333333334 L 0 1.1666666666666667 C 0 0.8572474171717962 0.12291626383860907 0.5605011358857155 0.3417086998621623 0.3417086998621623 C 0.5605011358857155 0.12291626383860907 0.8572474171717962 2.590520390792032e-16 1.1666666666666667 0 L 7.116666555404664 0 Z"
                                }
                            }
                        }
                    }
                    Text {
                        id: label_6

                        height: 15
                        width: 52

                        anchors.left: parent.left
                        anchors.leftMargin: 34
                        anchors.top: parent.top
                        anchors.topMargin: 6.50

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
                    id: button_6

                    height: 28
                    width: 85

                    anchors.left: parent.left
                    anchors.leftMargin: 107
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
                        anchors.topMargin: 7

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_4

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
                                id: _vector_4_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#ebdbb2"
                                strokeWidth: 1.60

                                PathSvg {
                                    id: _vector_4_ShapePath0_PathSvg0

                                    path: "M 5.25 7 L 5.25 0 M 5.25 7 L 2.3333333333333335 4.083333333333334 M 5.25 7 L 8.166666666666668 4.083333333333334 M 10.5 7 L 10.5 9.333333333333334 C 10.5 9.642752582828205 10.377083458006384 9.939498585959276 10.15829102198283 10.15829102198283 C 9.939498585959276 10.377083458006384 9.642752582828205 10.5 9.333333333333334 10.5 L 1.1666666666666667 10.5 C 0.8572474171717962 10.5 0.5605011358857155 10.377083458006384 0.3417086998621623 10.15829102198283 C 0.12291626383860907 9.939498585959276 2.590520390792032e-16 9.642752582828205 0 9.333333333333334 L 0 7"
                                }
                            }
                        }
                    }
                    Text {
                        id: label_7

                        height: 15
                        width: 40

                        anchors.left: parent.left
                        anchors.leftMargin: 34
                        anchors.top: parent.top
                        anchors.topMargin: 6.50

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
                Text {
                    id: text_action

                    height: 13
                    width: 93

                    anchors.left: parent.left
                    anchors.leftMargin: 202
                    anchors.top: parent.top
                    anchors.topMargin: 7.50

                    color: "#83a598"
                    font.family: "Inter"
                    font.pixelSize: 11
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("Reset parameters")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
                Text {
                    id: shortcut

                    height: 12
                    width: 66

                    anchors.left: parent.left
                    anchors.leftMargin: 304
                    anchors.top: parent.top
                    anchors.topMargin: 8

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
                id: action_guidance

                height: 12
                width: 561

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 241

                color: "#bdae93"
                font.family: "Inter"
                font.pixelSize: 10
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                text: qsTr("One primary action per panel. Compact toolbar actions use 28 px height.")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
                wrapMode: Text.Wrap
            }
        }
        Rectangle {
            id: input_examples

            height: 278
            width: 600

            anchors.left: parent.left
            anchors.leftMargin: 616
            anchors.top: parent.top

            border.color: "#504945"
            border.width: 1
            clip: true
            color: "#3c3836"
            radius: 6

            Rectangle {
                id: section_heading_2

                height: 16
                width: 560

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 20

                clip: true
                color: "transparent"

                Text {
                    id: title_3

                    height: 16
                    width: 143

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#ebdbb2"
                    font.family: "Inter"
                    font.pixelSize: 13
                    font.weight: Font.DemiBold
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("03 / Inputs & selectors")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
                Text {
                    id: specification_2

                    height: 12
                    width: 99

                    anchors.left: parent.left
                    anchors.leftMargin: 462
                    anchors.top: parent.top
                    anchors.topMargin: 4

                    color: "#928374"
                    font.family: "JetBrains Mono"
                    font.pixelSize: 9
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("H 32 · R 4 · PX 10")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
            }
            Rectangle {
                id: numeric_field_states

                height: 69
                width: 560

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 52

                clip: true
                color: "transparent"

                Rectangle {
                    id: input_field

                    height: 69
                    width: 178.67

                    anchors.left: parent.left
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Text {
                        id: label_8

                        height: 13
                        width: 180

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#bdae93"
                        font.family: "Inter"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Default · Sample size n")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                    Rectangle {
                        id: control

                        height: 32
                        width: 178.67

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
                    Text {
                        id: helper

                        height: 12
                        width: 180

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 57

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 10
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Integer · n ≥ 1")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                }
                Rectangle {
                    id: input_field_1

                    height: 69
                    width: 178.67

                    anchors.left: parent.left
                    anchors.leftMargin: 190.67
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Text {
                        id: label_9

                        height: 13
                        width: 180

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#bdae93"
                        font.family: "Inter"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Focused · Sample mean x̄")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                    Rectangle {
                        id: control_1

                        height: 32
                        width: 178.67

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
                    Text {
                        id: helper_1

                        height: 12
                        width: 180

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 57

                        color: "#928374"
                        font.family: "Inter"
                        font.pixelSize: 10
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Editable numeric value")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                }
                Rectangle {
                    id: input_field_2

                    height: 69
                    width: 178.67

                    anchors.left: parent.left
                    anchors.leftMargin: 381.33
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Text {
                        id: label_10

                        height: 13
                        width: 180

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#bdae93"
                        font.family: "Inter"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Invalid · Known σ")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                    Rectangle {
                        id: control_2

                        height: 32
                        width: 178.67

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 19

                        border.color: "#fb4934"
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
                            text: qsTr("−2.00")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Text {
                        id: helper_2

                        height: 12
                        width: 180

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 57

                        color: "#fb4934"
                        font.family: "Inter"
                        font.pixelSize: 10
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Must be greater than 0")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                }
            }
            Rectangle {
                id: selector_and_disabled_field

                height: 51
                width: 560

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 137

                clip: true
                color: "transparent"

                Rectangle {
                    id: input_field_3

                    height: 51
                    width: 274

                    anchors.left: parent.left
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Text {
                        id: label_11

                        height: 13
                        width: 275

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#bdae93"
                        font.family: "Inter"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Distribution selector")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                    Rectangle {
                        id: control_3

                        height: 32
                        width: 274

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
                            anchors.leftMargin: 251
                            anchors.top: parent.top
                            anchors.topMargin: 9.50

                            clip: true
                            color: "transparent"

                            Shape {
                                id: _vector_5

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
                                    id: _vector_5_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#bdae93"
                                    strokeWidth: 1.50

                                    PathSvg {
                                        id: _vector_5_ShapePath0_PathSvg0

                                        path: "M 0 0 L 3.25 3.25 L 6.5 0"
                                    }
                                }
                            }
                        }
                    }
                }
                Rectangle {
                    id: input_field_4

                    height: 51
                    width: 274

                    anchors.left: parent.left
                    anchors.leftMargin: 286
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Text {
                        id: label_12

                        height: 13
                        width: 275

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#bdae93"
                        font.family: "Inter"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Disabled · Significance α")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                        wrapMode: Text.Wrap
                    }
                    Rectangle {
                        id: control_4

                        height: 32
                        width: 274

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 19

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#282828"
                        radius: 4

                        Text {
                            id: value_4

                            height: 16
                            width: 30

                            anchors.left: parent.left
                            anchors.leftMargin: 10
                            anchors.top: parent.top
                            anchors.topMargin: 8

                            color: "#928374"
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
                id: divider_1

                height: 1
                width: 560

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 204

                color: "#504945"
            }
            Rectangle {
                id: choice_controls

                height: 14
                width: 560

                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: parent.top
                anchors.topMargin: 221

                clip: true
                color: "transparent"

                Rectangle {
                    id: checkbox_example

                    height: 14
                    width: 77

                    anchors.left: parent.left
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: checked_box

                        height: 14
                        width: 14

                        anchors.left: parent.left
                        anchors.top: parent.top

                        border.color: "#83a598"
                        border.width: 1
                        clip: true
                        color: "#458588"
                        radius: 2

                        Rectangle {
                            id: check

                            height: 10
                            width: 10

                            anchors.left: parent.left
                            anchors.leftMargin: 2
                            anchors.top: parent.top
                            anchors.topMargin: 2

                            clip: true
                            color: "transparent"

                            Shape {
                                id: _vector_6

                                height: 4.58
                                width: 6.67

                                anchors.bottom: parent.bottom
                                anchors.bottomMargin: parent.height * 0.2917
                                anchors.left: parent.left
                                anchors.leftMargin: parent.width * 0.167
                                anchors.right: parent.right
                                anchors.rightMargin: parent.width * 0.1664
                                anchors.top: parent.top
                                anchors.topMargin: parent.height * 0.25

                                ShapePath {
                                    id: _vector_6_ShapePath0

                                    fillColor: "#00000000"
                                    strokeColor: "#fbf1c7"
                                    strokeWidth: 2

                                    PathSvg {
                                        id: _vector_6_ShapePath0_PathSvg0

                                        path: "M 6.665999889373779 0 L 2.083124965429306 4.583000183105469 L 0 2.499818281693892"
                                    }
                                }
                            }
                        }
                    }
                    Text {
                        id: label_13

                        height: 13
                        width: 57

                        anchors.left: parent.left
                        anchors.leftMargin: 21
                        anchors.top: parent.top
                        anchors.topMargin: 0.50

                        color: "#ebdbb2"
                        font.family: "Inter"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Two-tailed")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: checkbox_example_1

                    height: 14
                    width: 74

                    anchors.left: parent.left
                    anchors.leftMargin: 99
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: empty_box

                        height: 14
                        width: 14

                        anchors.left: parent.left
                        anchors.top: parent.top

                        border.color: "#928374"
                        border.width: 1
                        color: "#242424"
                        radius: 2
                    }
                    Text {
                        id: label_14

                        height: 13
                        width: 54

                        anchors.left: parent.left
                        anchors.leftMargin: 21
                        anchors.top: parent.top
                        anchors.topMargin: 0.50

                        color: "#bdae93"
                        font.family: "Inter"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Show grid")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Text {
                    id: focus_guidance

                    height: 12
                    width: 99

                    anchors.left: parent.left
                    anchors.leftMargin: 195
                    anchors.top: parent.top
                    anchors.topMargin: 1

                    color: "#928374"
                    font.family: "JetBrains Mono"
                    font.pixelSize: 9
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("1 px focus outline")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
            }
        }
    }
    Rectangle {
        id: display_and_visual_language

        height: 382
        width: 1216

        anchors.left: parent.left
        anchors.leftMargin: 32
        anchors.top: parent.top
        anchors.topMargin: 561

        clip: true
        color: "transparent"

        Rectangle {
            id: lCD_treatment

            height: 382
            width: 404

            anchors.left: parent.left
            anchors.top: parent.top

            border.color: "#504945"
            border.width: 1
            clip: true
            color: "#3c3836"
            radius: 6

            Rectangle {
                id: section_heading_3

                height: 16
                width: 372

                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.top: parent.top
                anchors.topMargin: 16

                clip: true
                color: "transparent"

                Text {
                    id: title_4

                    height: 16
                    width: 139

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#ebdbb2"
                    font.family: "Inter"
                    font.pixelSize: 13
                    font.weight: Font.DemiBold
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("04 / Blue LCD register")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
                Text {
                    id: specification_3

                    height: 12
                    width: 88

                    anchors.left: parent.left
                    anchors.leftMargin: 285
                    anchors.top: parent.top
                    anchors.topMargin: 4

                    color: "#928374"
                    font.family: "JetBrains Mono"
                    font.pixelSize: 9
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("R 4 · MONOSPACED")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
            }
            Image {
                id: blue_LCD_readout

                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.top: parent.top
                anchors.topMargin: 42

                clip: true
                source: Qt.resolvedUrl("assets/blue_LCD_readout.png")
            }
            Text {
                id: display_guidance

                height: 11
                width: 373

                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.top: parent.top
                anchors.topMargin: 329

                color: "#bdae93"
                font.family: "Inter"
                font.pixelSize: 9
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                text: qsTr("Inset bezel · fixed precision · explicit error register")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
                wrapMode: Text.Wrap
            }
        }
        Rectangle {
            id: typography_and_feedback

            height: 382
            width: 796

            anchors.left: parent.left
            anchors.leftMargin: 420
            anchors.top: parent.top

            clip: true
            color: "transparent"

            Rectangle {
                id: typography_specimens

                height: 212
                width: 796

                anchors.left: parent.left
                anchors.top: parent.top

                border.color: "#504945"
                border.width: 1
                clip: true
                color: "#3c3836"
                radius: 6

                Rectangle {
                    id: section_heading_4

                    height: 16
                    width: 756

                    anchors.left: parent.left
                    anchors.leftMargin: 20
                    anchors.top: parent.top
                    anchors.topMargin: 20

                    clip: true
                    color: "transparent"

                    Text {
                        id: title_5

                        height: 16
                        width: 105

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#ebdbb2"
                        font.family: "Inter"
                        font.pixelSize: 13
                        font.weight: Font.DemiBold
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("05 / Typography")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: specification_4

                        height: 12
                        width: 120

                        anchors.left: parent.left
                        anchors.leftMargin: 637
                        anchors.top: parent.top
                        anchors.topMargin: 4

                        color: "#928374"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("INTER + JETBRAINS MONO")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: type_specimens

                    height: 98
                    width: 756

                    anchors.left: parent.left
                    anchors.leftMargin: 20
                    anchors.top: parent.top
                    anchors.topMargin: 50

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: interface_type

                        height: 96
                        width: 500

                        anchors.left: parent.left
                        anchors.top: parent.top

                        clip: true
                        color: "transparent"

                        Text {
                            id: heading_specimen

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
                        Text {
                            id: heading_specification

                            height: 12
                            width: 142

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 36

                            color: "#928374"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 9
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("22 / 600 · Workspace title")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                        Text {
                            id: body_specimen

                            height: 18
                            width: 501

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 57

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 12
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            lineHeight: 18
                            lineHeightMode: Text.FixedHeight
                            text: qsTr("Independent sample. Known population σ.")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                            wrapMode: Text.Wrap
                        }
                        Text {
                            id: body_specification

                            height: 12
                            width: 142

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 84

                            color: "#928374"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 9
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("12 / 400 · Body & controls")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Rectangle {
                        id: technical_type

                        height: 98
                        width: 232

                        anchors.left: parent.left
                        anchors.leftMargin: 524
                        anchors.top: parent.top

                        clip: true
                        color: "transparent"

                        Text {
                            id: numeric_specimen

                            height: 37
                            width: 102

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#83a598"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 28
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("0.3173")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                        Text {
                            id: numeric_specification

                            height: 12
                            width: 109

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 44

                            color: "#928374"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 9
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("28 / 400 · LCD value")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                        Text {
                            id: formula_specimen

                            height: 16
                            width: 153

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 63

                            color: "#ebdbb2"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 12
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Z = (x̄ − μ₀) / (σ/√n)")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                        Text {
                            id: formula_specification

                            height: 12
                            width: 136

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 86

                            color: "#928374"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 9
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("12 / 400 · Formula & data")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                }
                Text {
                    id: type_guidance

                    height: 12
                    width: 757

                    anchors.left: parent.left
                    anchors.leftMargin: 20
                    anchors.top: parent.top
                    anchors.topMargin: 162

                    color: "#bdae93"
                    font.family: "Inter"
                    font.pixelSize: 10
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("Tabular numerals for data. Sentence case for labels. No decorative display fonts.")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                    wrapMode: Text.Wrap
                }
            }
            Rectangle {
                id: feedback_and_chart_language

                height: 158
                width: 796

                anchors.left: parent.left
                anchors.top: parent.top
                anchors.topMargin: 224

                border.color: "#504945"
                border.width: 1
                clip: true
                color: "#3c3836"
                radius: 6

                Rectangle {
                    id: section_heading_5

                    height: 16
                    width: 756

                    anchors.left: parent.left
                    anchors.leftMargin: 20
                    anchors.top: parent.top
                    anchors.topMargin: 20

                    clip: true
                    color: "transparent"

                    Text {
                        id: title_6

                        height: 16
                        width: 181

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#ebdbb2"
                        font.family: "Inter"
                        font.pixelSize: 13
                        font.weight: Font.DemiBold
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("06 / Status & chart language")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Text {
                        id: specification_5

                        height: 12
                        width: 120

                        anchors.left: parent.left
                        anchors.leftMargin: 637
                        anchors.top: parent.top
                        anchors.topMargin: 4

                        color: "#928374"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("COLOR + EXPLICIT LABEL")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: status_examples

                    height: 20
                    width: 296

                    anchors.left: parent.left
                    anchors.leftMargin: 20
                    anchors.top: parent.top
                    anchors.topMargin: 50

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: status_badge

                        height: 20
                        width: 77

                        anchors.left: parent.left
                        anchors.top: parent.top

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
                    Rectangle {
                        id: status_badge_1

                        height: 20
                        width: 56

                        anchors.left: parent.left
                        anchors.leftMargin: 87
                        anchors.top: parent.top

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#282828"
                        radius: 4

                        Rectangle {
                            id: indicator_1

                            height: 4
                            width: 4

                            anchors.left: parent.left
                            anchors.leftMargin: 7
                            anchors.top: parent.top
                            anchors.topMargin: 8

                            color: "#83a598"
                            radius: 1
                        }
                        Text {
                            id: status_1

                            height: 12
                            width: 34

                            anchors.left: parent.left
                            anchors.leftMargin: 16
                            anchors.top: parent.top
                            anchors.topMargin: 4

                            color: "#83a598"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 9
                            font.weight: Font.Medium
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("EDITED")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Rectangle {
                        id: status_badge_2

                        height: 20
                        width: 83

                        anchors.left: parent.left
                        anchors.leftMargin: 153
                        anchors.top: parent.top

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#282828"
                        radius: 4

                        Rectangle {
                            id: indicator_2

                            height: 4
                            width: 4

                            anchors.left: parent.left
                            anchors.leftMargin: 7
                            anchors.top: parent.top
                            anchors.topMargin: 8

                            color: "#fb4934"
                            radius: 1
                        }
                        Text {
                            id: status_2

                            height: 12
                            width: 61

                            anchors.left: parent.left
                            anchors.leftMargin: 16
                            anchors.top: parent.top
                            anchors.topMargin: 4

                            color: "#fb4934"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 9
                            font.weight: Font.Medium
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("INPUT ERROR")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Rectangle {
                        id: status_badge_3

                        height: 20
                        width: 50

                        anchors.left: parent.left
                        anchors.leftMargin: 246
                        anchors.top: parent.top

                        border.color: "#504945"
                        border.width: 1
                        clip: true
                        color: "#282828"
                        radius: 4

                        Rectangle {
                            id: indicator_3

                            height: 4
                            width: 4

                            anchors.left: parent.left
                            anchors.leftMargin: 7
                            anchors.top: parent.top
                            anchors.topMargin: 8

                            color: "#bdae93"
                            radius: 1
                        }
                        Text {
                            id: status_3

                            height: 12
                            width: 28

                            anchors.left: parent.left
                            anchors.leftMargin: 16
                            anchors.top: parent.top
                            anchors.topMargin: 4

                            color: "#bdae93"
                            font.family: "JetBrains Mono"
                            font.pixelSize: 9
                            font.weight: Font.Medium
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("READY")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                }
                Rectangle {
                    id: plot_key_examples

                    height: 12
                    width: 756

                    anchors.left: parent.left
                    anchors.leftMargin: 20
                    anchors.top: parent.top
                    anchors.topMargin: 84

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: curve_style

                        height: 12
                        width: 108

                        anchors.left: parent.left
                        anchors.top: parent.top

                        clip: true
                        color: "transparent"

                        Rectangle {
                            id: curve_sample

                            height: 2
                            width: 28

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 5

                            color: "#83a598"
                        }
                        Text {
                            id: label_15

                            height: 12
                            width: 74

                            anchors.left: parent.left
                            anchors.leftMargin: 35
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Density · 2.5 px")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Rectangle {
                        id: tail_style

                        height: 12
                        width: 96

                        anchors.left: parent.left
                        anchors.leftMargin: 132
                        anchors.top: parent.top

                        clip: true
                        color: "transparent"

                        Rectangle {
                            id: fill_sample

                            height: 12
                            width: 20

                            anchors.left: parent.left
                            anchors.top: parent.top

                            color: "#66458588"
                        }
                        Text {
                            id: label_16

                            height: 12
                            width: 70

                            anchors.left: parent.left
                            anchors.leftMargin: 27
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Tail area · 40%")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                    Rectangle {
                        id: grid_style

                        height: 12
                        width: 74

                        anchors.left: parent.left
                        anchors.leftMargin: 252
                        anchors.top: parent.top

                        clip: true
                        color: "transparent"

                        Rectangle {
                            id: grid_sample

                            height: 1
                            width: 20

                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.topMargin: 5.50

                            color: "#928374"
                        }
                        Text {
                            id: label_17

                            height: 12
                            width: 48

                            anchors.left: parent.left
                            anchors.leftMargin: 27
                            anchors.top: parent.top

                            color: "#bdae93"
                            font.family: "Inter"
                            font.pixelSize: 10
                            font.weight: Font.Normal
                            horizontalAlignment: Text.AlignLeft
                            text: qsTr("Grid · 1 px")
                            textFormat: Text.PlainText
                            verticalAlignment: Text.AlignTop
                        }
                    }
                }
                Text {
                    id: status_palette

                    height: 12
                    width: 293

                    anchors.left: parent.left
                    anchors.leftMargin: 20
                    anchors.top: parent.top
                    anchors.topMargin: 110

                    color: "#928374"
                    font.family: "JetBrains Mono"
                    font.pixelSize: 9
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("SUCCESS #b8bb26   /   ERROR #fb4934   /   GRID #3c4241")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
            }
        }
    }
    Rectangle {
        id: layout_and_behavior_specifications

        height: 174
        width: 1216

        anchors.left: parent.left
        anchors.leftMargin: 32
        anchors.top: parent.top
        anchors.topMargin: 963

        clip: true
        color: "transparent"

        Rectangle {
            id: expanded_selector_example

            height: 174
            width: 338

            anchors.left: parent.left
            anchors.top: parent.top

            border.color: "#504945"
            border.width: 1
            clip: true
            color: "#3c3836"
            radius: 6

            Rectangle {
                id: section_heading_6

                height: 16
                width: 306

                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.top: parent.top
                anchors.topMargin: 16

                clip: true
                color: "transparent"

                Text {
                    id: title_7

                    height: 16
                    width: 146

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#ebdbb2"
                    font.family: "Inter"
                    font.pixelSize: 13
                    font.weight: Font.DemiBold
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("07 / Expanded selector")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
            }
            Rectangle {
                id: distribution_menu

                height: 92
                width: 306

                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.top: parent.top
                anchors.topMargin: 42

                border.color: "#83a598"
                border.width: 1
                clip: true
                color: "#242424"
                radius: 4

                Rectangle {
                    id: menu_option

                    height: 28
                    width: 300

                    anchors.left: parent.left
                    anchors.leftMargin: 3
                    anchors.top: parent.top
                    anchors.topMargin: 3

                    clip: true
                    color: "#344547"
                    radius: 3

                    Text {
                        id: label_18

                        height: 13
                        width: 97

                        anchors.left: parent.left
                        anchors.leftMargin: 8
                        anchors.top: parent.top
                        anchors.topMargin: 7.50

                        color: "#ebdbb2"
                        font.family: "Inter"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Normal (Gaussian)")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                    Rectangle {
                        id: check_1

                        height: 12
                        width: 12

                        anchors.left: parent.left
                        anchors.leftMargin: 280
                        anchors.top: parent.top
                        anchors.topMargin: 8

                        clip: true
                        color: "transparent"

                        Shape {
                            id: _vector_7

                            height: 5.50
                            width: 8

                            anchors.bottom: parent.bottom
                            anchors.bottomMargin: parent.height * 0.2917
                            anchors.left: parent.left
                            anchors.leftMargin: parent.width * 0.166667
                            anchors.right: parent.right
                            anchors.rightMargin: parent.width * 0.166733
                            anchors.top: parent.top
                            anchors.topMargin: parent.height * 0.25

                            ShapePath {
                                id: _vector_7_ShapePath0

                                fillColor: "#00000000"
                                strokeColor: "#83a598"
                                strokeWidth: 1.50

                                PathSvg {
                                    id: _vector_7_ShapePath0_PathSvg0

                                    path: "M 7.999199867248535 0 L 2.4997499585151672 5.499599933624268 L 0 2.999781781976873"
                                }
                            }
                        }
                    }
                }
                Rectangle {
                    id: menu_option_1

                    height: 28
                    width: 300

                    anchors.left: parent.left
                    anchors.leftMargin: 3
                    anchors.top: parent.top
                    anchors.topMargin: 32

                    clip: true
                    color: "#00000000"
                    radius: 3

                    Text {
                        id: label_19

                        height: 13
                        width: 45

                        anchors.left: parent.left
                        anchors.leftMargin: 8
                        anchors.top: parent.top
                        anchors.topMargin: 7.50

                        color: "#bdae93"
                        font.family: "Inter"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Binomial")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: menu_option_2

                    height: 28
                    width: 300

                    anchors.left: parent.left
                    anchors.leftMargin: 3
                    anchors.top: parent.top
                    anchors.topMargin: 61

                    clip: true
                    color: "#00000000"
                    radius: 3

                    Text {
                        id: label_20

                        height: 13
                        width: 42

                        anchors.left: parent.left
                        anchors.leftMargin: 8
                        anchors.top: parent.top
                        anchors.topMargin: 7.50

                        color: "#bdae93"
                        font.family: "Inter"
                        font.pixelSize: 11
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("Poisson")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
            }
        }
        Rectangle {
            id: spacing_and_geometry

            height: 174
            width: 862

            anchors.left: parent.left
            anchors.leftMargin: 354
            anchors.top: parent.top

            border.color: "#504945"
            border.width: 1
            clip: true
            color: "#3c3836"
            radius: 6

            Rectangle {
                id: section_heading_7

                height: 16
                width: 830

                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.top: parent.top
                anchors.topMargin: 16

                clip: true
                color: "transparent"

                Text {
                    id: title_8

                    height: 16
                    width: 165

                    anchors.left: parent.left
                    anchors.top: parent.top

                    color: "#ebdbb2"
                    font.family: "Inter"
                    font.pixelSize: 13
                    font.weight: Font.DemiBold
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("08 / Qt Widgets geometry")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
                Text {
                    id: specification_6

                    height: 12
                    width: 99

                    anchors.left: parent.left
                    anchors.leftMargin: 732
                    anchors.top: parent.top
                    anchors.topMargin: 4

                    color: "#928374"
                    font.family: "JetBrains Mono"
                    font.pixelSize: 9
                    font.weight: Font.Normal
                    horizontalAlignment: Text.AlignLeft
                    text: qsTr("DENSE, NOT CRAMPED")
                    textFormat: Text.PlainText
                    verticalAlignment: Text.AlignTop
                }
            }
            Rectangle {
                id: spacing_scale

                height: 42
                width: 830

                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.top: parent.top
                anchors.topMargin: 46

                clip: true
                color: "transparent"

                Rectangle {
                    id: spacing_token

                    height: 39
                    width: 6

                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.topMargin: 3

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: spacing_sample

                        height: 20
                        width: 4

                        anchors.left: parent.left
                        anchors.leftMargin: 1
                        anchors.top: parent.top

                        color: "#458588"
                        radius: 2
                    }
                    Text {
                        id: value_5

                        height: 13
                        width: 7

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 26

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 10
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("4")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: spacing_token_1

                    height: 39
                    width: 8

                    anchors.left: parent.left
                    anchors.leftMargin: 26
                    anchors.top: parent.top
                    anchors.topMargin: 3

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: spacing_sample_1

                        height: 20
                        width: 8

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#458588"
                        radius: 2
                    }
                    Text {
                        id: value_6

                        height: 13
                        width: 7

                        anchors.left: parent.left
                        anchors.leftMargin: 1
                        anchors.top: parent.top
                        anchors.topMargin: 26

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 10
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("8")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: spacing_token_2

                    height: 39
                    width: 12

                    anchors.left: parent.left
                    anchors.leftMargin: 54
                    anchors.top: parent.top
                    anchors.topMargin: 3

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: spacing_sample_2

                        height: 20
                        width: 12

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#458588"
                        radius: 2
                    }
                    Text {
                        id: value_7

                        height: 13
                        width: 13

                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.topMargin: 26

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 10
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("12")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: spacing_token_3

                    height: 39
                    width: 16

                    anchors.left: parent.left
                    anchors.leftMargin: 86
                    anchors.top: parent.top
                    anchors.topMargin: 3

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: spacing_sample_3

                        height: 20
                        width: 16

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#458588"
                        radius: 2
                    }
                    Text {
                        id: value_8

                        height: 13
                        width: 13

                        anchors.left: parent.left
                        anchors.leftMargin: 2
                        anchors.top: parent.top
                        anchors.topMargin: 26

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 10
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("16")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: spacing_token_4

                    height: 39
                    width: 24

                    anchors.left: parent.left
                    anchors.leftMargin: 122
                    anchors.top: parent.top
                    anchors.topMargin: 3

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: spacing_sample_4

                        height: 20
                        width: 24

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#458588"
                        radius: 2
                    }
                    Text {
                        id: value_9

                        height: 13
                        width: 13

                        anchors.left: parent.left
                        anchors.leftMargin: 6
                        anchors.top: parent.top
                        anchors.topMargin: 26

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 10
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("24")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: spacing_token_5

                    height: 39
                    width: 32

                    anchors.left: parent.left
                    anchors.leftMargin: 166
                    anchors.top: parent.top
                    anchors.topMargin: 3

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: spacing_sample_5

                        height: 20
                        width: 32

                        anchors.left: parent.left
                        anchors.top: parent.top

                        color: "#458588"
                        radius: 2
                    }
                    Text {
                        id: value_10

                        height: 13
                        width: 13

                        anchors.left: parent.left
                        anchors.leftMargin: 10
                        anchors.top: parent.top
                        anchors.topMargin: 26

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 10
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("32")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: divider_2

                    height: 38
                    width: 1

                    anchors.left: parent.left
                    anchors.leftMargin: 218
                    anchors.top: parent.top
                    anchors.topMargin: 4

                    color: "#504945"
                }
                Rectangle {
                    id: radius_token

                    height: 42
                    width: 35

                    anchors.left: parent.left
                    anchors.leftMargin: 239
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: corner_sample

                        height: 24
                        width: 35

                        anchors.left: parent.left
                        anchors.top: parent.top

                        border.color: "#928374"
                        border.width: 1
                        color: "#282828"
                        radius: 4
                    }
                    Text {
                        id: value_11

                        height: 12
                        width: 12

                        anchors.left: parent.left
                        anchors.leftMargin: 12
                        anchors.top: parent.top
                        anchors.topMargin: 30

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("R4")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: radius_token_1

                    height: 42
                    width: 35

                    anchors.left: parent.left
                    anchors.leftMargin: 294
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: corner_sample_1

                        height: 24
                        width: 35

                        anchors.left: parent.left
                        anchors.top: parent.top

                        border.color: "#928374"
                        border.width: 1
                        color: "#282828"
                        radius: 6
                    }
                    Text {
                        id: value_12

                        height: 12
                        width: 12

                        anchors.left: parent.left
                        anchors.leftMargin: 12
                        anchors.top: parent.top
                        anchors.topMargin: 30

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("R6")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
                Rectangle {
                    id: radius_token_2

                    height: 42
                    width: 35

                    anchors.left: parent.left
                    anchors.leftMargin: 349
                    anchors.top: parent.top

                    clip: true
                    color: "transparent"

                    Rectangle {
                        id: corner_sample_2

                        height: 24
                        width: 35

                        anchors.left: parent.left
                        anchors.top: parent.top

                        border.color: "#928374"
                        border.width: 1
                        color: "#282828"
                        radius: 8
                    }
                    Text {
                        id: value_13

                        height: 12
                        width: 12

                        anchors.left: parent.left
                        anchors.leftMargin: 12
                        anchors.top: parent.top
                        anchors.topMargin: 30

                        color: "#bdae93"
                        font.family: "JetBrains Mono"
                        font.pixelSize: 9
                        font.weight: Font.Normal
                        horizontalAlignment: Text.AlignLeft
                        text: qsTr("R8")
                        textFormat: Text.PlainText
                        verticalAlignment: Text.AlignTop
                    }
                }
            }
            Text {
                id: geometry_guidance

                height: 32
                width: 831

                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.top: parent.top
                anchors.topMargin: 102

                color: "#bdae93"
                font.family: "Inter"
                font.pixelSize: 10
                font.weight: Font.Normal
                horizontalAlignment: Text.AlignLeft
                lineHeight: 16
                lineHeightMode: Text.FixedHeight
                text: qsTr("Panel inset 12–16 px · Section gap 12 px · Label gap 6 px · Borders 1 px\nUse 4 px controls, 6 px panels and 8 px grouped surfaces. No oversized pills.")
                textFormat: Text.PlainText
                verticalAlignment: Text.AlignTop
                wrapMode: Text.Wrap
            }
        }
    }
    Image {
        id: guide_footer

        anchors.left: parent.left
        anchors.leftMargin: 32
        anchors.top: parent.top
        anchors.topMargin: 1157

        clip: true
        source: Qt.resolvedUrl("assets/guide_footer.svg")

        Text {
            id: artifact_note

            height: 12
            width: 366

            anchors.left: parent.left
            anchors.top: parent.top
            anchors.topMargin: 12

            color: "#928374"
            font.family: "Inter"
            font.pixelSize: 10
            font.weight: Font.Normal
            horizontalAlignment: Text.AlignLeft
            text: qsTr("Editable UI examples · Scientific-instrument clarity, familiar desktop behavior.")
            textFormat: Text.PlainText
            verticalAlignment: Text.AlignTop
        }
        Text {
            id: product_signature

            height: 12
            width: 126

            anchors.left: parent.left
            anchors.leftMargin: 1091
            anchors.top: parent.top
            anchors.topMargin: 12

            color: "#83a598"
            font.family: "JetBrains Mono"
            font.pixelSize: 9
            font.weight: Font.Normal
            horizontalAlignment: Text.AlignLeft
            text: qsTr("MATH 105 / BLUE GRUVBOX")
            textFormat: Text.PlainText
            verticalAlignment: Text.AlignTop
        }
    }
}