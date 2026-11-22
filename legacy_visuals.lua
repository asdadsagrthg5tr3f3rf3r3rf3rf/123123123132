-- Standalone port of the Legacy watermark controls to the public Lua API.
local storage_key = "legacy_visuals.watermark.v1"
local tab, container = "LUA", "A"

local enabled = ui.new_checkbox(tab, container, "Legacy watermark")
local style = ui.new_combobox(tab, container, "Legacy watermark style", "Default", "Simple", "Alternative")
local position = ui.new_combobox(tab, container, "Legacy watermark position", "Top-right", "Bottom-center")
local title = ui.new_textbox(tab, container, "Legacy watermark text")
local accent = ui.new_color_picker(tab, container, "Legacy watermark accent", 255, 255, 255, 255)
local background = ui.new_color_picker(tab, container, "Legacy watermark background", 50, 50, 50, 255)
local show_fps = ui.new_checkbox(tab, container, "Legacy watermark FPS")
local show_ping = ui.new_checkbox(tab, container, "Legacy watermark ping")
local show_clock = ui.new_checkbox(tab, container, "Legacy watermark clock")
local font = ui.new_combobox(tab, container, "Legacy watermark font", "Default", "Small", "Bold")

local controls = {style, position, title, accent, background, show_fps, show_ping, show_clock, font}
local font_flags = {Default = "", Small = "-", Bold = "b"}

local function restore_color(ref, values)
    if type(values) ~= "table" then return end
    for i = 1, 4 do
        local value = values[i]
        if type(value) ~= "number" or value ~= value or value < 0 or value > 255 then return end
    end
    ui.set(ref, math.floor(values[1]), math.floor(values[2]), math.floor(values[3]), math.floor(values[4]))
end

local settings = database.read(storage_key)
if type(settings) == "table" then
    ui.set(enabled, settings.enabled == true)
    ui.set(show_fps, settings.fps == true)
    ui.set(show_ping, settings.ping == true)
    ui.set(show_clock, settings.clock == true)
    if settings.style == "Simple" or settings.style == "Alternative" then ui.set(style, settings.style) end
    if settings.position == "Bottom-center" then ui.set(position, settings.position) end
    if settings.font == "Small" or settings.font == "Bold" then ui.set(font, settings.font) end
    if type(settings.title) == "string" then ui.set(title, settings.title) end
    restore_color(accent, settings.accent)
    restore_color(background, settings.background)
else
    ui.set(show_fps, true)
end

local function update_controls()
    local visible = ui.get(enabled)
    for i = 1, #controls do ui.set_visible(controls[i], visible) end
end

ui.set_callback(enabled, update_controls)
update_controls()

client.set_event_callback("shutdown", function()
    database.write(storage_key, {
        enabled = ui.get(enabled),
        style = ui.get(style),
        position = ui.get(position),
        font = ui.get(font),
        title = ui.get(title),
        accent = {ui.get(accent)},
        background = {ui.get(background)},
        fps = ui.get(show_fps),
        ping = ui.get(show_ping),
        clock = ui.get(show_clock),
    })
    database.flush()
end)

local function rounded(value)
    return math.floor(value + 0.5)
end

client.set_event_callback("paint_ui", function()
    if not ui.get(enabled) then return end
    local width, height = client.screen_size()
    if width <= 24 or height <= 24 then return end

    local caption = ui.get(title):gsub("%c", " ")
    local parts = {caption ~= "" and caption or "legacy"}
    if ui.get(show_fps) then
        local frame_time = globals.absoluteframetime()
        if frame_time > 0 then parts[#parts + 1] = rounded(1 / frame_time) .. " FPS" end
    end
    if ui.get(show_ping) then
        local latency = client.latency()
        if latency and latency > 0 then parts[#parts + 1] = rounded(latency * 1000) .. " ms" end
    end
    if ui.get(show_clock) then
        local hours, minutes = client.system_time()
        if hours and minutes then parts[#parts + 1] = string.format("%02d:%02d", hours, minutes) end
    end
    local text = table.concat(parts, "  |  ")
    local flags = font_flags[ui.get(font)] or ""
    local text_width, text_height = renderer.measure_text(flags, text)
    if text_width <= 0 or text_height <= 0 then return end

    local margin, padding = 12, 8
    local box_width = math.min(text_width + 2 * padding, width - 2 * margin)
    local box_height = text_height + 2 * padding
    if box_width <= 2 * padding or box_height + 2 * margin > height then return end
    local x, y = width - margin - box_width, margin
    if ui.get(position) == "Bottom-center" then
        x, y = math.floor((width - box_width) / 2), height - margin - box_height
    end
    local r, g, b, a = ui.get(accent)
    local selected_style = ui.get(style)
    if selected_style ~= "Simple" then
        renderer.rectangle(x, y, box_width, box_height, ui.get(background))
        if selected_style == "Alternative" then
            renderer.rectangle(x, y, 2, box_height, r, g, b, a)
        else
            renderer.rectangle(x, y, box_width, 2, r, g, b, a)
        end
    end
    renderer.text(x + padding, y + padding, r, g, b, a, flags, box_width - 2 * padding, text)
end)
