#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICityDistricts1
namespace GameCore::Interfaces {
class ICityDistricts1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b9a0
    ICityDistricts1();
    // XP2 declaration 0x2c7b9c0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool HasDistrict(GameCore::DistrictTypes, bool, bool) const = 0;  // virtual slot 2
    // No separate body
    virtual int GetNumDistricts(bool, bool, bool, bool) const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::DistrictTypes GetDistrictAt(int, bool) const = 0;  // virtual slot 4
    // No separate body
    virtual void FillCache(GameCore::CityDistricts::Reflection::Constants1 *) = 0;  // virtual slot 5
    // No separate body
    virtual void FillCache(GameCore::CityDistricts::Reflection::Variants1 *, bool) = 0;  // virtual slot 6
};
}
#endif // XP2 scaffold
