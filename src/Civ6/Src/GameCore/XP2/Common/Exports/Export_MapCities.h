#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map { class CityContainer; }
namespace GameCore::Map { class CityContainer; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapCities.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class MapCities : public GameCore::Interfaces::IMapCities1 {
protected:
    const GameCore::Map::CityContainer * m_pkMapCities;
    const GameCore::Cache::Map::CityContainer * m_pkCacheMapCities;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8a910
    MapCities(const GameCore::Map::CityContainer * pkMapCities);
    // XP2 declaration 0x2c8a950
    MapCities(const GameCore::Cache::Map::CityContainer * pkMapCities);
    // XP2 declaration 0x2c8a990
    ~MapCities();
    // XP2 declaration 0x2c8a9a0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8aa10
    virtual const GameCore::Player::ComponentID GetCity(int iX, int iY) const;
    // XP2 declaration 0x2c8aa40
    virtual const GameCore::Player::ComponentID GetDistrict(int iX, int iY) const;
protected:
    // XP2 declaration 0x2c8aa00
    virtual void Destroy();
    // XP2 declaration 0x2c8aab0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8aac0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8a8f0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8a900
    static void * operator new(size_t bytes);
};

inline unsigned int MapCities::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapCities::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapCities::~MapCities() = default;
}
