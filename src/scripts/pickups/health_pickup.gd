class_name HealthPickup extends BasePickup

@export var health_gain: int

func can_pickup() -> bool:
	if health_component.get_current_health() == health_component.get_max_health():
		return false
	
	return true
	
func apply_pickup() -> void:
	health_component._recover_health(health_gain)
