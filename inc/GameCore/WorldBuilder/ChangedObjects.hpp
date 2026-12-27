#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjectEntry; }

#include "GameCore/WorldBuilder/ChangedObjectMap.hpp"

namespace GameCore::WorldBuilder {

class ChangedObjects {
    GameCore::WorldBuilder::ChangedObjectMap m_kEntries;
public:
    // XP2 declaration 0x2d75550
    const GameCore::WorldBuilder::ChangedObjectEntry * Find(GameCore::Player::ComponentID kID) const;
    // XP2 declaration 0x2d75590
    GameCore::WorldBuilder::ChangedObjectEntry * Edit(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d74d20
    GameCore::WorldBuilder::ChangedObjectEntry * Add(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d755d0
    void Remove(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d75620
    void Clear();
};

} // namespace GameCore::WorldBuilder
