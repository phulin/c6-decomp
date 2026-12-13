#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::MapCities
namespace GameCore::Exports {
class MapCities : public GameCore::Interfaces::IMapCities1 {
public:
    // XP2 declaration 0x2c8a910
    MapCities(const GameCore::Map::CityContainer * pkMapCities);
    // XP2 declaration 0x2c8a950
    MapCities(const GameCore::Cache::Map::CityContainer * pkMapCities);
    // XP2 declaration 0x2c8a990
    ~MapCities();
    // XP2 declaration 0x2c8a9a0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8aa10
    virtual const GameCore::Player::ComponentID GetCity(int iX, int iY) const;  // virtual slot 2
    // XP2 declaration 0x2c8aa40
    virtual const GameCore::Player::ComponentID GetDistrict(int iX, int iY) const;  // virtual slot 3
protected:
    const GameCore::Map::CityContainer * m_pkMapCities;  // offset 0x8
    const GameCore::Cache::Map::CityContainer * m_pkCacheMapCities;  // offset 0x10
    // XP2 declaration 0x2c8aa00
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8aab0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8aac0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8a8f0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8a900
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
