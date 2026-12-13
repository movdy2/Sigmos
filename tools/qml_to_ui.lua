#!/usr/bin/env lua5.4
-- Converts the Figma-for-Qt exports in `figma/*.qml` into Qt Designer forms.
--
-- The exports are absolute-positioned trees (Rectangle / Text / Image / Shape with `anchors` to the
-- parent), which map one to one onto widgets: a Rectangle becomes a QFrame, a Text a QLabel, an
-- Image a styled QLabel, and a Shape is written out as a small SVG and shown as a stretched image.
-- Colours, radii, borders and fonts travel in each widget's stylesheet, so the form looks like the
-- design without any code behind it.
--
-- Usage:
--   lua5.4 tools/qml_to_ui.lua                 regenerate the forms, the shape icons and the .qrc
--   lua5.4 tools/qml_to_ui.lua --check         fail unless the files on disk are up to date
local function dirname(path)
    return path:match('^(.*)/[^/]+$') or '.'
end

-- The class name of each form is a decision, not a transformation of a file name.
local CLASS_NAMES = {
    ['MATH_105_Probability_Statistics_Assistant'] = 'MainShell',
    ['Blue_Gruvbox_Component_Style_Guide'] = 'StyleGuide',
    ['Hypothesis_Testing_One_Sample_t_Test'] = 'OneSampleTTest',
    ['Hypothesis_Testing_Two_Sample_t_Test'] = 'TwoSampleTTest',
    ['One_Sample_t_Test_Ready'] = 'OneSampleReady',
    ['One_Sample_t_Test_Edited'] = 'OneSampleEdited',
    ['One_Sample_t_Test_Input_Error'] = 'OneSampleInputError',
}

local SOURCE_DIR = 'figma'
local FORM_DIR = 'src/ui/design'
local SHAPE_DIR = 'figma/assets/shapes'
local RESOURCE_FILE = 'figma/design.qrc'

-- ------------------------------------------------------------------ parsing ------

