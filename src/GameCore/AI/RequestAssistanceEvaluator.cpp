#include "FixedPointT.inl"
#include "GameCore/AI/RequestAssistanceEvaluator.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/AI/RequestAssistanceEvaluator.cpp.h"
#include <algorithm>

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_REQUEST_ASSISTANCE;

// Linux XP2 RVA 0x208b2e0
GameCore::FixedPoint RequestAssistanceEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_REQUEST_ASSISTANCE);

    const int numWars = owner.GetDiplomacy().NumMajorCivWars();
    worth *= GameCore::FixedPoint{numWars} /
        GameCore::FixedPoint{std::max(
            1, GameCore::Player::Manager::GetInstance().GetAliveMajorsCount())};

    const int ownerThreat = diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID()));
    const int otherThreat = diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID()));
    const int bestThreat = std::min(ownerThreat, otherThreat);
    worth += GameCore::FixedPoint{bestThreat * 10 - 10};
    return worth;
}

// Linux XP2 RVA 0x208b1d0
GameCore::FixedPoint RequestAssistanceEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_REQUEST_ASSISTANCE);

    const auto & aliveMajorIDs = GameCore::Player::Manager::GetInstance().GetAliveMajorIDs();
    auto begin = aliveMajorIDs.begin();
    const auto end = aliveMajorIDs.end();
    int numWars;
    if (begin == end) {
        numWars = 1;
    } else {
        numWars = 0;
        do {
            const GameCore::PlayerTypes & civId = *begin;
            numWars += owner.GetDiplomacy().IsAtWarWith(civId);
            ++begin;
        } while (begin != end);
        ++numWars;
    }

    GameCore::FixedPoint warCount{numWars};
    cost *= warCount;

    const int ownerThreat = diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID()));
    const int otherThreat = diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID()));
    const int bestThreat = std::min(ownerThreat, otherThreat);
    cost -= GameCore::FixedPoint{bestThreat * 10 - 10};
    return cost;
}

// Linux XP2 RVA 0x208b3d0
bool RequestAssistanceEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    return owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_REQUEST_ASSISTANCE, other.GetID(), false, false, false, nullptr, true);
}

// Linux XP2 RVA 0x2092320
void RequestAssistanceEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x208b420
void RequestAssistanceEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x2092330
GameCore::FixedPoint RequestAssistanceEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}

} // namespace GameCore::AI
