#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/MinorCivWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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

    if (tokensIveGiven > 1) {
        const int excessTokensNeeded =
            actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED ? 0 : 2;
        if (minorCivInfluence.GetMostTokensReceived() > tokensIveGiven + excessTokensNeeded) {
            if (actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED) {
                return baseWarValue;
            }

            for (GameCore::Player::Instance * const & majorCiv :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (minorCivInfluence.GetSuzerain() == majorCiv->GetID() &&
                    (owner.GetDiplomaticAI().GetDiplomaticScore(majorCiv->GetID()) < -5 ||
                     owner.GetDiplomacy().IsAtWarWith(majorCiv->GetID()))) {
                    return baseWarValue;
                }
            }
        }
        return 0;
    }
    return baseWarValue - minorCivWarCost;
}

// Linux XP2 RVA 0x208b740
bool MinorCivWarEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    return owner.GetDiplomacy().CanDeclareWarOn(other.GetID(), WarTypes::SURPRISE_WAR, false, false, -1, nullptr) && owner.GetMilitaryAI().HasOperationAgainst(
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

} // namespace GameCore::AI
