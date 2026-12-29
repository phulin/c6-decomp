#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City::EventStream { class Entry; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::City { class Religion; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityReligion_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityReligion_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityReligion_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::City {

class Religion {
public:
    struct Values;
private:
    using ReligionInCityVector = eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>;
    using CityReligiousPressureVector = eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>;
public:
    struct Values {
        GameCore::CityReligion::Reflection::Variants1 m_kVariants;
        GameCore::Cache::City::Religion::ReligionInCityVector m_vkReligionsInCity;
        GameCore::Cache::City::Religion::CityReligiousPressureVector m_vkReligiousPressureSources;
    };
protected:
    GameCore::Cache::City::Instance * m_pkParent;
    GameCore::Cache::City::Religion::Values m_kValues;
public:
    // XP2 declaration 0x271f670
    Religion(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x271f680
    void Initialize(const GameCore::City::Religion * pkCityReligion, bool bInitailizeChildObjects);
    // XP2 declaration 0x271f860
    void Update(const GameCore::City::Religion * pkCityReligion, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x271f8e0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x271f900
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x271f910
    GameCore::ReligionTypes GetMajorityReligion() const;
    // XP2 declaration 0x271f920
    GameCore::BeliefTypes GetActivePantheon() const;
    // XP2 declaration 0x271f930
    void GetReligionsInCity(GameCore::Cache::City::Religion::ReligionInCityVector & kReligionsInCity) const;
    // XP2 declaration 0x271f940
    GameCore::FixedPoint GetPressureFromCity() const;
    // XP2 declaration 0x271f960
    GameCore::FixedPoint GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x271f9d0
    GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const;
    // XP2 declaration 0x271fa50
    GameCore::ReligionTypes GetNextReligion() const;
    // XP2 declaration 0x271fa60
    int GetTurnsToNextReligion() const;
    // XP2 declaration 0x271fa70
    const GameCore::Cache::City::Religion::CityReligiousPressureVector & GetReligiousPressureSources() const;
    // XP2 declaration 0x271f690
    static void Fill(const GameCore::City::Religion * pkCityReligion, GameCore::Cache::City::Religion::Values & kValues);
    // XP2 declaration 0x271f890
    static void Check(const GameCore::City::Religion * pkCityReligion, const GameCore::Cache::City::Religion::Values & kValues);
};

} // namespace GameCore::Cache::City
