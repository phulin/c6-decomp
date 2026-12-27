#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjects; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "GameCore/WorldBuilder/Configuration/ConfigurationValueHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangeHandler.hpp"

namespace GameCore::WorldBuilder::Configuration {

class RulesetHandler : public GameCore::WorldBuilder::Configuration::ConfigurationValueHandler {
    // XP2 declaration 0x2d5de00
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d5de20
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kValue);
    // XP2 declaration 0x2d5dde0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, const char * pszName);
public:
    // XP2 declaration 0x2d5dc90
    RulesetHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
};

} // namespace GameCore::WorldBuilder::Configuration
