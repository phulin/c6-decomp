#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_DistrictProduction.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_BuildChargeProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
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
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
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
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d93100
void DistrictProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d93210
bool DistrictProduction::CanStart(const GameCore::Unit::Instance* pkUnit,
                                  const GameCore::Unit::Commands::Command&,
                                  bool,
                                  GameCore::Unit::Commands::ResultsType*) {
    if (pkUnit == nullptr || pkUnit->GetBuildCharges() <= 0 || pkUnit->IsGreatPerson() ||
        !pkUnit->CanMove()) return false;

    const auto* plot = pkUnit->GetPlot();
    if (plot == nullptr) return false;
    if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) && plot->GetOwner() != pkUnit->GetOwner())
        return false;

    if (plot->GetCityAttributes().GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1) ||
        plot->GetCityAttributes().IsDistrictComplete()) return false;
    if (GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(
            plot->GetCityAttributes().GetDistrictType()))->IsInternalOnly()) return false;

    const auto* city = GameCore::City::CManager::EditCity(
        plot->GetCityAttributes().GetOwningCity());
    const auto& queue = city->GetBuildQueue();
    if (queue.GetCurrentProductionDistrict() == static_cast<GameCore::DistrictTypes>(-1) || queue.GetCurrentProductionDistrict() != plot->GetCityAttributes().GetDistrictType()) return false;

    int percent = 0;
    return CanAddProduction(pkUnit, plot->GetCityAttributes().GetDistrictType(), percent);
}

// Linux XP2 RVA 0x2d93390
bool DistrictProduction::CanAddProduction(const GameCore::Unit::Instance* pkUnit,
                                          GameCore::DistrictTypes eDistrict,
                                          int& iPercentAdded) {
    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (player.GetUnitModifiedDistrictPercent() > 0) {
        iPercentAdded = player.GetUnitModifiedDistrictPercent();
        return true;
    }

    const auto& productions = GameCore::Definitions::GetDistrict_BuildChargeProductionDefinitions();
    for (auto* production : productions) {
        const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
        const auto* district = districts.Find(production->GetDistrictType());
        if (district) {
            const auto districtType = static_cast<GameCore::DistrictTypes>(district->GetCollectionIndex());
            if (districtType == eDistrict) {
                const auto& units = GameCore::Definitions::GetUnitDefinitions();
                const auto* unit = units.Find(production->GetUnitType());
                if (unit) {
                    const auto unitType = static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex());
                    if (unitType == pkUnit->GetType()) {
                        iPercentAdded = production->GetPercentProductionPerCharge();
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d934a0
void DistrictProduction::Start(GameCore::Unit::Instance* pkUnit,
                               const GameCore::Unit::Commands::Command& kCommand) {
    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* plot = pkUnit->GetPlot();
    const auto district = plot->GetCityAttributes().GetDistrictType();
    auto& city = *GameCore::City::CManager::EditCity(
        plot->GetCityAttributes().GetOwningCity());
    auto& queue = city.EditBuildQueue();
    int percentAdded = 0;
    if (!CanAddProduction(pkUnit, plot->GetCityAttributes().GetDistrictType(), percentAdded)) return;

    const GameCore::FixedPoint percent(percentAdded);
    const GameCore::FixedPoint cost(queue.GetDistrictProductionCost(
        district, static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::ResourceTypes>(-1)));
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

// Linux XP2 RVA 0x2d93180
DistrictProduction* DistrictProduction::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON_UNIT_COMMANDS("XP2_Unit_Commands_DistrictProduction.cpp"),
        34, 51, 0) DistrictProduction();
}

// Linux XP2 RVA 0x2d931f0
DistrictProduction::DistrictProduction() {
    m_uiCommandTypeHash = Types::DISTRICT_PRODUCTION;
}

} // namespace GameCore::Unit::Commands::XP2
