#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Turn.hpp"
#include "GameCore/Combat/Manager.hpp"

namespace Simulation::CityTransfer { struct CityRules; }
namespace Simulation::FoundCity { struct Player; }
namespace GameCore::City { struct Placement; }
namespace Simulation::CityRangeAttack { struct District; }

namespace Simulation::Combat {

// Both unit strength queries use the working city on the defender's plot.
// The anti-air query uses the owning city at the target instead.
struct CityCombatPlots {
    const GameCore::City::Placement& world;
    PlotCoord defender, target;
    std::function<std::int32_t(std::int32_t)> suzerain;
    std::function<bool(std::int32_t, std::int32_t)> teams_friendly;
    [[nodiscard]] const GameCore::City::Instance* WorkingCity() const;
    [[nodiscard]] const GameCore::City::Instance* OwningCity() const;
};

std::int32_t GetCityCombatBonus(const MeleeUnit&, const MeleeContext&);
std::int32_t GetCityFriendlyCombatBonus(const MeleeUnit&, const MeleeContext&);

} // namespace Simulation::Combat

namespace Simulation::CityCombat {
using Int = std::int32_t;

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431120
struct AdjustCitiesUrbanDefenses {
    Simulation::CityCombat::Int defense_value = 0;
    bool Initialize(std::optional<Simulation::CityCombat::Int> defense_value_q8 = {});
    bool Apply(Simulation::CityTransfer::CityRules&, const Simulation::FoundCity::Player&) const;
    bool Remove(Simulation::CityTransfer::CityRules&, const Simulation::FoundCity::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24701a0
    static void Construct();
};

// Linux XP2 RVA 0x2435a30
struct AdjustCityAttacksPerTurn {
    Simulation::CityCombat::Int amount = 0;
    bool Initialize(std::optional<Simulation::CityCombat::Int> amount_q8 = {});
    bool Apply(Simulation::CityRangeAttack::District& center) const;
    bool Remove(Simulation::CityRangeAttack::District& center) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2578770
    static void Construct();
};

// Linux XP2 RVA 0x2435c70
struct AdjustCitySiegeProtection {
    bool protect = false;
    bool Initialize(std::optional<bool> protected_value = {});
    bool Apply(GameCore::City::Instance&, GameCore::Unit::Manager&) const;
    bool Remove(GameCore::City::Instance&, GameCore::Unit::Manager&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257e870
    static void Construct();
};

// Linux XP2 RVA 0x24376f0
struct AdjustCityPreventBypassOuterDefenses {
    bool Initialize();
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25eca60
    static void Construct();
};

// Linux XP2 RVA 0x2437710
struct AdjustCityPreventMeleeAttackOuterDefenses {
    bool Initialize();
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ecfa0
    static void Construct();
};

// District::EditCity may fail. Its result is the input to the two effect methods.
// Linux XP2 RVA 0x2437870
struct AdjustDistrictAttackRange {
    Simulation::CityCombat::Int amount = 0;
    bool Initialize(std::optional<Simulation::CityCombat::Int> amount_q8 = {});
    bool Apply(GameCore::City::Instance* city) const;
    bool Remove(GameCore::City::Instance* city) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f0ac0
    static void Construct();
};

// Linux XP2 RVA 0x2430e10
struct AdjustCityHitPoints {
    Simulation::CityCombat::Int amount = 0;
    bool Initialize(std::optional<Simulation::CityCombat::Int> amount_q8 = {});
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24684f0
    static void Construct();
};

// Linux XP2 RVA 0x2431360
struct AdjustCityInnerDefense {
    Simulation::CityCombat::Int amount = 0;
    bool Initialize(std::optional<Simulation::CityCombat::Int> amount_q8 = {});
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24752c0
    static void Construct();
};

// Linux XP2 RVA 0x2431380
struct AdjustCityOuterDefense {
    Simulation::CityCombat::Int amount = 0;
    bool Initialize(std::optional<Simulation::CityCombat::Int> amount_q8 = {});
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2475820
    static void Construct();
};

// Linux XP2 RVA 0x2431440
struct AdjustCityRangedStrike {
    Simulation::CityCombat::Int amount = 0;
    bool Initialize(std::optional<Simulation::CityCombat::Int> amount_q8 = {});
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24779d0
    static void Construct();
};

// Linux XP2 RVA 0x2435970
struct AdjustCityAirDefenseBonus {
    Simulation::CityCombat::Int amount = 0;
    bool Initialize(std::optional<Simulation::CityCombat::Int> amount_q8 = {});
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2576730
    static void Construct();
};

// Linux XP2 RVA 0x2435a70
struct AdjustCityCombatBonus {
    Simulation::CityCombat::Int amount = 0;
    bool Initialize(std::optional<Simulation::CityCombat::Int> amount_q8 = {});
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2579230
    static void Construct();
};

// Linux XP2 RVA 0x2437650
struct AdjustCityFriendlyCombatBonus {
    Simulation::CityCombat::Int amount = 0;
    bool Initialize(std::optional<Simulation::CityCombat::Int> amount_q8 = {});
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25eafa0
    static void Construct();
};

} // namespace GameEffects::Effects
