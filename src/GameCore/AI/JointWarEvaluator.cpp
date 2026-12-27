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
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/Player/Instance.inl"
#include "Types/VectorLifetime.inl"
#include "au/GameCore/AI/JointWarEvaluator.cpp.h"

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;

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

    GameCore::PlayerTypes highestThreatPlayer = static_cast<GameCore::PlayerTypes>(-1);
    for (int threat = 1;
         highestThreatPlayer == static_cast<GameCore::PlayerTypes>(-1) &&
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
    if (highestThreatPlayer != static_cast<GameCore::PlayerTypes>(-1) &&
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

// Linux XP2 RVA 0x2088bd0
GameCore::FixedPoint JointWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance & a, const GameCore::Player::Instance & b,
    int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    GameCore::PlayerTypes target = static_cast<GameCore::PlayerTypes>(dealData);
    if (target == static_cast<GameCore::PlayerTypes>(-1)) {
        if (direction == GameCore::AI::DealDirection::FROM_B_TO_A) return GameCore::AI::ValueManager::INVALID_PV;

        // Pick the most threatening player that the evaluating player is already hostile to.
        const auto & diplomacy = a.GetDiplomacy();
        const auto & diplomaticAI = a.GetDiplomaticAI();
        const int oldestDenouncement = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() - 5;
        for (int rank = 1; target == static_cast<GameCore::PlayerTypes>(-1) &&
                           rank <= GameCore::Player::Manager::GetInstance().GetAliveMajorsCount(); ++rank) {
            for (const auto & player : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
                if (diplomaticAI.GetThreatRanking(player) == rank &&
                    (diplomacy.HasBeenDenouncedBy(player) ||
                     (diplomacy.HasDenounced(player) && diplomacy.GetDenouncedTurn(player) < oldestDenouncement))) {
                    target = player;
                    break;
                }
            }
        }

        if (target == static_cast<GameCore::PlayerTypes>(-1) ||
            GameCore::Game::DiplomaticRelations::Get().IsAtWar(target, a.GetID()) ||
            GameCore::Game::DiplomaticRelations::Get().IsAtWar(target, b.GetID()))
            return GameCore::AI::ValueManager::INVALID_PV;
        const bool canDeclare =
            (a.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, true, false, -1, nullptr) &&
             b.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, true, false, -1, nullptr)) ||
            a.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, false, false, -1, nullptr) ||
            b.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, false, false, -1, nullptr);
        if (!canDeclare) return GameCore::AI::ValueManager::INVALID_PV;
        if (GameCore::Game::DiplomaticRelations::Get().IsAllied(target, b.GetID()) || target == a.GetID() ||
            target == b.GetID())
            return GameCore::AI::ValueManager::INVALID_PV;
        dealData = static_cast<int>(target);
    }

    if (!a.GetDiplomacy().HasMet(target)) return GameCore::AI::ValueManager::INVALID_PV;

    bool knowsCity = false;
    for (const auto & city : a.GetTargets().GetKnowledgeBase().GetKnownCities()) {
        if (city.GetOwner() == target) {
            knowsCity = true;
            break;
        }
    }
    if (!knowsCity) {
        if (direction == GameCore::AI::DealDirection::FROM_B_TO_A)
            return GameCore::AI::ValueManager::INVALID_PV * GameCore::FixedPoint(-1);
        return GameCore::AI::ValueManager::INVALID_PV;
    }

    if (direction == GameCore::AI::DealDirection::FROM_A_TO_B) {
        const GameCore::FixedPoint value =
            std::min(GameCore::AI::ValueManager::Value(GameCore::WarTypes::JOINT_WAR,
                                                       a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false),
                     GameCore::FixedPoint(100));
        return value * GameCore::FixedPoint(-1);
    }
    if (secondData == static_cast<uint>(GameCore::WarTypes::NO_WAR)) {
        Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1, 0>> actions;
        actions.reserve(20);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_HOLY_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR);
        GameCore::FixedPoint bestScore(0);
        const auto best = a.GetDiplomaticAI().GetBestAction(actions, target, true, false, &bestScore);
        if (best == INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::SURPRISE_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_FORMAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::FORMAL_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_HOLY_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::HOLY_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::LIBERATION_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::RECONQUEST_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::PROTECTORATE_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::COLONIAL_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::TERRITORIAL_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::GOLDEN_AGE_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION)
            secondData = static_cast<uint>(GameCore::WarTypes::WAR_OF_RETRIBUTION);
        else if (best == INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::IDEOLOGICAL_WAR);
        return bestScore;
    }
    return std::min(GameCore::AI::ValueManager::Value(GameCore::WarTypes::JOINT_WAR,
                                                      a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target,
                                                      false),
                    GameCore::FixedPoint(100));
}

// Linux XP2 RVA 0x20922f0
void JointWarEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x2088bc0
void JointWarEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

} // namespace GameCore::AI
