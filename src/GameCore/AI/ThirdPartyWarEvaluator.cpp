#include "FixedPointT.inl"
#include "GameCore/AI/ThirdPartyWarEvaluator.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WarTypes.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/AI/ThirdPartyWarEvaluator.cpp.h"
#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20892a0
GameCore::FixedPoint ThirdPartyWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}

// Linux XP2 RVA 0x20893e0
bool ThirdPartyWarEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

// Linux XP2 RVA 0x2089400
GameCore::FixedPoint ThirdPartyWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance & a, const GameCore::Player::Instance &,
    int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    const GameCore::PlayerTypes target = static_cast<GameCore::PlayerTypes>(dealData);
    const GameCore::WarTypes warType = static_cast<GameCore::WarTypes>(secondData);
    if (target == static_cast<GameCore::PlayerTypes>(-1) || warType == GameCore::WarTypes::NO_WAR) {
        if (direction == GameCore::AI::DealDirection::FROM_B_TO_A) return GameCore::AI::ValueManager::INVALID_PV;
        return GameCore::AI::ValueManager::INVALID_PV * GameCore::FixedPoint(-1);
    }
    bool knowsCity = false;
    for (const auto & city : a.GetTargets().GetKnowledgeBase().GetKnownCities()) {
        if (city.GetOwner() == target) {
            knowsCity = true;
            break;
        }
    }
    if (knowsCity || a.GetDiplomacy().IsAtWarWith(target)) {
        const GameCore::FixedPoint formalValue = GameCore::AI::ValueManager::Value(
            GameCore::WarTypes::FORMAL_WAR, a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false);
        if (direction == GameCore::AI::DealDirection::FROM_A_TO_B) {
            const GameCore::FixedPoint value = GameCore::AI::ValueManager::Value(
                warType, a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false);
            if (formalValue < GameCore::FixedPoint(0)) return -value;
            return std::max(formalValue * GameCore::FixedPoint(0.5f) - value,
                            GameCore::FixedPoint(100) * GameCore::FixedPoint(-1));
        }
        const GameCore::FixedPoint value = GameCore::AI::ValueManager::Value(
            warType, a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false);
        if (formalValue < GameCore::FixedPoint(0))
            return std::max(value, GameCore::FixedPoint(100) * GameCore::FixedPoint(-1));
        return value - formalValue;
    }
    if (direction == GameCore::AI::DealDirection::FROM_B_TO_A) return GameCore::AI::ValueManager::INVALID_PV;
    return GameCore::AI::ValueManager::INVALID_PV * GameCore::FixedPoint(-1);
}

// Linux XP2 RVA 0x2092300
void ThirdPartyWarEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x20893f0
void ThirdPartyWarEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

} // namespace GameCore::AI
