#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::CityDistricts
namespace GameCore::Exports {
class CityDistricts : public GameCore::Interfaces::ICityDistricts1 {
public:
    // XP2 declaration 0x2c7b790
    CityDistricts(GameCore::City::Districts * pkCityDistricts);
    // XP2 declaration 0x2c7b7d0
    CityDistricts(const GameCore::Cache::City::Districts * pkCityDistricts);
    // XP2 declaration 0x2c7b810
    ~CityDistricts();
    // XP2 declaration 0x2c7b820
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c7b890
    virtual bool HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const;  // virtual slot 2
    // XP2 declaration 0x2c7b8c0
    virtual int GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const;  // virtual slot 3
    // XP2 declaration 0x2c7b900
    virtual GameCore::DistrictTypes GetDistrictAt(int plotid, bool bMustBeComplete) const;  // virtual slot 4
    // XP2 declaration 0x2c7b980
    virtual void FillCache(GameCore::CityDistricts::Reflection::Constants1 * pkData);  // virtual slot 5
    // XP2 declaration 0x2c7b990
    virtual void FillCache(GameCore::CityDistricts::Reflection::Variants1 * pkData, bool bOnlyChanged);  // virtual slot 6
protected:
    GameCore::City::Districts * m_pkCityDistricts;  // offset 0x8
    const GameCore::Cache::City::Districts * m_pkCacheCityDistricts;  // offset 0x10
    // XP2 declaration 0x2c7b880
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c7b9e0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b9f0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7b770
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b780
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
