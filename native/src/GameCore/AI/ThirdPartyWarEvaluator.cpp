#include "FixedPointT.inl"
#include "GameCore/AI/ThirdPartyWarEvaluator.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;

// Linux XP2 RVA 0x20892b0
GameCore::FixedPoint ThirdPartyWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (owner.GetDiplomacy().NumMajorCivWars() == 0)
        return GameCore::AI::ValueManager::INVALID_PV;
    if (owner.GetDiplomacy().IsAtWarWith(other.GetID()))
        return GameCore::AI::ValueManager::INVALID_PV;

    const int VALUE_PER_MAJOR_WAR = 50;
    const GameCore::AI::DiplomaticActions * const action =
        &INDEX_DIPLOACTION_THIRD_PARTY_WAR;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(owner, other, diplo, *action);
    worth += GameCore::FixedPoint{
        owner.GetDiplomacy().NumMajorCivWars() * VALUE_PER_MAJOR_WAR};
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, *action, DiploActions::ActionScaling::MAJOR, true);
    worth += DiploActions::GetTrustValue(
        owner, other, diplo, *action, DiploActions::ActionScaling::MODERATE, true);
    return worth;
}

// Linux XP2 RVA 0x20892a0
GameCore::FixedPoint ThirdPartyWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}

} // namespace GameCore::AI