local function parse(text)
    local root = { kind = 'document', props = {}, children = {} }
    local stack = { { indent = -1, node = root } }
    for line in (text .. '\n'):gmatch('([^\n]*)\n') do
        local indent = #(line:match('^( *)') or '')
        local item = line:match('^%s*(%a[%w]*)%s*{%s*$')
        local key, value = line:match('^%s*([%w%.]+)%s*:%s*(.-)%s*$')
        if item then
            while #stack > 1 and stack[#stack].indent >= indent do
                table.remove(stack)
            end
            local node = { kind = item, props = {}, children = {} }
            local parent = stack[#stack].node
            parent.children[#parent.children + 1] = node
            stack[#stack + 1] = { indent = indent, node = node }
        elseif key then
            -- A property belongs to the closest item that is less indented than it is.
            for index = #stack, 1, -1 do
                if stack[index].indent < indent then
                    stack[index].node.props[key] = value
                    break
                end
            end
        elseif line:match('^%s*}%s*$') then
            while #stack > 1 and stack[#stack].indent >= indent do
                table.remove(stack)
            end
        end
    end
    return root
end

-- --------------------------------------------------------------------- maths ------

-- `parent.width * 0.208333` and friends: only arithmetic over the parent size is allowed, so the
-- string is checked before it is compiled.
local function evaluate(expression, parentWidth, parentHeight)
    if not expression or expression == '' then
        return nil
    end
    parentWidth = parentWidth or 0
    parentHeight = parentHeight or 0
    local text = expression
        :gsub('parent%.width', '(' .. string.format('%.10g', parentWidth) .. ')')
        :gsub('parent%.height', '(' .. string.format('%.10g', parentHeight) .. ')')
    if text:find('[^%d%.%+%-%*/%(%)%seE]') then
        return nil
    end
    local chunk = load('return ' .. text)
    if not chunk then
        return nil
    end
    local ok, value = pcall(chunk)
    if ok and type(value) == 'number' and value == value then
        return value
    end
    return nil
end

-- The geometry of one item, in its parent's coordinates.
local function geometry(item, parentWidth, parentHeight)
    local props = item.props
    local left = props['anchors.left'] == 'parent.left'
    local right = props['anchors.right'] == 'parent.right'
    local top = props['anchors.top'] == 'parent.top'
    local bottom = props['anchors.bottom'] == 'parent.bottom'
    local lm = evaluate(props['anchors.leftMargin'], parentWidth, parentHeight) or 0
    local rm = evaluate(props['anchors.rightMargin'], parentWidth, parentHeight) or 0
    local tm = evaluate(props['anchors.topMargin'], parentWidth, parentHeight) or 0
    local bm = evaluate(props['anchors.bottomMargin'], parentWidth, parentHeight) or 0

    local width = evaluate(props.width, parentWidth, parentHeight)
    local height = evaluate(props.height, parentWidth, parentHeight)
    if not width and left and right then
        width = parentWidth - lm - rm
    end
    if not height and top and bottom then
        height = parentHeight - tm - bm
    end
    width = width or 0
    height = height or 0

    local x = 0
    local y = 0
    if left then
        x = lm
    elseif right then
        x = parentWidth - rm - width
    end
    if top then
        y = tm
    elseif bottom then
        y = parentHeight - bm - height
    end
    return x, y, width, height
end

-- --------------------------------------------------------------------- style ------

local function round(value)
    return math.floor(value + 0.5)
end

-- QML colours are `#RRGGBB` or `#AARRGGBB`; a widget's stylesheet wants CSS.
local function cssColor(color)
    if not color then
        return nil
    end
    if color == 'transparent' then
        return 'transparent'
    end
    local hex = color:match('^#(%x+)$')
    if not hex then
        return nil
    end
    if #hex == 6 then
        return '#' .. hex:lower()
    end
    if #hex == 8 then
        local alpha = tonumber(hex:sub(1, 2), 16) / 255
        local red = tonumber(hex:sub(3, 4), 16)
        local green = tonumber(hex:sub(5, 6), 16)
        local blue = tonumber(hex:sub(7, 8), 16)
        return string.format('rgba(%d, %d, %d, %.3f)', red, green, blue, alpha)
    end
    return nil
end

local function escape(text)
    local replaced = text
        :gsub('&', '&amp;')
        :gsub('<', '&lt;')
        :gsub('>', '&gt;')
    return replaced
end

local function escapeAttribute(text)
    return escape(text):gsub('"', '&quot;')
end

local function unquote(value)
    local inner = value:match('^qsTr%("(.*)"%)$') or value:match('^"(.*)"$')
    if not inner then
        return value
    end
    inner = inner:gsub('\\"', '"'):gsub('\\n', '\n'):gsub('\\\\', '\\')
    return inner
end

local function alignmentOf(item)
    local parts = {}
    local horizontal = item.props.horizontalAlignment
    if horizontal == 'Text.AlignHCenter' then
        parts[#parts + 1] = 'Qt::AlignHCenter'
    elseif horizontal == 'Text.AlignRight' then
        parts[#parts + 1] = 'Qt::AlignRight'
    else
        parts[#parts + 1] = 'Qt::AlignLeft'
    end
    local vertical = item.props.verticalAlignment
    if vertical == 'Text.AlignVCenter' then
        parts[#parts + 1] = 'Qt::AlignVCenter'
    elseif vertical == 'Text.AlignBottom' then
        parts[#parts + 1] = 'Qt::AlignBottom'
    else
        parts[#parts + 1] = 'Qt::AlignTop'
    end
    return table.concat(parts, '|')
end

-- Qt Quick names a weight, Qt Designer takes the number: Medium is 500, DemiBold 600, Bold 700.
local WEIGHTS = {
    ['Font.Light'] = '300',
    ['Font.Normal'] = '400',
    ['Font.Medium'] = '500',
    ['Font.DemiBold'] = '600',
    ['Font.Bold'] = '700',
}

-- The font and colour of a Text item, as one stylesheet.
local function textStyle(item)
    local rules = {}
    local color = cssColor(item.props.color)
    if color then
        rules[#rules + 1] = 'color: ' .. color
    end
    local family = item.props['font.family']
    if family then
        rules[#rules + 1] = string.format('font-family: "%s"', unquote(family))
    end
    local size = evaluate(item.props['font.pixelSize'])
    if size and size > 0 then
        rules[#rules + 1] = string.format('font-size: %dpx', round(size))
    end
    local weight = WEIGHTS[item.props['font.weight']]
    if weight then
        rules[#rules + 1] = 'font-weight: ' .. weight
    end
    if item.props['font.italic'] == 'true' then
        rules[#rules + 1] = 'font-style: italic'
    end
    return table.concat(rules, '; ')
end

-- A Rectangle is a background, a border and a corner radius.
local function rectangleStyle(item)
    local rules = {}
    local color = cssColor(item.props.color)
    if color then
        rules[#rules + 1] = 'background-color: ' .. color
    end
    local radius = evaluate(item.props.radius)
    if radius and radius > 0 then
        rules[#rules + 1] = string.format('border-radius: %dpx', round(radius))
    end
    local borderWidth = evaluate(item.props['border.width'])
    local borderColor = cssColor(item.props['border.color'])
    if borderWidth and borderWidth > 0 and borderColor then
        rules[#rules + 1] = string.format('border: %dpx solid %s', round(borderWidth), borderColor)
    end
    return table.concat(rules, '; ')
end

-- The exported images are sized by their own pixels: the QML gives them anchors and no width, and
-- Qt Quick falls back to the source's size. So does the converter.
local function assetSize(path)
    local handle = io.open(SOURCE_DIR .. '/' .. path, 'rb')
    if not handle then
        return nil
    end
    local data = handle:read('*a')
    handle:close()
    if path:match('%.svg$') then
        local width = data:match('width="([%d%.]+)') or data:match('viewBox="[%d%.%-]+ [%d%.%-]+ ([%d%.]+)')
        local height = data:match('height="([%d%.]+)') or data:match('viewBox="[%d%.%-]+ [%d%.%-]+ [%d%.]+ ([%d%.]+)')
        return tonumber(width), tonumber(height)
    end
    if path:match('%.png$') and #data > 24 then
        local function word(offset)
            local a, b, c, d = data:byte(offset, offset + 3)
            return ((a * 256 + b) * 256 + c) * 256 + d
        end
        return word(17), word(21)
    end
    return nil
end

-- --------------------------------------------------------------------- shapes ------

local function pathBounds(path)
    local minX, minY, maxX, maxY = math.huge, math.huge, -math.huge, -math.huge
    local numbers = {}
    for number in path:gmatch('-?%d+%.?%d*') do
        numbers[#numbers + 1] = tonumber(number)
    end
    for index = 1, #numbers - 1, 2 do
        local x, y = numbers[index], numbers[index + 1]
        if x < minX then minX = x end
        if x > maxX then maxX = x end
        if y < minY then minY = y end
        if y > maxY then maxY = y end
    end
    if minX == math.huge then
        return 0, 0, 1, 1
    end
    return minX, minY, math.max(maxX - minX, 0.5), math.max(maxY - minY, 0.5)
end

local function shapeSvg(item)
    local paths = {}
    local strokeWidth = 1
    local minX, minY = math.huge, math.huge
    local maxX, maxY = -math.huge, -math.huge
    for _, child in ipairs(item.children) do
        if child.kind == 'ShapePath' then
            for _, grandchild in ipairs(child.children) do
                local data = grandchild.props.path
                if data then
                    data = data:gsub('^"(.*)"$', '%1')
                    local bx, by, bw, bh = pathBounds(data)
                    minX = math.min(minX, bx)
                    minY = math.min(minY, by)
                    maxX = math.max(maxX, bx + bw)
                    maxY = math.max(maxY, by + bh)
                    local fill = cssColor(child.props.fillColor) or 'none'
                    local stroke = cssColor(child.props.strokeColor)
                    local width = evaluate(child.props.strokeWidth) or 0
                    if width > 0 then
                        strokeWidth = width
                    end
                    local attributes = { string.format('d="%s"', escapeAttribute(data)) }
                    attributes[#attributes + 1] = string.format('fill="%s"', fill)
                    if stroke then
                        attributes[#attributes + 1] = string.format('stroke="%s"', stroke)
                        attributes[#attributes + 1] = string.format('stroke-width="%.2f"', width)
                    end
                    paths[#paths + 1] = '<path ' .. table.concat(attributes, ' ') .. '/>'
                end
            end
        end
    end
    if #paths == 0 then
        return nil
    end
    local padding = strokeWidth / 2
    if minX == math.huge then
        minX, minY, maxX, maxY = 0, 0, 1, 1
    end
    local width = math.max(maxX - minX, 0.5) + padding * 2
    local height = math.max(maxY - minY, 0.5) + padding * 2
    local svg = string.format(
        '<svg xmlns="http://www.w3.org/2000/svg" width="%.2f" height="%.2f" viewBox="%.2f %.2f %.2f %.2f">\n%s\n</svg>\n',
        width, height, minX - padding, minY - padding, width, height, table.concat(paths, '\n'))
    return svg
end

-- -------------------------------------------------------------------- emitting ------

local function sanitizeName(id)
    local name = (id or 'item'):gsub('[^%w_]', '_')
    if name:match('^%d') then
        name = 'item_' .. name
    end
    return name
end

local Emitter = {}
Emitter.__index = Emitter

function Emitter.new()
    return setmetatable({ lines = {}, shapes = {}, assets = {}, used = {} }, Emitter)
end

function Emitter:unique(id)
    local base = sanitizeName(id)
    local name = base
    local counter = 1
    while self.used[name] do
        counter = counter + 1
        name = base .. '_' .. counter
    end
    self.used[name] = true
    return name
end

function Emitter:widget(class, name, x, y, width, height, style, extra)
    local lines = self.lines
    lines[#lines + 1] = string.format(
        '<widget class="%s" name="%s"><property name="geometry"><rect><x>%d</x><y>%d</y><width>%d</width><height>%d</height></rect></property>',
        class, name, round(x), round(y), round(width), round(height))
    if style and style ~= '' then
        lines[#lines + 1] = string.format('<property name="styleSheet"><string notr="true">%s</string></property>',
            escape(style))
    end
    if extra then
        lines[#lines + 1] = extra
    end
end

function Emitter:close()
    self.lines[#self.lines + 1] = '</widget>'
end

function Emitter:emit(item, originX, originY, parentWidth, parentHeight, className)
    -- `geometry` answers in the parent's coordinates, which is what a .ui form stores; the absolute
    -- position is only needed to lay the children out.
    local x, y, width, height = geometry(item, parentWidth, parentHeight)
    local absoluteX, absoluteY = originX + x, originY + y
    local name = self:unique(item.props.id)

    if item.kind == 'Text' then
        local text = unquote(item.props.text or '')
        local wrap = item.props.wrapMode ~= nil
        self:widget('QLabel', name, x, y, width, height, textStyle(item),
            string.format('<property name="text"><string>%s</string></property>', escape(text))
            .. string.format('<property name="alignment"><set>%s</set></property>', alignmentOf(item))
            .. string.format('<property name="wordWrap"><bool>%s</bool></property>', wrap and 'true' or 'false'))
        self:close()
        return
    end

    if item.kind == 'Image' then
        -- An image is a frame with the picture behind it, so the widgets drawn on top of it (a title
        -- bar carries the title, for instance) still have a parent to sit in.
        local asset = (item.props.source or ''):match('^Qt%.resolvedUrl%("(.-)"%)$')
            or (item.props.source or ''):match('^"(.-)"$')
        if asset and (width <= 0 or height <= 0) then
            local assetWidth, assetHeight = assetSize(asset)
            if assetWidth then
                x, y, width, height = geometry(item, parentWidth, parentHeight)
                width = width > 0 and width or assetWidth
                height = height > 0 and height or assetHeight
                absoluteX, absoluteY = originX + x, originY + y
            end
        end
        local style = ''
        if asset then
            -- The design has a few empty image placeholders; they stay empty frames.
            self.assets[asset] = true
            style = string.format(
                'background-image: url(:/design/%s); background-repeat: no-repeat; background-position: center;',
                asset)
        end
        self:widget('QFrame', name, x, y, width, height, style,
            '<property name="frameShape"><enum>QFrame::NoFrame</enum></property>')
        for _, child in ipairs(item.children) do
            self:emit(child, absoluteX, absoluteY, width, height, className)
        end
        self:close()
        return
    end

    if item.kind == 'Shape' then
        local svg = shapeSvg(item)
        if svg then
            local file = string.format('%s/%s_%s.svg', SHAPE_DIR, className, sanitizeName(item.props.id))
            self.shapes[file] = svg
            local style = string.format('border-image: url(:/design/shapes/%s_%s.svg) 0 0 0 0 stretch stretch;',
                className, sanitizeName(item.props.id))
            self:widget('QLabel', name, x, y, width, height, style, nil)
            self:close()
        end
        return
    end

    -- An Item or Rectangle: a plain frame, with its own children inside it.
    local style = rectangleStyle(item)
    self:widget('QFrame', name, x, y, width, height, style,
        '<property name="frameShape"><enum>QFrame::NoFrame</enum></property>')
    for _, child in ipairs(item.children) do
        self:emit(child, absoluteX, absoluteY, width, height, className)
    end
    self:close()
end

function Emitter:document(className, item, width, height)
    local lines = self.lines
    lines[#lines + 1] = '<?xml version="1.0" encoding="UTF-8"?>'
    lines[#lines + 1] = '<ui version="4.0">'
    lines[#lines + 1] = '<class>' .. className .. '</class>'
    self:widget('QWidget', className, 0, 0, width, height, rectangleStyle(item),
        string.format('<property name="minimumSize"><size><width>%d</width><height>%d</height></size></property>',
            round(width), round(height)))
    for _, child in ipairs(item.children) do
        self:emit(child, 0, 0, width, height, className)
    end
    self:close()
    lines[#lines + 1] = '<resources/>'
    lines[#lines + 1] = '<connections/>'
    lines[#lines + 1] = '</ui>'
    return table.concat(lines, '\n') .. '\n'
end

-- ----------------------------------------------------------------------- files ------

local function readFile(path)
    local file = assert(io.open(path, 'rb'))
    local content = file:read('*a')
    file:close()
    return content
end

local function writeFile(path, content)
    local directory = dirname(path)
    os.execute(string.format('mkdir -p "%s"', directory))
    local file = assert(io.open(path, 'wb'))
    file:write(content)
    file:close()
end

-- The design project file lists its own screens, so the converter reads that list instead of
-- guessing from a directory (and it works without a shell).
local function qmlFiles()
    local project = readFile(SOURCE_DIR .. '/Untitled.qmlproject')
    local files = {}
    local seen = {}
    for name in project:gmatch('"([^"]+%.qml)"') do
        local path = SOURCE_DIR .. '/' .. name
        if not seen[path] then
            local handle = io.open(path, 'rb')
            if handle then
                handle:close()
                seen[path] = true
                files[#files + 1] = path
            end
        end
    end
    table.sort(files)
    return files
end

local function convert()
    local outputs = {}
    local assets = {}
    for _, path in ipairs(qmlFiles()) do
        local stem = path:match('([^/]+)%.qml$')
        local className = CLASS_NAMES[stem]
        if className then
            local document = parse(readFile(path))
            local root
            for _, child in ipairs(document.children) do
                if child.kind == 'Rectangle' or child.kind == 'Item' then
                    root = child
                    break
                end
            end
            assert(root, 'no root item in ' .. path)
            local width = evaluate(root.props.width) or 1280
            local height = evaluate(root.props.height) or 800
            local emitter = Emitter.new()
            local form = emitter:document(className, root, width, height)
            outputs[FORM_DIR .. '/' .. className .. '.ui'] = form
            for file, svg in pairs(emitter.shapes) do
                outputs[file] = svg
            end
            for asset in pairs(emitter.assets) do
                assets[asset] = true
            end
        end
    end

    -- One resource file for the design: the images the forms show, the icons written above, and the
    -- fonts the designs were drawn in.
    local entries = {}
    for asset in pairs(assets) do
        entries[#entries + 1] = '    <file alias="' .. asset .. '">assets/' .. asset:gsub('^assets/', '') .. '</file>'
    end
    for file in pairs(outputs) do
        local shape = file:match('^' .. SHAPE_DIR .. '/()')
        if shape then
            local name = file:sub(shape)
            entries[#entries + 1] = '    <file alias="shapes/' .. name .. '">assets/shapes/' .. name .. '</file>'
        end
    end
    for _, font in ipairs({ 'inter-regular.ttf', 'inter-semibold.ttf', 'jetbrainsmono-medium.ttf', 'jetbrainsmono-regular.ttf' }) do
        entries[#entries + 1] = '    <file alias="fonts/' .. font .. '">fonts/' .. font .. '</file>'
    end
    table.sort(entries)
    local qrc = '<?xml version="1.0" encoding="UTF-8"?>\n<RCC>\n  <qresource prefix="/design">\n'
        .. table.concat(entries, '\n') .. '\n  </qresource>\n</RCC>\n'
    outputs[RESOURCE_FILE] = qrc
    return outputs
end

local function main()
    local check = false
    for index = 1, #arg do
        if arg[index] == '--check' then
            check = true
        end
    end

    local outputs = convert()
    local names = {}
    for path in pairs(outputs) do
        names[#names + 1] = path
    end
    table.sort(names)

    local stale = {}
    for _, path in ipairs(names) do
        if check then
            local existing = io.open(path, 'rb')
            if not existing then
                stale[#stale + 1] = path .. ' (missing)'
            else
                local content = existing:read('*a')
                existing:close()
                if content ~= outputs[path] then
                    stale[#stale + 1] = path .. ' (out of date)'
                end
            end
        else
            writeFile(path, outputs[path])
        end
    end

    if check then
        if #stale > 0 then
            for _, entry in ipairs(stale) do
                io.stderr:write('qml_to_ui: ' .. entry .. '\n')
            end
            io.stderr:write(string.format('qml_to_ui: %d file(s) differ; run tools/qml_to_ui.lua\n', #stale))
            os.exit(1)
        end
        print(string.format('qml_to_ui: %d generated file(s) are up to date', #names))
        return
    end
    print(string.format('qml_to_ui: wrote %d file(s) from %s', #names, SOURCE_DIR))
end

main()
