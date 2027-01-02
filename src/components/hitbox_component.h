#pragma once

#include <godot_cpp/godot.hpp>

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/physical_bone_simulator3d.hpp>
#include <godot_cpp/classes/physical_bone3d.hpp>

#include "../globals.h"

using namespace godot;

class HitBoxComponent;

enum HitBodyType {
  PLAYER, AI, OTHER
};

struct HitBodyData
{
  Node3D* hitBody = nullptr;
  HitBoxComponent* hitBoxComp = nullptr;
  HitBodyType hitBodyType;
};

class HitBoxComponent : public Node3D 
{
  GDCLASS(HitBoxComponent, Node3D);
public:
  void _ready() override;

protected:
  static void _bind_methods();

private:
  GD_DEFINE_PROPERTY(CollisionShape3D*, hitboxCollider, nullptr);
};