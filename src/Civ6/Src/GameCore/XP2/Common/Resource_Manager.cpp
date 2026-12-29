#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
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
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include <algorithm>
#include <vector>

// Linux XP2 RVA 0x2bcba20
GameCore::ResourceTypes GameCore::Map::Resource::Manager::GetVisibleResource(GameCore::PlayerTypes ePlayer,
    GameCore::ResourceTypes eResource) {
    if (ePlayer == GameCore::PlayerTypes::NO_PLAYER || ePlayer == GameCore::PlayerTypes::OBSERVER_ID)
        return eResource;
    return GetVisibleResource(GameCore::Context::Globals::GetPlayer(ePlayer), eResource);
}

// Linux XP2 RVA 0x2bcba70
bool GameCore::Map::Resource::Manager::CanCityAutoHarvestResource(
    const GameCore::Map::Plot::Instance* pkPlot, const GameCore::City::Instance& kCity,
    bool bIgnorePlotOwner) {
    if (!pkPlot) return false;
    if (!bIgnorePlotOwner && pkPlot->GetCityAttributes().GetOwningCity() != kCity.GetComponentID()) return false;
    const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(kCity.GetOwner());
    return CanPlayerHarvestResource(pkPlot, kPlayer, false, true, nullptr);
}

// Linux XP2 RVA 0x2bcbb00
bool GameCore::Map::Resource::Manager::CanPlayerHarvestResource(
    const GameCore::Map::Plot::Instance* pkPlot, const GameCore::Player::Instance& kPlayer,
    bool bIsExclusionTest, bool bIgnoreImprovement, GameCore::Unit::Operations::ResultsType* pkResults) {
    if (!pkPlot) return false;
    GameCore::ResourceTypes eResource = pkPlot->GetResourceType();
    if (eResource == GameCore::ResourceTypes::NO_RESOURCE) return false;
    if (!bIgnoreImprovement && pkPlot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT)
        return false;

    const GameCore::Definition::Resource* const& pkResource =
        GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
    if (!pkResource) return false;
    if (pkResource->GetHarvests().GetCount() == 0) return false;

    if (GameCore::Context::Globals::GetGame()) {
        if (GameCore::Game::NationalParks::Get().IsNationalPark(pkPlot->GetLocation())) return false;
    }
    if (GameCore::Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex()) &&
        !GameCore::Rules::Players::Get().IsAllowedToWorkFallout(kPlayer.GetID(), pkPlot->GetIndex())) return false;
    bool bCanHarvest = !kPlayer.GetResources().IsPreventHarvestResource();
    if (!bCanHarvest || bIsExclusionTest) return bCanHarvest;

    if (pkResults) {
        const GameCore::Definition::Resource_HarvestReferenceCollection& harvests = pkResource->GetHarvests();
        for (const GameCore::Definition::Resource_Harvest* const& pkHarvest : harvests) {
            GameCore::YieldTypes eYield = GameCore::Definition::Utility::NameToYieldType(
                pkHarvest->GetYieldTypeHash());
            int iAmount = pkHarvest->GetAmount();
            if (iAmount <= 0) continue;
            iAmount = GameCore::Rules::Economic::Get().CalculateHarvestYield(
                iAmount, &kPlayer, pkPlot);
            Localization::String szString = Localization::Lookup("LOC_OPERATION_HARVEST_YIELDS_RESOURCE_AMOUNT");
            szString << iAmount;
            szString << GameCore::Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield))->GetIconString();
            szString << GameCore::Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield))->GetName();
            GameCore::Reporting::AddString(*pkResults, 0xa3540d8d, szString);
        }
        Localization::String szString = Localization::Lookup("LOC_OPERATION_HARVEST_REMOVES_RESOURCE");
        szString << GameCore::Definitions::GetResourceDefinitions().At(
            static_cast<uint>(eResource))->GetName();
        GameCore::Reporting::AddString(*pkResults, 0xa3540d8d, szString);
    }

    bool bTechOkay = true;
    const GameCore::Definition::Resource_Harvest* const pkHarvest = pkResource->GetHarvests().At(0);
    const GameCore::Definition::Technology* const preReqTech = pkHarvest->GetPrereqTechReference();
    if (preReqTech) {
        const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(preReqTech->GetCollectionIndex());
        if (!kPlayer.GetTechs().HasTech(eTech)) {
            bTechOkay = false;
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_OPERATION_HARVEST_REQUIRES_TECH");
                szString << GameCore::Definitions::GetTechnologyDefinitions().At(
                    static_cast<uint>(eTech))->GetName();
                GameCore::Reporting::AddString(*pkResults, 0x87150719, szString);
            }
        }
    }
    return bTechOkay;
}

