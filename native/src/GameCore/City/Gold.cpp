#include "GameCore/City/Gold.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x2889700
const GameCore::City::Instance & Gold::GetCity() const {
    return *m_pCity;
}

} // namespace GameCore::City

#include "Types/Vector.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Religion.hpp"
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
#include "GameCore/HashID.hpp"
#include "GameCore/PlotCoord.hpp"

// Linux XP2 RVA 0x2887bb0
void GameCore::City::Gold::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x2887a00
Gold::~Gold() = default;

// Linux XP2 RVA 0x2b9c870
int Gold::GetSiphonedGold() const {
    return m_iSiphonedGold;
}

// Linux XP2 RVA 0x2b9c880
void Gold::ChangeSiphonedGold(int iDelta) {
    m_iSiphonedGold += iDelta;
}

// Linux XP2 RVA 0x2423020
void Gold::ChangeUnitCostModifier(GameCore::UnitTypes eUnit, int iDelta) {
    m_aiUnitCostModifier[int(eUnit)] += iDelta;
}

// Linux XP2 RVA 0x2889710
int Gold::GetUnitCostModifier(GameCore::UnitTypes eUnit) const {
    return m_aiUnitCostModifier[int(eUnit)];
}

// Linux XP2 RVA 0x241feb0
void Gold::ChangeBuildingCostModifier(GameCore::BuildingTypes eBuilding, int iDelta) {
    m_aiBuildingCostModifier[int(eBuilding)] += iDelta;
}

// Linux XP2 RVA 0x2889740
int Gold::GetBuildingCostModifier(GameCore::BuildingTypes eBuilding) const {
    return m_aiBuildingCostModifier[int(eBuilding)];
}

// Linux XP2 RVA 0x242ae40
void Gold::ChangeDistrictCostModifier(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_aiDistrictCostModifier[int(eDistrict)] += iDelta;
}

// Linux XP2 RVA 0x2889770
int Gold::GetDistrictCostModifier(GameCore::DistrictTypes eDistrict) const {
    return m_aiDistrictCostModifier[int(eDistrict)];
}

// Linux XP2 RVA 0x2422180
void Gold::ChangePlotCostModifier(int iDelta) {
    m_iPlotCostModifier += iDelta;
}

// Linux XP2 RVA 0x242cad0
void Gold::ChangePlotCostTerrainModifier(GameCore::TerrainTypes eTerrain, int iDelta) {
    m_aiPlotCostTerrainModifier[int(eTerrain)] += iDelta;
}

// Linux XP2 RVA 0x2428500
void Gold::SetCanPurchaseDistricts(bool bEnabled) {
    m_bCanPurchaseDistricts = bEnabled;
}

// Linux XP2 RVA 0x2705c40
bool Gold::CanPurchaseDistricts() const {
    return m_bCanPurchaseDistricts;
}

// Linux XP2 RVA 0x2428540
void Gold::ChangeGoldFromCitizens(int iDelta) {
    m_iGoldFromCitizens += iDelta;
}

// Linux XP2 RVA 0x2888410
bool Gold::IsUnitFaithPurchaseEnabled(GameCore::UnitTypes unitType) const {
    if (unitType == UnitTypes::NO_UNIT) return false;
    const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(unitType));
    const int index = static_cast<int>(definition->GetCollectionIndex());
    return m_aiUnitFaithPurchaseEnabled[index] > 0;
}

// Linux XP2 RVA 0x2888460
bool Gold::IsBuildingFaithPurchaseEnabled(GameCore::BuildingTypes buildingType) const {
    if (buildingType == BuildingTypes::NO_BUILDING) return false;
    const auto* definition = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(buildingType));
    const int index = static_cast<int>(definition->GetCollectionIndex());
    return m_aiBuildingFaithPurchaseEnabled[index] > 0;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28897c0
int GameCore::City::Gold::GetPlotCostModifier() const { return m_iPlotCostModifier; }

namespace GameCore::City {

// Linux XP2 RVA 0x2888220
void Gold::SetBuildingFaithPurchaseByDistrict(GameCore::DistrictTypes eDistrict, bool bNewValue) {
    for (const auto* building : Definitions::GetBuildingDefinitions()) {
        const auto* district = building->GetPrereqDistrictReference();
        if (district && district->GetCollectionIndex() == uint(eDistrict)) {
            int& count = m_aiBuildingFaithPurchaseEnabled[building->GetCollectionIndex()];
            if (bNewValue) ++count;
            else --count;
        }
    }
}

} // namespace GameCore::City
