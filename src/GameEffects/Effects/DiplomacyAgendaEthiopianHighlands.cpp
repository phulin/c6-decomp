#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/Effects/DiplomacyAgendaEthiopianHighlands.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaEthiopianHighlands.cpp.h"

// Linux XP2 RVA 0x235fdb0
bool GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235f910
const char * DiplomacyAgendaEthiopianHighlands::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ETHIOPIAN_HIGHLANDS"; }

// Linux XP2 RVA 0x235f920
void DiplomacyAgendaEthiopianHighlands::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235faf0
const char * DiplomacyAgendaEthiopianHighlands::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    if (value >= m_iHighScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ETHIOPIAN_HIGHLANDS_POSITIVE";
    if (value <= m_iLowScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ETHIOPIAN_HIGHLANDS_NEGATIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ETHIOPIAN_HIGHLANDS";
}

// Linux XP2 RVA 0x235fb40
int DiplomacyAgendaEthiopianHighlands::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    (void)iCurrentTurn;
    const GameEffects::PlayerReference & owningPlayer = GetOwner();
    const GameCore::AI::CivKnowledge & ownerKnowledge = owningPlayer->GetTargets().GetKnowledgeBase();
    if (!owningPlayer->GetDiplomacy().HasMet(otherPlayer)) return 0;

    GameCore::Player::Instance & opposingPlayer = GameCore::Context::Globals::GetPlayer(otherPlayer);
    const GameCore::Map::Instance & map = GameCore::Game::GetInstance().GetMap();
    int iScore = 0;
    for (const GameCore::City::Instance & city : opposingPlayer.GetCities()) {
        if (!ownerKnowledge.GetKnownCity(city.GetComponentID())) continue;
        int numHillNeighbors = 0;
        map.IterateRing(city.GetPlot(), 1,
            // Linux XP2 RVA 0x23fcd90
            [&numHillNeighbors](const GameCore::Map::Plot::Instance * plot) {
                if (plot->IsHills()) ++numHillNeighbors;
            });
        if (city.GetPlot()->IsHills() || numHillNeighbors >= 3) iScore -= m_nearHillsPenalty;
        else iScore += m_offHillsBonus;
    }
    const int maxDiploMagnitude = m_iMaxDiploMagnitude;
    const int minDiploMagnitude = -maxDiploMagnitude;
    const int lowerBoundScore = iScore >= minDiploMagnitude ? iScore : minDiploMagnitude;
    const int cappedScore = lowerBoundScore > maxDiploMagnitude ? maxDiploMagnitude : lowerBoundScore;
    int result = 0;
    if (cappedScore >= m_iHighScoreThreshold) result = cappedScore;
    else if (cappedScore <= m_iLowScoreThreshold) result = cappedScore;
    return result;
}

// Linux XP2 RVA 0x235fd90
bool DiplomacyAgendaEthiopianHighlands::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x235f930
bool DiplomacyAgendaEthiopianHighlands::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_nearHillsPenalty = args.GetNumericValue("NearHillsPenalty", 3).AsInt();
    m_offHillsBonus = args.GetNumericValue("MinWarLengthTuns", 3).AsInt();
    m_iMaxDiploMagnitude = args.GetNumericValue("MaxDiploModifierMagnitude", 25).AsInt();
    m_iHighScoreThreshold = args.GetNumericValue("HighThreshold", 5).AsInt();
    m_iLowScoreThreshold = args.GetNumericValue("LowThreshold", -5).AsInt();
    return true;
}

// Linux XP2 RVA 0x235fd50
bool DiplomacyAgendaEthiopianHighlands::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    SetModifierValue(CalculateScore(object->GetID()));
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}


// Linux XP2 RVA 0x235fdc0
void DiplomacyAgendaEthiopianHighlands::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaEthiopianHighlands.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>> autoregDiplomacyAgendaEthiopianHighlands;
}
