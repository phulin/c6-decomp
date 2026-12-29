#include "Civ6/Src/GameCore/Shared/XP2/CItyCommands/XP2_City_Commands_Purchase.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_FAITH;
}

namespace GameCore::City::Commands::XP2 {

// Linux XP2 RVA 0x2704f30
void Purchase::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2704ff0
bool Purchase::CanStart(const GameCore::City::Instance* pkCity,
                        const GameCore::District::Instance*,
                        const GameCore::City::Commands::Command& kRequest,
                        bool bIsExclusionTest,
                        GameCore::City::Commands::ResultsType* pkResults) {
    const auto* pkParameters = GetParameters(kRequest.pkParameters.get());
    if (pkCity && pkParameters) {
        const auto& kQueue = pkCity->GetBuildQueue();
        const auto& player = Context::Globals::GetPlayer(pkCity->GetOwner());
        const auto& treasury = player.GetTreasury();
        const auto& religion = player.GetReligion();
        const auto& units = player.GetUnits();
        const auto cityID = pkCity->GetID();

        switch (pkParameters->eDirective) {
        case 2: {
            const auto ePurchaseYield = pkParameters->eYieldType;
            if (ePurchaseYield == YIELD_GOLD) {
                if (pkCity->GetGold().CanPurchaseDistricts()) {
                    if (pkCity->GetBuildQueue().CanZone(pkParameters->eDistrictType, bIsExclusionTest,
                                                        pkParameters->AsLocation(), pkResults)) {
                        const auto eDistrict = pkParameters->eDistrictType;
                        const auto* pkDistrict = pkCity->GetDistricts().GetDistrict(eDistrict, false);
                        if (pkDistrict && pkCity->GetDistricts().IsPillaged(pkDistrict)) return false;
                        if (bIsExclusionTest) return true;
                        const auto cityID = pkCity->GetID();
                        if (treasury.CanAffordDistrict(cityID, eDistrict)) return true;
                    }
                }
            } else if (ePurchaseYield == YIELD_FAITH) {
                auto& kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
                const auto& kPlayerGovernors = Player::Governors::Get(kPlayer);
                const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(pkCity);
                if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetCanFaithPurchaseDistricts()) {
                    if (pkCity->GetBuildQueue().CanZone(pkParameters->eDistrictType, bIsExclusionTest,
                                                        pkParameters->AsLocation(), pkResults)) {
                        if (bIsExclusionTest) return true;
                        const auto cityID = pkCity->GetID();
                        const auto eDistrict = pkParameters->eDistrictType;
                        if (religion.CanAffordDistrict(cityID, eDistrict)) return true;
                    }
                }
            }
            break;
        }
        case 1: {
            if (kQueue.CanConstruct(pkParameters->eBuildingType, bIsExclusionTest,
                                    pkParameters->AsLocation(), pkResults, false, false, false, false, false)) {
                if (!pkCity->GetBuildings().IsPillaged(pkParameters->eBuildingType)) {
                    if (bIsExclusionTest) return true;
                    const auto eBuilding = pkParameters->eBuildingType;
                    const auto ePurchaseYield = pkParameters->eYieldType;
                    if (ePurchaseYield == YIELD_GOLD) return treasury.CanAffordBuilding(cityID, eBuilding);
                    return religion.CanAffordBuilding(cityID, eBuilding);
                }
            }
            break;
        }
        case 0: {
            GameCore::UnitTypes eUnit = pkParameters->eUnitType;
            GameCore::MilitaryFormationTypes eFormation = pkParameters->eMilitaryFormationType;
            if (kQueue.CanTrain(eUnit, bIsExclusionTest, pkResults, eFormation, false, true)) {
                if (bIsExclusionTest) return true;

                bool bCanPurchase = true;
                if (!pkCity->GetGold().CanPlaceUnit(eUnit)) {
                    if (pkResults) {
                        Localization::String message("LOC_CITY_UNIT_STACK_ILLEGAL");
                        Reporting::AddString(*pkResults, 0x87150719u, message);
                    }
                    bCanPurchase = false;
                }

                const GameCore::Definition::UnitReference pUnitInfo =
                    Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
                if (!pUnitInfo) {
                    bCanPurchase = false;
                } else {
                    if (player.IsMajor() && !pkCity->GetBuildQueue().CanIgnoreStrategicResourceRequirements()) {
                        const GameCore::Definition::ResourceReference pResourceInfo =
                            pUnitInfo->GetStrategicResourceReference();
                        if (pResourceInfo) {
                            const auto* unitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
                            if (unitXP2Info) {
                                const auto& kPlayerResources = player.GetResources();
                                ResourceTypes eResource = static_cast<ResourceTypes>(pResourceInfo->GetCollectionIndex());
                                int iAvailableResourceAmount = player.GetResources().GetResourceAmount(
                                    eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
                                int iUnitResourceCost = pkCity->GetBuildQueue().GetUnitResourceCost(eUnit, eFormation);
                                if (iUnitResourceCost > iAvailableResourceAmount) {
                                    if (!pkResults) return false;
                                    Localization::String szString;
                                    if (iAvailableResourceAmount > 0) {
                                        {
                                            const Localization::String szLocalizedString = Localization::Lookup(
                                                "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT_PARTIAL");
                                            szString = szLocalizedString;
                                        }
                                        szString << (iUnitResourceCost - iAvailableResourceAmount);
                                    } else {
                                        {
                                            const Localization::String szLocalizedString = Localization::Lookup(
                                                "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT");
                                            szString = szLocalizedString;
                                        }
                                        szString << iUnitResourceCost;
                                    }
                                    szString << pResourceInfo->GetName();
                                    String::Basic resourceIcon("[ICON_");
                                    resourceIcon.Append(pResourceInfo->GetTypeName());
                                    resourceIcon.Append("]");
                                    szString << resourceIcon.c_str();
                                    Reporting::AddString(*pkResults, 0x87150719u, szString);
                                    return false;
                                }
                            }
                        }
                    }
                }

                GameCore::YieldTypes ePurchaseYield = pkParameters->eYieldType;
                if (pUnitInfo && Definition::Utility::NameToFormationClassType(pUnitInfo->GetFormationClassHash()) !=
                    FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
                    if (ePurchaseYield == YIELD_GOLD && units.GetBannedProductionYield() == YIELD_GOLD) {
                        if (pkResults) {
                            Localization::String szString("LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_GOLD");
                            Reporting::AddString(*pkResults, 0x87150719u, szString);
                        }
                        bCanPurchase = false;
                    }
                    if (ePurchaseYield == YIELD_FAITH && units.GetBannedProductionYield() == YIELD_FAITH) {
                        if (pkResults) {
                            Localization::String szString("LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_FAITH");
                            Reporting::AddString(*pkResults, 0x87150719u, szString);
                        }
                        bCanPurchase = false;
                    }
                }

                if (ePurchaseYield == YIELD_GOLD) {
                    if (!treasury.CanAffordUnit(cityID, eUnit, eFormation)) bCanPurchase = false;
                } else if (ePurchaseYield == YIELD_FAITH) {
                    if (!religion.CanAffordUnit(cityID, eUnit, eFormation)) bCanPurchase = false;
                }
                if (bCanPurchase) return true;
            }
            break;
        }
        case 4:
            if (Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x44f5fe2au)) {
                if (pkCity->GetGold().CanPurchasePlots(pkResults)) return true;
            }
            break;
        }
    }
    return false;
}

