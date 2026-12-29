#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapRiverManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapTerrain.h"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapTerrainManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapRiverManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Feature_Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapFeatureManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapCityPlots.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapCityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeatureManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/CoordRange.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Plot.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapCities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapUnits.h"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Map.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapCities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlot.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMap.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapCities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapUnits.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlot.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89920
Map::Map(GameCore::Map::Instance * pkMap)
    : m_pkMap(pkMap), m_pkCacheMap(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c89960
Map::Map(const GameCore::Cache::Map::Instance * pkMap)
    : m_pkMap(nullptr), m_pkCacheMap(pkMap), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c89a10
void Map::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89900
void Map::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c89910
void * Map::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c899b0
void * Map::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMap1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMap1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8a760
void Map::FillCache(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const {
    if (m_pkMap) {
        GameCore::Cache::Map::Instance::Fill(m_pkMap, pkData, false);
        return;
    }
    m_pkCacheMap->Get(pkData, false);
}

// Linux XP2 RVA 0x2c8a720
void Map::FillCache(GameCore::Map::Reflection::Constants1 * pkData) const {
    if (m_pkMap) {
        GameCore::Cache::Map::Instance::Fill(m_pkMap, pkData);
        return;
    }
    m_pkCacheMap->Get(pkData);
}

// Linux XP2 RVA 0x2c8a740
void Map::FillCache(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const {
    if (m_pkMap) {
        GameCore::Cache::Map::Instance::Fill(m_pkMap, pkData, false);
        return;
    }
    m_pkCacheMap->Get(pkData, false);
}

// Linux XP2 RVA 0x2c8a150
GameCore::DirectionTypes Map::GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    if (m_pkMap) return m_pkMap->GetDirectionToPlot(kSource, kDest);
    return m_pkCacheMap->GetDirectionToPlot(kSource, kDest);
}

// Linux XP2 RVA 0x2c8a100
int Map::GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    if (m_pkMap) return m_pkMap->GetPlotDistance(kSource, kDest);
    return m_pkCacheMap->GetPlotDistance(kSource, kDest);
}

// Linux XP2 RVA 0x2c8a6f0
const GameCore::Map::ComponentIDFixedVector & Map::GetUnits(int iX, int iY, uint uiLayerID) const {
    return m_pkMap->GetUnits().GetUnits(iX, iY, uiLayerID);
}

// Linux XP2 RVA 0x2c8a4d0
int Map::GetPlotCount() const {
    if (m_pkMap) return m_pkMap->GetPlotCount();
    return m_pkCacheMap->GetPlotCount();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8a5b0
GameCore::Interfaces::IMapCities1 * Map::EditCities() {
    return new GameCore::Exports::MapCities(&m_pkMap->GetCities());
}

// Linux XP2 RVA 0x2c89e50
GameCore::Interfaces::IPlot1 * Map::EditPlot(int iX, int iY) {
    auto* plot = m_pkMap->EditPlot(iX, iY);
    if (plot) return new GameCore::Exports::Plot(plot);
    return nullptr;
}

// Linux XP2 RVA 0x2c89d60
GameCore::Interfaces::IPlot1 * Map::EditPlot(uint uiPlotIndex) {
    auto* plot = m_pkMap->EditPlot(uiPlotIndex);
    if (plot) return new GameCore::Exports::Plot(plot);
    return nullptr;
}

// Linux XP2 RVA 0x2c89f40
GameCore::Interfaces::IPlot1 * Map::EditPlot(const GameCore::PlotCoord & kLocation) {
    auto* plot = m_pkMap->EditPlot(kLocation);
    if (plot) return new GameCore::Exports::Plot(plot);
    return nullptr;
}

// Linux XP2 RVA 0x2c8a4f0
GameCore::Interfaces::IMapUnits1 * Map::EditUnits() {
    return new GameCore::Exports::MapUnits(&m_pkMap->GetUnits());
}

// Linux XP2 RVA 0x2c8a600
const GameCore::Interfaces::IMapCities1 * Map::GetCities() const {
    if (m_pkMap != nullptr) return new GameCore::Exports::MapCities(&m_pkMap->GetCities());
    return new GameCore::Exports::MapCities(&m_pkCacheMap->GetCities());
}

// Linux XP2 RVA 0x2c89fa0
const GameCore::Interfaces::IPlot1 * Map::GetPlot(const GameCore::PlotCoord & kLocation) const {
    if (m_pkMap) {
        auto* plot = m_pkMap->EditPlot(kLocation);
        if (plot) return new GameCore::Exports::Plot(plot);
        return nullptr;
    }
    auto* plot2 = m_pkCacheMap->GetPlot(kLocation);
    if (plot2) return new GameCore::Exports::Plot(plot2);
    return nullptr;
}

// Linux XP2 RVA 0x2c89eb0
const GameCore::Interfaces::IPlot1 * Map::GetPlot(int iX, int iY) const {
    if (m_pkMap) {
        auto* plot = m_pkMap->EditPlot(iX, iY);
        if (plot) return new GameCore::Exports::Plot(plot);
        return nullptr;
    }
    auto* plot2 = m_pkCacheMap->GetPlot(iX, iY);
    if (plot2) return new GameCore::Exports::Plot(plot2);
    return nullptr;
}

// Linux XP2 RVA 0x2c8a540
const GameCore::Interfaces::IMapUnits1 * Map::GetUnits() const {
    if (m_pkMap != nullptr) return new GameCore::Exports::MapUnits(&m_pkMap->GetUnits());
    return new GameCore::Exports::MapUnits(&m_pkCacheMap->GetUnits());
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8a030
GameCore::Interfaces::IPlot1 * Map::EditAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) {
    auto* plot = m_pkMap->EditPlot(m_pkMap->GetAdjacentPlotLocation(kLocation, eDirection));
    if (plot) return new GameCore::Exports::Plot(plot);
    return nullptr;
}

// Linux XP2 RVA 0x2c89a20
GameCore::Interfaces::ICvUnknown * Map::EditComponent(::Types::GUID guidInterface) {
    if (m_pkMap != nullptr) {
        if (guidInterface == GameCore::Interfaces::IMapTerrainManager1::GetInterfaceId()) return new GameCore::Exports::MapTerrainManager(&GameCore::Map::Terrain::Manager::Edit());
        if (guidInterface == GameCore::Interfaces::IMapRiverManager1::GetInterfaceId()) return new GameCore::Exports::MapRiverManager(&GameCore::Map::River::Manager::Edit());
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c8a670
const GameCore::Player::ComponentID Map::GetCity(int iX, int iY) const {
    return m_pkMap->GetCities().GetCity(iX, iY);
}

// Linux XP2 RVA 0x2c89ae0
const GameCore::Interfaces::ICvUnknown * Map::GetComponent(::Types::GUID guidInterface) const {
    if (m_pkMap != nullptr) {
        if (guidInterface == GameCore::Interfaces::IMapCityPlots1::GetInterfaceId()) return new GameCore::Exports::MapCityPlots(&m_pkMap->GetCityPlots());
        if (guidInterface == GameCore::Interfaces::IMapTerrainManager1::GetInterfaceId()) return new GameCore::Exports::MapTerrainManager(&GameCore::Map::Terrain::Manager::Edit());
        if (guidInterface == GameCore::Interfaces::IMapFeatureManager1::GetInterfaceId()) return new GameCore::Exports::MapFeatureManager(&GameCore::Map::Feature::Manager::Edit());
        if (guidInterface == GameCore::Interfaces::IMapRiverManager1::GetInterfaceId()) return new GameCore::Exports::MapRiverManager(&GameCore::Map::River::Manager::Edit());
        return nullptr;
    }
    if (m_pkCacheMap != nullptr) {
        if (guidInterface == GameCore::Interfaces::IMapCityPlots1::GetInterfaceId()) return new GameCore::Exports::MapCityPlots(&m_pkCacheMap->GetCityPlots());
        if (guidInterface == GameCore::Interfaces::IMapTerrainManager1::GetInterfaceId()) return new GameCore::Exports::MapTerrainManager(&GameCore::Cache::Map::Terrain::Manager::Edit());
        if (guidInterface == GameCore::Interfaces::IMapFeatureManager1::GetInterfaceId()) return new GameCore::Exports::MapFeatureManager(&GameCore::Cache::Map::Feature::Manager::Edit());
        if (guidInterface == GameCore::Interfaces::IMapRiverManager1::GetInterfaceId()) return new GameCore::Exports::MapRiverManager(&GameCore::Cache::Map::River::Manager::Edit());
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c8a6b0
const GameCore::Player::ComponentID Map::GetDistrict(int iX, int iY) const {
    return m_pkMap->GetCities().GetDistrict(iX, iY);
}

// Linux XP2 RVA 0x2c8a3a0
GameCore::PlotCoord Map::GetPlotCoord(int iIndex) const {
    if (m_pkMap) {
        if (iIndex >= 0 && m_pkMap->GetPlotCount() > iIndex) return GameCore::PlotCoord(iIndex % m_pkMap->GetGridWidth(), iIndex / m_pkMap->GetGridWidth());
        return GameCore::PlotCoord();
    }
    if (iIndex >= 0 && m_pkCacheMap->GetPlotCount() > iIndex) return GameCore::PlotCoord(iIndex % m_pkCacheMap->GetGridWidth(), iIndex / m_pkCacheMap->GetGridWidth());
    return GameCore::PlotCoord();
}

// Linux XP2 RVA 0x2c8a170
GameCore::PlotCoord Map::GetPlotCoord(int iPlotX, int iPlotY) const {
    if (m_pkMap) {
        const auto gridWidth = m_pkMap->GetGridWidth();
        const auto gridHeight = m_pkMap->GetGridHeight();
        const auto wrapX = m_pkMap->IsWrapX();
        const auto wrapY = m_pkMap->IsWrapY();
        const auto coordRange = GameCore::Map::CoordRange(iPlotX, gridWidth, wrapX);
        const auto coordRange2 = GameCore::Map::CoordRange(iPlotY, gridHeight, wrapY);
        if (coordRange >= 0 && coordRange2 < gridHeight && coordRange < gridWidth && coordRange2 >= 0) return GameCore::PlotCoord(coordRange, coordRange2);
        return GameCore::PlotCoord();
    }
    const auto gridWidth2 = m_pkCacheMap->GetGridWidth();
    const auto gridHeight2 = m_pkCacheMap->GetGridHeight();
    const auto wrapX2 = m_pkCacheMap->IsWrapX();
    const auto wrapY2 = m_pkCacheMap->IsWrapY();
    const auto coordRange3 = GameCore::Map::CoordRange(iPlotX, gridWidth2, wrapX2);
    const auto coordRange4 = GameCore::Map::CoordRange(iPlotY, gridHeight2, wrapY2);
    if (coordRange3 < 0 || coordRange4 >= gridHeight2) return GameCore::PlotCoord();
    if (coordRange3 < gridWidth2 && coordRange4 >= 0) return GameCore::PlotCoord(coordRange3, coordRange4);
    return GameCore::PlotCoord();
}

// Linux XP2 RVA 0x2c8a280
GameCore::PlotCoord Map::GetPlotCoord(const GameCore::PlotCoord & kLocation) const {
    if (m_pkMap) {
        const auto gridWidth = m_pkMap->GetGridWidth();
        const auto gridHeight = m_pkMap->GetGridHeight();
        const auto wrapX = m_pkMap->IsWrapX();
        const auto wrapY = m_pkMap->IsWrapY();
        const auto coordRange = GameCore::Map::CoordRange(kLocation.x, gridWidth, wrapX);
        const auto coordRange2 = GameCore::Map::CoordRange(kLocation.y, gridHeight, wrapY);
        if (coordRange >= 0 && coordRange2 < gridHeight && coordRange < gridWidth && coordRange2 >= 0) return GameCore::PlotCoord(coordRange, coordRange2);
        return GameCore::PlotCoord();
    }
    const auto gridWidth2 = m_pkCacheMap->GetGridWidth();
    const auto gridHeight2 = m_pkCacheMap->GetGridHeight();
    const auto wrapX2 = m_pkCacheMap->IsWrapX();
    const auto wrapY2 = m_pkCacheMap->IsWrapY();
    const auto coordRange3 = GameCore::Map::CoordRange(kLocation.x, gridWidth2, wrapX2);
    const auto coordRange4 = GameCore::Map::CoordRange(kLocation.y, gridHeight2, wrapY2);
    if (coordRange3 < 0 || coordRange4 >= gridHeight2) return GameCore::PlotCoord();
    if (coordRange3 < gridWidth2 && coordRange4 >= 0) return GameCore::PlotCoord(coordRange3, coordRange4);
    return GameCore::PlotCoord();
}

// Linux XP2 RVA 0x2c8a440
uint32 Map::GetPlotIndex(GameCore::PlotCoord kCoord) const {
    if (m_pkMap != nullptr) {
        kCoord = GetPlotCoord(kCoord);
        if (kCoord.IsValid()) return (m_pkMap->GetGridWidth() * kCoord.y) + kCoord.x;
        return 0;
    }
    kCoord = GetPlotCoord(kCoord);
    if (kCoord.IsValid()) return (m_pkCacheMap->GetGridWidth() * kCoord.y) + kCoord.x;
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89dc0
const GameCore::Interfaces::IPlot1 * Map::GetPlot(uint uiPlotIndex) const {
    if (m_pkMap) {
        auto* plot = m_pkMap->GetPlot(uiPlotIndex);
        if (plot) return new GameCore::Exports::Plot(const_cast<GameCore::Map::Plot::Instance *>(plot));
        return nullptr;
    }
    auto* plot2 = m_pkCacheMap->GetPlot(uiPlotIndex);
    if (plot2) return new GameCore::Exports::Plot(plot2);
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8a0a0
const GameCore::Interfaces::IPlot1 * Map::GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    GameCore::PlotCoord plotCoord;
    return GetPlot((m_pkMap != nullptr ? m_pkMap->GetAdjacentPlotLocation(kLocation, eDirection) : m_pkCacheMap->GetAdjacentPlotLocation(kLocation, eDirection)));
}

// Linux XP2 RVA 0x2c8a120
GameCore::PlotCoord Map::GetAdjacentPlotLocation(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    return (m_pkMap != nullptr ? m_pkMap->GetAdjacentPlotLocation(kLocation, eDirection) : m_pkCacheMap->GetAdjacentPlotLocation(kLocation, eDirection));
}

} // namespace GameCore::Exports
