#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjects; }
namespace GameCore::WorldBuilder { class ValueChangedEntry; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "uint.hpp"

namespace GameCore::WorldBuilder {

class ValueChangeHandler {
protected:
    GameCore::WorldBuilder::ChangedObjects * m_pkChangedObjects;
    // XP2 declaration 0x2d5ccd0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, const char * pszName);
    // XP2 declaration 0x2d5de60
    virtual bool Validate(const GameCore::Player::ComponentID & kID, uint uiType);
    // XP2 declaration 0x2d757a0
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d757b0
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);
public:
    // XP2 declaration 0x2d5af20
    ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
    // XP2 declaration 0x2d5cce0
    // XP2 declaration 0x2d757c0
    virtual ~ValueChangeHandler() = default;
    // XP2 declaration 0x2d74c70
    virtual GameCore::WorldBuilder::ValueChangedEntry * Add(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName);
    // XP2 declaration 0x2d74fc0
    virtual void Set(const GameCore::Player::ComponentID & kID, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d74eb0
    virtual const GameCore::WorldBuilder::ValueEntry & Get(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName);
    // XP2 declaration 0x2d74ed0
    virtual void Remove(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName);
    // XP2 declaration 0x2d75050
    virtual GameCore::WorldBuilder::ValueChangedEntry * Add(const GameCore::Player::ComponentID & kID, const char * pszName);
    // XP2 declaration 0x2d75210
    virtual void Set(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d75110
    virtual const GameCore::WorldBuilder::ValueEntry & Get(const GameCore::Player::ComponentID & kID, const char * pszName);
    // XP2 declaration 0x2d75140
    virtual void Remove(const GameCore::Player::ComponentID & kID, const char * pszName);
};

} // namespace GameCore::WorldBuilder