// Linux XP2 RVA 0x2bcbe60
bool GameCore::Map::Resource::Manager::CanUnitHarvestResource(
    const GameCore::Map::Plot::Instance* pkPlot, const GameCore::Unit::Instance* pkUnit,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType* pkResults) {
    if (!pkPlot) return false;
    if (!pkUnit) return false;
    if (pkPlot->GetOwner() != pkUnit->GetOwner()) return false;
    return CanPlayerHarvestResource(pkPlot, GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()),
        bIsExclusionTest, false, pkResults);
}

// Linux XP2 RVA 0x2bcbed0
bool GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance* pkPlot) {
    struct PotentialLocation {
        int iPlotIndex;
        int iScore;
    };

    GameCore::Map::Resource::Builder& kBuilder = GameCore::Context::Globals::EditMap()->GetResourceBuilder();
    std::vector<PotentialLocation> aLocations;
    for (uint iPlotLoop = 0; iPlotLoop < static_cast<uint>(GameCore::City::CityHexspace::GetNumPlots()); ++iPlotLoop) {
        if (iPlotLoop == 0) continue;
        const GameCore::Map::Plot::Instance* pkTargetPlot = GameCore::City::CityHexspace::GetPlotFromCenterLocation(
            pkPlot->GetLocation(), static_cast<int>(iPlotLoop));
        if (pkTargetPlot) {
            int iScore = ScorePlotForResourceMove(pkPlot, pkTargetPlot, iPlotLoop);
            if (iScore > 0) {
                PotentialLocation kLoc;
                kLoc.iPlotIndex = pkTargetPlot->GetIndex();
                kLoc.iScore = iScore;
                aLocations.push_back(kLoc);
            }
        }
    }

    if (aLocations.size() == 0u) {
        kBuilder.SetResourceType(pkPlot, GameCore::ResourceTypes::NO_RESOURCE, 0);
        return false;
    }
    ASL::StdLib::Sort::sort(aLocations.begin(), aLocations.end(), [](const PotentialLocation& lhs,
        const PotentialLocation& rhs) { return lhs.iScore > rhs.iScore; });
    GameCore::Map::Plot::Instance* pkTargetPlot = GameCore::Context::Globals::EditMap()->EditPlot(
        aLocations[0].iPlotIndex);
    kBuilder.SetResourceType(pkTargetPlot, pkPlot->GetResourceType(), pkPlot->GetResourceCount());
    kBuilder.SetResourceType(pkPlot, GameCore::ResourceTypes::NO_RESOURCE, 0);
    return true;
}

// Linux XP2 RVA 0x2bcc170
bool GameCore::Map::Resource::Manager::CanAccessResourceForProjectProduction(
    const GameCore::City::Instance& kProductionCity, GameCore::ResourceTypes eResource) {
    const GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(kProductionCity.GetOwner());
    if (kPlayer.GetResources().HasResource(eResource,
            GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED)) return true;
    return kPlayer.GetResources().HasResource(eResource,
        GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED);
}

