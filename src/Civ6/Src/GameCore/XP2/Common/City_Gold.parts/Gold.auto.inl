#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
