#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder {

class ValueChangeHandler {
public:
    // XP2 declaration 0x2d5af20
    ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
protected:
    // XP2 declaration 0x2d5ccd0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, const char * pszName);
public:
    // XP2 declaration 0x2d5cce0
    // XP2 declaration 0x2d757c0
    virtual ~ValueChangeHandler();
protected:
    // XP2 declaration 0x2d5de60
    virtual bool Validate(const GameCore::Player::ComponentID & kID, unsigned int uiType);
public:
    // XP2 declaration 0x2d74c70
    virtual GameCore::WorldBuilder::ValueChangedEntry * Add(const GameCore::Player::ComponentID & kID, unsigned int uiType, const char * pszName);
    // XP2 declaration 0x2d74eb0
    virtual const GameCore::WorldBuilder::ValueEntry & Get(const GameCore::Player::ComponentID & kID, unsigned int uiType, const char * pszName);
    // XP2 declaration 0x2d74ed0
    virtual void Remove(const GameCore::Player::ComponentID & kID, unsigned int uiType, const char * pszName);
    // XP2 declaration 0x2d74fc0
    virtual void Set(const GameCore::Player::ComponentID & kID, unsigned int uiType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d75050
    virtual GameCore::WorldBuilder::ValueChangedEntry * Add(const GameCore::Player::ComponentID & kID, const char * pszName);
    // XP2 declaration 0x2d75110
    virtual const GameCore::WorldBuilder::ValueEntry & Get(const GameCore::Player::ComponentID & kID, const char * pszName);
    // XP2 declaration 0x2d75140
    virtual void Remove(const GameCore::Player::ComponentID & kID, const char * pszName);
    // XP2 declaration 0x2d75210
    virtual void Set(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry && kValue);
protected:
    // XP2 declaration 0x2d757a0
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d757b0
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);
private:
    GameCore::WorldBuilder::ChangedObjects * m_pkChangedObjects;  // 0x8
};

} // namespace xp2::GameCore::WorldBuilder
