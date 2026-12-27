#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::City { class Religion; }
namespace GameCore::City { class Religion; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/BeliefTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Interfaces/ICityReligion1.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class CityReligion : public GameCore::Interfaces::ICityReligion1 {
protected:
    GameCore::City::Religion * m_pkInstance;
    const GameCore::Cache::City::Religion * m_pkCacheInstance;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c7c400
    CityReligion(GameCore::City::Religion * pkInstance);
    // XP2 declaration 0x2c7c440
    CityReligion(const GameCore::Cache::City::Religion * pkInstance);
    // XP2 declaration 0x2c7c480
    ~CityReligion() = default;
    // XP2 declaration 0x2c7c490
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7c500
    virtual GameCore::ReligionTypes GetMajorityReligion() const;
    // XP2 declaration 0x2c7c520
    virtual GameCore::BeliefTypes GetActivePantheon() const;
    // XP2 declaration 0x2c7c540
    virtual GameCore::FixedPoint GetPressureFromCity() const;
    // XP2 declaration 0x2c7c570
    virtual GameCore::FixedPoint GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2c7c5a0
    virtual GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const;
    // XP2 declaration 0x2c7c5d0
    virtual GameCore::ReligionTypes GetNextReligion() const;
    // XP2 declaration 0x2c7c5f0
    virtual int GetTurnsToNextReligion() const;
protected:
    // XP2 declaration 0x2c7c4f0
    virtual void Destroy();
    // XP2 declaration 0x2c7c650
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7c660
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7c3e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7c3f0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
