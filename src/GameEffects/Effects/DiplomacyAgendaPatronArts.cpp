#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaPatronArts.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaPatronArts.cpp.h"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23db8f0
const char * DiplomacyAgendaPatronArts::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_PATRON_OF_ARTS"; }

// Linux XP2 RVA 0x23db900
void DiplomacyAgendaPatronArts::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dbaa0
bool DiplomacyAgendaPatronArts::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        const int mainPlayerGreatWorks = GetOwner()->GetStats().GetNumGreatWorks();
        const int otherPlayerGreatWorks = object->GetStats().GetNumGreatWorks();
        int numActivePlayers = 1;
        int ranking = 1;
        for (const GameCore::Player::Instance * pkPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++numActivePlayers;
                ranking += pkPlayer->GetStats().GetNumGreatWorks() > otherPlayerGreatWorks;
            }
        }
        if (numActivePlayers > 1) {
            if (otherPlayerGreatWorks > 0 &&
                ranking <= std::max(1, static_cast<int>((1.0f - m_TopPercentage) * numActivePlayers))) {
                diploAdjustment = m_TopRankingDiploMod;
            } else if (mainPlayerGreatWorks > 0 &&
                       ranking >= (1.0f - m_BottomPercentage) * numActivePlayers) {
                diploAdjustment = m_BottomRankingDiploMod;
            }
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dbc60
bool DiplomacyAgendaPatronArts::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24389e0
const char * DiplomacyAgendaPatronArts::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_PATRON_OF_ARTS";
}

// Linux XP2 RVA 0x23db910
bool DiplomacyAgendaPatronArts::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 70).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 30).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", -8).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", 8).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaPatronArts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>> autoregDiplomacyAgendaPatronArts;
}
