#include "GameCore/WorldBuilder/Configuration/MapScriptHandler.inl"
#include "GameCore/WorldBuilder/ValueEntry.inl"
#include "GameCore/Configuration/Map/Functions.hpp"
#include "GameCore/Configuration/Map/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "String/Buffer.inl"
#include "au/GameCore/WorldBuilder/Configuration/MapScriptHandler.cpp.h"

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5dcd0
bool MapScriptHandler::Validate(const Player::ComponentID& kID, const char*) { return kID.GetID() == 0x6ced5ca0u; }

// Linux XP2 RVA 0x2d5dcf0
bool MapScriptHandler::SetOriginal(const Player::ComponentID&, ValueEntry& kEntry) {
    const auto& map = GameCore::Configuration::Map::GetInstance();
    ::String::Buffer<1300, ::String::ASCII> script;
    map.GetScript(script.GetBufferWriter(), script.GetBufferSize());
    kEntry.SetValue(script.c_str());
    return true;
}

// Linux XP2 RVA 0x2d5ddb0
bool MapScriptHandler::SetTarget(const Player::ComponentID&, const ValueEntry& kValue) {
    const char* script = static_cast<const char*>(kValue.GetValue());
    GameCore::Configuration::Map::EditInstance().SetScript(script);
    return true;
}

} // namespace GameCore::WorldBuilder::Configuration
