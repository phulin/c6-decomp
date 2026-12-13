#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::CityReligion
namespace GameCore::Exports {
class CityReligion : public GameCore::Interfaces::ICityReligion1 {
public:
    // XP2 declaration 0x2c7c400
    CityReligion(GameCore::City::Religion * pkInstance);
    // XP2 declaration 0x2c7c440
    CityReligion(const GameCore::Cache::City::Religion * pkInstance);
    // XP2 declaration 0x2c7c480
    ~CityReligion();
    // XP2 declaration 0x2c7c490
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c7c500
    virtual GameCore::ReligionTypes GetMajorityReligion() const;  // virtual slot 2
    // XP2 declaration 0x2c7c520
    virtual GameCore::BeliefTypes GetActivePantheon() const;  // virtual slot 3
    // XP2 declaration 0x2c7c540
    virtual GameCore::FixedPoint GetPressureFromCity() const;  // virtual slot 4
    // XP2 declaration 0x2c7c570
    virtual GameCore::FixedPoint GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const;  // virtual slot 5
    // XP2 declaration 0x2c7c5a0
    virtual GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const;  // virtual slot 6
    // XP2 declaration 0x2c7c5d0
    virtual GameCore::ReligionTypes GetNextReligion() const;  // virtual slot 7
    // XP2 declaration 0x2c7c5f0
    virtual int GetTurnsToNextReligion() const;  // virtual slot 8
protected:
    GameCore::City::Religion * m_pkInstance;  // offset 0x8
    const GameCore::Cache::City::Religion * m_pkCacheInstance;  // offset 0x10
    // XP2 declaration 0x2c7c4f0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c7c650
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7c660
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7c3e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7c3f0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
