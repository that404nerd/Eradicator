extends MeshInstance3D

@onready var material: Material = get_surface_override_material(0)
var health_glow_tween: Tween = null
var std_material: StandardMaterial3D = null

func _ready() -> void:
	health_glow_tween = create_tween()
	std_material = get_active_material(0)

func _process(_delta: float) -> void:
	print('hello')
	health_glow_tween.tween_property(self, "emission", Color(0.648, 0.648, 0.648, 0.0), 1.0)
	#health_glow_tween.tween_property(self, "emission", Color(0.0, 0.0, 0.0, 0.0), 1.0)
