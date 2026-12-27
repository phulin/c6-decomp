#pragma once
#include "GameCore/City/Gold.hpp"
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
