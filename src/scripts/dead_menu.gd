extends Control

@onready var game: Node3D = $".."


func _on_restart_button_pressed() -> void:
	if game:
		game._restart()

func _on_quit_button_pressed() -> void:
	if game:
		game._quit()
