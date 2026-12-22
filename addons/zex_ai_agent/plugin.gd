@tool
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
