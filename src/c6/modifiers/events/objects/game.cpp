#include "c6/modifiers/events/objects/game.hpp"

#include "c6/modifiers/events/external_types.hpp"

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x23eb610
GameObject::GameObject(Objects& objects, Id subtype, Id value)
    : ModifierObject(0), objects(objects), subtype(subtype), value(value) {}

// Linux XP2 RVA 0x23eb680
ObjectTypeId GameObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x443a48e2c7d95be2ULL, 0xedce29f9916d4987ULL});
}

// Linux XP2 RVA 0x23eb8b0
bool GameObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const GameObject*>(&other);
    return rhs && subtype == rhs->subtype && value == rhs->value;
}

// Linux XP2 RVA 0x23eb920
bool GameObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23eb950
Game* GameObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eb970
const Game* GameObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eb930
Id GameObject::GetGameSubType() const { return subtype; }

// Linux XP2 RVA 0x23eb940
Id GameObject::GetGameSubValue() const { return value; }

// Linux XP2 RVA 0x23eb740
ObjectInterface* GameObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23eb6a0
Object GameObject::GetPrimaryObject() { return MakeGameObject(objects, 0, 0); }

} // namespace c6::modifiers::events
