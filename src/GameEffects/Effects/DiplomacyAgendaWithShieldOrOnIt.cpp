#include "GameCore/Player/Instance.inl"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/IncursionsList.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Types/Vector.inl"
#include "GameEffects/Effects/DiplomacyAgendaWithShieldOrOnIt.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaWithShieldOrOnIt.cpp.h"

#include <algorithm>

// Linux XP2 RVA 0x23659d0
bool GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365140
const char * DiplomacyAgendaWithShieldOrOnIt::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_WITH_SHIELD_OR_ON_IT"; }

// Linux XP2 RVA 0x2365150
void DiplomacyAgendaWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2365480
const char * DiplomacyAgendaWithShieldOrOnIt::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int score = int(other) == -1 ? 0 : GetCurrentValue(other);
    if (score > m_iHighScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_WITH_SHIELD_OR_ON_IT_POSITIVE";
    if (score < m_iLowScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_WITH_SHIELD_OR_ON_IT_NEGATIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_WITH_SHIELD_OR_ON_IT";
}

// Linux XP2 RVA 0x23654d0
int DiplomacyAgendaWithShieldOrOnIt::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    int iScore = 0;
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const GameEffects::PlayerReference & owningPlayer = GetOwner();
    if (!owningPlayer->GetDiplomacy().HasMet(otherPlayer)) return iScore;

    const GameCore::Player::DiplomacyBlackboard & ownerBlackboard =
        owningPlayer->GetDiplomacy().GetBlackboard();
    (void)ownerBlackboard;
    GameCore::Player::Instance & opposingPlayer =
        GameCore::Context::Globals::EditPlayer(otherPlayer);
    int turnsSinceLastAtWar = 0x7fffffff;
    int turnsSinceStartOfWar = 0;
    for (const GameCore::PlayerTypes & civID :
         GameCore::Context::Globals::GetGame()->GetPlayerManager().GetWasEverAliveMajorIDs()) {
        if (civID == otherPlayer) continue;

        const bool atWar = opposingPlayer.GetDiplomacy().IsAtWarWith(civID);
        const int warChangeTurn = opposingPlayer.GetDiplomacy().GetAtWarChangeTurn(civID);
        int turnsSince = iCurrentTurn - warChangeTurn;
        if (atWar) {
            turnsSinceStartOfWar = turnsSince;
            goto calculateWarScore;
        }

        if (turnsSince <= 0) turnsSince = 1;
        turnsSince = std::min(m_iturnsToRampAWP, turnsSince);
        turnsSinceLastAtWar = std::min(turnsSinceLastAtWar, turnsSince);
    }

    if (turnsSinceLastAtWar <= 0) goto calculateWarScore;
    {
        const int rampTurns = turnsSinceLastAtWar < m_iturnsToRampAWP
            ? turnsSinceLastAtWar : m_iturnsToRampAWP;
        const GameCore::FixedPoint rampPercent =
            GameCore::FixedPoint(rampTurns) / GameCore::FixedPoint(m_iturnsToRampAWP);
        const GameCore::FixedPoint rampedScore =
            rampPercent * GameCore::FixedPoint(m_iAvoidedWarPenalty);
        iScore = rampedScore >= GameCore::FixedPoint(0) ? rampedScore.Ceil() : rampedScore.Floor();

        const int incursionsSinceWar = owningPlayer->GetDiplomacy().GetIncursionsSince(
            otherPlayer,
            GameCore::PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_AT_WAR_BONUS_APPLIED,
            -1, nullptr);
        if (incursionsSinceWar > 0) {
            const GameCore::FixedPoint fadePercent = GameCore::FixedPoint(1) - rampPercent;
            const GameCore::FixedPoint fadedScore =
                GameCore::FixedPoint(m_iWentToWarBonus) * fadePercent;
            const int finalFadedScore = fadedScore >= GameCore::FixedPoint(0)
                ? fadedScore.Ceil() : fadedScore.Floor();
            if (finalFadedScore <= 0) {
                owningPlayer->EditDiplomacy().ClearIncursionData(
                    otherPlayer,
                    GameCore::PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_AT_WAR_BONUS_APPLIED);
            }
            iScore += finalFadedScore;
        }
    }
    goto finishPaidForPeace;

calculateWarScore:
    if (turnsSinceStartOfWar < m_iMinWarLengthTurns) {
        iScore = 0;
    } else {
        iScore = m_iWentToWarBonus;
        const int incursionsSinceWar = owningPlayer->GetDiplomacy().GetIncursionsSince(
            otherPlayer,
            GameCore::PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_AT_WAR_BONUS_APPLIED,
            -1, nullptr);
        if (incursionsSinceWar <= 0) {
            owningPlayer->EditDiplomacy().AddIncursionData(
                otherPlayer,
                GameCore::PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_AT_WAR_BONUS_APPLIED,
                iCurrentTurn);
        }
    }

finishPaidForPeace:
    GameCore::Player::IncursionsList Incursions;
    const int TimesPaidForPeace = owningPlayer->GetDiplomacy().GetIncursionsSince(
        otherPlayer,
        GameCore::PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_PAID_FOR_PEACE,
        -1, &Incursions);
    if (TimesPaidForPeace > 0 && Incursions.size() > 0) {
        uint i = 0;
        do {
            int turnsSince = iCurrentTurn - Incursions[i].m_TurnMade;
            if (turnsSince < 0) turnsSince = 0;
            turnsSince = std::min(m_iturnsToFadeP4P, turnsSince);
            const GameCore::FixedPoint fadePercent =
                GameCore::FixedPoint(m_iturnsToFadeP4P - turnsSince) /
                GameCore::FixedPoint(m_iturnsToFadeP4P);
            const GameCore::FixedPoint fadedScore =
                GameCore::FixedPoint(m_iPaidForPeacePenalty) * fadePercent;
            iScore += fadedScore >= GameCore::FixedPoint(0)
                ? fadedScore.Ceil() : fadedScore.Floor();
            ++i;
        } while (i < Incursions.size());
    }

    int minScore = -m_iMaxDiploMagnitude;
    if (iScore >= minScore) minScore = iScore;
    if (minScore > m_iMaxDiploMagnitude) minScore = m_iMaxDiploMagnitude;
    if (minScore <= m_iHighScoreThreshold && minScore >= m_iLowScoreThreshold)
        minScore = 0;
    return minScore;
}

