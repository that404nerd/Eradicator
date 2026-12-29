extends Node3D

@onready var enemies: Array = get_children()
@onready var total_enemy_count: int = enemies.size()
var curr_enemy_count: int = 0
var health_comp: HealthComponent = null

signal wave_finished

func _ready() -> void:
	print(enemies.size())
	for enemy in enemies:
		health_comp = enemy.get_health_component()
		health_comp.death.connect(_on_enemy_death)
		
func _on_enemy_death():
	curr_enemy_count += 1
	if curr_enemy_count == total_enemy_count:
		emit_signal("wave_finished")
