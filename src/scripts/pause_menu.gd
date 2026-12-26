extends Control

@onready var game: Node3D = $".."

func _resume() -> void:
	Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED)
	visible = false
	get_tree().paused = false
	
func _pause() -> void:
	Input.set_mouse_mode(Input.MOUSE_MODE_VISIBLE)
	visible = true
	get_tree().paused = true

func _input(_event: InputEvent) -> void:
	if Input.is_action_just_pressed("pause_game") && !get_tree().paused:
		_pause()
		
	elif Input.is_action_just_pressed("pause_game") && get_tree().paused:
		_resume()

func _on_resume_button_pressed() -> void:
	_resume()

func _on_restart_button_pressed() -> void:
	game._restart()

func _on_quit_button_pressed() -> void:
	game._quit()

func _on_escape_button_pressed() -> void:
	_resume()
