#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/GreatPeople.hpp"

namespace GameCore::Unit { struct Instance; }
namespace Simulation::RangedOperations { struct Actor; }

namespace GameEffects::Effects {

// Initialize receives definition collection indexes and signed Q8 Amounts.
// Linux XP2 RVA 0x2432740
struct AdjustPlayerYieldModifierPerEarnedGreatPerson {
    Simulation::GreatPeople::Int yield = 0, amount = 0;
    bool Initialize(Simulation::GreatPeople::Int yield_type = 0, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::GreatPeoplePoints&) const;
    bool Remove(GameCore::Player::GreatPeoplePoints&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a60d0
    static void Construct();
};

// Linux XP2 RVA 0x2431e00
struct AdjustGreatPersonPatronageDiscountPercent {
    Simulation::GreatPeople::Int yield = Simulation::GreatPeople::none, amount = 0;
    bool Initialize(Simulation::GreatPeople::Int yield_type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::GreatPeoplePoints&) const;
    bool Remove(GameCore::Player::GreatPeoplePoints&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248e5a0
    static void Construct();
};

// Linux XP2 RVA 0x2431e20
struct AdjustGreatPersonPointPercent {
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none, amount = 0;
    bool Initialize(Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::GreatPeoplePoints&) const;
    bool Remove(GameCore::Player::GreatPeoplePoints&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248eb00
    static void Construct();
};

// Linux XP2 RVA 0x2431e40
struct AdjustGreatPersonPoints {
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none;
    Simulation::GreatPeople::Q8 amount = 0;
    bool Initialize(Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::GreatPeoplePoints&) const;
    bool Remove(GameCore::Player::GreatPeoplePoints&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248f090
    static void Construct();
};

// Linux XP2 RVA 0x2431e60
struct AdjustGreatPersonPointsRefundPercent {
    Simulation::GreatPeople::Int amount = 0;
    bool Initialize(Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::GreatPeoplePoints&) const;
    bool Remove(GameCore::Player::GreatPeoplePoints&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248f600
    static void Construct();
};

// Linux XP2 RVA 0x2432080
struct AdjustPlayerFreeGreatPersonPoints {
    Simulation::GreatPeople::Int amount = 0;
    bool Initialize(Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(GameCore::Player::GreatPeoplePoints&) const;
    bool Remove(GameCore::Player::GreatPeoplePoints&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24951a0
    static void Construct();
};

// Linux XP2 RVA 0x2437bc0
struct AdjustNoGreatPersonPoints {
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none;
    bool Initialize(Simulation::GreatPeople::Int type = Simulation::GreatPeople::none);
    bool Apply(GameCore::Player::GreatPeoplePoints&) const;
    bool Remove(GameCore::Player::GreatPeoplePoints&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f9410
    static void Construct();
};

// Linux XP2 RVA 0x2431de0
struct AdjustGreatPersonGuarantee {
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none, era = Simulation::GreatPeople::none;
    bool Initialize(Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Int era_type = Simulation::GreatPeople::none);
    bool Apply(GameCore::Game::GreatPeople&, const Simulation::GreatPeople::Player&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248e040
    static void Construct();
};

// Linux XP2 RVA 0x24344d0
struct GrantFreeGreatPersonClassInCity {
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none, amount = 0;
    bool Initialize(Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(GameCore::Game::GreatPeople&, const GameCore::City::Instance&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e6030
    static void Construct();
};

// Linux XP2 RVA 0x2435ab0
struct AdjustCityGreatPersonPointsModifier {
    Simulation::GreatPeople::Int amount = 0;
    bool Initialize(Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(Simulation::GreatPeople::CityView&) const;
    bool Remove(Simulation::GreatPeople::CityView&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2579cf0
    static void Construct();
};

// Linux XP2 RVA 0x24312e0
struct AdjustCityHappinessGreatPerson {
    Simulation::Happiness level = Simulation::Happiness::None;
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none, amount = 0;
    bool Initialize(Simulation::Happiness state = Simulation::Happiness::None, Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(Simulation::CityYields&) const;
    bool Remove(Simulation::CityYields&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2473d10
    static void Construct();
};

// Linux XP2 RVA 0x2435de0
struct AdjustDistrictGreatPersonPoints {
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none;
    Simulation::GreatPeople::Q8 amount = 0;
    bool multiplicative = false;
    bool Initialize(Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0, bool multiply = false);
    bool Apply(Simulation::GreatPeople::District&) const;
    bool Remove(Simulation::GreatPeople::District&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2581ed0
    static void Construct();
};

// Linux XP2 RVA 0x24330c0
struct AdjustUnitGreatPersonCharges {
    Simulation::GreatPeople::Int amount = 0;
    bool Initialize(Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(const Simulation::GreatPeople::GreatGrants&, GameCore::Unit::Instance&) const;
    bool Remove(const Simulation::GreatPeople::GreatGrants&, GameCore::Unit::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bbd70
    static void Construct();
};

// Linux XP2 RVA 0x2433080
struct AdjustUnitGreatPeoplePointsPerKill {
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none, amount = 0;
    bool Initialize(Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(Simulation::RangedOperations::Actor*) const;
    bool Remove(Simulation::RangedOperations::Actor*) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bb2b0
    static void Construct();
};

// Linux XP2 RVA 0x24330a0
struct AdjustUnitGreatPeoplePointsPerKillStrength {
    Simulation::GreatPeople::Int person_class = Simulation::GreatPeople::none, amount = 0;
    bool Initialize(Simulation::GreatPeople::Int type = Simulation::GreatPeople::none, Simulation::GreatPeople::Q8 amount_q8 = 0);
    bool Apply(Simulation::RangedOperations::Actor*) const;
    bool Remove(Simulation::RangedOperations::Actor*) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bb810
    static void Construct();
};

} // namespace GameEffects::Effects
