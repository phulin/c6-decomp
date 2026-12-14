#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::City {

class Religion {
public:
    class Values;
    // XP2 declaration 0x271b260
    ~Religion();
    // XP2 declaration 0x271f670
    Religion(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x271f680
    void Initialize(const GameCore::City::Religion * pkCityReligion, bool bInitailizeChildObjects);
    // XP2 declaration 0x271f690
    // DWARF: static void Fill(const GameCore::City::Religion * pkCityReligion, GameCore::Cache::City::Religion::Values & kValues);
    static void Fill(const GameCore::City::Religion * pkCityReligion, xp2::Type<"GameCore::Cache::City::Religion::Values"> & kValues);
    // XP2 declaration 0x271f860
    void Update(const GameCore::City::Religion * pkCityReligion, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x271f890
    // DWARF: static void Check(const GameCore::City::Religion * pkCityReligion, const GameCore::Cache::City::Religion::Values & kValues);
    static void Check(const GameCore::City::Religion * pkCityReligion, const xp2::Type<"GameCore::Cache::City::Religion::Values"> & kValues);
    // XP2 declaration 0x271f8e0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x271f900
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x271f910
    GameCore::ReligionTypes GetMajorityReligion() const;
    // XP2 declaration 0x271f920
    GameCore::BeliefTypes GetActivePantheon() const;
    // XP2 declaration 0x271f930
    // DWARF: void GetReligionsInCity(GameCore::Cache::City::Religion::ReligionInCityVector & kReligionsInCity) const;
    void GetReligionsInCity(xp2::Type<"GameCore::Cache::City::Religion::ReligionInCityVector"> & kReligionsInCity) const;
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
    // DWARF: const GameCore::Cache::City::Religion::CityReligiousPressureVector & GetReligiousPressureSources() const;
    const xp2::Type<"GameCore::Cache::City::Religion::CityReligiousPressureVector"> & GetReligiousPressureSources() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::City::Religion::Values"> m_kValues;  // 0x8
};

class Religion::Values {
public:
    // XP2 declaration 0x27180e0
    Values();
    // XP2 declaration 0x27185c0
    ~Values();
    // XP2 declaration 0x271fa80
    Religion::Values & operator=(const Religion::Values &);
private:
    xp2::Type<"GameCore::CityReligion::Reflection::Variants1"> m_kVariants;  // 0x0
    xp2::Type<"GameCore::Cache::City::Religion::ReligionInCityVector"> m_vkReligionsInCity;  // 0x18
    xp2::Type<"GameCore::Cache::City::Religion::CityReligiousPressureVector"> m_vkReligiousPressureSources;  // 0x38
};

} // namespace xp2::GameCore::Cache::City
