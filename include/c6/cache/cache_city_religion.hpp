#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::City::Religion
namespace GameCore::Cache::City {
class Religion {
public:
    // XP2 declaration 0x271b260
    ~Religion();
    // XP2 declaration 0x271f670
    Religion(GameCore::Cache::City::Instance * pkParent);
private:
    using ReligionInCityVector = eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>;
    using CityReligiousPressureVector = eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>;
public:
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
private:
    struct Values;
public:
    // XP2 declaration 0x271f690
    static void Fill(const GameCore::City::Religion * pkCityReligion, GameCore::Cache::City::Religion::Values & kValues);
    // XP2 declaration 0x271f890
    static void Check(const GameCore::City::Religion * pkCityReligion, const GameCore::Cache::City::Religion::Values & kValues);
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::City::Religion::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Religion::Values
namespace GameCore::Cache::City {
struct Religion::Values {
public:
    // XP2 declaration 0x27180e0
    Values();
    // XP2 declaration 0x27185c0
    ~Values();
    // XP2 declaration 0x271fa80
    GameCore::Cache::City::Religion::Values & operator=(const GameCore::Cache::City::Religion::Values &);
    GameCore::CityReligion::Reflection::Variants1 m_kVariants;  // offset 0x0
    GameCore::Cache::City::Religion::ReligionInCityVector m_vkReligionsInCity;  // offset 0x18
    GameCore::Cache::City::Religion::CityReligiousPressureVector m_vkReligiousPressureSources;  // offset 0x38
};
}
#endif // XP2 scaffold
