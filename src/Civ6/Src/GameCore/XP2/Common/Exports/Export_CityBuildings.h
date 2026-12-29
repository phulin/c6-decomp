#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Buildings; }
namespace GameCore::City { class Buildings; }
namespace GameCore::CityBuildings::Reflection { struct Constants1; }
namespace GameCore::CityBuildings::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildings.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class CityBuildings : public GameCore::Interfaces::ICityBuildings1 {
protected:
    GameCore::City::Buildings * m_pkBuildings;
    const GameCore::Cache::City::Buildings * m_pkCacheBuildings;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c7ad10
    CityBuildings(GameCore::City::Buildings * pkBuildings);
    // XP2 declaration 0x2c7ad50
    CityBuildings(const GameCore::Cache::City::Buildings * pkBuildings);
    // XP2 declaration 0x2c7ad90
    ~CityBuildings();
    // XP2 declaration 0x2c7ada0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7ae10
    virtual void FillCache(GameCore::CityBuildings::Reflection::Constants1 * pkData);
    // XP2 declaration 0x2c7ae20
    virtual void FillCache(GameCore::CityBuildings::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x2c7ae30
    virtual uint GetBuildingLocationListSize() const;
    // XP2 declaration 0x2c7ae60
    virtual uint GetBuildingLocationList(short * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x2c7af20
    virtual uint GetWonderCount() const;
    // XP2 declaration 0x2c7afb0
    virtual bool IsPillaged(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2c7afd0
    virtual bool HasBuilding(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2c7aff0
    virtual int GetBuildingLocation(GameCore::BuildingTypes eBuilding) const;
protected:
    // XP2 declaration 0x2c7ae00
    virtual void Destroy();
    // XP2 declaration 0x2c7b050
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b060
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7acf0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7ad00
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityBuildings_Reflection.h"
namespace GameCore::Exports {
inline unsigned int CityBuildings::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityBuildings::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void CityBuildings::FillCache(GameCore::CityBuildings::Reflection::Constants1 *) {}
}
namespace GameCore::Exports {
inline void CityBuildings::FillCache(GameCore::CityBuildings::Reflection::Variants1 *, bool) {}
}
namespace GameCore::Exports {
inline CityBuildings::~CityBuildings() = default;
}
