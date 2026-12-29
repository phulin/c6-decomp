#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AlliancePlayersShareSuzerain.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AlliancePlayersShareSuzerain.cpp.h"

namespace GameEffects::Effects {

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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>> autoregAlliancePlayersShareSuzerain;
}
