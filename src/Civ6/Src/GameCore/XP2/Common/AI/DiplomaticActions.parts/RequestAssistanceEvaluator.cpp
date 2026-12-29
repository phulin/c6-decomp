#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/RequestAssistanceEvaluator.hpp"
#include "Reconstruction/inc/GameCore/AI/DiploActions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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
        GameCore::FixedPoint{std::max(GameCore::Player::Manager::GetInstance().GetAliveMajorsCount(), 1)};

    const int otherThreat = diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID()));
    const int bestThreat = std::min(diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())), otherThreat);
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
    if (begin != end) {
        numWars = 0;
        do {
            const GameCore::PlayerTypes & civId = *begin;
            if (owner.GetDiplomacy().IsAtWarWith(civId)) ++numWars;
            ++begin;
        } while (begin != end);
        ++numWars;
    } else {
        numWars = 1;
    }

    GameCore::FixedPoint warCount{numWars};
    cost *= warCount;

    const int otherThreat = diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID()));
    const int bestThreat = (diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())) > otherThreat ? otherThreat : diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())));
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

} // namespace GameCore::AI
