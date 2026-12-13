#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::CityBuildings
namespace GameCore::Exports {
class CityBuildings : public GameCore::Interfaces::ICityBuildings1 {
public:
    // XP2 declaration 0x2c7ad10
    CityBuildings(GameCore::City::Buildings * pkBuildings);
    // XP2 declaration 0x2c7ad50
    CityBuildings(const GameCore::Cache::City::Buildings * pkBuildings);
    // XP2 declaration 0x2c7ad90
    ~CityBuildings();
    // XP2 declaration 0x2c7ada0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c7ae10
    virtual void FillCache(GameCore::CityBuildings::Reflection::Constants1 * pkData);  // virtual slot 2
    // XP2 declaration 0x2c7ae20
    virtual void FillCache(GameCore::CityBuildings::Reflection::Variants1 * pkData, bool bOnlyChanged);  // virtual slot 3
    // XP2 declaration 0x2c7ae30
    virtual uint GetBuildingLocationListSize() const;  // virtual slot 4
    // XP2 declaration 0x2c7ae60
    virtual uint GetBuildingLocationList(short * pkBuffer, uint uiBufferSize) const;  // virtual slot 5
    // XP2 declaration 0x2c7af20
    virtual uint GetWonderCount() const;  // virtual slot 6
    // XP2 declaration 0x2c7afb0
    virtual bool IsPillaged(GameCore::BuildingTypes eBuilding) const;  // virtual slot 7
    // XP2 declaration 0x2c7afd0
    virtual bool HasBuilding(GameCore::BuildingTypes eBuilding) const;  // virtual slot 8
    // XP2 declaration 0x2c7aff0
    virtual int GetBuildingLocation(GameCore::BuildingTypes eBuilding) const;  // virtual slot 9
protected:
    GameCore::City::Buildings * m_pkBuildings;  // offset 0x8
    const GameCore::Cache::City::Buildings * m_pkCacheBuildings;  // offset 0x10
    // XP2 declaration 0x2c7ae00
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c7b050
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b060
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7acf0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7ad00
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
