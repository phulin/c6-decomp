#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/Map.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Interfaces/IMapCities1.hpp"
#include "GameCore/Interfaces/IPlot1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Reflection/Constants1.hpp"
#include "GameCore/Map/Reflection/Counts1.hpp"
#include "GameCore/Map/Reflection/Resources1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Exports/Map.cpp.h"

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

// Linux XP2 RVA 0x2c8a7c0
unsigned int Map::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8a7d0
unsigned int Map::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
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
Map::~Map() = default;
}
