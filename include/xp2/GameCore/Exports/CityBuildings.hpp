#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICityBuildings1.hpp"

namespace xp2::GameCore::Exports {

class CityBuildings : public GameCore::Interfaces::ICityBuildings1 {
public:
    // XP2 declaration 0x2c7acf0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7ad00
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7ad10
    CityBuildings(GameCore::City::Buildings * pkBuildings);
    // XP2 declaration 0x2c7ad50
    CityBuildings(const GameCore::Cache::City::Buildings * pkBuildings);
    // XP2 declaration 0x2c7ad90
    ~CityBuildings();
    // XP2 declaration 0x2c7ada0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c7ae00
    virtual void Destroy();
public:
    // XP2 declaration 0x2c7ae10
    // DWARF: virtual void FillCache(GameCore::CityBuildings::Reflection::Constants1 * pkData);
    virtual void FillCache(xp2::Type<"GameCore::CityBuildings::Reflection::Constants1"> * pkData);
    // XP2 declaration 0x2c7ae20
    // DWARF: virtual void FillCache(GameCore::CityBuildings::Reflection::Variants1 * pkData, bool bOnlyChanged);
    virtual void FillCache(xp2::Type<"GameCore::CityBuildings::Reflection::Variants1"> * pkData, bool bOnlyChanged);
    // XP2 declaration 0x2c7ae30
    virtual unsigned int GetBuildingLocationListSize() const;
    // XP2 declaration 0x2c7ae60
    virtual unsigned int GetBuildingLocationList(short * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c7af20
    virtual unsigned int GetWonderCount() const;
    // XP2 declaration 0x2c7afb0
    virtual bool IsPillaged(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2c7afd0
    virtual bool HasBuilding(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2c7aff0
    virtual int GetBuildingLocation(GameCore::BuildingTypes eBuilding) const;
protected:
    // XP2 declaration 0x2c7b050
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b060
    unsigned int DecrementReference();
private:
    GameCore::City::Buildings * m_pkBuildings;  // 0x8
    const GameCore::Cache::City::Buildings * m_pkCacheBuildings;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
