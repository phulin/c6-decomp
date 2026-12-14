#pragma once

#include "xp2/types.hpp"
#include "GameCore/CityReligion/Reflection/CityReligiousPressure.hpp"
#include "GameCore/CityReligion/Reflection/ReligionInCity1.hpp"
#include <EASTL/vector.h>
#include "GameCore/CityReligion/Reflection/Variants1.hpp"

namespace GameCore::Cache::City {

class Religion {
public:
    using CityReligiousPressureVector = eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure>;
    using ReligionInCityVector = eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1>;

    class Values {
    public:
        // XP2 declaration 0x27180e0
        Values();
        // XP2 declaration 0x27185c0
        ~Values();
        // XP2 declaration 0x271fa80
        Religion::Values & operator=(const Religion::Values &);
        GameCore::CityReligion::Reflection::Variants1 m_kVariants;  // 0x0
        ReligionInCityVector m_vkReligionsInCity;  // 0x18
        CityReligiousPressureVector m_vkReligiousPressureSources;  // 0x38
    };

    // XP2 declaration 0x271b260
    ~Religion();
    // XP2 declaration 0x271f670
    Religion(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x271f680
    void Initialize(const GameCore::City::Religion * pkCityReligion, bool bInitailizeChildObjects);
    // XP2 declaration 0x271f690
    // DWARF: static void Fill(const GameCore::City::Religion * pkCityReligion, GameCore::Cache::City::Religion::Values & kValues);
    static void Fill(const GameCore::City::Religion * pkCityReligion, Values & kValues);
    // XP2 declaration 0x271f860
    void Update(const GameCore::City::Religion * pkCityReligion, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x271f890
    // DWARF: static void Check(const GameCore::City::Religion * pkCityReligion, const GameCore::Cache::City::Religion::Values & kValues);
    static void Check(const GameCore::City::Religion * pkCityReligion, const Values & kValues);
    // XP2 declaration 0x271f8e0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    GameCore::Cache::City::Instance * GetCity() const;
    GameCore::ReligionTypes GetMajorityReligion() const;
    GameCore::BeliefTypes GetActivePantheon() const;
    // XP2 declaration 0x271f930
    // DWARF: void GetReligionsInCity(GameCore::Cache::City::Religion::ReligionInCityVector & kReligionsInCity) const;
    void GetReligionsInCity(ReligionInCityVector & kReligionsInCity) const;
    // XP2 declaration 0x271f940
    GameCore::FixedPoint GetPressureFromCity() const;
    // XP2 declaration 0x271f960
    GameCore::FixedPoint GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x271f9d0
    GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const;
    GameCore::ReligionTypes GetNextReligion() const;
    int GetTurnsToNextReligion() const;
    // XP2 declaration 0x271fa70
    // DWARF: const GameCore::Cache::City::Religion::CityReligiousPressureVector & GetReligiousPressureSources() const;
    const CityReligiousPressureVector & GetReligiousPressureSources() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};


} // namespace GameCore::Cache::City
