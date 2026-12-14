#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Configuration {

// Native base: public GameCore::WorldBuilder::Configuration::ConfigurationValueHandler
class RulesetHandler {
public:
    // XP2 declaration 0x2d5dc90
    RulesetHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
private:
    // XP2 declaration 0x2d5dde0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, const char * pszName);
    // XP2 declaration 0x2d5de00
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d5de20
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kValue);
public:
    // XP2 declaration 0x2d5de90
    virtual ~RulesetHandler();
};

} // namespace xp2::GameCore::WorldBuilder::Configuration
