#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::CityDistricts::Reflection { struct Constants1; }
namespace GameCore::CityDistricts::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class ICityDistricts1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b9c0
    static ::Types::GUID GetInterfaceId();
    virtual bool HasDistrict(GameCore::DistrictTypes, bool, bool) const = 0;
    virtual int GetNumDistricts(bool, bool, bool, bool) const = 0;
    virtual GameCore::DistrictTypes GetDistrictAt(int, bool) const = 0;
    virtual void FillCache(GameCore::CityDistricts::Reflection::Constants1 *) = 0;
    virtual void FillCache(GameCore::CityDistricts::Reflection::Variants1 *, bool) = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityDistricts_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityDistricts1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3f3423ba, 0x1e16, 0x4f99,
            {0xbc, 0x54, 0x07, 0xcf, 0x0e, 0x9c, 0xb7, 0x04}};
    return id;
}
}
