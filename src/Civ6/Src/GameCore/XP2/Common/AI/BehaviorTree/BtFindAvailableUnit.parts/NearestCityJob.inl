#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.parts/NearestCityJob.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d74c0
inline GameCore::IDType NearestCityJob::GetUnit() const { return m_unitId; }

// Linux XP2 RVA 0x26d7500
inline GameCore::DistrictTypes NearestCityJob::GetNeededDistrict() const { return m_neededDistrict; }

// Linux XP2 RVA 0x26d7510
inline bool NearestCityJob::GetNeedsGreatWorkBuilding() const {
    return m_needsGreatWorkBuilding;
}

} // namespace GameCore::AI::BehaviorTree
