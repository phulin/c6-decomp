#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City::EventStream { class Entry; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::City { class Power; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityPower_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::City {

class Power {
public:
    struct Values;
private:
    using FreePowerSourceList = eastl::vector<GameCore::CityPower::Reflection::FreePowerSource1, eastl::allocator>;
    using FreePowerSourceFixedList = eastl::fixed_vector<GameCore::CityPower::Reflection::FreePowerSource1, 5, true, eastl::allocator>;
    using TemporaryPowerSourceList = eastl::vector<GameCore::CityPower::Reflection::TemporaryPowerSource1, eastl::allocator>;
    using RequiredPowerSourceList = eastl::vector<GameCore::CityPower::Reflection::RequiredPowerSource1, eastl::allocator>;
    using GeneratedPowerSourceList = eastl::vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, eastl::allocator>;
    using GeneratedPowerSourceFixedList = eastl::fixed_vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, 1, true, eastl::allocator>;
public:
    struct Values {
        GameCore::CityPower::Reflection::Variants1 m_kVariants;
        GameCore::Cache::City::Power::FreePowerSourceList m_vFreePowerSources;
        GameCore::Cache::City::Power::TemporaryPowerSourceList m_vTemporaryPowerSources;
        GameCore::Cache::City::Power::RequiredPowerSourceList m_vRequiredPowerSources;
        GameCore::Cache::City::Power::GeneratedPowerSourceList m_vGeneratedPowerSources;
    };
protected:
    GameCore::Cache::City::Instance * m_pkParent;
    GameCore::Cache::City::Power::Values m_kValues;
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
};

} // namespace GameCore::Cache::City

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
namespace GameCore::Cache::City {
inline bool Power::IsFullyPowered() const {
    return m_kValues.m_kVariants.m_bFullyPowered;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetFreePower() const {
    return m_kValues.m_kVariants.m_xFreePower;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetTemporaryPower() const {
    return m_kValues.m_kVariants.m_xTemporaryPower;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetRequiredPower() const {
    return m_kValues.m_kVariants.m_xRequiredPower;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetMissingPower() const {
    return GetRequiredPower() - GetFreePower() - GetTemporaryPower();
}
}
namespace GameCore::Cache::City {
inline bool Power::IsFullyPoweredByActiveProject() const {
    return m_kValues.m_kVariants.m_bFullyPoweredByActiveProject;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Instance * Power::GetCity() const {
    return m_pkParent;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Power::TemporaryPowerSourceList & Power::GetTemporaryPowerSources() const {
    return m_kValues.m_vTemporaryPowerSources;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Power::RequiredPowerSourceList & Power::GetRequiredPowerSources() const {
    return m_kValues.m_vRequiredPowerSources;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Power::GeneratedPowerSourceList & Power::GetGeneratedPowerSources() const {
    return m_kValues.m_vGeneratedPowerSources;
}
}
