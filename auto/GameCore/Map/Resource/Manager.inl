#pragma once
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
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
#include "GameCore/Definition/HarvestPrerequisite.inl"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "String/BasicT.hpp"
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
