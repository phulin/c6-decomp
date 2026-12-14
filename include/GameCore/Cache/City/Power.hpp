#pragma once

#include "xp2/types.hpp"
#include "GameCore/CityPower/Reflection/FreePowerSource1.hpp"
#include "GameCore/CityPower/Reflection/GeneratedPowerSource1.hpp"
#include "GameCore/CityPower/Reflection/RequiredPowerSource1.hpp"
#include "GameCore/CityPower/Reflection/TemporaryPowerSource1.hpp"
#include <EASTL/fixed_vector.h>
#include <EASTL/vector.h>
#include "GameCore/CityPower/Reflection/Variants1.hpp"

namespace GameCore::Cache::City {

class Power {
public:
    using FreePowerSourceFixedList = eastl::fixed_vector<GameCore::CityPower::Reflection::FreePowerSource1, 5, true>;
    using FreePowerSourceList = eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1>;
    using GeneratedPowerSourceFixedList = eastl::fixed_vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, 1, true>;
    using GeneratedPowerSourceList = eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1>;
    using RequiredPowerSourceList = eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1>;
    using TemporaryPowerSourceList = eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1>;

    class Values {
    public:
        // XP2 declaration 0x27181f0
        Values();
        // XP2 declaration 0x2718470
        ~Values();
        // XP2 declaration 0x271d320
        Power::Values & operator=(const Power::Values &);
        GameCore::CityPower::Reflection::Variants1 m_kVariants;  // 0x0
        FreePowerSourceList m_vFreePowerSources;  // 0x10
        TemporaryPowerSourceList m_vTemporaryPowerSources;  // 0x30
        RequiredPowerSourceList m_vRequiredPowerSources;  // 0x50
        GeneratedPowerSourceList m_vGeneratedPowerSources;  // 0x70
    };

    // XP2 declaration 0x271b230
    ~Power();
    // XP2 declaration 0x271c9d0
    Power(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x271c9e0
    void Initialize(const GameCore::City::Power * pkPower, bool bInitializeChildObjects);
    // XP2 declaration 0x271c9f0
    // DWARF: static void Fill(const GameCore::City::Power * pkPower, GameCore::Cache::City::Power::Values & kValues);
    static void Fill(const GameCore::City::Power * pkPower, Values & kValues);
    // XP2 declaration 0x271cce0
    void Update(const GameCore::City::Power * pkPower, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x271cd10
    // DWARF: static void Check(const GameCore::City::Power * pkPower, const GameCore::Cache::City::Power::Values & kValues);
    static void Check(const GameCore::City::Power * pkPower, const Values & kValues);
    // XP2 declaration 0x271cd60
    GameCore::FixedPoint CountFreePowerBySource(GameCore::FreePowerSourceTypes eSource) const;
    // XP2 declaration 0x271ce00
    // DWARF: uint CountFreePowerByPlots(GameCore::Cache::City::Power::FreePowerSourceFixedList & vFreePowerPlots) const;
    unsigned int CountFreePowerByPlots(FreePowerSourceFixedList & vFreePowerPlots) const;
    // XP2 declaration 0x271cf60
    // DWARF: uint CountGeneratedPowerByPlots(GameCore::Cache::City::Power::GeneratedPowerSourceFixedList & vGeneratedPowerPlots) const;
    unsigned int CountGeneratedPowerByPlots(GeneratedPowerSourceFixedList & vGeneratedPowerPlots) const;
    // XP2 declaration 0x271d0d0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    bool IsFullyPoweredByActiveProject() const;
    // XP2 declaration 0x277e980
    GameCore::FixedPoint GetRequiredPower() const;
    // XP2 declaration 0x277e9a0
    // DWARF: const GameCore::Cache::City::Power::TemporaryPowerSourceList & GetTemporaryPowerSources() const;
    const TemporaryPowerSourceList & GetTemporaryPowerSources() const;
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x277e9f0
    // DWARF: const GameCore::Cache::City::Power::RequiredPowerSourceList & GetRequiredPowerSources() const;
    const RequiredPowerSourceList & GetRequiredPowerSources() const;
    // XP2 declaration 0x277ea30
    // DWARF: const GameCore::Cache::City::Power::GeneratedPowerSourceList & GetGeneratedPowerSources() const;
    const GeneratedPowerSourceList & GetGeneratedPowerSources() const;
    // XP2 declaration 0x277ec50
    GameCore::FixedPoint GetFreePower() const;
    // XP2 declaration 0x277ec70
    GameCore::FixedPoint GetTemporaryPower() const;
    // XP2 declaration 0x277ec90
    GameCore::FixedPoint GetMissingPower() const;
    bool IsFullyPowered() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};


} // namespace GameCore::Cache::City
