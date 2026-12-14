#pragma once

#include "xp2/types.hpp"
#include "GameCore/CityPower/Reflection/FreePowerSource1.hpp"
#include "GameCore/CityPower/Reflection/GeneratedPowerSource1.hpp"
#include "GameCore/CityPower/Reflection/RequiredPowerSource1.hpp"
#include "GameCore/CityPower/Reflection/TemporaryPowerSource1.hpp"
#include <EASTL/fixed_vector.h>
#include <EASTL/vector.h>
#include "GameCore/CityPower/Reflection/Variants1.hpp"

namespace c6 { struct PowerContext; }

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
        Values();
        ~Values();
        Power::Values & operator=(const Power::Values &);
        GameCore::CityPower::Reflection::Variants1 m_kVariants;  // 0x0
        FreePowerSourceList m_vFreePowerSources;  // 0x10
        TemporaryPowerSourceList m_vTemporaryPowerSources;  // 0x30
        RequiredPowerSourceList m_vRequiredPowerSources;  // 0x50
        GeneratedPowerSourceList m_vGeneratedPowerSources;  // 0x70
    };

    ~Power();
    Power(GameCore::Cache::City::Instance * pkParent);
    void Initialize(const GameCore::City::Power* power, bool, const c6::PowerContext& context);
    // DWARF: static void Fill(const GameCore::City::Power * pkPower, GameCore::Cache::City::Power::Values & kValues);
    static void Fill(const GameCore::City::Power* power, Values& values, const c6::PowerContext& context);
    void Update(const GameCore::City::Power* power, bool, bool syncCheck, const c6::PowerContext& context);
    // DWARF: static void Check(const GameCore::City::Power * pkPower, const GameCore::Cache::City::Power::Values & kValues);
    static void Check(const GameCore::City::Power* power, const Values&, const c6::PowerContext& context);
    c6::FixedPointT<8> CountFreePowerBySource(GameCore::FreePowerSourceTypes eSource) const;
    // DWARF: uint CountFreePowerByPlots(GameCore::Cache::City::Power::FreePowerSourceFixedList & vFreePowerPlots) const;
    unsigned int CountFreePowerByPlots(FreePowerSourceFixedList & vFreePowerPlots) const;
    // DWARF: uint CountGeneratedPowerByPlots(GameCore::Cache::City::Power::GeneratedPowerSourceFixedList & vGeneratedPowerPlots) const;
    unsigned int CountGeneratedPowerByPlots(GeneratedPowerSourceFixedList & vGeneratedPowerPlots) const;
    // XP2 declaration 0x271d0d0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    bool IsFullyPoweredByActiveProject() const;
    c6::FixedPointT<8> GetRequiredPower() const;
    // DWARF: const GameCore::Cache::City::Power::TemporaryPowerSourceList & GetTemporaryPowerSources() const;
    const TemporaryPowerSourceList & GetTemporaryPowerSources() const;
    GameCore::Cache::City::Instance * GetCity() const;
    // DWARF: const GameCore::Cache::City::Power::RequiredPowerSourceList & GetRequiredPowerSources() const;
    const RequiredPowerSourceList & GetRequiredPowerSources() const;
    // DWARF: const GameCore::Cache::City::Power::GeneratedPowerSourceList & GetGeneratedPowerSources() const;
    const GeneratedPowerSourceList & GetGeneratedPowerSources() const;
    c6::FixedPointT<8> GetFreePower() const;
    c6::FixedPointT<8> GetTemporaryPower() const;
    c6::FixedPointT<8> GetMissingPower() const;
    bool IsFullyPowered() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};


} // namespace GameCore::Cache::City
