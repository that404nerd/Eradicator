#include "decal_spawner.h"
#include "../resources/weapon.h"
#include "hitbox_component.h"

void DecalSpawner::_ready()
{

}

void DecalSpawner::_bind_methods()
{
  GD_BIND_CUSTOM_PROPERTY(DecalSpawner, PackedScene, decal_scene, Variant::OBJECT, PROPERTY_HINT_RESOURCE_TYPE);
}

void DecalSpawner::_generate_decal(Dictionary collisionResult, Ref<Weapon> currentWeapon, HitBodyData hitBodyData)
{
  CollisionObject3D* colliderBody = nullptr;

  decal_scene = currentWeapon->get_weaponDecalResource();

  if(hitBodyData.hitBodyType == HitBodyType::PLAYER || hitBodyData.hitBodyType == HitBodyType::AI)
    return;

  if(!collisionResult.is_empty())
  {
    if(!decal_scene.is_valid())
    {
      print_error("Weapon has no decal scene!");
      return;
    }

    m_BulletDecalInstNode = decal_scene->instantiate();
    m_BulletDecalNode = Object::cast_to<Decal>(m_BulletDecalInstNode);

    if(collisionResult["collider"])
    {
      colliderBody = Object::cast_to<CollisionObject3D>(collisionResult["collider"]);

      if(colliderBody)
        colliderBody->add_child(m_BulletDecalNode);
      else
        print_error("Collider body is null! Either a CSG or collider doesn't exist, can't place decal!");
    }  
  }

  if(colliderBody)
  {
    m_HitPos = Vector3(collisionResult["position"]);

    if(hitBodyData.hitBody)
    {
      m_BulletDecalNode->set_global_position(m_HitPos);
      m_BulletDecalNode->look_at(m_BulletDecalNode->get_global_transform().origin + collisionResult["normal"], Vector3(0.0f, 1.0f, 0.0f));
      m_BulletDecalNode->rotate_object_local(Vector3(1.0f, 0.0f, 0.0f), 90.0f);
    }
  }

}