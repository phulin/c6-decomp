#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map { class CityPlots; }
namespace GameCore::Map { class CityPlots; }
namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapCityPlots.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class MapCityPlots : public GameCore::Interfaces::IMapCityPlots1 {
protected:
    const GameCore::Map::CityPlots * m_pkMapCityPlots;
    const GameCore::Cache::Map::CityPlots * m_pkCacheMapCityPlots;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8ab00
    MapCityPlots(const GameCore::Map::CityPlots * pkMapCityPlots);
    // XP2 declaration 0x2c8ab40
    MapCityPlots(const GameCore::Cache::Map::CityPlots * pkMapCityPlots);
    // XP2 declaration 0x2c8ab80
    ~MapCityPlots();
    // XP2 declaration 0x2c8ab90
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8ac00
    virtual GameCore::Player::CityID GetWorkingCityID(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c8ac60
    virtual GameCore::Player::CityID GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c8acc0
    virtual uint GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Interfaces::IMapCityPlots1::CityPlotArray & kOutput) const;
protected:
    // XP2 declaration 0x2c8abf0
    virtual void Destroy();
    // XP2 declaration 0x2c8ad10
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8ad20
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8aae0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8aaf0
    static void * operator new(size_t bytes);
};

inline unsigned int MapCityPlots::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapCityPlots::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapCityPlots::~MapCityPlots() = default;
}
