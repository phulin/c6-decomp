#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICityDistricts1.hpp"

namespace xp2::GameCore::Exports {

class CityDistricts : public GameCore::Interfaces::ICityDistricts1 {
public:
    // XP2 declaration 0x2c7b770
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b780
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7b790
    CityDistricts(GameCore::City::Districts * pkCityDistricts);
    // XP2 declaration 0x2c7b7d0
    CityDistricts(const GameCore::Cache::City::Districts * pkCityDistricts);
    // XP2 declaration 0x2c7b810
    ~CityDistricts();
    // XP2 declaration 0x2c7b820
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c7b880
    virtual void Destroy();
public:
    // XP2 declaration 0x2c7b890
    virtual bool HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const;
    // XP2 declaration 0x2c7b8c0
    virtual int GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const;
    // XP2 declaration 0x2c7b900
    virtual GameCore::DistrictTypes GetDistrictAt(int plotid, bool bMustBeComplete) const;
    // XP2 declaration 0x2c7b980
    // DWARF: virtual void FillCache(GameCore::CityDistricts::Reflection::Constants1 * pkData);
    virtual void FillCache(xp2::Type<"GameCore::CityDistricts::Reflection::Constants1"> * pkData);
    // XP2 declaration 0x2c7b990
    // DWARF: virtual void FillCache(GameCore::CityDistricts::Reflection::Variants1 * pkData, bool bOnlyChanged);
    virtual void FillCache(xp2::Type<"GameCore::CityDistricts::Reflection::Variants1"> * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c7b9e0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b9f0
    unsigned int DecrementReference();
private:
    GameCore::City::Districts * m_pkCityDistricts;  // 0x8
    const GameCore::Cache::City::Districts * m_pkCacheCityDistricts;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
