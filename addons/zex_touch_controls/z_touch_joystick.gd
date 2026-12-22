@tool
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
