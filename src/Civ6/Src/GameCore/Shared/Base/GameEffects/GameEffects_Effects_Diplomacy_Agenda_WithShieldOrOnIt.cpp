#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_WithShieldOrOnIt.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <algorithm>

#define AGENDA_MAX(a, b) (((a) > (b)) ? (a) : (b))

#define AGENDA_MIN(a, b) (((a) < (b)) ? (a) : (b))

#define AGENDA_CLAMP(x, low, high) AGENDA_MIN(AGENDA_MAX(x, low), high)

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365140
const char * DiplomacyAgendaWithShieldOrOnIt::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_WITH_SHIELD_OR_ON_IT"; }

// Linux XP2 RVA 0x2365150
void DiplomacyAgendaWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo &) {}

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

// Linux XP2 RVA 0x2365480
const char * DiplomacyAgendaWithShieldOrOnIt::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int score = int(other) != -1 ? GetCurrentValue(other) : 0;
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
        if (civID != otherPlayer) {
            if (opposingPlayer.GetDiplomacy().IsAtWarWith(civID)) {
                turnsSinceStartOfWar = iCurrentTurn - opposingPlayer.GetDiplomacy().GetAtWarChangeTurn(civID);
                turnsSinceLastAtWar = 0;
                break;
            }
            const int warChangeTurn = opposingPlayer.GetDiplomacy().GetAtWarChangeTurn(civID);
            int turnsSince = iCurrentTurn - warChangeTurn;
            turnsSince = AGENDA_CLAMP(turnsSince, 1, m_iturnsToRampAWP);
            if (turnsSince < turnsSinceLastAtWar) turnsSinceLastAtWar = turnsSince;
        }
    }

    if (turnsSinceLastAtWar > 0) {
        turnsSinceLastAtWar = AGENDA_CLAMP(turnsSinceLastAtWar, 0, m_iturnsToRampAWP);
        GameCore::FixedPoint rampPercent = GameCore::FixedPoint(turnsSinceLastAtWar) / GameCore::FixedPoint(m_iturnsToRampAWP);
        GameCore::FixedPoint rampedScore = rampPercent * GameCore::FixedPoint(m_iAvoidedWarPenalty);
        iScore = rampedScore >= GameCore::FixedPoint(0) ? rampedScore.Ceil() : rampedScore.Floor();

        if (owningPlayer->GetDiplomacy().GetIncursionsSince(otherPlayer, GameCore::PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_AT_WAR_BONUS_APPLIED, -1, nullptr) > 0) {
            GameCore::FixedPoint fadePercent = GameCore::FixedPoint(1) - rampPercent;
            GameCore::FixedPoint fadedScore = GameCore::FixedPoint(m_iWentToWarBonus) * fadePercent;
            const int finalFadedScore = fadedScore >= GameCore::FixedPoint(0) ? fadedScore.Ceil() : fadedScore.Floor();
            if (finalFadedScore <= 0) owningPlayer->EditDiplomacy().ClearIncursionData(otherPlayer, GameCore::PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_AT_WAR_BONUS_APPLIED);
            iScore += finalFadedScore;
        }
    } else {
        if (turnsSinceStartOfWar >= m_iMinWarLengthTurns) {
            iScore = m_iWentToWarBonus;
            if (owningPlayer->GetDiplomacy().GetIncursionsSince(otherPlayer, GameCore::PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_AT_WAR_BONUS_APPLIED, -1, nullptr) <= 0)
                owningPlayer->EditDiplomacy().AddIncursionData(otherPlayer, GameCore::PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_AT_WAR_BONUS_APPLIED, iCurrentTurn);
        }
    }

    GameCore::Player::IncursionsList Incursions;
    const int TimesPaidForPeace = owningPlayer->GetDiplomacy().GetIncursionsSince(
        otherPlayer,
        GameCore::PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_PAID_FOR_PEACE,
        -1, &Incursions);
    if (TimesPaidForPeace > 0) {
        for (uint i = 0; i < Incursions.size(); ++i) {
            int turnsSince = iCurrentTurn - Incursions[i].m_TurnMade;
            turnsSince = AGENDA_CLAMP(turnsSince, 0, m_iturnsToFadeP4P);
            GameCore::FixedPoint fadePercent = GameCore::FixedPoint(m_iturnsToFadeP4P - turnsSince) / GameCore::FixedPoint(m_iturnsToFadeP4P);
            GameCore::FixedPoint fadedScore = GameCore::FixedPoint(m_iPaidForPeacePenalty) * fadePercent;
            iScore += fadedScore >= GameCore::FixedPoint(0) ? fadedScore.Ceil() : fadedScore.Floor();
        }
    }

    iScore = AGENDA_CLAMP(iScore, -m_iMaxDiploMagnitude, m_iMaxDiploMagnitude);
    if (iScore > m_iHighScoreThreshold || iScore < m_iLowScoreThreshold) return iScore;
    return 0;
}

// Linux XP2 RVA 0x2365970
bool DiplomacyAgendaWithShieldOrOnIt::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    SetModifierValue(CalculateScore(object->GetID()));
    DiplomacySimpleEffect::Apply(object, modifierId);
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23659c0
bool DiplomacyAgendaWithShieldOrOnIt::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x23659d0
bool GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23659e0
void DiplomacyAgendaWithShieldOrOnIt::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>> autoregDiplomacyAgendaWithShieldOrOnIt;

} // namespace