// Linux XP2 RVA 0x2bcc450
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitPurchase(
    const GameCore::City::Instance& kProductionCity, GameCore::DomainTypes eProductionDomain,
    GameCore::ResourceTypes eResource, GameCore::City::Operations::ResultsType* pkResults) {
    const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(kProductionCity.GetOwner());
    GameCore::CivilizationLevelTypes eCivLevel = kPlayer.GetLevel();
    const GameCore::Definition::CivilizationLevel* const pCivLevelInfo =
        GameCore::Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(eCivLevel));
    if (pCivLevelInfo && pCivLevelInfo->IsIgnoresUnitStrategicResourceRequirements()) return true;

    int iResourceAmount = kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    iResourceAmount += kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, true);
    if (iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE()) return true;
    if (iResourceAmount > 0 && kPlayer.GetResources().IsFullAccessOneStrategic()) return true;
    if (iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT() &&
        kProductionCity.GetDistricts().HasDistrictOfMilitaryDomain(eProductionDomain)) return true;
    if (!pkResults) return false;

    const GameCore::Definition::Resource* const pResourceInfo =
        GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
    GameCore::DistrictTypes eRelevantDistrict = kPlayer.GetDistricts().GetMilitaryDomainDistrict(eProductionDomain);
    const GameCore::Definition::District* const pRelevantDistrictInfo =
        GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(eRelevantDistrict));
    if (!pResourceInfo || !pRelevantDistrictInfo) return false;

    Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_REQUIRES_RESOURCE_ACCESS");
    szString << pResourceInfo->GetName();
    szString << GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE();
    szString << GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT();
    szString << pRelevantDistrictInfo->GetName();
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::Encoding::ASCII> resourceIcon("[ICON_");
    resourceIcon.Append(pResourceInfo->GetTypeName());
    resourceIcon.AppendLiteral("]");
    szString << resourceIcon.c_str();
    GameCore::Reporting::AddString(*pkResults, 0x87150719, szString);
    return false;
}

// Linux XP2 RVA 0x2bcc6d0
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitUpgrade(
    GameCore::PlayerTypes eUnitOwner, GameCore::DomainTypes eUpgradeDomain, GameCore::ResourceTypes eResource) {
    const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(eUnitOwner);
    const GameCore::CivilizationLevelTypes eCivLevel = kPlayer.GetLevel();
    const GameCore::Definition::CivilizationLevel* const pCivLevelInfo =
        GameCore::Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(eCivLevel));
    if (pCivLevelInfo && pCivLevelInfo->IsIgnoresUnitStrategicResourceRequirements()) return true;
    int iResourceAmount = kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    iResourceAmount += kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, true);
    return iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING();
}

// Linux XP2 RVA 0x2bcc770
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitHealing(
    const GameCore::Player::Instance& kUnitOwner, GameCore::ResourceTypes eResource) {
    const GameCore::CivilizationLevelTypes eCivLevel = kUnitOwner.GetLevel();
    const GameCore::Definition::CivilizationLevel* const pCivLevelInfo =
        GameCore::Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(eCivLevel));
    if (pCivLevelInfo && pCivLevelInfo->IsIgnoresUnitStrategicResourceRequirements()) return true;
    int iResourceAmount = kUnitOwner.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    iResourceAmount += kUnitOwner.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, true);
    return iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_HEALING();
}

