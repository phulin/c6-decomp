#include "c6/game_effects_objects_congress.hpp"

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x23e99c0
CongressObject::CongressObject(Objects& objects) : ModifierObject(0), objects(objects) {}

// Linux XP2 RVA 0x23e9a20
ObjectTypeId CongressObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x41ea25c94cc798deULL, 0xf7dc5fc25faaad8aULL});
}

// Linux XP2 RVA 0x23e9d10
bool CongressObject::Equal(const ModifierObject& other) const { return other.GetTypeId() == GetTypeId(); }

// Linux XP2 RVA 0x23e9c90
bool CongressObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23e9d40
Game* CongressObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e9d60
const Game* CongressObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e9ac0
ObjectInterface* CongressObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::Congress
// XP2 pending 0x23e9a00
GameEffects::Objects::Congress::~Congress() {
    throw "TODO: reconstruct 0x23e9a00";
}
// XP2 pending 0x23e9b50
std::__1::string GameEffects::Objects::Congress::ToString() const {
    throw "TODO: reconstruct 0x23e9b50";
}
// XP2 pending 0x23e9a40
std::__1::string GameEffects::Objects::Congress::GetTypeName() const {
    throw "TODO: reconstruct 0x23e9a40";
}
// XP2 pending 0x23e9a80
std::__1::string GameEffects::Objects::Congress::GetName() const {
    throw "TODO: reconstruct 0x23e9a80";
}
// XP2 pending 0x23e9ca0
bool GameEffects::Objects::Congress::operator<(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x23e9ca0";
}
#endif // XP2 scaffold
