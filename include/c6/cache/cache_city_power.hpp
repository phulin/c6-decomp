#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::City::Power
namespace GameCore::Cache::City {
class Power {
public:
    // XP2 declaration 0x271b230
    ~Power();
private:
    using FreePowerSourceList = eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>;
    using FreePowerSourceFixedList = eastl::fixed_vector<GameCore::CityPower::Reflection::FreePowerSource1, 5, true, eastl::allocator>;
    using TemporaryPowerSourceList = eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator>;
    using RequiredPowerSourceList = eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator>;
    using GeneratedPowerSourceList = eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>;
    using GeneratedPowerSourceFixedList = eastl::fixed_vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, 1, true, eastl::allocator>;
    struct Values;
public:
    // XP2 declaration 0x271c9d0
    Power(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x271c9e0
    void Initialize(const GameCore::City::Power * pkPower, bool bInitializeChildObjects);
    // XP2 declaration 0x271cce0
    void Update(const GameCore::City::Power * pkPower, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x271d0d0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x277e9d0
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x277ec50
    GameCore::FixedPoint GetFreePower() const;
    // No separate body
    const GameCore::Cache::City::Power::FreePowerSourceList & GetFreePowerSources() const;
    // XP2 declaration 0x271cd60
    GameCore::FixedPoint CountFreePowerBySource(GameCore::FreePowerSourceTypes eSource) const;
    // XP2 declaration 0x271ce00
    uint CountFreePowerByPlots(GameCore::Cache::City::Power::FreePowerSourceFixedList & vFreePowerPlots) const;
    // XP2 declaration 0x277ec70
    GameCore::FixedPoint GetTemporaryPower() const;
    // XP2 declaration 0x277e9a0
    const GameCore::Cache::City::Power::TemporaryPowerSourceList & GetTemporaryPowerSources() const;
    // XP2 declaration 0x277e980
    GameCore::FixedPoint GetRequiredPower() const;
    // XP2 declaration 0x277e9f0
    const GameCore::Cache::City::Power::RequiredPowerSourceList & GetRequiredPowerSources() const;
    // XP2 declaration 0x277ec90
    GameCore::FixedPoint GetMissingPower() const;
    // XP2 declaration 0x277ea30
    const GameCore::Cache::City::Power::GeneratedPowerSourceList & GetGeneratedPowerSources() const;
    // XP2 declaration 0x271cf60
    uint CountGeneratedPowerByPlots(GameCore::Cache::City::Power::GeneratedPowerSourceFixedList & vGeneratedPowerPlots) const;
    // XP2 declaration 0x277ed50
    bool IsFullyPowered() const;
    // XP2 declaration 0x277e970
    bool IsFullyPoweredByActiveProject() const;
    // XP2 declaration 0x271c9f0
    static void Fill(const GameCore::City::Power * pkPower, GameCore::Cache::City::Power::Values & kValues);
    // XP2 declaration 0x271cd10
    static void Check(const GameCore::City::Power * pkPower, const GameCore::Cache::City::Power::Values & kValues);
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::City::Power::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Power::Values
namespace GameCore::Cache::City {
struct Power::Values {
public:
    // XP2 declaration 0x27181f0
    Values();
    // XP2 declaration 0x2718470
    ~Values();
    // XP2 declaration 0x271d320
    GameCore::Cache::City::Power::Values & operator=(const GameCore::Cache::City::Power::Values &);
    GameCore::CityPower::Reflection::Variants1 m_kVariants;  // offset 0x0
    GameCore::Cache::City::Power::FreePowerSourceList m_vFreePowerSources;  // offset 0x10
    GameCore::Cache::City::Power::TemporaryPowerSourceList m_vTemporaryPowerSources;  // offset 0x30
    GameCore::Cache::City::Power::RequiredPowerSourceList m_vRequiredPowerSources;  // offset 0x50
    GameCore::Cache::City::Power::GeneratedPowerSourceList m_vGeneratedPowerSources;  // offset 0x70
};
}
#endif // XP2 scaffold
