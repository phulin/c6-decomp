#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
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
