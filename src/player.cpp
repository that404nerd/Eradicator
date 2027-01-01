#include "player.h"

#include "components/character_component.h"
#include "components/weapon_effects_components.h"
#include "components/health_component.h"
#include "components/hitbox_component.h"
#include "systems/input_command_system.h"

void Player::_ready()
{
  CharacterComponent::_ready();
  m_InputCmdSystem = get_input_command_system();

  if(weapon_effects_component)
    weapon_effects_component->_init();

  m_HealthComp = get_health_component();
  m_HealthComp->connect("death", Callable(this, "_on_player_death"));
}

void Player::_bind_methods()
{
  GD_BIND_CUSTOM_PROPERTY(Player, WeaponEffectsComponent, weapon_effects_component, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(Player, Camera3D, player_camera, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(Player, HitBoxComponent, player_hitbox, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);

  ClassDB::bind_method(D_METHOD("_on_player_death"), &Player::_on_player_death);

  ADD_SIGNAL(MethodInfo("player_dead"));
}

void Player::_unhandled_input(const Ref<InputEvent>& event)
{
}

void Player::_on_player_death()
{
  emit_signal("player_dead");
}

void Player::_process(double delta)
{
  m_InputDir = m_InputCmdSystem->get_input_dir();
  set_wish_dir(get_global_transform().basis.xform(Vector3(m_InputDir.x, 0.0f, m_InputDir.y)).normalized());

  CharacterComponent::_process(delta);

  if(weapon_effects_component)
    weapon_effects_component->_update(delta);
}

void Player::_physics_process(double delta)
{
  CharacterComponent::_physics_process(delta);
}