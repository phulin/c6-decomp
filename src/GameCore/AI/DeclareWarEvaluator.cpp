#include "GameCore/Player/Manager.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/DeclareWarEvaluator.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;

bool ms_bForceDeclarWarWithHuman = false;

// Linux XP2 RVA 0x2086900
GameCore::FixedPoint DeclareWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::WarTypes warType) {
    if (ms_bForceDeclarWarWithHuman && !owner.IsHuman() && other.IsHuman())
        return GameCore::FixedPoint{20};

    GameCore::AI::DiplomaticActions warAction =
        GameCore::AI::DiplomaticActions::NO_DIPLOMATIC_ACTION;
    switch (warType) {
    case GameCore::WarTypes::FORMAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
        break;
    case GameCore::WarTypes::HOLY_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
        break;
    case GameCore::WarTypes::RECONQUEST_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
        break;
    case GameCore::WarTypes::LIBERATION_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
        break;
    case GameCore::WarTypes::PROTECTORATE_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
        break;
    case GameCore::WarTypes::COLONIAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
        break;
    case GameCore::WarTypes::TERRITORIAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
        break;
    case GameCore::WarTypes::GOLDEN_AGE_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
        break;
    case GameCore::WarTypes::WAR_OF_RETRIBUTION:
        warAction = INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
        break;
    case GameCore::WarTypes::IDEOLOGICAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
        break;
    default:
        break;
    }

    auto actionFavorability = diplo->GetActionDesirability(warAction);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(other.GetID(), warAction);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::DISFAVORED)
        return GameCore::AI::ValueManager::INVALID_PV;

    GameCore::FixedPoint warValue =
        diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())].GetWarValue();
    GameCore::FixedPoint warCost =
        diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())].GetWarCost();
    if (actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED) {
        const GameCore::FixedPoint zero{0};
        warCost = warCost < zero ? zero : warCost;
        warValue += warCost;
    } else {
        warValue += warCost;
        if (!diplo->IsMajorThreat(other.GetID()))
            warValue += GameCore::AI::ValueManager::WarmongerCost(
                warType, owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner,
                other.GetID());
    }

    return warValue;
}

// Linux XP2 RVA 0x2086ba0
bool DeclareWarEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    bool isPrepped,
    GameCore::WarTypes warType) {
    if (!owner.GetDiplomacy().CanDeclareWarOn(
            other.GetID(), warType, false, false, -1, nullptr))
        return false;
    if (isPrepped)
        return owner.GetMilitaryAI().HasOperationAgainst(
            other.GetID(), true, 0, GameCore::AI::Operation::OP_NO_POSITION);
    return true;
}

// Linux XP2 RVA 0x2086d70
void DeclareWarEvaluator::TakeAction(
    GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & opponent,
    GameCore::WarTypes warType) {
    GameCore::Diplomacy::Manager::SendAction(
        GameCore::Diplomacy::Action::SetWarState::Create(
            owner.GetID(), opponent.GetID(), warType, false));
}

// Linux XP2 RVA 0x2092b70
GameCore::FixedPoint DeclareWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes) {
    return 0;
}

// Linux XP2 RVA 0x2086c40
void DeclareWarEvaluator::PrepareAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    int warCount = 0;
    const int majorCount = Player::Manager::GetInstance().GetAliveMajorsCount();
    for (const PlayerTypes majorId : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (majorId != owner.GetID() &&
            (owner.GetDiplomacy().IsAtWarWith(majorId) || owner.GetMilitaryAI().IsPreparingForWarWith(majorId)))
            ++warCount;
    }
    if (warCount > majorCount >> 1) return;
    if (owner.GetDiplomacy().HasDeclaredFriendship(other.GetID())) return;
    if (owner.GetDiplomacy().HasAllied(other.GetID())) return;
    owner.GetMilitaryAI().PrepareForWarWith(other.GetID(), true);
}

// Linux XP2 RVA 0x2092a30
GameCore::FixedPoint DeclareWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}

} // namespace GameCore::AI
