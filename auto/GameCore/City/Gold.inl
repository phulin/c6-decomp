#pragma once
#include "GameCore/City/Gold.hpp"
#include "GameCore/Game/BuyPlotRange.inl"
#include "GameCore/ParentPtr.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DistrictHolyCity.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/BuildQueue.inl"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/District/Instance.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/PlotCoord.hpp"
namespace GameCore::City {
inline int Gold::GetSiphonedGold() const {
    return m_iSiphonedGold;
}
}
namespace GameCore::City {
inline void Gold::ChangeSiphonedGold(int iDelta) {
    m_iSiphonedGold += iDelta;
}
}
namespace GameCore::City {
inline void Gold::ChangeUnitCostModifier(GameCore::UnitTypes eUnit, int iDelta) {
    m_aiUnitCostModifier[int(eUnit)] += iDelta;
}
}
namespace GameCore::City {
inline void Gold::ChangeBuildingCostModifier(GameCore::BuildingTypes eBuilding, int iDelta) {
    m_aiBuildingCostModifier[int(eBuilding)] += iDelta;
}
}
namespace GameCore::City {
inline void Gold::ChangeDistrictCostModifier(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_aiDistrictCostModifier[int(eDistrict)] += iDelta;
}
}
namespace GameCore::City {
inline void Gold::ChangePlotCostModifier(int iDelta) {
    m_iPlotCostModifier += iDelta;
}
}
namespace GameCore::City {
inline void Gold::ChangePlotCostTerrainModifier(GameCore::TerrainTypes eTerrain, int iDelta) {
    m_aiPlotCostTerrainModifier[int(eTerrain)] += iDelta;
}
}
namespace GameCore::City {
inline void Gold::SetCanPurchaseDistricts(bool bEnabled) {
    m_bCanPurchaseDistricts = bEnabled;
}
}
namespace GameCore::City {
inline bool Gold::CanPurchaseDistricts() const {
    return m_bCanPurchaseDistricts;
}
}
namespace GameCore::City {
inline void Gold::ChangeGoldFromCitizens(int iDelta) {
    m_iGoldFromCitizens += iDelta;
}
}
namespace GameCore::City {
inline void Gold::SetUnitFaithPurchaseEnabled(GameCore::UnitTypes unitType, bool bNewValue) {
    if (unitType == GameCore::UnitTypes::NO_UNIT) return;
    const auto* unit = Definitions::GetUnitDefinitions().Find(static_cast<uint>(unitType));
    const int index = static_cast<int>(unit->GetCollectionIndex());
    int& count = m_aiUnitFaithPurchaseEnabled[index];
    int value = count;
    if (bNewValue) value += 1;
    else value -= 1;
    count = value;
}
}
namespace GameCore::City {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Gold::SetBuildingFaithPurchaseEnabled(GameCore::BuildingTypes buildingType, bool bNewValue) {
    if (buildingType == GameCore::BuildingTypes::NO_BUILDING) return;
    const auto* building = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(buildingType));
    const int index = static_cast<int>(building->GetCollectionIndex());
    int& count = m_aiBuildingFaithPurchaseEnabled[index];
    int value = count;
    if (bNewValue) value += 1;
    else value -= 1;
    count = value;
}
}
namespace GameCore::City {
inline const GameCore::City::Instance & Gold::GetCity() const {
    return *m_pCity;
}
}
inline void GameCore::City::Gold::DoFoundCity() {
}
namespace GameCore::City {
inline int Gold::GetUnitCostModifier(GameCore::UnitTypes eUnit) const {
    return m_aiUnitCostModifier[int(eUnit)];
}
}
namespace GameCore::City {
inline int Gold::GetBuildingCostModifier(GameCore::BuildingTypes eBuilding) const {
    return m_aiBuildingCostModifier[int(eBuilding)];
}
}
namespace GameCore::City {
inline int Gold::GetDistrictCostModifier(GameCore::DistrictTypes eDistrict) const {
    return m_aiDistrictCostModifier[int(eDistrict)];
}
}
inline int GameCore::City::Gold::GetPlotCostModifier() const { return m_iPlotCostModifier; }
namespace GameCore::City {
inline int Gold::GetPlotCostTerrainModifier(GameCore::TerrainTypes eTerrain) const {
    return m_aiPlotCostTerrainModifier[static_cast<std::uint64_t>(eTerrain)];
}
}
namespace GameCore::City {
inline AutoVariableString Gold::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_iPlotCostModifier=%i", m_iPlotCostModifier);
    return text;
}
}
namespace GameCore::City {
inline bool Gold::IsUnitFaithPurchaseEnabled(GameCore::UnitTypes unitType) const {
    if (unitType == UnitTypes::NO_UNIT) return false;
    const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(unitType));
    const int index = static_cast<int>(definition->GetCollectionIndex());
    return m_aiUnitFaithPurchaseEnabled[index] > 0;
}
}
namespace GameCore::City {
inline bool Gold::IsBuildingFaithPurchaseEnabled(GameCore::BuildingTypes buildingType) const {
    if (buildingType == BuildingTypes::NO_BUILDING) return false;
    const auto* definition = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(buildingType));
    const int index = static_cast<int>(definition->GetCollectionIndex());
    return m_aiBuildingFaithPurchaseEnabled[index] > 0;
}
}
