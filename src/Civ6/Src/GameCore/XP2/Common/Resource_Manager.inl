#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
inline int GameCore::Map::Resource::Manager::ScorePlotForResourceMove(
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/HarvestPrerequisite.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
inline bool GameCore::Map::Resource::Manager::IsResourceVisible(GameCore::PlayerTypes ePlayer,
    GameCore::ResourceTypes eResource) {
    if (ePlayer == GameCore::PlayerTypes::NO_PLAYER) return eResource != GameCore::ResourceTypes::NO_RESOURCE;
    return IsResourceVisible(GameCore::Context::Globals::GetPlayer(ePlayer), eResource);
}
inline bool GameCore::Map::Resource::Manager::IsResourceVisible(const GameCore::Player::Instance& kPlayer,
    GameCore::ResourceTypes eResource) {
    return kPlayer.GetResources().IsResourceVisible(eResource);
}
inline bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitProduction(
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
inline bool GameCore::Map::Resource::Manager::HasResourceInTerritory(
    const GameCore::Player::Instance& kPlayer, GameCore::ResourceTypes eResource) {
    if (eResource == GameCore::ResourceTypes::NO_RESOURCE) return false;
    const GameCore::Player::Cities& kCityList = kPlayer.GetCities();
    for (const GameCore::City::Instance& city : kCityList) {
        if (city.GetResources().CountLocalResourceTypes(eResource, false) > 0) return true;
    }
    return false;
}
inline GameCore::ResourceTypes GameCore::Map::Resource::Manager::GetVisibleResource(
    const GameCore::Player::Instance& kPlayer, GameCore::ResourceTypes eResource) {
    return kPlayer.GetResources().GetVisibleResource(eResource);
}
