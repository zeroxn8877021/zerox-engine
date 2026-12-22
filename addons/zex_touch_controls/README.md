# Zex Touch Controls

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
