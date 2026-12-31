#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_BuildingProduction.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_BuildChargeProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7e950
void BuildingProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7ea50
bool BuildingProduction::CanStart(const GameCore::Unit::Instance* pkUnit,
                                  const Command&,
                                  bool,
                                  ResultsType*) {
    if (pkUnit == nullptr || pkUnit->GetBuildCharges() <= 0) return false;
    if (pkUnit->IsGreatPerson()) return false;
    if (!pkUnit->CanMove()) return false;

    const auto* plot = pkUnit->GetPlot();
    if (plot == nullptr) return false;
    if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) &&
        plot->GetOwner() != pkUnit->GetOwner()) return false;
    if (plot->GetCityAttributes().GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1)) return false;
    if (!plot->GetCityAttributes().IsDistrictComplete()) return false;
    if (GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(
            plot->GetCityAttributes().GetDistrictType()))->IsInternalOnly()) return false;

    const auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    const auto& queue = city->GetBuildQueue();
    if (queue.GetCurrentProductionBuilding() == static_cast<GameCore::BuildingTypes>(-1)) return false;
    if (queue.GetConstructionPlot(queue.GetCurrentProductionBuilding()) != pkUnit->GetPlot()->GetIndex()) return false;

    int percent = 0;
    if (CanAddProduction(pkUnit, queue.GetCurrentProductionBuilding(), percent)) return true;
    return false;
}

// Linux XP2 RVA 0x2d7ebd0
bool BuildingProduction::CanAddProduction(const GameCore::Unit::Instance* pkUnit,
                                          GameCore::BuildingTypes eBuilding,
                                          int& iPercentAdded) {
    const auto & kBuildChargeDefs = GameCore::Definitions::GetBuilding_BuildChargeProductionDefinitions();
    for (const auto * pBuildChargeDef : kBuildChargeDefs) {
        const auto & kBuildingDefs = GameCore::Definitions::GetBuildingDefinitions();
        const auto * const pBuildingDef = kBuildingDefs.Find(pBuildChargeDef->GetBuildingType());
        if (pBuildingDef != nullptr) {
            const auto eBuildChargeBuilding = static_cast<GameCore::BuildingTypes>(pBuildingDef->GetCollectionIndex());
            if (eBuildChargeBuilding == eBuilding) {
                const auto & kUnitDefs = GameCore::Definitions::GetUnitDefinitions();
                const auto * const pUnitDef = kUnitDefs.Find(pBuildChargeDef->GetUnitType());
                if (pUnitDef != nullptr) {
                    const auto eBuildChargeUnit = static_cast<GameCore::UnitTypes>(pUnitDef->GetCollectionIndex());
                    if (eBuildChargeUnit == pkUnit->GetType()) {
                        iPercentAdded = pBuildChargeDef->GetPercentProductionPerCharge();
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d7ecb0
void BuildingProduction::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* plot = pkUnit->GetPlot();
    auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    auto& queue = city->EditBuildQueue();
    int percentAdded = 0;
    if (!CanAddProduction(pkUnit, queue.GetCurrentProductionBuilding(), percentAdded)) return;

    const GameCore::FixedPoint percent(percentAdded);
    const GameCore::FixedPoint cost(queue.GetBuildingProductionCost(
        queue.GetCurrentProductionBuilding(), static_cast<GameCore::FeatureTypes>(-1),
        static_cast<GameCore::ResourceTypes>(-1)));
    queue.AddProgress(cost * percent / GameCore::FixedPoint(100), GameCore::FixedPoint(0), true);

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            0xe23b112du, pkUnit->GetComponentID(),
            static_cast<int>(0xb164c04cu));
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() <= 0) {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
    }
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d7e9d0
BuildingProduction* BuildingProduction::Create() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(XP2\Common\UnitCommands\Unit_Commands_BuildingProduction.cpp)", "XP2/Common/UnitCommands/Unit_Commands_BuildingProduction.cpp"),
        32, 51, 0) BuildingProduction();
}

// Linux XP2 RVA 0x2d7ea10
GameCore::UnitCommandTypes BuildingProduction::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::BUILDING_PRODUCTION);
}

// Linux XP2 RVA 0x2d7ea30
BuildingProduction::BuildingProduction() {
    m_uiCommandTypeHash = Types::BUILDING_PRODUCTION;
}

} // namespace GameCore::Unit::Commands
