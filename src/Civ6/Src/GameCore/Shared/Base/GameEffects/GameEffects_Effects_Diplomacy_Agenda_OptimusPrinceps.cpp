#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_OptimusPrinceps.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaOptimusPrinceps.cpp.h"

// Linux XP2 RVA 0x2364080
bool GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2363ce0
const char * DiplomacyAgendaOptimusPrinceps::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_OPTIMUS_PRINCEPS"; }

// Linux XP2 RVA 0x2363cf0
void DiplomacyAgendaOptimusPrinceps::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2363e90
bool DiplomacyAgendaOptimusPrinceps::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        const int mainPlayerStrength = GetOwner()->GetStats().GetNumOwnedTiles();
        const int otherPlayerStrength = object->GetStats().GetNumOwnedTiles();
        if (otherPlayerStrength > (1.0f + m_EquivalentTerritoryPercentage) * mainPlayerStrength) {
            diploAdjustment = m_BetterTerritoryBonus;
        } else if ((1.0f - m_EquivalentTerritoryPercentage) * mainPlayerStrength > otherPlayerStrength) {
            diploAdjustment = -m_BetterTerritoryBonus;
        }

        int numActivePlayers = 1;
        int ranking = 1;
        for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++numActivePlayers;
                ranking += pkPlayer->GetStats().GetNumOwnedTiles() > otherPlayerStrength;
            }
        }

        if (ranking <= m_TopTerritoryPercentage * numActivePlayers) {
            diploAdjustment += m_TopTerritoryBonus;
        } else if (ranking >= (1.0f - m_TopTerritoryPercentage) * numActivePlayers) {
            diploAdjustment -= m_TopTerritoryBonus;
        }
    }
    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x2364070
bool DiplomacyAgendaOptimusPrinceps::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433f10
const char * DiplomacyAgendaOptimusPrinceps::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_OPTIMUS_PRINCEPS";
}

// Linux XP2 RVA 0x2363d00
bool DiplomacyAgendaOptimusPrinceps::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopTerritoryPercentage = args.GetNumericValue("TopTerritoryPercentage", 25).AsInt() * 0.01f;
    m_TopTerritoryBonus = args.GetNumericValue("TopTerritoryBonus", 8).AsInt();
    m_EquivalentTerritoryPercentage = args.GetNumericValue("EquivalentTerritoryPercentage", 20).AsInt() * 0.01f;
    m_BetterTerritoryBonus = args.GetNumericValue("BetterTerritoryBonus", 5).AsInt();
    return true;
}

// Linux XP2 RVA 0x2364090
void DiplomacyAgendaOptimusPrinceps::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
    str << m_TopTerritoryPercentage << m_EquivalentTerritoryPercentage
        << static_cast<int>(m_TopTerritoryBonus)
        << static_cast<int>(m_BetterTerritoryBonus);
    str.NameArgument(str.GetArgumentCount() - 3, "TopTerritoryPercent");
    str.NameArgument(str.GetArgumentCount() - 2, "EquivalentTerritoryPercent");
    str.NameArgument(str.GetArgumentCount() - 1, "TopTerritoryBonus");
    str.NameArgument(str.GetArgumentCount(), "BetterTerritoryBonus");
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>> autoregDiplomacyAgendaOptimusPrinceps;
}
