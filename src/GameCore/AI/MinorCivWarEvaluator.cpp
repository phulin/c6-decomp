#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/MinorCivWarEvaluator.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/AI/MinorCivWarEvaluator.cpp.h"

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;

// Linux XP2 RVA 0x208b430
GameCore::FixedPoint MinorCivWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::AI::DiplomaticPreference actionFavorability =
        diplo->GetActionDesirability(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::NEUTRAL) {
        actionFavorability = diplo->GetPartnerActionPreference(
            other.GetID(), INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV);
    }
    if (actionFavorability == GameCore::AI::DiplomaticPreference::DISFAVORED) {
        return GameCore::AI::ValueManager::INVALID_PV;
    }
    if (other.IsMajor() || other.IsBarbarian()) return 0;

    const GameCore::Player::Influence & minorCivInfluence = other.GetInfluence();
    const int tokensIveGiven = minorCivInfluence.GetTokensReceived(owner.GetID());
    GameCore::FixedPoint baseWarValue = GameCore::AI::ValueManager::Value(
        GameCore::WarTypes::SURPRISE_WAR, owner.GetGrandStrategicAI().GetPlayerDiscount(),
        5, owner, other.GetID(),
        actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED);
    GameCore::FixedPoint minorCivWarCost{0};

    if (actionFavorability != GameCore::AI::DiplomaticPreference::FAVORED) {
        minorCivWarCost = GameCore::AI::ValueManager::InfluenceValue(
            tokensIveGiven, owner.GetGrandStrategicAI().GetPlayerDiscount(), 5,
            GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
                GameCore::AI::ValueHorizon::STANDARD),
            owner, other, &other.GetDiplomaticAI().GetInfluenceModifiers());

        const int DECLARED_FRIEND_SUZERAIN = 200;
        const int ALLY_SUZERAIN = 800;
        const GameCore::PlayerTypes suzerain = other.GetInfluence().GetSuzerain();
        if (suzerain != GameCore::PlayerTypes::NO_PLAYER) {
            if (owner.GetDiplomacy().HasAllied(suzerain)) {
                baseWarValue = 0;
                minorCivWarCost += ALLY_SUZERAIN;
            } else if (owner.GetDiplomacy().HasDeclaredFriendship(suzerain)) {
                minorCivWarCost += DECLARED_FRIEND_SUZERAIN;
            }
        }
    }

    if (tokensIveGiven >= 2) {
        const int excessTokensNeeded =
            actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED ? 0 : 2;
        if (minorCivInfluence.GetMostTokensReceived() > tokensIveGiven + excessTokensNeeded) {
            if (actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED) {
                return baseWarValue;
            }

            const GameCore::AI::Diplomatic & myDiploAi = owner.GetDiplomaticAI();
            for (GameCore::Player::Instance * const & majorCiv :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (minorCivInfluence.GetSuzerain() == majorCiv->GetID() &&
                    (myDiploAi.GetDiplomaticScore(majorCiv->GetID()) < -5 ||
                     owner.GetDiplomacy().IsAtWarWith(majorCiv->GetID()))) {
                    return baseWarValue;
                }
            }
        }
        return 0;
    }
    return baseWarValue - minorCivWarCost;
}

// Linux XP2 RVA 0x20935e0
GameCore::FixedPoint MinorCivWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}

// Linux XP2 RVA 0x208b740
bool MinorCivWarEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    if (!owner.GetDiplomacy().CanDeclareWarOn(other.GetID(), WarTypes::SURPRISE_WAR, false, false, -1, nullptr))
        return false;
    return owner.GetMilitaryAI().HasOperationAgainst(
        other.GetID(), true, 2, static_cast<Operation::OPERATION_POINTS>(5));
}

// Linux XP2 RVA 0x208b7d0
void MinorCivWarEvaluator::PrepareAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    owner.GetMilitaryAI().PrepareForWarWith(other.GetID(), true);
}

// Linux XP2 RVA 0x208b800
void MinorCivWarEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
        owner.GetID(), other.GetID(), WarTypes::SURPRISE_WAR, false));
}

// Linux XP2 RVA 0x20935f0
GameCore::FixedPoint MinorCivWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}

} // namespace GameCore::AI
