#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Districts; }
namespace GameCore::City { class Districts; }
namespace GameCore::CityDistricts::Reflection { struct Constants1; }
namespace GameCore::CityDistricts::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityDistricts.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class CityDistricts : public GameCore::Interfaces::ICityDistricts1 {
protected:
    GameCore::City::Districts * m_pkCityDistricts;
    const GameCore::Cache::City::Districts * m_pkCacheCityDistricts;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c7b790
    CityDistricts(GameCore::City::Districts * pkCityDistricts);
    // XP2 declaration 0x2c7b7d0
    CityDistricts(const GameCore::Cache::City::Districts * pkCityDistricts);
    // XP2 declaration 0x2c7b810
    ~CityDistricts();
    // XP2 declaration 0x2c7b820
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7b890
    virtual bool HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const;
    // XP2 declaration 0x2c7b8c0
    virtual int GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const;
    // XP2 declaration 0x2c7b900
    virtual GameCore::DistrictTypes GetDistrictAt(int plotid, bool bMustBeComplete) const;
    // XP2 declaration 0x2c7b980
    virtual void FillCache(GameCore::CityDistricts::Reflection::Constants1 * pkData);
    // XP2 declaration 0x2c7b990
    virtual void FillCache(GameCore::CityDistricts::Reflection::Variants1 * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c7b880
    virtual void Destroy();
    // XP2 declaration 0x2c7b9e0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b9f0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7b770
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b780
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityDistricts_Reflection.h"
namespace GameCore::Exports {
inline unsigned int CityDistricts::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityDistricts::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void CityDistricts::FillCache(GameCore::CityDistricts::Reflection::Constants1 *) {}
}
namespace GameCore::Exports {
inline void CityDistricts::FillCache(GameCore::CityDistricts::Reflection::Variants1 *, bool) {}
}
namespace GameCore::Exports {
inline CityDistricts::~CityDistricts() = default;
}
