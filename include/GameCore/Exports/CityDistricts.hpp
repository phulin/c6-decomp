#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICityDistricts1.hpp"

namespace GameCore::Exports {

class CityDistricts : public GameCore::Interfaces::ICityDistricts1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    CityDistricts(GameCore::City::Districts * pkCityDistricts);
    CityDistricts(const GameCore::Cache::City::Districts * pkCityDistricts);
    ~CityDistricts();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c7b890
    bool HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const override;
    // XP2 declaration 0x2c7b8c0
    int GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const override;
    // XP2 declaration 0x2c7b900
    GameCore::DistrictTypes GetDistrictAt(int plotid, bool bMustBeComplete) const override;
    // XP2 declaration 0x2c7b980
    // DWARF: virtual void FillCache(GameCore::CityDistricts::Reflection::Constants1 * pkData);
    void FillCache(xp2::Type<"GameCore::CityDistricts::Reflection::Constants1"> * pkData) override;
    // XP2 declaration 0x2c7b990
    // DWARF: virtual void FillCache(GameCore::CityDistricts::Reflection::Variants1 * pkData, bool bOnlyChanged);
    void FillCache(xp2::Type<"GameCore::CityDistricts::Reflection::Variants1"> * pkData, bool bOnlyChanged) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::City::Districts * m_pkCityDistricts;  // 0x8
    const GameCore::Cache::City::Districts * m_pkCacheCityDistricts;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
