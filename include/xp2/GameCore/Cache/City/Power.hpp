#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::City {

class Power {
public:
    class Values;
    // XP2 declaration 0x271b230
    ~Power();
    // XP2 declaration 0x271c9d0
    Power(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x271c9e0
    void Initialize(const GameCore::City::Power * pkPower, bool bInitializeChildObjects);
    // XP2 declaration 0x271c9f0
    // DWARF: static void Fill(const GameCore::City::Power * pkPower, GameCore::Cache::City::Power::Values & kValues);
    static void Fill(const GameCore::City::Power * pkPower, xp2::Type<"GameCore::Cache::City::Power::Values"> & kValues);
    // XP2 declaration 0x271cce0
    void Update(const GameCore::City::Power * pkPower, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x271cd10
    // DWARF: static void Check(const GameCore::City::Power * pkPower, const GameCore::Cache::City::Power::Values & kValues);
    static void Check(const GameCore::City::Power * pkPower, const xp2::Type<"GameCore::Cache::City::Power::Values"> & kValues);
    // XP2 declaration 0x271cd60
    GameCore::FixedPoint CountFreePowerBySource(GameCore::FreePowerSourceTypes eSource) const;
    // XP2 declaration 0x271ce00
    // DWARF: uint CountFreePowerByPlots(GameCore::Cache::City::Power::FreePowerSourceFixedList & vFreePowerPlots) const;
    unsigned int CountFreePowerByPlots(xp2::Type<"GameCore::Cache::City::Power::FreePowerSourceFixedList"> & vFreePowerPlots) const;
    // XP2 declaration 0x271cf60
    // DWARF: uint CountGeneratedPowerByPlots(GameCore::Cache::City::Power::GeneratedPowerSourceFixedList & vGeneratedPowerPlots) const;
    unsigned int CountGeneratedPowerByPlots(xp2::Type<"GameCore::Cache::City::Power::GeneratedPowerSourceFixedList"> & vGeneratedPowerPlots) const;
    // XP2 declaration 0x271d0d0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x277e970
    bool IsFullyPoweredByActiveProject() const;
    // XP2 declaration 0x277e980
    GameCore::FixedPoint GetRequiredPower() const;
    // XP2 declaration 0x277e9a0
    // DWARF: const GameCore::Cache::City::Power::TemporaryPowerSourceList & GetTemporaryPowerSources() const;
    const xp2::Type<"GameCore::Cache::City::Power::TemporaryPowerSourceList"> & GetTemporaryPowerSources() const;
    // XP2 declaration 0x277e9d0
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x277e9f0
    // DWARF: const GameCore::Cache::City::Power::RequiredPowerSourceList & GetRequiredPowerSources() const;
    const xp2::Type<"GameCore::Cache::City::Power::RequiredPowerSourceList"> & GetRequiredPowerSources() const;
    // XP2 declaration 0x277ea30
    // DWARF: const GameCore::Cache::City::Power::GeneratedPowerSourceList & GetGeneratedPowerSources() const;
    const xp2::Type<"GameCore::Cache::City::Power::GeneratedPowerSourceList"> & GetGeneratedPowerSources() const;
    // XP2 declaration 0x277ec50
    GameCore::FixedPoint GetFreePower() const;
    // XP2 declaration 0x277ec70
    GameCore::FixedPoint GetTemporaryPower() const;
    // XP2 declaration 0x277ec90
    GameCore::FixedPoint GetMissingPower() const;
    // XP2 declaration 0x277ed50
    bool IsFullyPowered() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::City::Power::Values"> m_kValues;  // 0x8
};

class Power::Values {
public:
    // XP2 declaration 0x27181f0
    Values();
    // XP2 declaration 0x2718470
    ~Values();
    // XP2 declaration 0x271d320
    Power::Values & operator=(const Power::Values &);
private:
    xp2::Type<"GameCore::CityPower::Reflection::Variants1"> m_kVariants;  // 0x0
    xp2::Type<"GameCore::Cache::City::Power::FreePowerSourceList"> m_vFreePowerSources;  // 0x10
    xp2::Type<"GameCore::Cache::City::Power::TemporaryPowerSourceList"> m_vTemporaryPowerSources;  // 0x30
    xp2::Type<"GameCore::Cache::City::Power::RequiredPowerSourceList"> m_vRequiredPowerSources;  // 0x50
    xp2::Type<"GameCore::Cache::City::Power::GeneratedPowerSourceList"> m_vGeneratedPowerSources;  // 0x70
};

} // namespace xp2::GameCore::Cache::City
