@tool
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
