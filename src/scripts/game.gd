extends Node3D

@onready var pause_menu: Control = $PauseMenu
@onready var dead_menu: Control = $DeadMenu
@onready var player: Player = get_tree().get_first_node_in_group("player")
@onready var hud: Control = $HUD
@onready var game_completed: Control = $GameCompleted
@onready var level_0: Node3D = $Level0
@onready var fade_layer: CanvasLayer = $FadeLayer

func _ready() -> void:
	get_tree().paused = false
	hud.visible = true
	pause_menu.visible = false
	fade_layer.visible = false
	game_completed.visible = false
	dead_menu.visible = false
	Input.set_mouse_mode(Input.MOUSE_MODE_CAPTURED)
	
	var wave_manager = level_0.get_node("%WaveManager")
	wave_manager.game_over.connect(_on_game_over)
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
	fade_layer.visible = true
	await fade_layer._fade(1.0, 0.3).finished
		
	fade_layer.visible = false
	
	fade_layer.queue_free()
	pause_menu.queue_free()
	hud.queue_free()
	level_0.queue_free()
	Input.set_mouse_mode(Input.MOUSE_MODE_VISIBLE)
	dead_menu.visible = true
	
func _on_game_over() -> void:
	fade_layer.visible = true
	await fade_layer._fade(1.0, 1.5).finished
	
	fade_layer.visible = false
	
	fade_layer.queue_free()
	pause_menu.queue_free()
	hud.queue_free()
	dead_menu.queue_free()
	level_0.queue_free()
	Input.set_mouse_mode(Input.MOUSE_MODE_VISIBLE)
	game_completed.visible = true
	
