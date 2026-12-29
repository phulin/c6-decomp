#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::District { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::District::Reflection { struct Constants1; }
namespace GameCore::District::Reflection { struct Variants1; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class DistrictID; }
namespace GameCore { struct PlotCoord; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDistrict.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class District : public GameCore::Interfaces::IDistrict1 {
protected:
    GameCore::District::Instance * m_pkDistrict;
    const GameCore::Cache::District::Instance * m_pkCacheDistrict;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c85770
    District(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x2c857b0
    District(const GameCore::Cache::District::Instance * pkDistrict);
    // XP2 declaration 0x2c857f0
    ~District();
    // XP2 declaration 0x2c85800
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c85870
    virtual uint GetID() const;
    // XP2 declaration 0x2c85890
    virtual GameCore::Player::DistrictID GetComponentID() const;
    // XP2 declaration 0x2c85930
    virtual GameCore::DistrictTypes GetType() const;
    // XP2 declaration 0x2c858c0
    virtual GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2c858e0
    virtual GameCore::Player::CityID GetCityID() const;
    // XP2 declaration 0x2c85950
    virtual GameCore::PlotCoord GetLocation() const;
    // XP2 declaration 0x2c85980
    virtual bool IsCityCenter() const;
    // XP2 declaration 0x2c859a0
    virtual bool IsComplete() const;
    // XP2 declaration 0x2c859c0
    virtual bool IsPillaged() const;
    // XP2 declaration 0x2c859e0
    virtual int GetMaxDamage(GameCore::DefenseTypes eDefenseType) const;
    // XP2 declaration 0x2c85a00
    virtual GameCore::FixedPoint GetDefenseStrength() const;
    // XP2 declaration 0x2c85a30
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes eYieldType) const;
    // XP2 declaration 0x2c85a70
    virtual void FillCache(GameCore::District::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x2c85a80
    virtual void FillCache(GameCore::District::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x2c85a90
    virtual void Push(lua_State * L) const;
protected:
    // XP2 declaration 0x2c85860
    virtual void Destroy();
    // XP2 declaration 0x2c85ae0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c85af0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c85750
    static void operator delete(void * p);
    // XP2 declaration 0x2c85760
    static void * operator new(size_t bytes);
};

inline unsigned int District::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int District::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline District::~District() = default;
}
