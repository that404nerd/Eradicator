extends Node3D

@onready var player: Player = get_tree().get_first_node_in_group("player")
@onready var hud: Control = $HUD
@onready var ambience_player: AudioStreamPlayer3D = $AmbiencePlayer

func _ready() -> void:
	ambience_player.play()
	get_tree().paused = false
	hud.visible = true
	Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED)
	
func _input(_event: InputEvent) -> void:
	if Input.is_action_just_pressed("escape_focus"):
		if Input.get_mouse_mode() == Input.MOUSE_MODE_CAPTURED:
			Input.set_mouse_mode(Input.MOUSE_MODE_VISIBLE)
		else:
			Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED)
