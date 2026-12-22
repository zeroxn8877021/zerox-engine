@tool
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
