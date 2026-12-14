#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IMapCities1.hpp"

namespace GameCore::Exports {

class MapCities : public GameCore::Interfaces::IMapCities1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    MapCities(const GameCore::Map::CityContainer * pkMapCities);
    MapCities(const GameCore::Cache::Map::CityContainer * pkMapCities);
    ~MapCities();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8aa10
    const GameCore::Player::ComponentID GetCity(int iX, int iY) const override;
    // XP2 declaration 0x2c8aa40
    const GameCore::Player::ComponentID GetDistrict(int iX, int iY) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    const GameCore::Map::CityContainer * m_pkMapCities;  // 0x8
    const GameCore::Cache::Map::CityContainer * m_pkCacheMapCities;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
