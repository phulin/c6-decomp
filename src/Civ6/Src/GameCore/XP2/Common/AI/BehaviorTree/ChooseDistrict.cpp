#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ChooseDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::AI {
extern AiTargetType TARGET_LOW_PRIORITY_UNIT;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26ddd40
ACTION_STATE CityAttackUnitsNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& currentTree) {
    CityAttackUnitsData& myData = data.CityAttackUnits;
    if (myData.TagHash == 0) {
        uint tagHash = UINT32_MAX;
        const auto* tag = myData.PreferredTag.Get();
        if (tag) {
            tag = myData.PreferredTag.Get();
            if (!tag->IsEmpty()) {
                const auto* type = Definitions::GetUnitAiTypeDefinitions().Find(
                    Utilities::MakeHash(myData.PreferredTag.Get()->c_str()));
                tagHash = type->GetCollectionIndex();
            }
        }
        myData.TagHash = tagHash;
    }
    myData.AttackedUnit = static_cast<UnitTypes>(-1);

    IdList cityList;
    owner.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cityList);
    if (cityList.size() == 0) return ACTION_STATE::BT_FAILURE;
    if (cityList.size() > 1) return ACTION_STATE::BT_ERROR;

    const City::Instance* city = owner.GetCities().Find(cityList[0]);
    if (!city) return ACTION_STATE::BT_ERROR;
    if (city->IsDelayedDeath()) return ACTION_STATE::BT_FAILURE;

    for (const unsigned int& districtId : city->GetDistricts()) {
        District::Instance* const district = owner.GetDistricts().Find(districtId);
        if (district && district->CanAttack()) return ACTION_STATE::BT_SUCCESS;
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26ddf50
void CityAttackUnitsNode::Execute(NodeData& data, BehaviorTree& currentTree, Manager&, Player::Instance& player) {
    CityAttackUnitsData& myData = data.CityAttackUnits;
    if (player.IsHuman()) return;

    IdList cityList;
    player.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cityList);
    City::Instance* city = player.GetCities().Find(cityList[0]);
    const Map::Instance* map = Context::Globals::GetMap();
    const AI::Targets& targets = player.GetTargets();

    for (const unsigned int& districtId : city->GetDistricts()) {
        District::Instance* const district = player.GetDistricts().Find(districtId);
        if (district && !district->IsMarkedForDelete() && district->CanAttack()) {
            const int range = district->GetAttackRange();
            PlotCoord cityLocation = district->GetLocation();
            bool targetIsPreferred = false;
            bool canKillTarget = false;
            int bestDamage = 0;
            int curTargetDamage = 0;
            PlotCoord attackPos;
            AI::TargetList validTargets = targets.GetTargetList().Filter(
                [map, range, cityLocation](const AI::AiTarget& target) {
                    return target.TargetType >= AI::TARGET_LOW_PRIORITY_UNIT &&
                        target.TargetType <= AI::TARGET_HIGH_PRIORITY_UNIT &&
                        map->GetPlotDistance(cityLocation, target.Location) <= range;
                });

            for (AI::AiTarget& target : validTargets) {
                Unit::Instance* targetUnit = Unit::CManager::EditUnit(target.TargetId);
                if (targetUnit && !targetUnit->IsDelayedDeath()) {
                    const bool curUnitIsPreferred = myData.TagHash != UINT32_MAX &&
                        player.GetGrandStrategicAI().GetUnitProduction().HasUnitAiType(
                            targetUnit->GetType(), static_cast<UnitAITypes>(myData.TagHash));
                    if ((curUnitIsPreferred == targetIsPreferred || !targetIsPreferred) &&
                        Unit::Sight::Manager::CanSeePlot(nullptr, player.GetID(), range, cityLocation, target.Location)) {
                        Combat::Results simulatedCombat;
                        simulatedCombat.SetType(CombatTypes::COMBAT_RANGED);
                        simulatedCombat.SetDistrict(Combat::MEMBER_ATTACKER, district);
                        simulatedCombat.SetUnit(Combat::MEMBER_DEFENDER, targetUnit);
                        simulatedCombat.SetLocation(targetUnit->GetLocation());
                        Combat::Manager::GenerateCombatResults(&simulatedCombat, true, true);
                        const int attackDamage = simulatedCombat.GetDamageTo(Combat::MEMBER_DEFENDER);
                        const int curDamage = targetUnit->GetDamage();
                        const bool killingAttack = targetUnit->GetDamage() + attackDamage >= targetUnit->GetMaxDamage();
                        if ((!canKillTarget || killingAttack) &&
                            curDamage + attackDamage > bestDamage + curTargetDamage) {
                            attackPos = targetUnit->GetLocation();
                            myData.AttackedUnit = targetUnit->GetType();
                            curTargetDamage = curDamage;
                            bestDamage = attackDamage;
                            canKillTarget = killingAttack;
                            targetIsPreferred = curUnitIsPreferred;
                        }
                    }
                }
            }

            if (bestDamage > 0) {
                City::Commands::Request attackRequest;
                City::Commands::RangeAttack::MakeRequest(attackPos, &attackRequest);
                if (City::Commands::Manager::Edit().CanStart(city, district, attackRequest, false, nullptr)) {
                    City::Commands::Manager::Edit().Start(city, district, attackRequest);
                }
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26ddee0
const char* CityAttackUnitsNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.CityAttackUnits;
    if (result == ACTION_STATE::BT_FAILURE)
        output = "Cannot attack";
    else if (myData.AttackedUnit != UnitTypes::NO_UNIT)
        output.Format("Attacked: %s", Definitions::GetUnitDefinitions().At(uint(myData.AttackedUnit))->GetUnitType());
    else
        output = "No enemy units in range";
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
