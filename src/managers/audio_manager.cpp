#include "audio_manager.h"

#include "movement_manager.h"
#include "weapon_manager.h"
#include "../singletons/event_bus.h"

void AudioManager::_ready()
{
  EventBus::get_singleton()->connect("weapon_equip", Callable(this, "_on_weapon_equip"));
  EventBus::get_singleton()->connect("weapon_fired", Callable(this, "_on_weapon_fired"));
  EventBus::get_singleton()->connect("weapon_reload_start", Callable(this, "_on_weapon_reload_start"));
  EventBus::get_singleton()->connect("weapon_unequip", Callable(this, "_on_weapon_unequip"));
  EventBus::get_singleton()->connect("land_on_floor", Callable(this, "_land_on_floor_sound"));
  EventBus::get_singleton()->connect("jump", Callable(this, "_on_jump"));
  EventBus::get_singleton()->connect("slide_start", Callable(this, "_on_slide_start"));
  EventBus::get_singleton()->connect("slide_end", Callable(this, "_on_slide_end"));

  m_FootstepTimer = max_footsteps_timer;
}

void AudioManager::_bind_methods()
{
  GD_BIND_CUSTOM_PROPERTY(AudioManager, MovementManager, movement_manager, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(AudioManager, AudioStreamPlayer3D, footsteps_player, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(AudioManager, AudioStreamPlayer3D, land_on_floor_audio_player, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(AudioManager, AudioStreamPlayer3D, jump_audio_player, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(AudioManager, AudioStreamPlayer3D, slide_start_audio_player, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(AudioManager, AudioStreamPlayer3D, slide_audio_player, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);

  GD_BIND_PROPERTY(AudioManager, max_footsteps_timer, Variant::FLOAT);
  GD_BIND_PROPERTY(AudioManager, max_crouch_footsteps_timer, Variant::FLOAT);
  
  ClassDB::bind_method(D_METHOD("_on_weapon_equip", "wepData"), &AudioManager::_on_weapon_equip);
  ClassDB::bind_method(D_METHOD("_on_weapon_fired", "wepData"), &AudioManager::_on_weapon_fired);
  ClassDB::bind_method(D_METHOD("_on_weapon_reload_start", "wepData", "skeleton"), &AudioManager::_on_weapon_reload_start);
  ClassDB::bind_method(D_METHOD("_on_weapon_unequip", "wepData"), &AudioManager::_on_weapon_unequip);

  ClassDB::bind_method(D_METHOD("_land_on_floor_sound"), &AudioManager::_land_on_floor_sound);
  ClassDB::bind_method(D_METHOD("_on_jump"), &AudioManager::_on_jump);
  ClassDB::bind_method(D_METHOD("_on_slide_start"), &AudioManager::_on_slide_start);
  ClassDB::bind_method(D_METHOD("_on_slide_end"), &AudioManager::_on_slide_end);
}

void AudioManager::_on_weapon_reload_start(WeaponEventData* wepData, Skeleton3D* skeleton)
{
  m_AudioStreamNode = wepData->audioStreamNode;

  if(!m_AudioStreamNode)
  {
    print_error(wepData->owner, ": Reload sound invalid!");
    return;
  }

  m_AudioStreamNode->play();
}

void AudioManager::_on_weapon_equip(WeaponEventData* wepData)
{
  m_AudioStreamNode = wepData->audioStreamNode;

  if(!m_AudioStreamNode)
  {
    print_error(wepData->owner, ": Equip sound invalid!");
    return;
  }

  m_AudioStreamNode->play();
}

void AudioManager::_on_weapon_unequip(WeaponEventData* wepData)
{
  m_AudioStreamNode = wepData->audioStreamNode;

  if(!m_AudioStreamNode)
  {
    print_error(wepData->owner, ": Unequip sound invalid!");
    return;
  }

  m_AudioStreamNode->play();
}

void AudioManager::_on_weapon_fired(WeaponEventData* wepData)
{
  m_AudioStreamNode = wepData->audioStreamNode;

  if(!m_AudioStreamNode)
  {
    print_error(wepData->owner, ": Shoot sound invalid!");
    return;
  }

  m_AudioStreamNode->play();
}

void AudioManager::_on_jump()
{
  if(!jump_audio_player) return;

  jump_audio_player->play();
}

void AudioManager::_land_on_floor_sound()
{
  if(!land_on_floor_audio_player) return;

  land_on_floor_audio_player->play();
}

void AudioManager::_on_slide_start()
{
  if(!slide_start_audio_player) return;

  slide_start_audio_player->play();
}

void AudioManager::_on_slide()
{
  if(!slide_audio_player) return;

  // slide_audio_player->play();
}

void AudioManager::_on_slide_end()
{
  if(!slide_audio_player || !slide_start_audio_player) return;

  slide_start_audio_player->stop();
  slide_audio_player->stop();
}

void AudioManager::_play_footsteps_sound(double delta)
{
  if(!footsteps_player)
  {
    print_error("Footsteps player is invalid!");
    return;
  }

  if(m_FootstepTimer > 0.0f) m_FootstepTimer -= delta;

  const MovementStateCtx& movementStateCtx = movement_manager->get_movement_state_ctx();

  if(m_FootstepTimer <= 0.0f)
  {
    if((movementStateCtx.IsSprinting || movementStateCtx.IsWalking))
    {
      footsteps_player->play();
      m_FootstepTimer = max_footsteps_timer;
    } else if(movementStateCtx.IsCrouching)
    {
      footsteps_player->play();
      m_FootstepTimer = max_crouch_footsteps_timer;
    }
  }

  if(movementStateCtx.IsInRest)
  {
    footsteps_player->stop();
    m_FootstepTimer = 0.0f;
  }

}

void AudioManager::_process(double delta)
{
  if(movement_manager->IsSliding())
  {
    _on_slide();
  }

  _play_footsteps_sound(delta);
}