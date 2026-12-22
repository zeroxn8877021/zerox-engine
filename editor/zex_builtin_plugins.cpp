/**************************************************************************/
/*  zex_builtin_plugins.cpp                                               */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             GODOT ENGINE                               */
/*                        https://godotengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#include "zex_builtin_plugins.h"

#include "core/io/dir_access.h"
#include "core/io/file_access.h"
#include "core/os/os.h"

// Zex Engine: embedded copies of the addons/ plugin sources from the engine
// repo. If a plugin under addons/ changes, regenerate the matching string
// below from the repo file so new projects get the same code.

namespace {

struct ZexBuiltinPluginFile {
	const char *relative_path; // Relative to the project root, e.g. "addons/zex_block_scripting/plugin.gd".
	const char *content;
};

struct ZexBuiltinPlugin {
	const char *name; // Folder name under addons/.
	const ZexBuiltinPluginFile *files;
	int file_count;
};

const ZexBuiltinPluginFile zex_block_scripting_files[] = {
	{ "addons/zex_block_scripting/plugin.cfg", R"ZEXEOF([plugin]

name="Z Block Scripting"
description="Blocks par click karke .zx script banao, bina code likhe. By Paras Sharma, Zex Studio."
author="Paras Sharma (Zex Studio)"
version="1.2.0"
script="plugin.gd"
)ZEXEOF" },
	{ "addons/zex_block_scripting/plugin.gd", R"ZEXEOF(@tool
extends EditorPlugin
# Z Block Scripting - built-in feature of Zex Engine
# Creator: Paras Sharma (Zex Studio)
# Block par click karo, neeche code preview mein uska .zx code jud jayega.
# "Save .zx" se preview ek .zx script file mein save ho jata hai.

const VELVET_BG := Color("#1a0508")
const VELVET_PANEL := Color("#2b0a10")
const VELVET_ACCENT := Color("#c1122f")
const VELVET_ACCENT_LIGHT := Color("#e5383b")
const VELVET_TEXT := Color("#f5e9eb")
const VELVET_MUTED := Color("#b98a92")

const DEFAULT_CODE := "extends Node2D\n# Z Block Scripting se bani .zx script - Zex Engine\n# Creator: Paras Sharma (Zex Studio)\n"

# Har block: category, button ka naam, aur preview mein judne wala code.
const BLOCKS: Array = [
    {"cat": "Events", "label": "Jab game shuru ho (_ready)", "code": "\nfunc _ready() -> void:\n\tprint(\"Game shuru\")\n"},
    {"cat": "Events", "label": "Har frame (_process)", "code": "\nfunc _process(delta: float) -> void:\n\tpass\n"},
    {"cat": "Events", "label": "Physics frame (_physics_process)", "code": "\nfunc _physics_process(delta: float) -> void:\n\tpass\n"},
    {"cat": "Events", "label": "Input aaye (_input)", "code": "\nfunc _input(event: InputEvent) -> void:\n\tif event.is_action_pressed(\"ui_accept\"):\n\t\tprint(\"Accept dabaya\")\n"},
    {"cat": "Events", "label": "Button dabne par", "code": "\nfunc _on_button_pressed() -> void:\n\tprint(\"Button dabaya\")\n"},
    {"cat": "Motion", "label": "Daayein chalo", "code": "\tposition.x += 200.0 * delta\n"},
    {"cat": "Motion", "label": "Baayein chalo", "code": "\tposition.x -= 200.0 * delta\n"},
    {"cat": "Motion", "label": "Upar chalo", "code": "\tposition.y -= 200.0 * delta\n"},
    {"cat": "Motion", "label": "Neeche chalo", "code": "\tposition.y += 200.0 * delta\n"},
    {"cat": "Motion", "label": "Velocity se chalo (CharacterBody2D)", "code": "\tvelocity.x = 200.0\n\tmove_and_slide()\n"},
    {"cat": "Motion", "label": "Jump karo", "code": "\tif is_on_floor():\n\t\tvelocity.y = -400.0\n"},
    {"cat": "Motion", "label": "Ghoomo (rotate)", "code": "\trotation += 1.0 * delta\n"},
    {"cat": "Control", "label": "Agar (if)", "code": "\tif true:\n\t\tpass\n"},
    {"cat": "Control", "label": "Agar / warna (if-else)", "code": "\tif true:\n\t\tpass\n\telse:\n\t\tpass\n"},
    {"cat": "Control", "label": "Dohrana (for loop)", "code": "\tfor i in range(5):\n\t\tprint(i)\n"},
    {"cat": "Control", "label": "Thoda ruko (wait)", "code": "\tawait get_tree().create_timer(1.0).timeout\n"},
    {"cat": "Variables", "label": "Score variable", "code": "\nvar score: int = 0\n"},
    {"cat": "Variables", "label": "Speed variable (Inspector mein)", "code": "\n@export var speed: float = 200.0\n"},
    {"cat": "Variables", "label": "Score badhao", "code": "\tscore += 1\n"},
    {"cat": "Looks", "label": "Dikhao / chhupao", "code": "\tvisible = not visible\n"},
    {"cat": "Looks", "label": "Rang badlo", "code": "\tmodulate = Color(1.0, 0.2, 0.3)\n"},
    {"cat": "Sound", "label": "Sound bajao", "code": "\t$AudioStreamPlayer.play()\n"},
    {"cat": "Objects", "label": "Khud ko hatao (queue_free)", "code": "\tqueue_free()\n"},
    {"cat": "Objects", "label": "Scene badlo", "code": "\tget_tree().change_scene_to_file(\"res://main.tscn\")\n"},
    {"cat": "Objects", "label": "Scene dobara shuru karo", "code": "\tget_tree().reload_current_scene()\n"},
    {"cat": "Mobile", "label": "Touch check karo", "code": "\tif event is InputEventScreenTouch and event.pressed:\n\t\tprint(\"Touch hua: \", event.position)\n"},
    {"cat": "Mobile", "label": "Phone vibrate karo", "code": "\tInput.vibrate_handheld(100)\n"},
    {"cat": "Mobile", "label": "Joystick direction lo (ZTouchJoystick)", "code": "\tvar dir: Vector2 = $ZTouchJoystick.value\n\tposition += dir * 200.0 * delta\n"},
    {"cat": "Mobile", "label": "Touch button dabne par (ZTouchButton)", "code": "\nfunc _on_z_touch_button_pressed() -> void:\n\tprint(\"Touch button dabaya\")\n"},
    {"cat": "Mobile", "label": "Joystick se CharacterBody chalao", "code": "\tvelocity = $ZTouchJoystick.value * 200.0\n\tmove_and_slide()\n"},
    {"cat": "Debug", "label": "Print karo", "code": "\tprint(\"Hello Zex\")\n"},
    {"cat": "Debug", "label": "Score print karo", "code": "\tprint(\"Score: \", score)\n"},
]

var dock: VBoxContainer
var preview: TextEdit
var status_label: Label
var save_dialog: FileDialog


func _enter_tree() -> void:
    dock = VBoxContainer.new()
    dock.name = "Z Blocks"
    dock.custom_minimum_size = Vector2(260.0, 0.0)
    dock.add_theme_constant_override("separation", 6)

    var title := Label.new()
    title.text = "Z Block Scripting"
    title.add_theme_color_override("font_color", VELVET_ACCENT_LIGHT)
    title.add_theme_font_size_override("font_size", 16)
    dock.add_child(title)

    var hint := Label.new()
    hint.text = "Block par click karo, code neeche jud jayega."
    hint.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
    hint.add_theme_color_override("font_color", VELVET_MUTED)
    dock.add_child(hint)

    var scroll := ScrollContainer.new()
    scroll.size_flags_vertical = Control.SIZE_EXPAND_FILL
    scroll.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
    dock.add_child(scroll)

    var blocks_box := VBoxContainer.new()
    blocks_box.size_flags_horizontal = Control.SIZE_EXPAND_FILL
    blocks_box.add_theme_constant_override("separation", 4)
    scroll.add_child(blocks_box)

    var current_cat := ""
    for block in BLOCKS:
        var cat: String = block["cat"]
        if cat != current_cat:
            current_cat = cat
            var cat_label := Label.new()
            cat_label.text = cat
            cat_label.add_theme_color_override("font_color", VELVET_ACCENT_LIGHT)
            cat_label.add_theme_font_size_override("font_size", 13)
            blocks_box.add_child(cat_label)
        var btn := Button.new()
        btn.text = block["label"]
        btn.alignment = HORIZONTAL_ALIGNMENT_LEFT
        btn.add_theme_color_override("font_color", VELVET_TEXT)
        btn.add_theme_stylebox_override("normal", _make_style(VELVET_PANEL))
        btn.add_theme_stylebox_override("hover", _make_style(VELVET_ACCENT))
        btn.add_theme_stylebox_override("pressed", _make_style(VELVET_ACCENT_LIGHT))
        btn.pressed.connect(_on_block_pressed.bind(block["code"]))
        blocks_box.add_child(btn)

    var preview_label := Label.new()
    preview_label.text = "Code preview (.zx)"
    preview_label.add_theme_color_override("font_color", VELVET_ACCENT_LIGHT)
    dock.add_child(preview_label)

    preview = TextEdit.new()
    preview.custom_minimum_size = Vector2(0.0, 200.0)
    preview.text = DEFAULT_CODE
    preview.add_theme_color_override("font_color", VELVET_TEXT)
    preview.add_theme_stylebox_override("normal", _make_style(VELVET_BG))
    dock.add_child(preview)

    var buttons_row := HBoxContainer.new()
    buttons_row.add_theme_constant_override("separation", 6)
    dock.add_child(buttons_row)

    var save_btn := Button.new()
    save_btn.text = "Save .zx"
    save_btn.size_flags_horizontal = Control.SIZE_EXPAND_FILL
    save_btn.add_theme_color_override("font_color", VELVET_TEXT)
    save_btn.add_theme_stylebox_override("normal", _make_style(VELVET_ACCENT))
    save_btn.add_theme_stylebox_override("hover", _make_style(VELVET_ACCENT_LIGHT))
    save_btn.pressed.connect(_on_save_pressed)
    buttons_row.add_child(save_btn)

    var clear_btn := Button.new()
    clear_btn.text = "Clear"
    clear_btn.add_theme_color_override("font_color", VELVET_TEXT)
    clear_btn.add_theme_stylebox_override("normal", _make_style(VELVET_PANEL))
    clear_btn.add_theme_stylebox_override("hover", _make_style(VELVET_ACCENT))
    clear_btn.pressed.connect(_on_clear_pressed)
    buttons_row.add_child(clear_btn)

    status_label = Label.new()
    status_label.text = ""
    status_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
    status_label.add_theme_color_override("font_color", VELVET_MUTED)
    dock.add_child(status_label)

    save_dialog = FileDialog.new()
    save_dialog.access = FileDialog.ACCESS_RESOURCES
    save_dialog.file_mode = FileDialog.FILE_MODE_SAVE_FILE
    save_dialog.filters = PackedStringArray(["*.zx ; Zex Script"])
    save_dialog.current_file = "z_block_script.zx"
    save_dialog.file_selected.connect(_on_file_selected)
    dock.add_child(save_dialog)

    add_control_to_dock(DOCK_SLOT_RIGHT_UL, dock)
    print("Z Block Scripting chalu - Zex Engine")


func _exit_tree() -> void:
    if dock:
        remove_control_from_docks(dock)
        dock.queue_free()
        dock = null


func _make_style(color: Color) -> StyleBoxFlat:
    var style := StyleBoxFlat.new()
    style.bg_color = color
    style.set_corner_radius_all(6)
    style.set_content_margin_all(8.0)
    return style


func _on_block_pressed(code: String) -> void:
    preview.text += code
    preview.set_caret_line(preview.get_line_count() - 1)
    status_label.text = "Block jud gaya. Code preview dekho."


func _on_clear_pressed() -> void:
    preview.text = DEFAULT_CODE
    status_label.text = "Preview saaf kar diya."


func _on_save_pressed() -> void:
    save_dialog.popup_centered_ratio(0.7)


func _on_file_selected(path: String) -> void:
    var save_path := path
    if not save_path.ends_with(".zx"):
        save_path += ".zx"
    var file := FileAccess.open(save_path, FileAccess.WRITE)
    if file == null:
        status_label.text = "Save nahi hua: " + save_path
        push_warning("Z Block Scripting: file save nahi hui: " + save_path)
        return
    file.store_string(preview.text)
    file.close()
    status_label.text = "Save ho gaya: " + save_path
    print("Z Block Scripting: script save hui: ", save_path)
    EditorInterface.get_resource_filesystem().scan()
)ZEXEOF" },
	{ "addons/zex_block_scripting/README.md", R"ZEXEOF(# Z Block Scripting

Zex Engine ka built-in block scripting feature. Creator: Paras Sharma (Zex Studio).

Blocks par click karo, neeche code preview mein us block ka `.zx` code jud
jayega. Phir **Save .zx** dabakar preview ko ek `.zx` script file mein save
kar do. Bina code likhe game logic banao, khaaskar phone par.

## Kaise chalu karein

1. Ye `addons/zex_block_scripting` folder apne project ke `addons/` folder
   mein rakho (agar pehle se nahi hai).
2. Editor mein **Project > Project Settings > Plugins** kholo.
3. **Z Block Scripting** ko **Enable** karo.
4. Editor ke right side mein **Z Blocks** dock dikhega.

## Blocks

Categories: Events, Motion, Control, Variables, Looks, Sound, Objects,
Mobile, Debug. Har block ek button hai; click karne se uska code preview
mein jud jata hai. Preview haath se bhi badla ja sakta hai.

## Abhi baaki

- Drag-and-drop canvas (abhi click karke block judta hai)
- Poore 87 blocks (abhi pehla set hai)
- Block ko seedha selected node par attach karna
)ZEXEOF" },
};

const ZexBuiltinPluginFile zex_ai_agent_files[] = {
	{ "addons/zex_ai_agent/plugin.cfg", R"ZEXEOF([plugin]

name="Zex AI Agent"
description="Zex AI chat dock: apni API key se AI se baat karo, .zx script banane mein madad lo. By Paras Sharma, Zex Studio."
author="Paras Sharma (Zex Studio)"
version="1.0.0"
script="plugin.gd"
)ZEXEOF" },
	{ "addons/zex_ai_agent/plugin.gd", R"ZEXEOF(@tool
extends EditorPlugin
## Zex AI Agent — editor dock plugin.
## By Paras Sharma, Zex Studio.

const ZexAIDock := preload("res://addons/zex_ai_agent/zex_ai_dock.gd")

var _dock: Control


func _enter_tree() -> void:
	_dock = ZexAIDock.new()
	_dock.name = "Zex AI"
	add_control_to_dock(DOCK_SLOT_RIGHT_UL, _dock)


func _exit_tree() -> void:
	if is_instance_valid(_dock):
		remove_control_from_docks(_dock)
		_dock.queue_free()
	_dock = null
)ZEXEOF" },
	{ "addons/zex_ai_agent/zex_ai_dock.gd", R"ZEXEOF(@tool
extends VBoxContainer
## Zex AI dock panel — Paras Sharma, Zex Studio.
##
## Apni custom API key daalo, AI se chat karo, jawab ke code block se
## .zx script save karo. Key sirf local config (user://) mein save hoti
## hai — project files mein nahi, code mein hardcode nahi, aur kabhi
## print/log nahi hoti.

const CONFIG_PATH := "user://zex_ai_agent.cfg"
const CONFIG_SECTION := "zex_ai"
const DEFAULT_ENDPOINT := "https://api.openai.com/v1/chat/completions"
const DEFAULT_MODEL := "gpt-4o-mini"

# Dark red velvet rang.
const COLOR_BG := Color(0.13, 0.03, 0.06)
const COLOR_PANEL := Color(0.20, 0.05, 0.09)
const COLOR_ACCENT := Color(0.62, 0.12, 0.25)
const COLOR_ACCENT_HOVER := Color(0.78, 0.18, 0.33)
const COLOR_TEXT := Color(0.96, 0.90, 0.91)
const COLOR_MUTED := Color(0.78, 0.64, 0.68)

var _api_key_edit: LineEdit
var _endpoint_edit: LineEdit
var _model_edit: LineEdit
var _chat_log: TextEdit
var _input_edit: TextEdit
var _send_button: Button
var _save_script_button: Button
var _status_label: Label
var _http: HTTPRequest
var _file_dialog: FileDialog

var _history: Array[Dictionary] = []
var _last_reply: String = ""
var _waiting: bool = false


func _ready() -> void:
	custom_minimum_size = Vector2(320.0, 0.0)
	add_theme_constant_override("separation", 8)
	_build_ui()
	_load_settings()
	_append_chat("Zex AI", "Namaste Paras! Apni API key, endpoint aur model bharo, Settings Save karo, phir neeche message likh kar Bhejo dabao. Jawab mein code aaya to '.zx Script Save Karo' se file ban jayegi.")


func _build_ui() -> void:
	var title := Label.new()
	title.text = "Zex AI"
	title.add_theme_font_size_override("font_size", 22)
	title.add_theme_color_override("font_color", COLOR_TEXT)
	add_child(title)

	var subtitle := Label.new()
	subtitle.text = "Paras Sharma · Zex Studio — chat + .zx script madad"
	subtitle.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	subtitle.add_theme_color_override("font_color", COLOR_MUTED)
	add_child(subtitle)

	_api_key_edit = _make_line_edit("API key (apni wali, local save hogi)", true)
	add_child(_make_label("API Key"))
	add_child(_api_key_edit)

	_endpoint_edit = _make_line_edit(DEFAULT_ENDPOINT, false)
	add_child(_make_label("Endpoint (OpenAI-compatible)"))
	add_child(_endpoint_edit)

	_model_edit = _make_line_edit(DEFAULT_MODEL, false)
	add_child(_make_label("Model"))
	add_child(_model_edit)

	var save_settings_button := _make_button("Settings Save Karo")
	save_settings_button.pressed.connect(_on_save_settings_pressed)
	add_child(save_settings_button)

	add_child(_make_label("Chat"))
	_chat_log = TextEdit.new()
	_chat_log.editable = false
	_chat_log.wrap_mode = TextEdit.LINE_WRAPPING_BOUNDARY
	_chat_log.custom_minimum_size = Vector2(0.0, 260.0)
	_chat_log.size_flags_vertical = Control.SIZE_EXPAND_FILL
	_chat_log.add_theme_color_override("font_color", COLOR_TEXT)
	_chat_log.add_theme_stylebox_override("normal", _make_stylebox(COLOR_BG))
	_chat_log.add_theme_stylebox_override("read_only", _make_stylebox(COLOR_BG))
	add_child(_chat_log)

	add_child(_make_label("Apna message"))
	_input_edit = TextEdit.new()
	_input_edit.wrap_mode = TextEdit.LINE_WRAPPING_BOUNDARY
	_input_edit.custom_minimum_size = Vector2(0.0, 72.0)
	_input_edit.placeholder_text = "Jaise: ek .zx script banao jo player ko WASD se move kare..."
	_input_edit.add_theme_color_override("font_color", COLOR_TEXT)
	_input_edit.add_theme_stylebox_override("normal", _make_stylebox(COLOR_PANEL))
	add_child(_input_edit)

	_send_button = _make_button("Bhejo")
	_send_button.pressed.connect(_on_send_pressed)
	add_child(_send_button)

	_save_script_button = _make_button(".zx Script Save Karo (jawab ke code se)")
	_save_script_button.disabled = true
	_save_script_button.pressed.connect(_on_save_script_pressed)
	add_child(_save_script_button)

	_status_label = Label.new()
	_status_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	_status_label.add_theme_color_override("font_color", COLOR_MUTED)
	add_child(_status_label)

	_http = HTTPRequest.new()
	_http.timeout = 120.0
	add_child(_http)
	_http.request_completed.connect(_on_request_completed)

	_file_dialog = FileDialog.new()
	_file_dialog.file_mode = FileDialog.FILE_MODE_SAVE_FILE
	_file_dialog.access = FileDialog.ACCESS_RESOURCES
	_file_dialog.title = "Zex AI — .zx script save karo"
	_file_dialog.filters = PackedStringArray(["*.zx ; Zex Script"])
	_file_dialog.current_file = "zex_ai_script.zx"
	_file_dialog.file_selected.connect(_on_script_file_selected)
	add_child(_file_dialog)


func _make_label(text: String) -> Label:
	var label := Label.new()
	label.text = text
	label.add_theme_color_override("font_color", COLOR_MUTED)
	return label


func _make_line_edit(placeholder: String, secret: bool) -> LineEdit:
	var edit := LineEdit.new()
	edit.placeholder_text = placeholder
	edit.secret = secret
	edit.add_theme_color_override("font_color", COLOR_TEXT)
	edit.add_theme_stylebox_override("normal", _make_stylebox(COLOR_PANEL))
	return edit


func _make_button(text: String) -> Button:
	var button := Button.new()
	button.text = text
	button.add_theme_color_override("font_color", COLOR_TEXT)
	button.add_theme_color_override("font_hover_color", COLOR_TEXT)
	button.add_theme_stylebox_override("normal", _make_stylebox(COLOR_ACCENT))
	button.add_theme_stylebox_override("hover", _make_stylebox(COLOR_ACCENT_HOVER))
	button.add_theme_stylebox_override("pressed", _make_stylebox(COLOR_PANEL))
	button.add_theme_stylebox_override("disabled", _make_stylebox(COLOR_BG))
	return button


func _make_stylebox(color: Color) -> StyleBoxFlat:
	var style := StyleBoxFlat.new()
	style.bg_color = color
	style.border_color = COLOR_ACCENT
	style.set_border_width_all(1)
	style.set_corner_radius_all(6)
	style.set_content_margin_all(8.0)
	return style


func _load_settings() -> void:
	_endpoint_edit.text = DEFAULT_ENDPOINT
	_model_edit.text = DEFAULT_MODEL
	var config := ConfigFile.new()
	if config.load(CONFIG_PATH) != OK:
		return
	_api_key_edit.text = str(config.get_value(CONFIG_SECTION, "api_key", ""))
	_endpoint_edit.text = str(config.get_value(CONFIG_SECTION, "endpoint", DEFAULT_ENDPOINT))
	_model_edit.text = str(config.get_value(CONFIG_SECTION, "model", DEFAULT_MODEL))


func _on_save_settings_pressed() -> void:
	var config := ConfigFile.new()
	config.set_value(CONFIG_SECTION, "api_key", _api_key_edit.text.strip_edges())
	config.set_value(CONFIG_SECTION, "endpoint", _endpoint_edit.text.strip_edges())
	config.set_value(CONFIG_SECTION, "model", _model_edit.text.strip_edges())
	if config.save(CONFIG_PATH) == OK:
		_set_status("Settings save ho gayi. Key sirf local config mein hai, project file mein nahi.")
	else:
		_set_status("Settings save nahi ho payi. Dobara try karo.")


func _on_send_pressed() -> void:
	if _waiting:
		return
	var api_key := _api_key_edit.text.strip_edges()
	var endpoint := _endpoint_edit.text.strip_edges()
	var model := _model_edit.text.strip_edges()
	var message := _input_edit.text.strip_edges()
	if api_key.is_empty():
		_set_status("Pehle apni API key bharo.")
		return
	if endpoint.is_empty() or model.is_empty():
		_set_status("Endpoint aur model dono bharo.")
		return
	if message.is_empty():
		_set_status("Pehle message likho.")
		return

	_append_chat("Tum", message)
	_input_edit.text = ""
	_history.append({"role": "user", "content": message})

	var messages: Array = [
		{
			"role": "system",
			"content": "Tum Zex AI ho, Zex Engine ke andar ka madadgaar, Paras Sharma (Zex Studio) ke liye. Scripting aur game banane ke task mein madad karo. Script maanga jaye to poora code ek hi code block mein do taaki .zx file mein save ho sake. Jawab saaf aur chhota rakho."
		}
	]
	for entry in _history:
		messages.append(entry)

	var payload := {
		"model": model,
		"messages": messages,
		"temperature": 0.7,
	}
	var headers := PackedStringArray([
		"Content-Type: application/json",
		"Authorization: Bearer " + api_key,
	])
	_waiting = true
	_send_button.disabled = true
	_set_status("Zex AI soch raha hai...")
	var err := _http.request(endpoint, headers, HTTPClient.METHOD_POST, JSON.stringify(payload))
	if err != OK:
		_waiting = false
		_send_button.disabled = false
		_set_status("Request shuru nahi ho payi (error %d). Endpoint check karo." % err)


func _on_request_completed(result: int, response_code: int, _headers: PackedStringArray, body: PackedByteArray) -> void:
	_waiting = false
	_send_button.disabled = false
	if result != HTTPRequest.RESULT_SUCCESS:
		_set_status("Network error (result %d). Internet aur endpoint check karo." % result)
		return

	var parsed: Variant = JSON.parse_string(body.get_string_from_utf8())
	if typeof(parsed) != TYPE_DICTIONARY:
		_set_status("Jawab samajh nahi aaya (HTTP %d)." % response_code)
		return
	var data: Dictionary = parsed

	if response_code < 200 or response_code >= 300:
		var detail := ""
		if data.has("error") and typeof(data["error"]) == TYPE_DICTIONARY:
			detail = str(data["error"].get("message", ""))
		_set_status("API error (HTTP %d). %s" % [response_code, detail])
		return

	var reply := ""
	if data.has("choices") and typeof(data["choices"]) == TYPE_ARRAY:
		var choices: Array = data["choices"]
		if not choices.is_empty() and typeof(choices[0]) == TYPE_DICTIONARY:
			var choice: Dictionary = choices[0]
			if choice.has("message") and typeof(choice["message"]) == TYPE_DICTIONARY:
				reply = str(choice["message"].get("content", ""))

	if reply.is_empty():
		_set_status("API se khaali jawab aaya. Model naam check karo.")
		return

	_last_reply = reply
	_history.append({"role": "assistant", "content": reply})
	_append_chat("Zex AI", reply)
	_save_script_button.disabled = _extract_code(reply).is_empty()
	_set_status("Jawab aa gaya.")


func _on_save_script_pressed() -> void:
	if _extract_code(_last_reply).is_empty():
		_set_status("Aakhri jawab mein code block nahi hai, save karne ko kuch nahi.")
		return
	_file_dialog.popup_centered_ratio(0.7)


func _on_script_file_selected(path: String) -> void:
	var code := _extract_code(_last_reply)
	if code.is_empty():
		_set_status("Code block nahi mila, file save nahi hui.")
		return
	var save_path := path
	if not save_path.ends_with(".zx"):
		save_path += ".zx"
	var file := FileAccess.open(save_path, FileAccess.WRITE)
	if file == null:
		_set_status("File save nahi ho payi: " + save_path)
		return
	file.store_string(code + "\n")
	file.close()
	_set_status(".zx script save ho gayi: " + save_path)


func _extract_code(text: String) -> String:
	var start := text.find("```")
	if start == -1:
		return ""
	var line_end := text.find("\n", start)
	if line_end == -1:
		return ""
	var end := text.find("```", line_end + 1)
	if end == -1:
		return text.substr(line_end + 1).strip_edges()
	return text.substr(line_end + 1, end - line_end - 1).strip_edges()


func _append_chat(who: String, text: String) -> void:
	if not _chat_log.text.is_empty():
		_chat_log.text += "\n\n"
	_chat_log.text += who + ": " + text
	_chat_log.scroll_vertical = 1000000.0


func _set_status(text: String) -> void:
	_status_label.text = text
)ZEXEOF" },
	{ "addons/zex_ai_agent/README.md", R"ZEXEOF(# Zex AI Agent

By Paras Sharma, Zex Studio.

Zex Engine ke editor mein "Zex AI" dock panel. Apni custom API key
daalo, AI se chat karo, aur jawab ke code block se `.zx` script save karo.

## Kaise chalu karein

1. Project Settings → Plugins mein **Zex AI Agent** enable karo.
2. Right side dock mein **Zex AI** panel khulega.
3. Apni API key bharo. Endpoint default OpenAI-compatible hai
   (`https://api.openai.com/v1/chat/completions`), chaaho to badal sakte
   ho. Model naam bhi apna wala daal sakte ho.
4. **Settings Save Karo** dabao. Key sirf local config (`user://`) mein
   save hoti hai — project files mein nahi, code mein hardcode nahi,
   aur kabhi print/log nahi hoti.
5. Message likho, **Bhejo** dabao. Jawab panel mein dikhega.
6. Jawab mein code block ho to **.zx Script Save Karo** se `.zx` file
   project mein save ho jayegi.

## Sach baat

Ye chat + script madad hai. AI poora engine khud nahi chalata, scene
khud nahi badalta — tum baat karte ho, script save karte ho, phir use
apne project mein lagate ho.
)ZEXEOF" },
};

const ZexBuiltinPluginFile zex_touch_controls_files[] = {
	{ "addons/zex_touch_controls/plugin.cfg", R"ZEXEOF([plugin]

name="Zex Touch Controls"
description="Mobile touch joystick aur touch button node, dark red velvet style mein. By Paras Sharma, Zex Studio."
author="Paras Sharma (Zex Studio)"
version="1.0.0"
script="plugin.gd"
)ZEXEOF" },
	{ "addons/zex_touch_controls/plugin.gd", R"ZEXEOF(@tool
extends EditorPlugin
# Zex Touch Controls - built-in feature of Zex Engine
# Creator: Paras Sharma (Zex Studio)
# Editor mein do naye node type milte hain: ZTouchJoystick aur ZTouchButton.

const JOYSTICK_SCRIPT := preload("z_touch_joystick.gd")
const BUTTON_SCRIPT := preload("z_touch_button.gd")


func _enter_tree() -> void:
    add_custom_type("ZTouchJoystick", "Control", JOYSTICK_SCRIPT, null)
    add_custom_type("ZTouchButton", "Control", BUTTON_SCRIPT, null)
    print("Zex Touch Controls chalu - Zex Engine")


func _exit_tree() -> void:
    remove_custom_type("ZTouchJoystick")
    remove_custom_type("ZTouchButton")
)ZEXEOF" },
	{ "addons/zex_touch_controls/z_touch_joystick.gd", R"ZEXEOF(@tool
extends Control
# ZTouchJoystick - Zex Engine mobile touch joystick
# Creator: Paras Sharma (Zex Studio)
# Use: scene mein ZTouchJoystick node jodo, phir script mein
# $ZTouchJoystick.value padho (Vector2, -1 se 1 tak har axis par).

signal direction_changed(value: Vector2)

@export var radius: float = 80.0
@export var deadzone: float = 0.15
@export var base_color: Color = Color(0.17, 0.04, 0.06, 0.75)
@export var knob_color: Color = Color(0.76, 0.07, 0.18, 0.95)

var value: Vector2 = Vector2.ZERO

var _touch_index: int = -1
var _knob_offset: Vector2 = Vector2.ZERO


func _ready() -> void:
    custom_minimum_size = Vector2(radius * 2.0, radius * 2.0)
    mouse_filter = Control.MOUSE_FILTER_STOP


func _gui_input(event: InputEvent) -> void:
    if Engine.is_editor_hint():
        return
    if event is InputEventScreenTouch:
        var touch := event as InputEventScreenTouch
        if touch.pressed and _touch_index == -1:
            _touch_index = touch.index
            _update_from_position(touch.position)
            accept_event()
        elif not touch.pressed and touch.index == _touch_index:
            _touch_index = -1
            _reset()
            accept_event()
    elif event is InputEventScreenDrag:
        var drag := event as InputEventScreenDrag
        if drag.index == _touch_index:
            _update_from_position(drag.position)
            accept_event()
    elif event is InputEventMouseButton:
        var mouse := event as InputEventMouseButton
        if mouse.button_index == MOUSE_BUTTON_LEFT:
            if mouse.pressed:
                _touch_index = -2
                _update_from_position(mouse.position)
            elif _touch_index == -2:
                _touch_index = -1
                _reset()
            accept_event()
    elif event is InputEventMouseMotion:
        var motion := event as InputEventMouseMotion
        if _touch_index == -2 and motion.button_mask & MOUSE_BUTTON_MASK_LEFT:
            _update_from_position(motion.position)
            accept_event()


func _update_from_position(pos: Vector2) -> void:
    var center := size * 0.5
    var offset := pos - center
    if offset.length() > radius:
        offset = offset.normalized() * radius
    _knob_offset = offset
    value = offset / radius
    if value.length() < deadzone:
        value = Vector2.ZERO
    direction_changed.emit(value)
    queue_redraw()


func _reset() -> void:
    _knob_offset = Vector2.ZERO
    value = Vector2.ZERO
    direction_changed.emit(value)
    queue_redraw()


func _draw() -> void:
    var center := size * 0.5
    draw_circle(center, radius, base_color)
    draw_arc(center, radius, 0.0, TAU, 64, knob_color, 3.0)
    draw_circle(center + _knob_offset, radius * 0.4, knob_color)
)ZEXEOF" },
	{ "addons/zex_touch_controls/z_touch_button.gd", R"ZEXEOF(@tool
extends Control
# ZTouchButton - Zex Engine mobile touch button
# Creator: Paras Sharma (Zex Studio)
# Use: scene mein ZTouchButton node jodo, pressed signal connect karo.
# action_name bharne par wahi Input action bhi press/release hota hai.

signal pressed
signal released

@export var text: String = "A"
@export var radius: float = 40.0
@export var action_name: StringName = &""
@export var base_color: Color = Color(0.17, 0.04, 0.06, 0.75)
@export var pressed_color: Color = Color(0.76, 0.07, 0.18, 0.95)
@export var text_color: Color = Color(0.96, 0.91, 0.92)

var _is_pressed: bool = false
var _touch_index: int = -1


func _ready() -> void:
    custom_minimum_size = Vector2(radius * 2.0, radius * 2.0)
    mouse_filter = Control.MOUSE_FILTER_STOP


func _gui_input(event: InputEvent) -> void:
    if Engine.is_editor_hint():
        return
    if event is InputEventScreenTouch:
        var touch := event as InputEventScreenTouch
        if touch.pressed and _touch_index == -1:
            _touch_index = touch.index
            _set_pressed(true)
            accept_event()
        elif not touch.pressed and touch.index == _touch_index:
            _touch_index = -1
            _set_pressed(false)
            accept_event()
    elif event is InputEventMouseButton:
        var mouse := event as InputEventMouseButton
        if mouse.button_index == MOUSE_BUTTON_LEFT:
            _set_pressed(mouse.pressed)
            accept_event()


func _set_pressed(is_now_pressed: bool) -> void:
    if _is_pressed == is_now_pressed:
        return
    _is_pressed = is_now_pressed
    if action_name != &"" and InputMap.has_action(action_name):
        if _is_pressed:
            Input.action_press(action_name)
        else:
            Input.action_release(action_name)
    if _is_pressed:
        pressed.emit()
    else:
        released.emit()
    queue_redraw()


func _draw() -> void:
    var center := size * 0.5
    var color := pressed_color if _is_pressed else base_color
    draw_circle(center, radius, color)
    draw_arc(center, radius, 0.0, TAU, 64, pressed_color, 3.0)
    var font := get_theme_default_font()
    var font_size := int(radius * 0.8)
    var text_size := font.get_string_size(text, HORIZONTAL_ALIGNMENT_LEFT, -1.0, font_size)
    var text_pos := center + Vector2(-text_size.x * 0.5, text_size.y * 0.35)
    draw_string(font, text_pos, text, HORIZONTAL_ALIGNMENT_LEFT, -1.0, font_size, text_color)
)ZEXEOF" },
	{ "addons/zex_touch_controls/README.md", R"ZEXEOF(# Zex Touch Controls

Zex Engine ka built-in mobile touch plugin. Creator: Paras Sharma (Zex Studio).

## Chalu karna

Project Settings > Plugins mein "Zex Touch Controls" enable karo.
Phir scene mein node jodte waqt do naye type milenge:

- **ZTouchJoystick** — touch/mouse drag se chalne wala joystick.
  Script mein `$ZTouchJoystick.value` padho (Vector2, har axis -1 se 1),
  ya `direction_changed(value)` signal connect karo.
- **ZTouchButton** — gol touch button. `pressed` / `released` signal
  connect karo, ya Inspector mein `action_name` bhar do to wahi Input
  action press/release hoga (jaise `ui_accept` ya apna `jump` action).

## Example (.zx)

```gdscript
func _process(delta: float) -> void:
    var dir: Vector2 = $ZTouchJoystick.value
    position += dir * 200.0 * delta
```

Rang Inspector se badal sakte ho; default dark red velvet hai.
)ZEXEOF" },
};

const ZexBuiltinPlugin zex_builtin_plugins[] = {
	{ "zex_block_scripting", zex_block_scripting_files, int(sizeof(zex_block_scripting_files) / sizeof(zex_block_scripting_files[0])) },
	{ "zex_ai_agent", zex_ai_agent_files, int(sizeof(zex_ai_agent_files) / sizeof(zex_ai_agent_files[0])) },
	{ "zex_touch_controls", zex_touch_controls_files, int(sizeof(zex_touch_controls_files) / sizeof(zex_touch_controls_files[0])) },
};

} // namespace

bool zex_install_builtin_plugins(const String &p_project_path, PackedStringArray &r_enabled_plugin_paths) {
	r_enabled_plugin_paths.clear();
	bool all_present = true;

	Ref<DirAccess> dir_access = DirAccess::create(DirAccess::ACCESS_FILESYSTEM);
	if (dir_access.is_null()) {
		ERR_PRINT("Zex Engine: could not create DirAccess to install built-in plugins.");
		return false;
	}

	for (const ZexBuiltinPlugin &plugin : zex_builtin_plugins) {
		bool plugin_present = true;
		for (int i = 0; i < plugin.file_count; i++) {
			const ZexBuiltinPluginFile &file = plugin.files[i];
			const String target_path = p_project_path.path_join(file.relative_path);
			if (FileAccess::exists(target_path)) {
				// Never overwrite: the user may have edited their copy.
				continue;
			}
			const Error dir_err = dir_access->make_dir_recursive(target_path.get_base_dir());
			if (dir_err != OK) {
				ERR_PRINT(vformat("Zex Engine: could not create folder for built-in plugin file '%s' (error %d).", target_path, dir_err));
				plugin_present = false;
				continue;
			}
			Error file_err = OK;
			Ref<FileAccess> file_access = FileAccess::open(target_path, FileAccess::WRITE, &file_err);
			if (file_access.is_null()) {
				ERR_PRINT(vformat("Zex Engine: could not write built-in plugin file '%s' (error %d).", target_path, file_err));
				plugin_present = false;
				continue;
			}
			file_access->store_string(String::utf8(file.content));
			file_access->close();
		}
		// Only enable a plugin whose files are all really there; enabling a
		// half-written plugin would just make the editor drop it again.
		for (int i = 0; i < plugin.file_count; i++) {
			if (!FileAccess::exists(p_project_path.path_join(plugin.files[i].relative_path))) {
				plugin_present = false;
				break;
			}
		}
		if (plugin_present) {
			r_enabled_plugin_paths.push_back(String("res://addons/") + plugin.name + "/plugin.cfg");
		} else {
			all_present = false;
		}
	}

	return all_present;
}
