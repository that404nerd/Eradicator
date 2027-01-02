#include "weapon_effects_components.h"

#include "../player.h"
#include "../resources/weapon.h"
#include "weapon_component.h"
#include "../managers/weapon_manager.h"
#include "../managers/movement_manager.h"

void WeaponEffectsComponent::_init()
{
  set_physics_process(false); 
  set_process(false);

  m_BasePos = hold_point_node->get_position();
  m_BaseRot = hold_point_node->get_rotation();

  ERR_FAIL_NULL_MSG(player, "Weapon Effects Component: Player is null!");
  ERR_FAIL_NULL_MSG(weapon_manager, "Weapon Effects Component: Weapon Manager is null!");
  ERR_FAIL_NULL_MSG(movement_manager, "Weapon Effects Component: Movement Manager is null!");
  ERR_FAIL_NULL_MSG(weapon_component, "Weapon Effects Component: Weapon Component is null!");
  ERR_FAIL_NULL_MSG(input_command_system, "Weapon Effects Component: Input Command System is null!");
  ERR_FAIL_NULL_MSG(hold_point_node, "Weapon Effects Component: Hold Point Node is null!");
  ERR_FAIL_NULL_MSG(weapon_actions_effect_holder, "Weapon Effects Component: Weapon Actions Effect Holder Node is null!");

  _init_data();

  weapon_manager->connect("weapon_switched", Callable(this, "_on_weapon_switched"));
  weapon_manager->connect("weapon_fired", Callable(this, "_on_weapon_fired"));
  weapon_manager->connect("weapon_reload_start", Callable(this, "_on_weapon_reload_start"));
  weapon_manager->connect("weapon_switched", Callable(this, "_on_weapon_switched"));

  print_line("Weapon Effects Component Initialized");
}

void WeaponEffectsComponent::_init_data()
{
  m_CurrentWeapon = weapon_component->get_current_weapon_res();
  m_WeaponArmatureNode = weapon_manager->get_weapon_armature_node();
  m_CurrentSkeleton = weapon_manager->get_armature_skeleton();
  m_RecoilVel = m_CurrentWeapon->get_recoilVector();

  _init_bob_data();
  _init_sway_data();
  _init_sway_data();
  _init_slide_data();
  _init_weapon_armature_bone_data();
}

