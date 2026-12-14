#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder {

class ChangedObjects {
public:
    // XP2 declaration 0x2d5a5e0
    ChangedObjects();
    // XP2 declaration 0x2d5a610
    ~ChangedObjects();
    // XP2 declaration 0x2d74d20
    GameCore::WorldBuilder::ChangedObjectEntry * Add(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d75550
    const GameCore::WorldBuilder::ChangedObjectEntry * Find(GameCore::Player::ComponentID kID) const;
    // XP2 declaration 0x2d75590
    GameCore::WorldBuilder::ChangedObjectEntry * Edit(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d755d0
    void Remove(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d75620
    void Clear();
private:
    GameCore::WorldBuilder::ChangedObjectMap m_kEntries;  // 0x0
};

} // namespace xp2::GameCore::WorldBuilder
