#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_LastVikingKing.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaLastVikingKing.cpp.h"

// Linux XP2 RVA 0x23631c0
bool GameEffects::Effects::DiplomacyAgendaLastVikingKing::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2362f80
bool DiplomacyAgendaLastVikingKing::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    bool result = false;
    int diploAdjustment = 0;
    if (object->IsMajor() && object->GetStats().GetNumOwnedCoastalLandTiles() > 0) {
        const int mainPlayerStrength = GetOwner()->GetStats().GetMilitaryStrength(
            GameCore::DomainTypes::DOMAIN_SEA, true);
        if (mainPlayerStrength == 0) return result;

        const int otherPlayerStrength = object->GetStats().GetMilitaryStrength(
            GameCore::DomainTypes::DOMAIN_SEA, true);
        if (otherPlayerStrength > (1.0f + m_EquivalentMilitaryPercentage) * mainPlayerStrength) {
            diploAdjustment = m_BetterMilitaryBonus;
        } else if (otherPlayerStrength < (1.0f - m_EquivalentMilitaryPercentage) * mainPlayerStrength) {
            diploAdjustment = -m_BetterMilitaryBonus;
        }

        int numActivePlayers = 1;
        int ranking = 1;
        for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++numActivePlayers;
                ranking += pkPlayer->GetStats().GetMilitaryStrength(
                    GameCore::DomainTypes::DOMAIN_SEA, true) > otherPlayerStrength;
            }
        }
        if (otherPlayerStrength == 0) ranking = numActivePlayers;
        if (ranking <= m_TopMilitaryPercentage * numActivePlayers) {
            diploAdjustment += m_TopMilitaryBonus;
        } else if (ranking >= (1.0f - m_TopMilitaryPercentage) * numActivePlayers) {
            diploAdjustment -= m_TopMilitaryBonus;
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    result = true;
    return result;
}

// Linux XP2 RVA 0x2362dd0
const char * DiplomacyAgendaLastVikingKing::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_LAST_VIKING_KING"; }

// Linux XP2 RVA 0x2362de0
void DiplomacyAgendaLastVikingKing::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23631b0
bool DiplomacyAgendaLastVikingKing::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433e30
const char * DiplomacyAgendaLastVikingKing::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_LAST_VIKING_KING";
}

// Linux XP2 RVA 0x2362df0
bool DiplomacyAgendaLastVikingKing::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopMilitaryPercentage = args.GetNumericValue("TopMilitaryPercentage", 30).AsInt() * 0.01f;
    m_TopMilitaryBonus = args.GetNumericValue("TopMilitaryBonus", 8).AsInt();
    m_EquivalentMilitaryPercentage = args.GetNumericValue("EquivalentMilitaryPercentage", 20).AsInt() * 0.01f;
    m_BetterMilitaryBonus = args.GetNumericValue("BetterMilitaryBonus", 5).AsInt();
    return true;
}

// Linux XP2 RVA 0x23631d0
void DiplomacyAgendaLastVikingKing::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
    str << m_TopMilitaryPercentage << m_EquivalentMilitaryPercentage
        << static_cast<int>(m_TopMilitaryBonus)
        << static_cast<int>(m_BetterMilitaryBonus);
    str.NameArgument(str.GetArgumentCount() - 3, "TopMilitaryPercent");
    str.NameArgument(str.GetArgumentCount() - 2, "EquivalentMilitaryPercent");
    str.NameArgument(str.GetArgumentCount() - 1, "TopMilitaryBonus");
    str.NameArgument(str.GetArgumentCount(), "BetterMilitaryBonus");
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>> autoregDiplomacyAgendaLastVikingKing;
}
