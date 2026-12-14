#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::CityDistricts::Reflection {
struct Constants1;
struct Variants1;
}

namespace GameCore::Interfaces {

class ICityDistricts1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICityDistricts1();
    static ::Types::GUID GetInterfaceId();

    virtual bool HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const = 0;
    virtual int GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const = 0;
    virtual GameCore::DistrictTypes GetDistrictAt(int plotid, bool bMustBeComplete) const = 0;
    virtual void FillCache(GameCore::CityDistricts::Reflection::Constants1 * pkData) = 0;
    virtual void FillCache(GameCore::CityDistricts::Reflection::Variants1 * pkData, bool bOnlyChanged) = 0;
};

} // namespace GameCore::Interfaces
