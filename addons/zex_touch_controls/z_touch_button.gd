@tool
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
