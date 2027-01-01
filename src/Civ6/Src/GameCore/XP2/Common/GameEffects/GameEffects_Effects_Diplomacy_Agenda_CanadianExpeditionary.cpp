#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Agenda_CanadianExpeditionary.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23da270
const char * DiplomacyAgendaCanadianExpeditionary::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_CANADIAN_EXPEDITIONARY"; }

// Linux XP2 RVA 0x23da280
void DiplomacyAgendaCanadianExpeditionary::GetTypeInfo(GameEffects::TypeInfo &) {}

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
        int numActivePlayers = 1;
        int ranking = 1;
        for (const GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++numActivePlayers;
                if (pkPlayer->GetStats().GetEmergenciesJoined() > otherPlayerEmergencies) ++ranking;
            }
        }
        if (numActivePlayers >= 2) {
            if (otherPlayerEmergencies > 0 &&
                std::max(1, static_cast<int>((1.0f - m_TopPercentage) * numActivePlayers))) {
                diploAdjustment = m_TopRankingDiploMod;
            } else if (mainPlayerEmergencies > 0 && ranking >= (1.0f - m_BottomPercentage) * numActivePlayers) {
                diploAdjustment = m_BottomRankingDiploMod;
            }
        }
    }
    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x23da5b0
bool DiplomacyAgendaCanadianExpeditionary::Remove(const GameEffects::PlayerReference &, int) { return true; }

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>> autoregDiplomacyAgendaCanadianExpeditionary;

} // namespace
