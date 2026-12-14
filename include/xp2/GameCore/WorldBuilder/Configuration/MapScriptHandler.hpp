#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Configuration {

// Native base: public GameCore::WorldBuilder::Configuration::ConfigurationValueHandler
class MapScriptHandler {
public:
    // XP2 declaration 0x2d5dc70
    MapScriptHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
private:
    // XP2 declaration 0x2d5dcd0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, const char * pszName);
    // XP2 declaration 0x2d5dcf0
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d5ddb0
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kValue);
public:
    // XP2 declaration 0x2d5de70
    virtual ~MapScriptHandler();
};

} // namespace xp2::GameCore::WorldBuilder::Configuration
