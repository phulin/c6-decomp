#include "c6/modifiers/events/objects/alliance.hpp"

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x23e7e50
AllianceObject::AllianceObject(Objects& objects, collections::AllianceReference key)
    : ModifierObject(0), objects(objects), key(key) {
    if (key.first > key.second) std::swap(this->key.first, this->key.second);
}

// Linux XP2 RVA 0x23e7f20
ObjectTypeId AllianceObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x4bd97c56691227abULL, 0x9d66752b9d720ab1ULL});
}

// Linux XP2 RVA 0x23e83e0
bool AllianceObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const AllianceObject*>(&other);
    return rhs && key == rhs->key;
}

// Linux XP2 RVA 0x23e8310
bool AllianceObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23e8480
Game* AllianceObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e84a0
const Game* AllianceObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e8460
collections::AllianceReference AllianceObject::GetAlliance() const { return key; }

// Linux XP2 RVA 0x23e80e0
ObjectInterface* AllianceObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == IAllianceInterface::GetInterfaceTypeId()) return static_cast<AllianceInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

} // namespace c6::modifiers::events
