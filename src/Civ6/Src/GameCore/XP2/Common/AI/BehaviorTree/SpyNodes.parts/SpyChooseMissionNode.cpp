#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/SpyNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
