#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ThirdPartyWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/AI/ThirdPartyWarEvaluator.cpp.h"
#include <algorithm>

namespace GameCore::AI {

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

} // namespace GameCore::AI
