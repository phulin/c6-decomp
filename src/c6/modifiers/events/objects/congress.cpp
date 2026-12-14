#include "c6/modifiers/events/objects/congress.hpp"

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