// Linux XP2 RVA 0x27057e0
void Purchase::Start(GameCore::City::Instance* pkCity,
                     GameCore::District::Instance* pkDistrict,
                     const GameCore::City::Commands::Command& kRequest) {
    const auto* pkParameters = GetParameters(kRequest.pkParameters.get());
    if (!pkCity || !pkParameters) return;

    auto& player = Context::Globals::GetPlayer(pkCity->GetOwner());
    auto& kQueue = pkCity->EditBuildQueue();
    const auto* pkMap = Context::Globals::GetMap();

    if (pkParameters->eDirective == 0) {
        GameCore::UnitTypes eUnit = pkParameters->eUnitType;
        GameCore::MilitaryFormationTypes eFormation = pkParameters->eMilitaryFormationType;
        const GameCore::Definition::UnitReference pUnitInfo =
            Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
        if (pUnitInfo) {
            GameCore::Definition::ResourceReference strategicResource =
                pUnitInfo->GetStrategicResourceReference();
            if (strategicResource) {
                auto& resources = player.EditResources();
                const int iChange = kQueue.GetUnitResourceCost(eUnit, eFormation);
                resources.ChangeResourceAmount(static_cast<ResourceTypes>(strategicResource->GetCollectionIndex()),
                    ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iChange);
                Game::Climate::Manager::Edit().ConsumeResource(player.GetID(),
                    static_cast<ResourceTypes>(strategicResource->GetCollectionIndex()), iChange,
                    ResourceUsageType::RESOURCE_USAGE_UNIT);
            }
            const int iChange = pkCity->GetPopulationUnitCreated(eUnit);
            if (pkCity->GetPopulation() + iChange >= 2)
                pkCity->ChangePopulation(iChange);
        }
    } else if (pkParameters->eDirective == 1) {
        GameCore::BuildingTypes eBuilding = pkParameters->eBuildingType;
        for (GameCore::Definition::Building_ResourceCost* const pResourceCostInfo :
             Definitions::GetBuilding_ResourceCostDefinitions()) {
            if (!pResourceCostInfo) continue;
            if (!pResourceCostInfo->GetBuildingReference()) continue;
            if (!pResourceCostInfo->GetResourceReference()) continue;
            if (static_cast<uint>(eBuilding) != pResourceCostInfo->GetBuildingReference()->GetCollectionIndex())
                continue;
            ResourceTypes eResource = static_cast<ResourceTypes>(
                pResourceCostInfo->GetResourceReference()->GetCollectionIndex());
            auto& kPlayerResources = player.EditResources();
            int iStartProductionCost = pResourceCostInfo->GetStartProductionCost();
            int iRequiredResourceAmount = Rules::Economic::Get().AdjustForGameSpeed(iStartProductionCost);
            kPlayerResources.ChangeResourceAmount(eResource,
                ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iRequiredResourceAmount);
            Game::Climate::Manager::Edit().ConsumeResource(player.GetID(), eResource, iRequiredResourceAmount,
                ResourceUsageType::RESOURCE_USAGE_BUILDING);
        }
    } else if (pkParameters->eDirective == 2 && pkParameters->eYieldType == static_cast<YieldTypes>(5)) {
        GameCore::DistrictTypes eDistrict = pkParameters->eDistrictType;
        GameCore::PlotCoord location = pkParameters->AsLocation();
        auto& religion = player.EditReligion();
        if (!location.IsValid() && kQueue.HasBeenPlaced(eDistrict)) {
            int iConstructionPlotIndex = kQueue.GetZoningPlot(eDistrict);
            const GameCore::Map::Plot::Instance* pkConstructionPlot = pkMap->GetPlot(iConstructionPlotIndex);
            if (pkConstructionPlot) location = pkConstructionPlot->GetLocation();
        }
        if (location.IsValid()) {
            const GameCore::Definition::DistrictReference pDistrictInfo =
                Definitions::GetDistrictDefinitions().At(static_cast<uint>(eDistrict));
            if (pDistrictInfo) {
                GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
                GameCore::Map::Plot::Instance* pkDistrictPlot = Context::Globals::EditMap()->EditPlot(location);
                if (pkDistrictPlot) {
                    GameCore::YieldTypes ePurchaseYield = pkParameters->eYieldType;
                    int iGoldCost = pkCity->GetGold().GetDistrictPurchaseCost(ePurchaseYield, eDistrict);
                    religion.ChangeFaithBalance(FixedPointT<8u>(-iGoldCost));
                    kQueue.CreateDistrict(eDistrict, location, 100);
                    Reporting::Event::Send(Reporting::Event::Type(0x418bc436u, 0x080d3734u),
                        pkCity->GetComponentID(), pkCity->GetLocation(), static_cast<int>(eDistrict), 0);
                    BaseHandler::Start(pkCity, pkDistrict, kRequest);
                }
            }
        }
    }

    if (pkParameters->eDirective == 2 && pkParameters->eYieldType == static_cast<YieldTypes>(5)) return;
    GameCore::City::Commands::XP1::Purchase::Start(pkCity, pkDistrict, kRequest);
}

// Linux XP2 RVA 0x2704f60
GameCore::City::Commands::XP2::Purchase * Purchase::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_CITY_COMMANDS("XP2_City_Commands_Purchase.cpp"),
        47, 51, 0) Purchase();
}

} // namespace GameCore::City::Commands::XP2
