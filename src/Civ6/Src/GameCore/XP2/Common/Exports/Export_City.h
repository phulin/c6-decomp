#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::City { class Instance; }
namespace GameCore::City::Reflection { struct Constants1; }
namespace GameCore::City::Reflection { struct Variants1; }
namespace GameCore::Interfaces { class ICityBuildQueue1; }
namespace GameCore::Interfaces { class ICityBuildings1; }
namespace GameCore::Interfaces { class ICityCitizens1; }
namespace GameCore::Interfaces { class ICityCulture1; }
namespace GameCore::Interfaces { class ICityDistricts1; }
namespace GameCore::Interfaces { class ICityGold1; }
namespace GameCore::Interfaces { class ICityGrowth1; }
namespace GameCore::Interfaces { class ICityPower1; }
namespace GameCore::Interfaces { class ICityReligion1; }
namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class City : public GameCore::Interfaces::ICity1 {
protected:
    GameCore::City::Instance * m_pkCity;
    const GameCore::Cache::City::Instance * m_pkCacheCity;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c799e0
    City(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2c79a20
    City(const GameCore::Cache::City::Instance * pkCity);
    // XP2 declaration 0x2c79a60
    ~City();
    // XP2 declaration 0x2c79a70
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c79ae0
    virtual uint GetID() const;
    // XP2 declaration 0x2c79b00
    virtual GameCore::Player::CityID GetComponentID() const;
    // XP2 declaration 0x2c79b30
    virtual GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2c79b50
    virtual GameCore::PlayerTypes GetOriginalOwner() const;
    // XP2 declaration 0x2c79b70
    virtual GameCore::PlotCoord GetLocation() const;
    // XP2 declaration 0x2c79ba0
    virtual bool IsOccupied() const;
    // XP2 declaration 0x2c79bc0
    virtual bool IsCapital() const;
    // XP2 declaration 0x2c79be0
    virtual int GetPopulation() const;
    // XP2 declaration 0x2c79c00
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2c79c30
    virtual const char * GetName() const;
    // XP2 declaration 0x2c7a450
    virtual void FillCache(GameCore::City::Reflection::Constants1 * pkData);
    // XP2 declaration 0x2c7a460
    virtual void FillCache(GameCore::City::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x2c79c50
    virtual const GameCore::Interfaces::ICityCitizens1 * GetCitizens() const;
    // XP2 declaration 0x2c79cc0
    virtual GameCore::Interfaces::ICityCitizens1 * EditCitizens();
    // XP2 declaration 0x2c79d30
    virtual const GameCore::Interfaces::ICityDistricts1 * GetDistricts() const;
    // XP2 declaration 0x2c79da0
    virtual GameCore::Interfaces::ICityDistricts1 * EditDistricts();
    // XP2 declaration 0x2c79e10
    virtual const GameCore::Interfaces::ICityBuildings1 * GetBuildings() const;
    // XP2 declaration 0x2c79e80
    virtual GameCore::Interfaces::ICityBuildings1 * EditBuildings();
    // XP2 declaration 0x2c79ef0
    virtual const GameCore::Interfaces::ICityBuildQueue1 * GetBuildQueue() const;
    // XP2 declaration 0x2c79f60
    virtual GameCore::Interfaces::ICityBuildQueue1 * EditBuildQueue();
    // XP2 declaration 0x2c79fd0
    virtual const GameCore::Interfaces::ICityGrowth1 * GetGrowth() const;
    // XP2 declaration 0x2c7a040
    virtual GameCore::Interfaces::ICityGrowth1 * EditGrowth();
    // XP2 declaration 0x2c7a0b0
    virtual const GameCore::Interfaces::ICityCulture1 * GetCulture() const;
    // XP2 declaration 0x2c7a120
    virtual GameCore::Interfaces::ICityCulture1 * EditCulture();
    // XP2 declaration 0x2c7a190
    virtual const GameCore::Interfaces::ICityGold1 * GetGold() const;
    // XP2 declaration 0x2c7a200
    virtual GameCore::Interfaces::ICityGold1 * EditGold();
    // XP2 declaration 0x2c7a270
    virtual const GameCore::Interfaces::ICityReligion1 * GetReligion() const;
    // XP2 declaration 0x2c7a2e0
    virtual GameCore::Interfaces::ICityReligion1 * EditReligion();
    // XP2 declaration 0x2c7a350
    virtual const GameCore::Interfaces::ICityPower1 * GetPower() const;
    // XP2 declaration 0x2c7a3c0
    virtual GameCore::Interfaces::ICityPower1 * EditPower();
    // XP2 declaration 0x2c7a430
    virtual const ::Data::TypedVariantMap & GetProperties() const;
    // XP2 declaration 0x2c7a470
    virtual void Push(lua_State * L) const;
protected:
    // XP2 declaration 0x2c79ad0
    virtual void Destroy();
    // XP2 declaration 0x2c7a4c0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7a4d0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c799c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c799d0
    static void * operator new(size_t bytes);
};

inline unsigned int City::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int City::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline City::~City() = default;
}
