#pragma once

#include <godot_cpp/godot.hpp>

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/audio_stream_player3d.hpp>
#include <godot_cpp/classes/skeleton3d.hpp>

#include "../globals.h"

struct WeaponEventData;
class MovementManager;
class WeaponManager;
class Weapon;

using namespace godot;

class AudioManager : public Node
{
  GDCLASS(AudioManager, Node);
public:
  void _ready() override;

  void _process(double delta) override;

  void _play_audio(WeaponEventData* wepData);

  void _on_weapon_equip(WeaponEventData* wepData);
  void _on_weapon_fired(WeaponEventData* wepData);
  void _on_weapon_reload_start(WeaponEventData* wepData, Skeleton3D* skeleton);
  void _on_weapon_unequip(WeaponEventData* wepData);


  void _on_jump();
  void _land_on_floor_sound();
  void _on_slide_start();
  void _on_slide();
  void _on_slide_end();

  void _play_footsteps_sound(double delta);

  ~AudioManager();

protected:
  static void _bind_methods();
private:
  GD_DEFINE_PROPERTY(MovementManager*, movement_manager, nullptr);
  GD_DEFINE_PROPERTY(WeaponManager*, weapon_manager, nullptr);
  GD_DEFINE_PROPERTY(AudioStreamPlayer3D*, footsteps_player, nullptr);
  GD_DEFINE_PROPERTY(AudioStreamPlayer3D*, land_on_floor_audio_player, nullptr);
  GD_DEFINE_PROPERTY(AudioStreamPlayer3D*, jump_audio_player, nullptr);
  GD_DEFINE_PROPERTY(AudioStreamPlayer3D*, slide_start_audio_player, nullptr);
  GD_DEFINE_PROPERTY(AudioStreamPlayer3D*, slide_audio_player, nullptr);

  GD_DEFINE_PROPERTY(float, max_footsteps_timer, 0.0f);
  GD_DEFINE_PROPERTY(float, max_crouch_footsteps_timer, 0.0f);

private:
  float m_FootstepTimer { 0.0f };
  AudioStreamPlayer3D* m_AudioStreamNode { nullptr };
};
