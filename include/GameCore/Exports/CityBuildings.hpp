#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICityBuildings1.hpp"

namespace GameCore::Exports {

class CityBuildings : public GameCore::Interfaces::ICityBuildings1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    CityBuildings(GameCore::City::Buildings * pkBuildings);
    CityBuildings(const GameCore::Cache::City::Buildings * pkBuildings);
    ~CityBuildings();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c7ae10
    // DWARF: virtual void FillCache(GameCore::CityBuildings::Reflection::Constants1 * pkData);
    void FillCache(xp2::Type<"GameCore::CityBuildings::Reflection::Constants1"> * pkData) override;
    // XP2 declaration 0x2c7ae20
    // DWARF: virtual void FillCache(GameCore::CityBuildings::Reflection::Variants1 * pkData, bool bOnlyChanged);
    void FillCache(xp2::Type<"GameCore::CityBuildings::Reflection::Variants1"> * pkData, bool bOnlyChanged) override;
    // XP2 declaration 0x2c7ae30
    unsigned int GetBuildingLocationListSize() const override;
    // XP2 declaration 0x2c7ae60
    unsigned int GetBuildingLocationList(short * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c7af20
    unsigned int GetWonderCount() const override;
    // XP2 declaration 0x2c7afb0
    bool IsPillaged(GameCore::BuildingTypes eBuilding) const override;
    // XP2 declaration 0x2c7afd0
    bool HasBuilding(GameCore::BuildingTypes eBuilding) const override;
    // XP2 declaration 0x2c7aff0
    int GetBuildingLocation(GameCore::BuildingTypes eBuilding) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::City::Buildings * m_pkBuildings;  // 0x8
    const GameCore::Cache::City::Buildings * m_pkCacheBuildings;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
