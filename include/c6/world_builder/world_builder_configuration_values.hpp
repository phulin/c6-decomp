#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Configuration::MapScriptHandler
namespace GameCore::WorldBuilder::Configuration {
class MapScriptHandler : public GameCore::WorldBuilder::Configuration::ConfigurationValueHandler {
public:
    // XP2 declaration 0x2d5de70
    virtual ~MapScriptHandler();  // virtual slot 0
private:
    // XP2 declaration 0x2d5dcf0
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);  // virtual slot 2
    // XP2 declaration 0x2d5ddb0
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kValue);  // virtual slot 3
    // XP2 declaration 0x2d5dcd0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, const char * pszName);  // virtual slot 0
public:
    // XP2 declaration 0x2d5dc70
    MapScriptHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Configuration::RulesetHandler
namespace GameCore::WorldBuilder::Configuration {
class RulesetHandler : public GameCore::WorldBuilder::Configuration::ConfigurationValueHandler {
public:
    // XP2 declaration 0x2d5de90
    virtual ~RulesetHandler();  // virtual slot 0
private:
    // XP2 declaration 0x2d5de00
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);  // virtual slot 2
    // XP2 declaration 0x2d5de20
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kValue);  // virtual slot 3
    // XP2 declaration 0x2d5dde0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, const char * pszName);  // virtual slot 0
public:
    // XP2 declaration 0x2d5dc90
    RulesetHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
};
}
#endif // XP2 scaffold
