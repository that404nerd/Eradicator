#pragma once

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/classes/character_body3d.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include <godot_cpp/classes/curve2d.hpp>
#include <godot_cpp/classes/skeleton3d.hpp>

#include "../globals.h"
#include "../utils/damped_spring.h"
#include "../resources/weapon.h"

using namespace godot;

struct WeaponEventData;
class MovementManager;
class WeaponComponent;
class InputCommandSystem;
class WeaponManager;
class Player;

class WeaponEffectsComponent : public Node
{
  GDCLASS(WeaponEffectsComponent, Node);

public:
  void _init();
  void _init_data();
  void _on_weapon_switched(Ref<Weapon> currentWeapon, String weaponName, Player* player);

  void _update_data(Ref<Weapon> currentWeapon);
  void _update(double delta);
  
public:
  void _init_bob_data();
  void _update_bob_data(Ref<Weapon> currentWeapon);
  void _weapon_bob(double delta);

public:
  void _init_sway_data();
  void _update_sway_data(Ref<Weapon> currentWeapon);

  void _weapon_idle_sway(double delta);
  void _weapon_sway(double delta, Vector3& sway_vel);

public:
  void _init_jump_data();
  void _update_jump_data(Ref<Weapon> currentWeapon);

  void _weapon_jump_effect(double delta);

public:
  void _init_slide_data();
  void _update_slide_data(Ref<Weapon> currentWeapon);

  void _weapon_slide_effect(double delta);

public:
  void _init_weapon_armature_bone_data();

  void _on_weapon_reload_start(WeaponEventData* wepData, Skeleton3D* skeleton3D);
  void _on_weapon_fired(WeaponEventData* wepData);

  void _weapon_recoil_effect(double delta);
  void _weapon_reload_effect(double delta);

protected:
  static void _bind_methods();

private:
  // The main rotation and position offsets that takes the offsets from the other effects and adds them up
  Vector3 m_BasePos {}, m_BaseRot {};
  Vector3 m_ArmaturePos {}, m_ArmatureRot {}, m_MouseVel {};

  // This is the final rotation of all one-shot actions like reload, recoil all summed up
  Vector3 m_WeaponOneShotActionsRotOffset {}; 

  // The offsets, position for weapon bobbing  
  float m_WeaponBobTime { 0.0f }, m_WeaponBobFreq { 0.0f }, m_WeaponBobAmp { 0.0f }, m_WeaponBobSmoothVal { 0.0f };

  Vector3 m_InitialGunPos {};
  Vector3 m_CharacterVel {};
  Vector3 m_BobOffset {}, m_BobVector {}, m_BobVel {};

  // The offsets, position for weapon sway
  const float SWAY_X_MIN { -0.40f }, SWAY_X_MAX { 0.60f };
  const float SWAY_Y_MIN { -0.70f }, SWAY_Y_MAX { 0.65f };

  float m_WeaponSwaySpringAngFreq { 0.0f }, m_WeaponSwaySpringDampedRatio { 0.0f };
  float m_IdleWeaponBobFreq { 0.0f }, m_IdleWeaponBobAmp { 0.0f }, m_IdleWeaponBobTime { 0.0f };

  Vector3 m_IdleSwayOffset {}, m_IdleSwayVector {};
  Vector3 m_SwayOffset {}, m_SwayVel {};

  // The offsets, position and rotation of the weapon during jump
  float m_JumpArmatureRiseAngFreq {}, m_JumpArmatureRiseDampingRatio {};
  float m_JumpArmatureWeaponRotAngFreq {}, m_JumpArmatureWeaponRotDampingRatio {};

  Vector3 m_JumpArmatureWeaponPos {}, m_JumpArmatureWeaponRot {};

  Vector3 m_JumpWeaponArmatureTiltPosOffset {}, m_JumpWeaponArmatureTiltRotOffset {};
  Vector3 m_JumpWeaponArmatureTiltPosVel {};
  Vector3 m_JumpWeaponArmatureTiltRot {}, m_JumpWeaponArmatureTiltRotVel {};

  // The offsets, position and rotation of the weapon during slide
  float m_SlideArmatureDipTransitionValue {};
  float m_SlideArmatureTiltAngFreq {}, m_SlideArmatureTiltDampingRatio {}, m_SlideDipMaxTimer {};
  float m_SlideArmatureDipResetAngFreq {}, m_SlideArmatureDipDampingRatio {};
  float m_SlideArmatureTiltEndAngFreq {}, m_SlideArmatureTiltEndDampingRatio {};
  float m_SlideDipResetTimer { 0.0f };

  Vector3 m_SlideTiltRotVector {}, m_SlideDipVector {};

  Vector3 m_SlideWeaponArmaturePosOffset {}, m_SlideWeaponArmaturePosVel {};
  Vector3 m_SlideWeaponRotOffset {}, m_SlideWeaponRotVel {};

  // For recoil
  Vector2 m_CurveOrigin {};
  Vector2 m_RecoilEqPos {};
  Vector3 m_RecoilSpringRot {}, m_RecoilVel {};
  
  // For reloading
  Vector3 m_ReloadBoneRot {};
  Transform3D m_ReloadBoneTransform {};

private:
  bool m_Jumped { false };
  int m_BoneID { -1 };

  DampedSpring m_DampedSpring {};

  Node3D *m_WeaponArmatureNode { nullptr };
  Ref<Weapon> m_CurrentWeapon { nullptr };
  Skeleton3D* m_CurrentSkeleton { nullptr };

private:
  GD_DEFINE_PROPERTY(Player*, player, nullptr);
  GD_DEFINE_PROPERTY(MovementManager*, movement_manager, nullptr);
  GD_DEFINE_PROPERTY(WeaponManager*, weapon_manager, nullptr);
  GD_DEFINE_PROPERTY(InputCommandSystem*, input_command_system, nullptr);
  GD_DEFINE_PROPERTY(WeaponComponent*, weapon_component, nullptr);
  GD_DEFINE_PROPERTY(Node3D*, hold_point_node, nullptr);
  GD_DEFINE_PROPERTY(Node3D*, weapon_actions_effect_holder, nullptr);

  GD_DEFINE_PROPERTY(bool, enable_weapon_bob_effect, true);
  GD_DEFINE_PROPERTY(bool, enable_weapon_sway_effect, true);
  GD_DEFINE_PROPERTY(bool, enable_weapon_jump_effect, true);
  GD_DEFINE_PROPERTY(bool, enable_weapon_slide_effect, true);
  GD_DEFINE_PROPERTY(bool, enable_weapon_recoil_effect, true);
  GD_DEFINE_PROPERTY(bool, enable_weapon_reload_effect, true);
};