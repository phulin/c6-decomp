#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::City { class Instance; }
namespace GameCore { class HashID; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::City { class Gold; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Gold &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Gold &);
}

namespace GameCore::City {

class Gold {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Gold &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Gold &);
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiUnitCostModifier;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiBuildingCostModifier;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiUnitFaithPurchaseEnabled;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiBuildingFaithPurchaseEnabled;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiDistrictCostModifier;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiPlotCostTerrainModifier;
    int m_iPlotCostModifier;
    int m_iSiphonedGold;
    bool m_bCanPurchaseDistricts;
    int m_iGoldFromCitizens;
public:
    // XP2 declaration 0x2887930
    Gold();
    // XP2 declaration 0x2887a00
    ~Gold();
    // XP2 declaration 0x2887a50
    void Initialize(GameCore::City::Instance * pCity);
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x2889700
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x2887bb0
    void DoFoundCity();
    // XP2 declaration 0x2b9c870
    int GetSiphonedGold() const;
    // XP2 declaration 0x2b9c880
    void ChangeSiphonedGold(int iDelta);
    // XP2 declaration 0x2887bc0
    int GetUnitPurchaseCost(GameCore::YieldTypes ePurchaseYield, GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eFormation) const;
    // XP2 declaration 0x2887e30
    int GetBuildingPurchaseCost(GameCore::YieldTypes ePurchaseYield, GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2887ff0
    int GetDistrictPurchaseCost(GameCore::YieldTypes ePurchaseYield, GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x28887b0
    int GetPurchaseCostByHash(GameCore::YieldTypes ePurchaseYield, GameCore::HashID itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    void SetUnitCostModifier(GameCore::UnitTypes, int);
    // XP2 declaration 0x2423020
    void ChangeUnitCostModifier(GameCore::UnitTypes eUnit, int iDelta);
    // XP2 declaration 0x2889710
    int GetUnitCostModifier(GameCore::UnitTypes eUnit) const;
    void SetBuildingCostModifier(GameCore::BuildingTypes, int);
    // XP2 declaration 0x241feb0
    void ChangeBuildingCostModifier(GameCore::BuildingTypes eBuilding, int iDelta);
    // XP2 declaration 0x2889740
    int GetBuildingCostModifier(GameCore::BuildingTypes eBuilding) const;
    void SetDistrictCostModifier(GameCore::DistrictTypes, int);
    // XP2 declaration 0x242ae40
    void ChangeDistrictCostModifier(GameCore::DistrictTypes eDistrict, int iDelta);
    // XP2 declaration 0x2889770
    int GetDistrictCostModifier(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2888360
    bool IsUnitFaithPurchaseEnabled(GameCore::HashID itemHash) const;
    // XP2 declaration 0x2888410
    bool IsUnitFaithPurchaseEnabled(GameCore::UnitTypes unitType) const;
    // XP2 declaration 0x2887fa0
    void SetUnitFaithPurchaseEnabled(GameCore::UnitTypes unitType, bool bNewValue);
    // XP2 declaration 0x2888100
    void SetUnitFaithPurchaseByTag(std::string & kTag, bool bNewValue);
    // XP2 declaration 0x28882b0
    bool IsBuildingFaithPurchaseEnabled(GameCore::HashID itemHash) const;
    // XP2 declaration 0x2888460
    bool IsBuildingFaithPurchaseEnabled(GameCore::BuildingTypes buildingType) const;
    // XP2 declaration 0x28881d0
    void SetBuildingFaithPurchaseEnabled(GameCore::BuildingTypes buildingType, bool bNewValue);
    // XP2 declaration 0x2888220
    void SetBuildingFaithPurchaseByDistrict(GameCore::DistrictTypes eDistrict, bool bNewValue);
    // XP2 declaration 0x28884b0
    int GetPlotPurchaseCost(GameCore::PlotCoord kCoord, bool ignoreAdjacency) const;
    void SetPlotCostModifier(int);
    // XP2 declaration 0x2422180
    void ChangePlotCostModifier(int iDelta);
    // XP2 declaration 0x28897c0
    int GetPlotCostModifier() const;
    // XP2 declaration 0x242cad0
    void ChangePlotCostTerrainModifier(GameCore::TerrainTypes eTerrain, int iDelta);
    // XP2 declaration 0x28897d0
    int GetPlotCostTerrainModifier(GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x2888930
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > GetPurchasablePlots() const;
    // XP2 declaration 0x2888a90
    bool CanPurchasePlots(GameCore::City::Commands::ResultsType * pkResults) const;
    // XP2 declaration 0x2888bb0
    bool CanPlaceUnit(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2888fc0
    bool CanPlaceUnitByHash(GameCore::HashID hID) const;
    // XP2 declaration 0x2888e90
    bool CanPlaceAtLocation(GameCore::UnitTypes eUnit, const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2428500
    void SetCanPurchaseDistricts(bool bEnabled);
    // XP2 declaration 0x2705c40
    bool CanPurchaseDistricts() const;
    // XP2 declaration 0x2428540
    void ChangeGoldFromCitizens(int iDelta);
    // XP2 declaration 0x2889060
    GameCore::FixedPoint GetGoldFromCitizens() const;
    // XP2 declaration 0x28890c0
    AutoVariableString toString() const;
};

} // namespace GameCore::City

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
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
