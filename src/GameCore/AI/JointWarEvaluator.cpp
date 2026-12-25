#include "FixedPointT.inl"
#include "GameCore/AI/JointWarEvaluator.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2088990
GameCore::FixedPoint JointWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}

// Linux XP2 RVA 0x20889a0
GameCore::FixedPoint JointWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const GameCore::Player::Diplomacy & ownerDiplomacy = owner.GetDiplomacy();
    const int hasDenouncedByTurn =
        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() - 5;

    GameCore::PlayerTypes highestThreatPlayer{-1};
    for (int threat = 1;
         highestThreatPlayer == GameCore::PlayerTypes{-1} &&
         threat <= GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
         ++threat) {
        for (const GameCore::PlayerTypes & playerId :
             GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (diplo->GetThreatRanking(playerId) != threat) continue;
            if (ownerDiplomacy.HasBeenDenouncedBy(playerId) ||
                ownerDiplomacy.GetDenouncedTurn(playerId) < hasDenouncedByTurn) {
                highestThreatPlayer = playerId;
                break;
            }
        }
    }

    const GameCore::Game::DiplomaticRelations & gameDiplomacy =
        GameCore::Game::DiplomaticRelations::Get();
    if (highestThreatPlayer != GameCore::PlayerTypes{-1} &&
        highestThreatPlayer != other.GetID()) {
        GameCore::FixedPoint warValue =
            diplo->GetDiploActionEvaluators()[static_cast<int>(highestThreatPlayer)].GetWarValue();
        warValue +=
            diplo->GetDiploActionEvaluators()[static_cast<int>(highestThreatPlayer)].GetWarCost();
        warValue += GameCore::AI::ValueManager::WarmongerCost(
            GameCore::WarTypes::JOINT_WAR, owner.GetGrandStrategicAI().GetPlayerDiscount(), 0,
            owner, highestThreatPlayer);
        if (warValue < GameCore::FixedPoint{0})
            warValue *= 0.5f;
        else
            warValue *= 1.5f;
        return warValue;
    }
    return 0;
}

// Linux XP2 RVA 0x2088bb0
bool JointWarEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

// Linux XP2 RVA 0x20922f0
void JointWarEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x2088bc0
void JointWarEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

} // namespace GameCore::AI
