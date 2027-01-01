extends Node3D

@export var inner_door_activator_area: Area3D
@export var outer_door_activator_area: Area3D

@onready var door_open_player: AudioStreamPlayer3D = $DoorOpenPlayer
@onready var door_close_player: AudioStreamPlayer3D = $DoorClosePlayer

var is_door_open: bool = false
var is_near_door: bool = false
var original_door_pos: Vector3
var door_tween: Tween

func _ready() -> void:
	original_door_pos = get_global_position()
	inner_door_activator_area.body_entered.connect(_on_inner_door_activator_pressed)
	outer_door_activator_area.body_entered.connect(_on_outer_door_activator_pressed)
	
func _operate_door() -> void:
	
	# Open the door
	if !is_door_open:
		
		if door_tween:
			door_tween.stop()
			
		if door_open_player:
			door_open_player.play()
		
		door_tween = get_tree().create_tween()
		await door_tween.tween_property(self, "global_position", 
			Vector3(original_door_pos.x - 1.6, original_door_pos.y, original_door_pos.z), 1.5).finished
		
		
			
		is_door_open = !is_door_open
		
	# Close the door
	else:
		if door_tween:
			door_tween.stop()
			
		if door_close_player:
			door_close_player.play()
			
		door_tween = get_tree().create_tween()
		
		await door_tween.tween_property(self, "global_position", 
			Vector3(original_door_pos.x, original_door_pos.y, original_door_pos.z), 1.5).finished
			
		is_door_open = !is_door_open
	
func _on_outer_door_activator_pressed(body: Node3D) -> void:
	if body is not Player: return
	is_near_door = true
	
func _on_inner_door_activator_pressed(body: Node3D) -> void:
	if body is not Player: return
	is_near_door = true
		
func _process(_delta: float) -> void:
	if is_near_door:
		if Input.is_action_just_pressed("interact"):
			_operate_door()
