#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICityReligion1.hpp"

namespace GameCore::Exports {

class CityReligion : public GameCore::Interfaces::ICityReligion1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    CityReligion(GameCore::City::Religion * pkInstance);
    CityReligion(const GameCore::Cache::City::Religion * pkInstance);
    ~CityReligion();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c7c500
    GameCore::ReligionTypes GetMajorityReligion() const override;
    // XP2 declaration 0x2c7c520
    GameCore::BeliefTypes GetActivePantheon() const override;
    // XP2 declaration 0x2c7c540
    GameCore::FixedPoint GetPressureFromCity() const override;
    // XP2 declaration 0x2c7c570
    GameCore::FixedPoint GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const override;
    // XP2 declaration 0x2c7c5a0
    GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const override;
    // XP2 declaration 0x2c7c5d0
    GameCore::ReligionTypes GetNextReligion() const override;
    // XP2 declaration 0x2c7c5f0
    int GetTurnsToNextReligion() const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::City::Religion * m_pkInstance;  // 0x8
    const GameCore::Cache::City::Religion * m_pkCacheInstance;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
