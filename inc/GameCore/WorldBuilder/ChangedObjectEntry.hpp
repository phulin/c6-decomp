#pragma once

#include "Libraries.hpp"

namespace GameCore::WorldBuilder { class ValueChangedEntry; }

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/WorldBuilder/ValueChangedList.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder {

class ChangedObjectEntry {
    GameCore::Player::ComponentID m_kID;
    GameCore::WorldBuilder::ValueChangedList m_kValueEdits;
public:
    // XP2 declaration 0x2d752a0
    ChangedObjectEntry(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d752c0
    ChangedObjectEntry(GameCore::WorldBuilder::ChangedObjectEntry && rhs);
    // XP2 declaration 0x2d75340
    const GameCore::WorldBuilder::ValueChangedEntry * Find(uint uiType) const;
    // XP2 declaration 0x2d75390
    const GameCore::WorldBuilder::ValueChangedEntry * Find(uint uiType, const char * pszName) const;
    // XP2 declaration 0x2d75410
    GameCore::WorldBuilder::ValueChangedEntry * Edit(uint uiType);
    // XP2 declaration 0x2d75460
    GameCore::WorldBuilder::ValueChangedEntry * Edit(uint uiType, const char * pszName);
    // XP2 declaration 0x2d754e0
    GameCore::WorldBuilder::ValueChangedEntry * Add(uint uiType);
    // XP2 declaration 0x2d74df0
    GameCore::WorldBuilder::ValueChangedEntry * Add(uint uiType, const char * pszName);
    // XP2 declaration 0x2d75310
    GameCore::WorldBuilder::ChangedObjectEntry & operator=(GameCore::WorldBuilder::ChangedObjectEntry && rhs);
    // XP2 declaration 0x2d66f70
    const GameCore::WorldBuilder::ValueChangedList & GetEntries() const;
private:
    ChangedObjectEntry(const GameCore::WorldBuilder::ChangedObjectEntry &);
    GameCore::WorldBuilder::ChangedObjectEntry & operator=(const GameCore::WorldBuilder::ChangedObjectEntry &);
};

} // namespace GameCore::WorldBuilder
