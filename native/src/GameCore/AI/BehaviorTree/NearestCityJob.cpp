#include "GameCore/AI/BehaviorTree/NearestCityJob.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

// Linux XP2 RVA 0x26d7510
bool GameCore::AI::BehaviorTree::NearestCityJob::GetNeedsGreatWorkBuilding() const {
    return m_needsGreatWorkBuilding;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d7500
GameCore::DistrictTypes NearestCityJob::GetNeededDistrict() const { return m_neededDistrict; }

} // namespace GameCore::AI::BehaviorTree
