#pragma once
#include "GameCore/AI/BehaviorTree/NearestCityJob.hpp"
#include "GameCore/AI/BehaviorTree/NearestCityJob.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
namespace GameCore::AI::BehaviorTree {
inline GameCore::PlotCoord NearestCityJob::GetPlot() const { return m_bestLocation; }
}
namespace GameCore::AI::BehaviorTree {
inline void NearestCityJob::Initialize(
    const GameCore::Player::Instance & owner, GameCore::IDType unitId,
    GameCore::DistrictTypes goal) {
    m_ownerId = owner.GetID();
    m_unitId = unitId;
    m_goalDistrict = goal;
}
}
namespace GameCore::AI::BehaviorTree {
inline NearestCityJob::NearestCityJob()
    : m_bestLocation(), m_needsGreatWorkBuilding(false),
      m_neededDistrict(GameCore::DistrictTypes(-1)) {}
}
