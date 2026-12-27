#include "GameCore/Definition/Unit.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Player/Instance.inl"
#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/SpyChooseMissionNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/BehaviorTree/SpyChooseMissionNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2704610
ACTION_STATE SpyChooseMissionNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance & owner,
                                          BehaviorTree & currentTree) {
    SpyChooseMissionData & myData = data.SpyChooseMission;
    if (!myData.SpyOperation.Get()) return ACTION_STATE::BT_ERROR;

    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (const unsigned int & unitId : myUnits) {
        const Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit && unit->GetDefinition()->IsSpy() && unit->GetPlot()) {
            const Player::CityID cityId = unit->GetPlot()->GetCityAttributes().GetOwningCity();
            if (cityId.IsInvalid()) continue;
            const EspionageAct act = owner.GetEspionageAI().GetBestOpFor(cityId, unit);
            if (act != static_cast<EspionageAct>(-1)) {
                if (myData.MinimumOdds.Get()) {
                    const UnitOperationTypes operation = Espionage::GetUnitOperationType(act);
                    const FixedPoint success =
                        Rules::Espionage::Get().GetResultProbability(
                            Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE, operation, unit, nullptr,
                            unit->GetLocation()) +
                        Rules::Espionage::Get().GetResultProbability(
                            Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED, operation, unit, nullptr,
                            unit->GetLocation());
                    if (success < FixedPoint(*myData.MinimumOdds.Get())) return ACTION_STATE::BT_FAILURE;
                }
                *myData.SpyOperation.Get() = static_cast<int>(act);
                return ACTION_STATE::BT_SUCCESS;
            }
        }
    }
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
