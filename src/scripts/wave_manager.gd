extends Node

# This is hacky as fuck but i just wanna finish this thing so no problems
@onready var func_godot_map: FuncGodotMap = $"../NavigationRegion3D/FuncGodotMap"

@onready var elevator_1_door_stream: AudioStreamPlayer3D = $"../ElevatorDoorSounds/Elevator1DoorStream"
@onready var elevator_2_door_stream: AudioStreamPlayer3D = $"../ElevatorDoorSounds/Elevator2DoorStream"
@onready var elevator_3_door_stream: AudioStreamPlayer3D = $"../ElevatorDoorSounds/Elevator3DoorStream"

# Elevator 1
@onready var elevator_door1: ElevatorDoor = $"../NavigationRegion3D/FuncGodotMap/entity_13_func_elevator_door"
@onready var elevator_door2: ElevatorDoor = $"../NavigationRegion3D/FuncGodotMap/entity_14_func_elevator_door"

# Elevator 2
@onready var elevator_door3: ElevatorDoor = func_godot_map.find_child("entity_1_func_elevator_door", true)
@onready var elevator_door4: ElevatorDoor = func_godot_map.find_child("entity_2_func_elevator_door", true)

# Elevator 3
@onready var elevator_door5: ElevatorDoor = $"../NavigationRegion3D/FuncGodotMap/entity_7_func_elevator_door"
@onready var elevator_door6: ElevatorDoor = $"../NavigationRegion3D/FuncGodotMap/entity_8_func_elevator_door"

@onready var wave_1: Node3D = $"../Wave1"
@onready var wave_2: Node3D = $"../Wave2"
@onready var wave_3: Node3D = $"../Wave3"

signal game_over

func _ready() -> void:
	wave_1.connect("wave_finished", _on_wave1_finished)
	wave_2.connect("wave_finished", _on_wave2_finished)
	wave_3.connect("wave_finished", _on_wave3_finished)
	
	await get_tree().create_timer(2).timeout
	elevator_1_door_stream.play()
	elevator_door1._start_movement()
	elevator_door2._start_movement()
	
func _on_wave1_finished() -> void:
	await get_tree().create_timer(5).timeout
	
	# Start Wave 2
	elevator_2_door_stream.play()
	elevator_door3._start_movement()
	elevator_door4._start_movement()
	
func _on_wave2_finished() -> void:
	await get_tree().create_timer(5).timeout
	
	# Start Wave 3
	elevator_3_door_stream.play()
	elevator_door5._start_movement()
	elevator_door6._start_movement()
	
func _on_wave3_finished() -> void:
	await get_tree().create_timer(3).timeout
	
	emit_signal("game_over")
	
