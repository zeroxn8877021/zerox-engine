@tool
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
