#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
namespace GameCore::Map {
inline GameCore::Player::ComponentID * ComponentIDFixedVector::Find(const GameCore::Player::ComponentID & id) {
    for (auto* entry = begin(); entry != end(); ++entry) {
        if (*entry == id) return entry;
    }
    return nullptr;
}
}
namespace GameCore::Map {
inline const GameCore::Player::ComponentID * ComponentIDFixedVector::Find(const GameCore::Player::ComponentID & id) const {
    for (auto* entry = begin(); entry != end(); ++entry) {
        if (*entry == id) return entry;
    }
    return nullptr;
}
}
namespace GameCore::Map {
inline void ComponentIDFixedVector::Add(const GameCore::Player::ComponentID & id) {
    if (!Find(id)) push_back(id);
}
}
namespace GameCore::Map {
inline bool ComponentIDFixedVector::Remove(const GameCore::Player::ComponentID & id) {
    for (auto* entry = begin(); entry != end(); ++entry) {
        if (*entry == id) {
            erase(entry);
            return true;
        }
    }
    return false;
}
}