// Linux XP2 RVA 0x23659c0
bool DiplomacyAgendaWithShieldOrOnIt::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2365160
bool DiplomacyAgendaWithShieldOrOnIt::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_iWentToWarBonus = args.GetNumericValue("WentToWarBonus", 6).AsInt();
    m_iMinWarLengthTurns = args.GetNumericValue("MinWarLengthTuns", 11).AsInt();
    m_iAvoidedWarPenalty = args.GetNumericValue("AvoidedWarPenalty", -4).AsInt();
    m_iturnsToRampAWP = args.GetNumericValue("AvoidedWarPenaltyTurnsToRampUp", 15).AsInt();
    m_iPaidForPeacePenalty = args.GetNumericValue("PaidForPeacePenalty", -8).AsInt();
    m_iturnsToFadeP4P = args.GetNumericValue("PaidForPeacePenaltyTurnsToFadeOut", 30).AsInt();
    m_iMaxDiploMagnitude = args.GetNumericValue("MaxDiploModifierMagnitude", 10).AsInt();
    m_iHighScoreThreshold = args.GetNumericValue("HighThreshold", 5).AsInt();
    m_iLowScoreThreshold = args.GetNumericValue("LowThreshold", -5).AsInt();
    return true;
}

// Linux XP2 RVA 0x2365970
bool DiplomacyAgendaWithShieldOrOnIt::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    SetModifierValue(CalculateScore(object->GetID()));
    DiplomacySimpleEffect::Apply(object, modifierId);
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}


// Linux XP2 RVA 0x23659e0
void DiplomacyAgendaWithShieldOrOnIt::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaWithShieldOrOnIt.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>> autoregDiplomacyAgendaWithShieldOrOnIt;
}
