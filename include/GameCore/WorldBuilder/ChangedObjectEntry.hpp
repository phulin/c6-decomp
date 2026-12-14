#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"

#include <list>

namespace GameCore::WorldBuilder {

using ValueChangedList = std::list<ValueChangedEntry>;

class ChangedObjectEntry {
public:
    // XP2 declaration 0x2d5adc0
    ~ChangedObjectEntry();
    // XP2 declaration 0x2d66f70
    const GameCore::WorldBuilder::ValueChangedList & GetEntries() const;
    // XP2 declaration 0x2d74df0
    GameCore::WorldBuilder::ValueChangedEntry * Add(unsigned int uiType, const char * pszName);
    // XP2 declaration 0x2d752a0
    ChangedObjectEntry(GameCore::Player::ComponentID kID);
    // XP2 declaration 0x2d752c0
    ChangedObjectEntry(GameCore::WorldBuilder::ChangedObjectEntry && rhs);
    // XP2 declaration 0x2d75310
    GameCore::WorldBuilder::ChangedObjectEntry & operator=(GameCore::WorldBuilder::ChangedObjectEntry && rhs);
    // XP2 declaration 0x2d75340
    const GameCore::WorldBuilder::ValueChangedEntry * Find(unsigned int uiType) const;
    // XP2 declaration 0x2d75390
    const GameCore::WorldBuilder::ValueChangedEntry * Find(unsigned int uiType, const char * pszName) const;
    // XP2 declaration 0x2d75410
    GameCore::WorldBuilder::ValueChangedEntry * Edit(unsigned int uiType);
    // XP2 declaration 0x2d75460
    GameCore::WorldBuilder::ValueChangedEntry * Edit(unsigned int uiType, const char * pszName);
    // XP2 declaration 0x2d754e0
    GameCore::WorldBuilder::ValueChangedEntry * Add(unsigned int uiType);
private:
    GameCore::Player::ComponentID m_kID;  // 0x0
    GameCore::WorldBuilder::ValueChangedList m_kValueEdits;  // 0x8
};

} // namespace GameCore::WorldBuilder
