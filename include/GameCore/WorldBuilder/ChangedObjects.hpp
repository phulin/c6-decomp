#pragma once

#include "XP2/Types.hpp"

#include <unordered_map>

namespace GameCore::WorldBuilder {

using ChangedObjectMap = std::unordered_map<unsigned long, ChangedObjectEntry>;

class ChangedObjects {
public:
    ChangedObjects();
    ~ChangedObjects();
    // XP2 declaration 0x2d74d20
    GameCore::WorldBuilder::ChangedObjectEntry * Add(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d75550
    const GameCore::WorldBuilder::ChangedObjectEntry * Find(GameCore::Player::ComponentID kID) const;
    // XP2 declaration 0x2d75590
    GameCore::WorldBuilder::ChangedObjectEntry * Edit(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d755d0
    void Remove(GameCore::Player::ComponentID kID);
    void Clear();
private:
    GameCore::WorldBuilder::ChangedObjectMap m_kEntries;  // 0x0
};

} // namespace GameCore::WorldBuilder
