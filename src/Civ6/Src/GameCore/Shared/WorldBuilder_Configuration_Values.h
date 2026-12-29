#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::WorldBuilder::Configuration::ConfigurationValueTypes {

enum class Types : uint { MapScript = 1827495072, Ruleset = static_cast<uint>(-1000790562), };

} // namespace GameCore::WorldBuilder::Configuration::ConfigurationValueTypes

namespace GameCore::WorldBuilder { class ValueChangeHandler; }

namespace GameCore::WorldBuilder::Configuration {

using ConfigurationValueHandler = GameCore::WorldBuilder::ValueChangeHandler;

} // namespace GameCore::WorldBuilder::Configuration

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjects; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

namespace GameCore::WorldBuilder::Configuration {

class MapScriptHandler : public GameCore::WorldBuilder::Configuration::ConfigurationValueHandler {
    // XP2 declaration 0x2d5dcf0
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);
    // XP2 declaration 0x2d5ddb0
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kValue);
    // XP2 declaration 0x2d5dcd0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, const char * pszName);
public:
    // XP2 declaration 0x2d5dc70
    MapScriptHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
};

} // namespace GameCore::WorldBuilder::Configuration

namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder { class ChangedObjects; }
namespace GameCore::WorldBuilder { class ValueEntry; }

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

// Linux XP2 RVA 0x2d5dc70
inline MapScriptHandler::MapScriptHandler(ChangedObjects* pkChangedObjects) : ConfigurationValueHandler(pkChangedObjects) {}

// Linux XP2 RVA 0x2d5dc90
inline RulesetHandler::RulesetHandler(ChangedObjects* pkChangedObjects) : ConfigurationValueHandler(pkChangedObjects) {}

} // namespace GameCore::WorldBuilder::Configuration
