#pragma once

#include <godot_cpp/godot.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/collision_object3d.hpp>
#include <godot_cpp/classes/decal.hpp>

#include "../globals.h"

class HitBodyData;

class Weapon;

using namespace godot;

class DecalSpawner : public Node3D {
  GDCLASS(DecalSpawner, Node3D)
public:
  void _ready() override;

  void _generate_decal(Dictionary collisionResult, Ref<Weapon> currentWeapon, HitBodyData hitBodyData);
protected:
  static void _bind_methods();
private:
  GD_DEFINE_PROPERTY(Ref<PackedScene>, decal_scene, nullptr);

  Node* m_BulletDecalInstNode { nullptr };
  Decal* m_BulletDecalNode { nullptr };
  Vector3 m_HitPos {};
};