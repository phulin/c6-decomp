#pragma once

#include "c6/city_turn.hpp"
#include "c6/combat.hpp"

namespace c6::city_transfer { struct CityRules; }
namespace c6::found_city { struct Player; struct World; }
namespace c6::city_range_attack { struct District; }

namespace c6::combat {

// Both unit strength queries use the working city on the defender's plot.
// The anti-air query uses the owning city at the target instead.
struct CityCombatPlots {
    const found_city::World& world;
    PlotCoord defender, target;
    std::function<std::int32_t(std::int32_t)> suzerain;
    std::function<bool(std::int32_t, std::int32_t)> teams_friendly;
    [[nodiscard]] const found_city::Record* WorkingCity() const;
    [[nodiscard]] const found_city::Record* OwningCity() const;
};

std::int32_t GetCityCombatBonus(const MeleeUnit&, const MeleeContext&);
std::int32_t GetCityFriendlyCombatBonus(const MeleeUnit&, const MeleeContext&);

} // namespace c6::combat

namespace c6::city_combat {
using Int = std::int32_t;
using found_city::Record;

struct AdjustCitiesUrbanDefenses {
    Int defense_value = 0;
    bool Initialize(std::optional<Int> defense_value_q8 = {});
    bool Apply(city_transfer::CityRules&, const found_city::Player&) const;
    bool Remove(city_transfer::CityRules&, const found_city::Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitiesUrbanDefenses
public:
    // XP2 declaration 0x2431120
    virtual ~AdjustCitiesUrbanDefenses();  // virtual slot 0
    // XP2 declaration 0x24701a0
    AdjustCitiesUrbanDefenses();
    // XP2 declaration 0x23458e0
    static const char * GetTypeName();
    // XP2 declaration 0x23458f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityAttacksPerTurn {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(city_range_attack::District& center) const;
    bool Remove(city_range_attack::District& center) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAttacksPerTurn
public:
    // XP2 declaration 0x2435a30
    virtual ~AdjustCityAttacksPerTurn();  // virtual slot 0
    // XP2 declaration 0x2578770
    AdjustCityAttacksPerTurn();
    // XP2 declaration 0x23a2a80
    static const char * GetTypeName();
    // XP2 declaration 0x23a2a90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCitySiegeProtection {
    bool protect = false;
    bool Initialize(std::optional<bool> protected_value = {});
    bool Apply(Record&, unit_lifetime::Manager&) const;
    bool Remove(Record&, unit_lifetime::Manager&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitySiegeProtection
public:
    // XP2 declaration 0x2435c70
    virtual ~AdjustCitySiegeProtection();  // virtual slot 0
    // XP2 declaration 0x257e870
    AdjustCitySiegeProtection();
    // XP2 declaration 0x23a3b40
    static const char * GetTypeName();
    // XP2 declaration 0x23a3b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityPreventBypassOuterDefenses {
    bool Initialize();
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPreventBypassOuterDefenses
public:
    // XP2 declaration 0x24376f0
    virtual ~AdjustCityPreventBypassOuterDefenses();  // virtual slot 0
    // XP2 declaration 0x25eca60
    AdjustCityPreventBypassOuterDefenses();
    // XP2 declaration 0x23cf200
    static const char * GetTypeName();
    // XP2 declaration 0x23cf210
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityPreventMeleeAttackOuterDefenses {
    bool Initialize();
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses
public:
    // XP2 declaration 0x2437710
    virtual ~AdjustCityPreventMeleeAttackOuterDefenses();  // virtual slot 0
    // XP2 declaration 0x25ecfa0
    AdjustCityPreventMeleeAttackOuterDefenses();
    // XP2 declaration 0x23cf250
    static const char * GetTypeName();
    // XP2 declaration 0x23cf260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

// District::EditCity may fail. Its result is the input to the two effect methods.
struct AdjustDistrictAttackRange {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record* city) const;
    bool Remove(Record* city) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAttackRange
public:
    // XP2 declaration 0x2437870
    virtual ~AdjustDistrictAttackRange();  // virtual slot 0
    // XP2 declaration 0x25f0ac0
    AdjustDistrictAttackRange();
    // XP2 declaration 0x23cfe00
    static const char * GetTypeName();
    // XP2 declaration 0x23cfe10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityHitPoints {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHitPoints
public:
    // XP2 declaration 0x2430e10
    virtual ~AdjustCityHitPoints();  // virtual slot 0
    // XP2 declaration 0x24684f0
    AdjustCityHitPoints();
    // XP2 declaration 0x23437e0
    static const char * GetTypeName();
    // XP2 declaration 0x23437f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityInnerDefense {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityInnerDefense
public:
    // XP2 declaration 0x2431360
    virtual ~AdjustCityInnerDefense();  // virtual slot 0
    // XP2 declaration 0x24752c0
    AdjustCityInnerDefense();
    // XP2 declaration 0x2347170
    static const char * GetTypeName();
    // XP2 declaration 0x2347180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityOuterDefense {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityOuterDefense
public:
    // XP2 declaration 0x2431380
    virtual ~AdjustCityOuterDefense();  // virtual slot 0
    // XP2 declaration 0x2475820
    AdjustCityOuterDefense();
    // XP2 declaration 0x2347250
    static const char * GetTypeName();
    // XP2 declaration 0x2347260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityRangedStrike {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityRangedStrike
public:
    // XP2 declaration 0x2431440
    virtual ~AdjustCityRangedStrike();  // virtual slot 0
    // XP2 declaration 0x24779d0
    AdjustCityRangedStrike();
    // XP2 declaration 0x23478a0
    static const char * GetTypeName();
    // XP2 declaration 0x23478b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityAirDefenseBonus {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAirDefenseBonus
public:
    // XP2 declaration 0x2435970
    virtual ~AdjustCityAirDefenseBonus();  // virtual slot 0
    // XP2 declaration 0x2576730
    AdjustCityAirDefenseBonus();
    // XP2 declaration 0x23a24c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a24d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityCombatBonus {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityCombatBonus
public:
    // XP2 declaration 0x2435a70
    virtual ~AdjustCityCombatBonus();  // virtual slot 0
    // XP2 declaration 0x2579230
    AdjustCityCombatBonus();
    // XP2 declaration 0x23a2c70
    static const char * GetTypeName();
    // XP2 declaration 0x23a2c80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityFriendlyCombatBonus {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityFriendlyCombatBonus
public:
    // XP2 declaration 0x2437650
    virtual ~AdjustCityFriendlyCombatBonus();  // virtual slot 0
    // XP2 declaration 0x25eafa0
    AdjustCityFriendlyCombatBonus();
    // XP2 declaration 0x23ced60
    static const char * GetTypeName();
    // XP2 declaration 0x23ced70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::city_combat
