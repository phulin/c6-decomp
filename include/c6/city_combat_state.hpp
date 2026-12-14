#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x23458e0
    static const char * GetTypeName();
    // XP2 declaration 0x23458f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431120
    void Destruct();
    // XP2 declaration 0x24701a0
    static void Construct();
};

struct AdjustCityAttacksPerTurn {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(city_range_attack::District& center) const;
    bool Remove(city_range_attack::District& center) const;

public:
    // XP2 declaration 0x23a2a80
    static const char * GetTypeName();
    // XP2 declaration 0x23a2a90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435a30
    void Destruct();
    // XP2 declaration 0x2578770
    static void Construct();
};

struct AdjustCitySiegeProtection {
    bool protect = false;
    bool Initialize(std::optional<bool> protected_value = {});
    bool Apply(Record&, unit_lifetime::Manager&) const;
    bool Remove(Record&, unit_lifetime::Manager&) const;

public:
    // XP2 declaration 0x23a3b40
    static const char * GetTypeName();
    // XP2 declaration 0x23a3b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435c70
    void Destruct();
    // XP2 declaration 0x257e870
    static void Construct();
};

struct AdjustCityPreventBypassOuterDefenses {
    bool Initialize();
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23cf200
    static const char * GetTypeName();
    // XP2 declaration 0x23cf210
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24376f0
    void Destruct();
    // XP2 declaration 0x25eca60
    static void Construct();
};

struct AdjustCityPreventMeleeAttackOuterDefenses {
    bool Initialize();
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23cf250
    static const char * GetTypeName();
    // XP2 declaration 0x23cf260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437710
    void Destruct();
    // XP2 declaration 0x25ecfa0
    static void Construct();
};

// District::EditCity may fail. Its result is the input to the two effect methods.
struct AdjustDistrictAttackRange {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record* city) const;
    bool Remove(Record* city) const;

public:
    // XP2 declaration 0x23cfe00
    static const char * GetTypeName();
    // XP2 declaration 0x23cfe10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437870
    void Destruct();
    // XP2 declaration 0x25f0ac0
    static void Construct();
};

struct AdjustCityHitPoints {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23437e0
    static const char * GetTypeName();
    // XP2 declaration 0x23437f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430e10
    void Destruct();
    // XP2 declaration 0x24684f0
    static void Construct();
};

struct AdjustCityInnerDefense {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x2347170
    static const char * GetTypeName();
    // XP2 declaration 0x2347180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431360
    void Destruct();
    // XP2 declaration 0x24752c0
    static void Construct();
};

struct AdjustCityOuterDefense {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x2347250
    static const char * GetTypeName();
    // XP2 declaration 0x2347260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431380
    void Destruct();
    // XP2 declaration 0x2475820
    static void Construct();
};

struct AdjustCityRangedStrike {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23478a0
    static const char * GetTypeName();
    // XP2 declaration 0x23478b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431440
    void Destruct();
    // XP2 declaration 0x24779d0
    static void Construct();
};

struct AdjustCityAirDefenseBonus {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23a24c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a24d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435970
    void Destruct();
    // XP2 declaration 0x2576730
    static void Construct();
};

struct AdjustCityCombatBonus {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23a2c70
    static const char * GetTypeName();
    // XP2 declaration 0x23a2c80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435a70
    void Destruct();
    // XP2 declaration 0x2579230
    static void Construct();
};

struct AdjustCityFriendlyCombatBonus {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8 = {});
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23ced60
    static const char * GetTypeName();
    // XP2 declaration 0x23ced70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437650
    void Destruct();
    // XP2 declaration 0x25eafa0
    static void Construct();
};

} // namespace c6::city_combat
