#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/ICityReligion1.hpp"

namespace xp2::GameCore::Exports {

class CityReligion : public GameCore::Interfaces::ICityReligion1 {
public:
    // XP2 declaration 0x2c7c3e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7c3f0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c7c400
    CityReligion(GameCore::City::Religion * pkInstance);
    // XP2 declaration 0x2c7c440
    CityReligion(const GameCore::Cache::City::Religion * pkInstance);
    // XP2 declaration 0x2c7c480
    ~CityReligion();
    // XP2 declaration 0x2c7c490
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c7c4f0
    virtual void Destroy();
public:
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
    // XP2 declaration 0x2c7c650
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7c660
    unsigned int DecrementReference();
private:
    GameCore::City::Religion * m_pkInstance;  // 0x8
    const GameCore::Cache::City::Religion * m_pkCacheInstance;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
