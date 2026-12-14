#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IMapCities1.hpp"

namespace xp2::GameCore::Exports {

class MapCities : public GameCore::Interfaces::IMapCities1 {
public:
    // XP2 declaration 0x2c8a8f0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8a900
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8a910
    MapCities(const GameCore::Map::CityContainer * pkMapCities);
    // XP2 declaration 0x2c8a950
    MapCities(const GameCore::Cache::Map::CityContainer * pkMapCities);
    // XP2 declaration 0x2c8a990
    ~MapCities();
    // XP2 declaration 0x2c8a9a0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8aa00
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8aa10
    virtual const GameCore::Player::ComponentID GetCity(int iX, int iY) const;
    // XP2 declaration 0x2c8aa40
    virtual const GameCore::Player::ComponentID GetDistrict(int iX, int iY) const;
protected:
    // XP2 declaration 0x2c8aab0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8aac0
    unsigned int DecrementReference();
private:
    const GameCore::Map::CityContainer * m_pkMapCities;  // 0x8
    const GameCore::Cache::Map::CityContainer * m_pkCacheMapCities;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
