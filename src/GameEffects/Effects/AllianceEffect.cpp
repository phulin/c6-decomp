#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "au/GameEffects/Effects/AllianceEffect.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9f50
bool AllianceEffect::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto & players = GameCore::Player::Manager::GetInstance();
    auto * alliance = object->QueryInterface<GameEffects::IAllianceInterface>();
    if (!alliance) return false;

    const auto playersInAlliance = alliance->GetAlliance();
    auto * first = players.EditValidPlayer(std::get<0>(playersInAlliance));
    auto * second = players.EditValidPlayer(std::get<1>(playersInAlliance));
    return first && second && Apply(first, second);
}

// Linux XP2 RVA 0x23a9fd0
bool AllianceEffect::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto & players = GameCore::Player::Manager::GetInstance();
    auto * alliance = object->QueryInterface<GameEffects::IAllianceInterface>();
    if (!alliance) return false;

    const auto playersInAlliance = alliance->GetAlliance();
    auto * first = players.EditValidPlayer(std::get<0>(playersInAlliance));
    auto * second = players.EditValidPlayer(std::get<1>(playersInAlliance));
    return first && second && Remove(first, second);
}

} // namespace GameEffects::Effects
