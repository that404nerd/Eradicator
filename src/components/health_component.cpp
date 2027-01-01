#include "health_component.h"

void HealthComponent::_ready()
{
  m_CurrentHealth = max_health;
}

void HealthComponent::_take_damage(int damage, Node* hitBody)
{
  if(m_CurrentHealth <= 0.0f || infinite_health)
    return;
  
  int actual_damage = Math::max(0, damage);
  m_CurrentHealth = Math::max(0, m_CurrentHealth - actual_damage);

  // print_line(hitBody->get_name(), " current health is: ", m_CurrentHealth);

  if(m_CurrentHealth <= 0.0f)
  {
    emit_signal("death");
  } else {
    emit_signal("health_changed", m_CurrentHealth, max_health);
  }
}

void HealthComponent::_recover_health(int healthGain)
{
  if(m_CurrentHealth == max_health)
    return;

  // Say player health is like 70, the health kit recovers 25.
  // now we need to recover only 20 but we have 25, thus we need 
  int recoveredHealth = Math::min(max_health, healthGain);
  m_CurrentHealth = Math::min(max_health, m_CurrentHealth + recoveredHealth);

  // print_line(m_CurrentHealth);

  emit_signal("health_changed", m_CurrentHealth, max_health);
}

void HealthComponent::_bind_methods()
{
  GD_BIND_PROPERTY(HealthComponent, max_health, Variant::FLOAT);
  GD_BIND_PROPERTY(HealthComponent, infinite_health, Variant::BOOL);

  ClassDB::bind_method(D_METHOD("get_current_health"), &HealthComponent::get_current_health);
  ClassDB::bind_method(D_METHOD("_recover_health", "healthGain"), &HealthComponent::_recover_health);
  ClassDB::bind_method(D_METHOD("_take_damage", "damage", "hitBody"), &HealthComponent::_take_damage);

  ADD_SIGNAL(MethodInfo("health_changed", PropertyInfo(Variant::INT, "currentHealth"), PropertyInfo(Variant::INT, "maxHealth")));
  ADD_SIGNAL(MethodInfo("death"));
}
