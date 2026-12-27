#include "GameEffects/Effects/AlliancePlayersShareSuzerain.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Effects/AlliancePlayersShareSuzerain.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x259a430
AlliancePlayersShareSuzerain::AlliancePlayersShareSuzerain() = default;

// Linux XP2 RVA 0x23aabf0
const char * AlliancePlayersShareSuzerain::GetTypeName() { return "EFFECT_ALLIANCE_SHARE_SUZERAIN"; }

// Linux XP2 RVA 0x23aac00
void AlliancePlayersShareSuzerain::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23aac10
bool AlliancePlayersShareSuzerain::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x23aac70
bool AlliancePlayersShareSuzerain::Apply(const GameEffects::ModifierObjectReference &, int) {
    auto * alliance = m_Owner->QueryInterface<GameEffects::IAllianceInterface>();
    if (alliance) {
        const auto first = std::get<0>(alliance->GetAlliance());
        const auto second = std::get<1>(alliance->GetAlliance());
        GameCore::Game::DiplomaticRelations::Edit().SetSharesSuzerain(first, second, true);
    }
    return true;
}

// Linux XP2 RVA 0x23aacc0
bool AlliancePlayersShareSuzerain::Remove(const GameEffects::ModifierObjectReference &, int) {
    auto * alliance = m_Owner->QueryInterface<GameEffects::IAllianceInterface>();
    if (alliance) {
        const auto first = std::get<0>(alliance->GetAlliance());
        const auto second = std::get<1>(alliance->GetAlliance());
        GameCore::Game::DiplomaticRelations::Edit().SetSharesSuzerain(first, second, false);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AlliancePlayersShareSuzerain.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>> autoregAlliancePlayersShareSuzerain;
}
