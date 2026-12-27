#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaRavenBanner.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaRavenBanner.cpp.h"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dbc70
const char * DiplomacyAgendaRavenBanner::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_RAVEN_BANNER"; }

// Linux XP2 RVA 0x23dbc80
void DiplomacyAgendaRavenBanner::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dbe20
bool DiplomacyAgendaRavenBanner::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        const int mainPlayerLevyGold = GetOwner()->GetStats().GetGoldSpentLevying();
        const int otherPlayerLevyGold = object->GetStats().GetGoldSpentLevying();
        int numActivePlayers = 1;
        int ranking = 1;
        for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++numActivePlayers;
                ranking += pkPlayer->GetStats().GetGoldSpentLevying() > otherPlayerLevyGold;
            }
        }
        if (numActivePlayers > 1) {
            if (otherPlayerLevyGold > 0
                && ranking <= std::max(1, static_cast<int>((1.0f - m_TopPercentage) * numActivePlayers))) {
                diploAdjustment = m_TopRankingDiploMod;
            } else if (mainPlayerLevyGold > 0 && ranking >= (1.0f - m_BottomPercentage) * numActivePlayers) {
                diploAdjustment = m_BottomRankingDiploMod;
            }
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dbfe0
bool DiplomacyAgendaRavenBanner::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2438a10
const char * DiplomacyAgendaRavenBanner::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_RAVEN_BANNER";
}

// Linux XP2 RVA 0x23dbc90
bool DiplomacyAgendaRavenBanner::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 70).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 30).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 8).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -8).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaRavenBanner.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>> autoregDiplomacyAgendaRavenBanner;
}
