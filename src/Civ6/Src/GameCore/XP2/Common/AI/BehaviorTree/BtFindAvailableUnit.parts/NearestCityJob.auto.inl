#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.parts/NearestCityJob.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.parts/NearestCityJob.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
