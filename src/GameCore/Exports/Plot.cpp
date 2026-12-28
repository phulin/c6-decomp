#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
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
#include "au/GameCore/Exports/Plot.cpp.h"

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
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91f60
void Plot::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c91f70
void * Plot::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c92010
void * Plot::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlot1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlot1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
Plot::~Plot() = default;
}