// Linux XP2 RVA 0x2bcc800
bool GameCore::Map::Resource::Manager::CanAccessResourceForAmenities(
    const GameCore::Player::Instance& kPlayer, GameCore::ResourceTypes eResource) {
    if (kPlayer.GetResources().HasResource(eResource,
            GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED) ||
        kPlayer.GetResources().HasResource(eResource,
            GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED)) {
        if (kPlayer.GetResources().IsBannedResource(eResource) == 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bcc040
int GameCore::Map::Resource::Manager::ScorePlotForResourceMove(
    GameCore::Map::Plot::Instance* pkOriginPlot, const GameCore::Map::Plot::Instance* pkTargetPlot, uint uiIndex) {
    GameCore::Map::Resource::Builder& kBuilder = GameCore::Context::Globals::EditMap()->GetResourceBuilder();
    const GameCore::ResourceTypes eResourceToMove = pkOriginPlot->GetResourceType();
    int iScore = 0;
    if (!kBuilder.CanHaveResource(pkTargetPlot, eResourceToMove, false)) return iScore;

    const int iDistance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
        pkOriginPlot->GetLocation(), pkTargetPlot->GetLocation());
    iScore = (3 - iDistance) * 400;
    if (pkOriginPlot->GetTerrainType() == pkTargetPlot->GetTerrainType()) iScore += 200;
    if (pkOriginPlot->GetFeatureType() == pkTargetPlot->GetFeatureType()) iScore += 100;
    if (pkOriginPlot->GetOwner() == pkTargetPlot->GetOwner()) iScore += 50;
    return iScore + uiIndex;
}

// Linux XP2 RVA 0x2bcc1d0
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitProduction(
    const GameCore::City::Instance& kProductionCity, GameCore::DomainTypes eProductionDomain,
    GameCore::ResourceTypes eResource, GameCore::City::Operations::ResultsType* pkResults) {
    const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(kProductionCity.GetOwner());
    GameCore::CivilizationLevelTypes eCivLevel = kPlayer.GetLevel();
    const GameCore::Definition::CivilizationLevel* const pCivLevelInfo =
        GameCore::Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(eCivLevel));
    if (pCivLevelInfo && pCivLevelInfo->IsIgnoresUnitStrategicResourceRequirements()) return true;

    int iResourceAmount = kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    iResourceAmount += kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, true);
    if (iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE()) return true;
    if (iResourceAmount > 0 && kPlayer.GetResources().IsFullAccessOneStrategic()) return true;
    if (iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT() &&
        kProductionCity.GetDistricts().HasDistrictOfMilitaryDomain(eProductionDomain)) return true;
    if (!pkResults) return false;

    const GameCore::Definition::Resource* const pResourceInfo =
        GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
    GameCore::DistrictTypes eRelevantDistrict = kPlayer.GetDistricts().GetMilitaryDomainDistrict(eProductionDomain);
    const GameCore::Definition::District* const pRelevantDistrictInfo =
        GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(eRelevantDistrict));
    if (!pResourceInfo || !pRelevantDistrictInfo) return false;

    Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_REQUIRES_RESOURCE_ACCESS");
    szString << pResourceInfo->GetName();
    szString << GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE();
    szString << GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT();
    szString << pRelevantDistrictInfo->GetName();
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::Encoding::ASCII> resourceIcon("[ICON_");
    resourceIcon.Append(pResourceInfo->GetTypeName());
    resourceIcon.AppendLiteral("]");
    szString << resourceIcon.c_str();
    GameCore::Reporting::AddString(*pkResults, 0x87150719, szString);
    return false;
}

// Linux XP2 RVA 0x2bcc860
bool GameCore::Map::Resource::Manager::HasResourceInTerritory(
    const GameCore::Player::Instance& kPlayer, GameCore::ResourceTypes eResource) {
    if (eResource == GameCore::ResourceTypes::NO_RESOURCE) return false;
    const GameCore::Player::Cities& kCityList = kPlayer.GetCities();
    for (const GameCore::City::Instance& city : kCityList) {
        if (city.GetResources().CountLocalResourceTypes(eResource, false) > 0) return true;
    }
    return false;
}

bool GameCore::Map::Resource::Manager::IsResourceVisible(GameCore::PlayerTypes ePlayer,
    GameCore::ResourceTypes eResource) {
    if (ePlayer == GameCore::PlayerTypes::NO_PLAYER) return eResource != GameCore::ResourceTypes::NO_RESOURCE;
    return IsResourceVisible(GameCore::Context::Globals::GetPlayer(ePlayer), eResource);
}

bool GameCore::Map::Resource::Manager::IsResourceVisible(const GameCore::Player::Instance& kPlayer,
    GameCore::ResourceTypes eResource) {
    return kPlayer.GetResources().IsResourceVisible(eResource);
}

GameCore::ResourceTypes GameCore::Map::Resource::Manager::GetVisibleResource(
    const GameCore::Player::Instance& kPlayer, GameCore::ResourceTypes eResource) {
    return kPlayer.GetResources().GetVisibleResource(eResource);
}
