#include "GameCore/Player/ComponentID.inl"
#include "Types/Vector.inl"
#include <algorithm>
#include "GameCore/AI/BehaviorTree/CanAlphaStrikeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/DefenseTypes.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI {
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4bc0
ACTION_STATE CanAlphaStrikeCityNode::Update(NodeData &, ACTION_STATE, bool,
                                             const GameCore::Player::Instance & owner,
                                             BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (!op || op->IsFinished()) return ACTION_STATE::BT_FAILURE;

    GameCore::PlotCoord goalLocation = op->GetTargetPoint();
    if (!goalLocation.IsValid()) return ACTION_STATE::BT_FAILURE;

    const GameCore::Map::Plot::Instance * plot =
        GameCore::Context::Globals::GetMap()->GetPlot(goalLocation);
    const GameCore::Player::CityID cityId = plot->GetCityAttributes().GetOwningCity();
    const auto & city = GameCore::City::CManager::GetCity(cityId);
    if (!city) return ACTION_STATE::BT_FAILURE;

    const GameCore::Player::DistrictID cityCenterId = city->GetDistrict().GetComponentID();
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    (void)map;

    int expectedGarrisonDamage = 0;
    for (const GameCore::AI::Operation::OperationTeam & team : *op) {
        ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > teamUnits;
        teamUnits.reserve(team.size());

        for (const unsigned int & unitId : team) {
            const auto & unit = owner.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!unit->CanMove()) continue;
            if (!unit->GetAiPlanner()) continue;

            const GameCore::AI::Planning::Instance * planner = unit->GetAiPlanner();
            const GameCore::AI::Planning::Instance::TargetInformation * cityTarget =
                planner->TargetInfo(cityCenterId, GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT);
            if (cityTarget && cityTarget->NumAttackPositions > 0) {
                const int bestDamage = *std::max_element(
                    cityTarget->ExpectedDamage,
                    cityTarget->ExpectedDamage + cityTarget->NumAttackPositions);
                expectedGarrisonDamage = static_cast<int>(
                    static_cast<unsigned int>(expectedGarrisonDamage) +
                    static_cast<unsigned int>(bestDamage));
            }

            teamUnits.push_back(unit);
        }
    }

    const float expectedDamage = static_cast<float>(expectedGarrisonDamage);
    const int remainingGarrison =
        city->GetDistrict().GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) -
        city->GetDistrict().GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON);
    return expectedDamage < static_cast<float>(remainingGarrison) * 0.5f
        ? ACTION_STATE::BT_FAILURE
        : ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree
