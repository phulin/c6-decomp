#include "FixedPointT.inl"
#include "GameCore/AI/DeclareFriendEvaluator.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2086450
GameCore::FixedPoint DeclareFriendEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(GameCore::PlayerTypes{other.GetID()}))
        return -ValueManager::INVALID_PV;

    const auto & action = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    cost -= GameCore::FixedPoint(
        diplo->WantsToBefriend(GameCore::PlayerTypes{other.GetID()}) ? 20 : 0);

    if (owner.GetMilitaryAI().HasOperationAgainst(
            GameCore::PlayerTypes{other.GetID()}, false, 0,
            GameCore::AI::Operation::OP_NO_POSITION))
        cost += GameCore::FixedPoint(30);

    for (const GameCore::PlayerTypes & majorCivId :
         GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (owner.GetDiplomacy().IsAtWarWith(majorCivId))
            cost -= GameCore::FixedPoint(5);
    }
    return cost;
}

// Linux XP2 RVA 0x2086640
GameCore::FixedPoint DeclareFriendEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(GameCore::PlayerTypes{other.GetID()}))
        return GameCore::FixedPoint(0);

    const auto & action = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(owner, other, diplo, action);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    worth += DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    worth += GameCore::FixedPoint(
        diplo->WantsToBefriend(GameCore::PlayerTypes{other.GetID()}) ? 20 : 0);

    for (const GameCore::PlayerTypes & majorCivId :
         GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (owner.GetDiplomacy().IsAtWarWith(majorCivId))
            worth += GameCore::FixedPoint(20);
    }
    return worth;
}

} // namespace GameCore::AI
