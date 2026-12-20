#include "GameCore/Exports/Plot.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Interfaces/IFeatureLayout1.hpp"
#include "GameCore/Interfaces/IMapFeature1.hpp"
#include "GameCore/Interfaces/IMapImprovement1.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/Plot/Reflection/Constants1.hpp"
#include "GameCore/Map/Plot/Reflection/TerrainVis1.hpp"
#include "GameCore/Map/Plot/Reflection/Variants1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "lua_State.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91f80
Plot::Plot(GameCore::Map::Plot::Instance * pkPlot)
    : m_pkPlot(pkPlot), m_pkCachePlot(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91fc0
Plot::Plot(const GameCore::Cache::Map::Plot::Instance * pkPlot)
    : m_pkPlot(nullptr), m_pkCachePlot(pkPlot), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c92070
void Plot::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c929b0
unsigned int Plot::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c929c0
unsigned int Plot::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
