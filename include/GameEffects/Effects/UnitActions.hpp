#pragma once

#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Unit/Commands/Relocation.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436580
struct AdjustUnitParadropAbility {
    bool enabled = false;
    bool Initialize(std::optional<bool> can_drop);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25958a0
    static void Construct();
};

// Linux XP2 RVA 0x2438610
struct AdjustUnitJumpAbility {
    Simulation::RelocationCommands::Int range = 0;
    bool Initialize(std::optional<Simulation::RelocationCommands::Int> range_q8);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2614360
    static void Construct();
};

// Linux XP2 RVA 0x2433600
struct AdjustUnitRaiding {
    bool enabled = false;
    Simulation::CoastalRaid::Id bonus = 0;
    bool Initialize(bool can_raid = false, Simulation::CoastalRaid::Id bonus_q8 = 0);
    bool Apply(Simulation::CoastalRaid::Modifiers&) const;
    bool Remove(Simulation::CoastalRaid::Modifiers&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c7010
    static void Construct();
};

// Linux XP2 RVA 0x2438440
struct AdjustUnitAdvancedCoastalRaid {
    bool enabled = false;
    bool Initialize(bool use_advanced = false);
    bool Apply(Simulation::CoastalRaid::Modifiers&) const;
    bool Remove(Simulation::CoastalRaid::Modifiers&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260fd80
    static void Construct();
};

// Linux XP2 RVA 0x2433be0
struct CityLevyUnitsInTerritory {
    Simulation::DismissalCommands::Int type = -1, duration = 0;
    bool Initialize(std::optional<Simulation::DismissalCommands::Int> definition, std::optional<Simulation::DismissalCommands::Int> duration_q8);
    bool Apply(Simulation::DismissalCommands::State&, const GameCore::City::Instance&) const;
    bool Remove(const GameCore::City::Instance&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24d2a70
    static void Construct();
};

// Linux XP2 RVA 0x2430e90
struct AddExpendedGreatPersonTiles {
    Simulation::GreatPeople::Int amount = 0;
    bool Initialize(std::optional<Simulation::GreatPeople::Q8> amount_q8);
    bool Apply(Simulation::GreatPeople::ActivationCity&) const;
    bool Remove(Simulation::GreatPeople::ActivationCity&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2469ab0
    static void Construct();
};

} // namespace GameEffects::Effects
