#include "c6/game_effects_objects_game.hpp"

#include "c6/game_effects_external_types.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Objects::Game
// XP2 pending 0x23eb660
GameEffects::Objects::Game::~Game() {
    throw "TODO: reconstruct 0x23eb660";
}
// XP2 pending 0x23eb7d0
std::__1::string GameEffects::Objects::Game::ToString() const {
    throw "TODO: reconstruct 0x23eb7d0";
}
// XP2 pending 0x23eb6c0
std::__1::string GameEffects::Objects::Game::GetTypeName() const {
    throw "TODO: reconstruct 0x23eb6c0";
}
// XP2 pending 0x23eb700
std::__1::string GameEffects::Objects::Game::GetName() const {
    throw "TODO: reconstruct 0x23eb700";
}
// XP2 pending 0x23eb810
bool GameEffects::Objects::Game::operator<(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x23eb810";
}
#endif // XP2 scaffold
