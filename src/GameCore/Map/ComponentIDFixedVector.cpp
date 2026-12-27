#include "GameCore/Map/ComponentIDFixedVector.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4ece0
GameCore::Player::ComponentID * ComponentIDFixedVector::Find(const GameCore::Player::ComponentID & id) {
    for (auto* entry = begin(); entry != end(); ++entry) {
        if (*entry == id) return entry;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a4ed80
bool ComponentIDFixedVector::Remove(const GameCore::Player::ComponentID & id) {
    for (auto* entry = begin(); entry != end(); ++entry) {
        if (*entry == id) {
            erase(entry);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a4ede0
const GameCore::Player::ComponentID * ComponentIDFixedVector::Find(const GameCore::Player::ComponentID & id) const {
    for (auto* entry = begin(); entry != end(); ++entry) {
        if (*entry == id) return entry;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2bf1050
void ComponentIDFixedVector::Add(const GameCore::Player::ComponentID & id) {
    if (!Find(id)) push_back(id);
}

} // namespace GameCore::Map
