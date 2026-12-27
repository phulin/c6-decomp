#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaCanadianExpeditionary.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaCanadianExpeditionary.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23da270
const char * DiplomacyAgendaCanadianExpeditionary::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_CANADIAN_EXPEDITIONARY"; }

// Linux XP2 RVA 0x23da280
void DiplomacyAgendaCanadianExpeditionary::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23da5b0
bool DiplomacyAgendaCanadianExpeditionary::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24388f0
const char * DiplomacyAgendaCanadianExpeditionary::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_CANADIAN_EXPEDITIONARY";
}

// Linux XP2 RVA 0x23da290
bool DiplomacyAgendaCanadianExpeditionary::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 70).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 30).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 8).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -8).AsInt();
    return true;
}

// Linux XP2 RVA 0x23da420
bool DiplomacyAgendaCanadianExpeditionary::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        const int mainPlayerEmergencies = GetOwner()->GetStats().GetEmergenciesJoined();
        const int otherPlayerEmergencies = object->GetStats().GetEmergenciesJoined();
        int ranking = 1;
        int numActivePlayers = 1;
        for (const GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++ranking;
                numActivePlayers += pkPlayer->GetStats().GetEmergenciesJoined() > otherPlayerEmergencies;
            }
        }
        if (ranking > 1) {
            if (otherPlayerEmergencies > 0) diploAdjustment = m_TopRankingDiploMod;
            else if (mainPlayerEmergencies > 0 && numActivePlayers >= (1.0f - m_BottomPercentage) * ranking)
                diploAdjustment = m_BottomRankingDiploMod;
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaCanadianExpeditionary.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>> autoregDiplomacyAgendaCanadianExpeditionary;
}
