#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationCityAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "au/GameCore/AI/BehaviorTree/CanAlphaStrikeCityNode.cpp.h"

namespace GameCore::AI {
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4bc0
ACTION_STATE CanAlphaStrikeCityNode::Update(NodeData &, ACTION_STATE, bool,
                                             const GameCore::Player::Instance & owner,
                                             BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;
    if (op->IsFinished()) return ACTION_STATE::BT_FAILURE;

    GameCore::PlotCoord goalLocation = op->GetTargetPoint();
    if (!goalLocation.IsValid()) return ACTION_STATE::BT_FAILURE;

    const GameCore::Player::CityID cityId =
        GameCore::Context::Globals::GetMap()->GetPlot(goalLocation)->GetCityAttributes().GetOwningCity();
    const auto & city = GameCore::City::CManager::GetCity(cityId);
    if (!city) return ACTION_STATE::BT_FAILURE;

    GameCore::Player::DistrictID cityCenterId = city->GetDistrict().GetComponentID();
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    (void)map;

    int expectedGarrisonDamage = 0;
    for (const GameCore::AI::Operation::OperationTeam & team : *op) {
        ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > teamUnits;
        teamUnits.reserve(team.size());

        for (const unsigned int & unitId : team) {
            const auto & unit = owner.GetUnits().Find(unitId);
            if (unit && !unit->IsDelayedDeath() && unit->CanMove()) {
                if (unit->GetAiPlanner()) {
                    const auto * cityTarget = unit->GetAiPlanner()->TargetInfo(
                        cityCenterId, GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT);
                    if (cityTarget && cityTarget->NumAttackPositions > 0) {
                        const int bestDamage = *std::max_element(
                            cityTarget->ExpectedDamage,
                            cityTarget->ExpectedDamage + cityTarget->NumAttackPositions);
                        expectedGarrisonDamage = static_cast<int>(
                            static_cast<unsigned int>(expectedGarrisonDamage) +
                            static_cast<unsigned int>(bestDamage));
                    }
                }
                teamUnits.push_back(unit);
            }
        }
    }

    if (expectedGarrisonDamage >= 0.5f * (
            city->GetDistrict().GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) -
            city->GetDistrict().GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON)))
        return ACTION_STATE::BT_SUCCESS;

    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
