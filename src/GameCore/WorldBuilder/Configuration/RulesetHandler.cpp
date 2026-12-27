#include "GameCore/WorldBuilder/Configuration/RulesetHandler.inl"
#include "GameCore/WorldBuilder/ValueEntry.inl"
#include "GameCore/Configuration/Game/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "au/GameCore/WorldBuilder/Configuration/RulesetHandler.cpp.h"

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5dde0
bool RulesetHandler::Validate(const Player::ComponentID& kID, const char*) { return kID.GetID() == 0xc45925deu; }

// Linux XP2 RVA 0x2d5de00
bool RulesetHandler::SetOriginal(const Player::ComponentID&, ValueEntry& kEntry) {
    kEntry.SetValue(GameCore::Configuration::Game::GetInstance().GetRuleSet());
    return true;
}

// Linux XP2 RVA 0x2d5de20
bool RulesetHandler::SetTarget(const Player::ComponentID&, const ValueEntry& kValue) {
    const char* ruleset = static_cast<const char*>(kValue.GetValue());
    GameCore::Configuration::Game::EditInstance().SetRuleSet(ruleset);
    return true;
}

} // namespace GameCore::WorldBuilder::Configuration
