extends Node3D

@onready var pause_menu: Control = $PauseMenu
@onready var player: Player = get_tree().get_first_node_in_group("player")

func _ready() -> void:
	get_tree().paused = false
	pause_menu.visible = false
	Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED)
	
	player.connect("player_dead", _on_player_dead)
	
func _input(_event: InputEvent) -> void:
	if Input.is_action_just_pressed("escape_focus"):
		if Input.get_mouse_mode() == Input.MOUSE_MODE_CAPTURED:
			Input.set_mouse_mode(Input.MOUSE_MODE_VISIBLE)
		else:
			Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED)
			

	
func _restart() -> void:
	get_tree().reload_current_scene()

func _quit() -> void:
	get_tree().quit()
			
func _on_player_dead() -> void:
	_restart()
			
func _process(_delta: float) -> void:
	pass