void WeaponEffectsComponent::_bind_methods()
{
  ClassDB::bind_method(D_METHOD("_on_weapon_fired", "wepData"), &WeaponEffectsComponent::_on_weapon_fired);
  ClassDB::bind_method(D_METHOD("_on_weapon_reload_start", "wepData", "skeleton3D"), &WeaponEffectsComponent::_on_weapon_reload_start);  
  ClassDB::bind_method(D_METHOD("_on_weapon_switched", "weapon", "weaponName", "player"), &WeaponEffectsComponent::_on_weapon_switched);

  ADD_GROUP("Required Nodes", "");
  GD_BIND_CUSTOM_PROPERTY(WeaponEffectsComponent, Player, player, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(WeaponEffectsComponent, MovementManager, movement_manager, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(WeaponEffectsComponent, WeaponManager, weapon_manager, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(WeaponEffectsComponent, WeaponComponent, weapon_component, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(WeaponEffectsComponent, InputCommandSystem, input_command_system, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(WeaponEffectsComponent, Node3D, hold_point_node, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);
  GD_BIND_CUSTOM_PROPERTY(WeaponEffectsComponent, Node3D, weapon_actions_effect_holder, Variant::OBJECT, PROPERTY_HINT_NODE_TYPE);

  ADD_GROUP("Effects Settings", "");
  GD_BIND_PROPERTY(WeaponEffectsComponent, enable_weapon_bob_effect, Variant::BOOL);
  GD_BIND_PROPERTY(WeaponEffectsComponent, enable_weapon_sway_effect, Variant::BOOL);
  GD_BIND_PROPERTY(WeaponEffectsComponent, enable_weapon_jump_effect, Variant::BOOL);
  GD_BIND_PROPERTY(WeaponEffectsComponent, enable_weapon_slide_effect, Variant::BOOL);
  GD_BIND_PROPERTY(WeaponEffectsComponent, enable_weapon_recoil_effect, Variant::BOOL);
  GD_BIND_PROPERTY(WeaponEffectsComponent, enable_weapon_reload_effect, Variant::BOOL);
}

void WeaponEffectsComponent::_update_data(Ref<Weapon> currentWeapon)
{
  if(enable_weapon_bob_effect)
    _update_bob_data(currentWeapon);

  if(enable_weapon_sway_effect)
    _update_sway_data(currentWeapon);

  if(enable_weapon_jump_effect)
    _update_jump_data(currentWeapon);

  if(enable_weapon_slide_effect)
    _update_slide_data(currentWeapon);
}

void WeaponEffectsComponent::_update(double delta)
{
  if(Input::get_singleton()->get_mouse_mode() == Input::MOUSE_MODE_CAPTURED)
  {
    m_MouseVel = Vector3(input_command_system->get_mouse_vel().x, input_command_system->get_mouse_vel().y, 0.0f);
  }
  
  if(enable_weapon_bob_effect)
    _weapon_bob(delta);

  if(enable_weapon_sway_effect)
  {
    _weapon_idle_sway(delta);
    _weapon_sway(delta, m_MouseVel);
  }

  if(enable_weapon_jump_effect)
    _weapon_jump_effect(delta);

  if(enable_weapon_slide_effect)
    _weapon_slide_effect(delta);

  if(enable_weapon_recoil_effect)
    _weapon_recoil_effect(delta);

  if(enable_weapon_reload_effect)
    _weapon_reload_effect(delta);

  
  // Set the final transforms 
  m_WeaponOneShotActionsRotOffset = m_RecoilSpringRot + (m_ReloadBoneRot * m_CurrentWeapon->get_reloadShakeSpeedMultiplier());
  m_WeaponArmatureNode = weapon_manager->get_weapon_armature_node();

  if (!hold_point_node) return;

  hold_point_node->set_position(
    m_BasePos +
    m_SwayOffset +
    m_BobOffset);

  m_WeaponArmatureNode->set_position(
    m_JumpWeaponArmatureTiltPosOffset +
    m_SlideWeaponArmaturePosOffset
  );

  m_WeaponArmatureNode->set_rotation(
    m_JumpWeaponArmatureTiltRotOffset +
    m_SlideWeaponRotOffset
  );

  Vector3 holdPointRot = Vector3(m_BaseRot + m_IdleSwayOffset);

  hold_point_node->set_rotation(holdPointRot);
  weapon_actions_effect_holder->set_rotation(m_WeaponOneShotActionsRotOffset);
}

//////////////////////////////////////////////////////////////////
/////////////////////// Init Functions ///////////////////////////
//////////////////////////////////////////////////////////////////
void WeaponEffectsComponent::_init_bob_data()
{
  m_WeaponBobFreq = m_CurrentWeapon->get_weapon_bob_freq();
  m_WeaponBobAmp = m_CurrentWeapon->get_weapon_bob_amp();
  m_WeaponBobSmoothVal = m_CurrentWeapon->get_weapon_bob_smooth_val();
}

void WeaponEffectsComponent::_init_sway_data()
{
  m_IdleWeaponBobFreq = m_CurrentWeapon->get_idle_weapon_bob_freq();
  m_IdleWeaponBobAmp = m_CurrentWeapon->get_idle_weapon_bob_amp();
  
  m_WeaponSwaySpringAngFreq = m_CurrentWeapon->get_weaponSwayAngularFreq();
  m_WeaponSwaySpringDampedRatio = m_CurrentWeapon->get_weaponSwayDampingRatio();
}

void WeaponEffectsComponent::_init_jump_data()
{
  m_JumpArmatureRiseAngFreq = m_CurrentWeapon->get_jump_armature_weapon_rise_ang_freq();
  m_JumpArmatureRiseDampingRatio = m_CurrentWeapon->get_jump_armature_weapon_rise_damping_ratio();
  m_JumpArmatureWeaponRotAngFreq = m_CurrentWeapon->get_jump_armature_weapon_rot_ang_freq();
  m_JumpArmatureWeaponRotDampingRatio = m_CurrentWeapon->get_jump_armature_weapon_rot_damping_ratio();

  m_JumpArmatureWeaponPos = m_CurrentWeapon->get_jump_armature_weapon_rise_pos();
  m_JumpArmatureWeaponRot = m_CurrentWeapon->get_jump_armature_weapon_rot();
}

void WeaponEffectsComponent::_init_slide_data()
{
  m_SlideTiltRotVector = m_CurrentWeapon->get_slide_armature_tilt_rot();
  m_SlideDipVector = m_CurrentWeapon->get_slide_armature_dip();
  m_SlideArmatureDipTransitionValue = m_CurrentWeapon->get_slide_armature_dip_transition_value();
  m_SlideArmatureTiltAngFreq = m_CurrentWeapon->get_slide_armature_tilt_ang_freq();
  m_SlideArmatureTiltDampingRatio = m_CurrentWeapon->get_slide_armature_tilt_damping_ratio();
  m_SlideDipMaxTimer = m_CurrentWeapon->get_slide_armature_dip_reset_timer();
  m_SlideArmatureDipResetAngFreq = m_CurrentWeapon->get_slide_armature_dip_reset_ang_freq();
  m_SlideArmatureDipDampingRatio = m_CurrentWeapon->get_slide_armature_dip_reset_damping_ratio();
  m_SlideArmatureTiltEndAngFreq = m_CurrentWeapon->get_slide_armature_tilt_end_ang_freq();
  m_SlideArmatureTiltEndDampingRatio = m_CurrentWeapon->get_slide_armature_tilt_end_damping_ratio();
}

void WeaponEffectsComponent::_init_weapon_armature_bone_data()
{
  StringName boneName = m_CurrentWeapon->get_weaponReloadRootBoneName();
  m_BoneID = m_CurrentSkeleton->find_bone(boneName);
}

////////////////////////////////////////////////////////////////////
/////////////////////// Update Functions ///////////////////////////
////////////////////////////////////////////////////////////////////
void WeaponEffectsComponent::_update_bob_data(Ref<Weapon> currentWeapon)
{
  m_WeaponBobFreq = currentWeapon->get_weapon_bob_freq();
  m_WeaponBobAmp = currentWeapon->get_weapon_bob_amp();
  m_WeaponBobSmoothVal = currentWeapon->get_weapon_bob_smooth_val();

  m_BobOffset = Vector3(0.0f, 0.0f, 0.0f);
  m_BobVel = Vector3(0.0f, 0.0f, 0.0f);
}

void WeaponEffectsComponent::_update_sway_data(Ref<Weapon> currentWeapon)
{
  m_IdleWeaponBobFreq = currentWeapon->get_idle_weapon_bob_freq();
  m_IdleWeaponBobAmp = currentWeapon->get_idle_weapon_bob_amp();

  m_IdleSwayVector = Vector3(0.0f, 0.0f, 0.0f);
}

void WeaponEffectsComponent::_update_jump_data(Ref<Weapon> currentWeapon)
{
  m_JumpArmatureRiseAngFreq = currentWeapon->get_jump_armature_weapon_rise_ang_freq();
  m_JumpArmatureRiseDampingRatio = currentWeapon->get_jump_armature_weapon_rise_damping_ratio();
  m_JumpArmatureWeaponRotAngFreq = currentWeapon->get_jump_armature_weapon_rot_ang_freq();
  m_JumpArmatureWeaponRotDampingRatio = currentWeapon->get_jump_armature_weapon_rot_damping_ratio();

  m_JumpArmatureWeaponPos = currentWeapon->get_jump_armature_weapon_rise_pos();
  m_JumpArmatureWeaponRot = currentWeapon->get_jump_armature_weapon_rot();
}

void WeaponEffectsComponent::_update_slide_data(Ref<Weapon> currentWeapon)
{
  m_SlideTiltRotVector = currentWeapon->get_slide_armature_tilt_rot();
  m_SlideDipVector = currentWeapon->get_slide_armature_dip();
  m_SlideArmatureDipTransitionValue = currentWeapon->get_slide_armature_dip_transition_value();
  m_SlideArmatureTiltAngFreq = currentWeapon->get_slide_armature_tilt_ang_freq();
  m_SlideArmatureTiltDampingRatio = currentWeapon->get_slide_armature_tilt_damping_ratio();
  m_SlideDipMaxTimer = currentWeapon->get_slide_armature_dip_reset_timer();
  m_SlideArmatureDipResetAngFreq = currentWeapon->get_slide_armature_dip_reset_ang_freq();
  m_SlideArmatureDipDampingRatio = currentWeapon->get_slide_armature_dip_reset_damping_ratio();
  m_SlideArmatureTiltEndAngFreq = currentWeapon->get_slide_armature_tilt_end_ang_freq();
  m_SlideArmatureTiltEndDampingRatio = currentWeapon->get_slide_armature_tilt_end_damping_ratio();
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////// Implementation of Actions ///////////////////////////
/////////////////////////////////////////////////////////////////////////////
void WeaponEffectsComponent::_weapon_bob(double delta)
{
  if(movement_manager->IsSliding())
    return;
  
  m_CharacterVel = player->get_velocity();

  bool onFloor = player->is_on_floor();
  float playerSpeed = m_CharacterVel.length();

  m_WeaponBobTime += delta * onFloor;
  
  if(playerSpeed > 0.01f)
  {
    float speed_factor = Math::clamp(playerSpeed / 10.0f, 0.0f, 1.0f);
    float angle = m_WeaponBobTime * Math::TAU;

    m_BobVector.x = Math::sin(angle) * m_WeaponBobAmp * speed_factor;
    m_BobVector.y = Math::sin(angle * 2.0f) * m_WeaponBobAmp * speed_factor;
  } 

  m_BobOffset = Utils::exp_decay(m_BobOffset, m_BobVector, 5.0f, delta);
}

void WeaponEffectsComponent::_weapon_idle_sway(double delta)
{
  m_CharacterVel = player->get_velocity();

  if(m_CharacterVel.length() > 0.1f || movement_manager->IsSliding())
    m_IdleSwayOffset = Utils::exp_decay(m_IdleSwayVector, Vector3(0.0f, 0.0f, 0.0f), 20.0f, (float)delta);

  m_IdleWeaponBobTime += delta;

  m_IdleSwayVector.x = Math::sin(m_IdleWeaponBobTime * m_IdleWeaponBobFreq) * m_IdleWeaponBobAmp;
  m_IdleSwayVector.y = Math::sin(m_IdleWeaponBobTime * m_IdleWeaponBobFreq * 0.618f) * m_IdleWeaponBobAmp;

  m_DampedSpring.CalcDampedSpringMotionParams(delta, 10.0f, 0.6f);
  m_DampedSpring.UpdateDampedSpringMotion(m_IdleSwayOffset, m_SwayVel, m_IdleSwayVector);
}

void WeaponEffectsComponent::_weapon_sway(double delta, Vector3& sway_vel)
{
  m_DampedSpring.CalcDampedSpringMotionParams((float)delta, m_WeaponSwaySpringAngFreq, m_WeaponSwaySpringDampedRatio);

  sway_vel.x = Math::clamp(sway_vel.x, SWAY_X_MIN, SWAY_X_MAX);
  sway_vel.y = Math::clamp(sway_vel.y, SWAY_Y_MIN, SWAY_Y_MAX);

  m_DampedSpring.UpdateDampedSpringMotion(m_SwayOffset, sway_vel, Vector3(0.0f, 0.0f, 0.0f));
}

void WeaponEffectsComponent::_weapon_jump_effect(double delta)
{
  m_WeaponArmatureNode = weapon_manager->get_weapon_armature_node();
  
  if(movement_manager->DidPressJump())
  {
    m_Jumped = true;
  }
  
  if(m_Jumped)
  {
    Vector3 weaponJumpRot = Vector3(0.0f, 0.0f, 0.0f);
    weaponJumpRot.x = Math::deg_to_rad(m_JumpArmatureWeaponRot.x);
    weaponJumpRot.y = Math::deg_to_rad(m_JumpArmatureWeaponRot.y);
    weaponJumpRot.z = Math::deg_to_rad(m_JumpArmatureWeaponRot.z);

    m_DampedSpring.CalcDampedSpringMotionParams(delta, m_JumpArmatureRiseAngFreq, m_JumpArmatureRiseDampingRatio);
    m_DampedSpring.UpdateDampedSpringMotion(m_JumpWeaponArmatureTiltPosOffset, m_JumpWeaponArmatureTiltPosVel, m_JumpArmatureWeaponPos);

    m_DampedSpring.CalcDampedSpringMotionParams(delta, m_JumpArmatureWeaponRotAngFreq, m_JumpArmatureWeaponRotDampingRatio);
    m_DampedSpring.UpdateDampedSpringMotion(m_JumpWeaponArmatureTiltRot, m_JumpWeaponArmatureTiltRotVel, weaponJumpRot);
  }
  
  if(movement_manager->IsJumpEnded())
  {
    m_Jumped = false;

    m_DampedSpring.CalcDampedSpringMotionParams(delta, m_JumpArmatureRiseAngFreq, m_JumpArmatureRiseDampingRatio);
    m_DampedSpring.UpdateDampedSpringMotion(m_JumpWeaponArmatureTiltPosOffset, m_JumpWeaponArmatureTiltPosVel, Vector3(0.0f, 0.0f, 0.0f));

    m_DampedSpring.CalcDampedSpringMotionParams(delta, m_JumpArmatureWeaponRotAngFreq, m_JumpArmatureWeaponRotDampingRatio);
    m_DampedSpring.UpdateDampedSpringMotion(m_JumpWeaponArmatureTiltRot, m_JumpWeaponArmatureTiltRotVel, Vector3(0.0f, 0.0f, 0.0f));
  }
}

void WeaponEffectsComponent::_weapon_slide_effect(double delta)
{
  m_WeaponArmatureNode = weapon_manager->get_weapon_armature_node();

  if(movement_manager->IsSliding() && !weapon_manager->IsReloading())
  {
    m_SlideWeaponRotOffset = m_WeaponArmatureNode->get_rotation();
    m_SlideWeaponArmaturePosOffset = m_WeaponArmatureNode->get_position();
  
    Vector3 slideTiltVector = m_SlideTiltRotVector;
    Vector3 slideDipVector = m_SlideDipVector;
  
    slideTiltVector.x = Math::deg_to_rad(slideTiltVector.x);
    slideTiltVector.y = Math::deg_to_rad(slideTiltVector.y);
    slideTiltVector.z = Math::deg_to_rad(slideTiltVector.z);
  
    m_SlideWeaponArmaturePosOffset = Utils::exp_decay(m_SlideWeaponArmaturePosOffset, slideDipVector, m_SlideArmatureDipTransitionValue, delta);
  
    m_DampedSpring.CalcDampedSpringMotionParams(delta, m_SlideArmatureTiltAngFreq, m_SlideArmatureTiltDampingRatio);
    m_DampedSpring.UpdateDampedSpringMotion(m_SlideWeaponRotOffset, m_SlideWeaponRotVel, slideTiltVector); 
  }

  if(m_SlideDipResetTimer <= 0.0f && movement_manager->IsSlideStarted())
  {
    m_SlideDipResetTimer = m_SlideDipMaxTimer;
  }
  
  if(movement_manager->IsSlideOver())
  {
    m_SlideDipResetTimer -= delta;
  }
  
  if(m_SlideDipResetTimer <= 0.0f)
  {
    m_DampedSpring.CalcDampedSpringMotionParams(delta, m_SlideArmatureDipResetAngFreq, m_SlideArmatureDipDampingRatio);
    m_DampedSpring.UpdateDampedSpringMotion(m_SlideWeaponArmaturePosOffset, m_SlideWeaponArmaturePosVel, Vector3(0.0f, 0.0f, 0.0f));
  }  
  
  m_DampedSpring.CalcDampedSpringMotionParams(delta, m_SlideArmatureTiltEndAngFreq, m_SlideArmatureTiltEndDampingRatio);
  m_DampedSpring.UpdateDampedSpringMotion(m_SlideWeaponRotOffset, m_SlideWeaponRotVel, Vector3(0.0f, 0.0f, 0.0f));
}


//////////////////////////////////////////////////////////////////////////////////////
/////////////////////// Implementation of one shot-actions ///////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
void WeaponEffectsComponent::_on_weapon_reload_start(WeaponEventData* wepData, Skeleton3D* skeleton3D)
{
  StringName boneName = m_CurrentWeapon->get_weaponReloadRootBoneName();
  m_BoneID = skeleton3D->find_bone(boneName);

  if(m_BoneID == -1)
  {
    print_error("Bone ID is not valid!");
  }
  m_CurrentSkeleton = skeleton3D;
}

void WeaponEffectsComponent::_on_weapon_fired(WeaponEventData* wepData)
{
  m_RecoilVel = wepData->currentWeapon->get_recoilVector();
}

void WeaponEffectsComponent::_weapon_recoil_effect(double delta)
{
  m_DampedSpring.CalcDampedSpringMotionParams(delta, m_CurrentWeapon->get_recoil_ang_freq(), m_CurrentWeapon->get_recoil_damping_ratio());
  m_DampedSpring.UpdateDampedSpringMotion(m_RecoilSpringRot, m_RecoilVel, Vector3(0.0f, 0.0f, 0.0f)); 
}

void WeaponEffectsComponent::_weapon_reload_effect(double delta)
{
  if(m_BoneID != -1)
  {
    m_ReloadBoneTransform = m_CurrentSkeleton->get_bone_pose(m_BoneID);
  }

  if(weapon_manager->get_weapon_state_ctx().IsReloading)
  {
    m_ReloadBoneRot = m_ReloadBoneTransform.basis.get_euler();
  }
 
  m_ReloadBoneRot = Utils::exp_decay(m_ReloadBoneRot, Vector3(0.0f, 0.0f, 0.0f), m_CurrentWeapon->get_reloadShakeResetMultiplier(), delta);
  m_ReloadBoneRot = Vector3(m_ReloadBoneRot.x, m_ReloadBoneRot.y, 0.0f);
}

void WeaponEffectsComponent::_on_weapon_switched(Ref<Weapon> currentWeapon, String weaponName, Player* player)
{
  m_CurrentWeapon = currentWeapon;
  _update_data(currentWeapon);
}