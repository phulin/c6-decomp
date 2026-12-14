#pragma once

#include "xp2/types.hpp"

#include "c6/great_people/great_people.hpp"

namespace c6::initialization { struct StartingUnit; }
namespace c6::ranged_operations { struct Actor; }

namespace c6::great_people {

// Initialize receives definition collection indexes and signed Q8 Amounts.
struct AdjustPlayerYieldModifierPerEarnedGreatPerson {
    Int yield = 0, amount = 0;
    bool Initialize(Int yield_type = 0, Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

public:
    // XP2 declaration 0x2352af0
    static const char * GetTypeName();
    // XP2 declaration 0x2352b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432740
    void Destruct();
    // XP2 declaration 0x24a60d0
    static void Construct();
};

struct AdjustGreatPersonPatronageDiscountPercent {
    Int yield = none, amount = 0;
    bool Initialize(Int yield_type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

public:
    // XP2 declaration 0x234d0a0
    static const char * GetTypeName();
    // XP2 declaration 0x234d0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431e00
    void Destruct();
    // XP2 declaration 0x248e5a0
    static void Construct();
};

struct AdjustGreatPersonPointPercent {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

public:
    // XP2 declaration 0x234d1c0
    static const char * GetTypeName();
    // XP2 declaration 0x234d1d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431e20
    void Destruct();
    // XP2 declaration 0x248eb00
    static void Construct();
};

struct AdjustGreatPersonPoints {
    Int person_class = none;
    Q8 amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

public:
    // XP2 declaration 0x234d2e0
    static const char * GetTypeName();
    // XP2 declaration 0x234d2f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431e40
    void Destruct();
    // XP2 declaration 0x248f090
    static void Construct();
};

struct AdjustGreatPersonPointsRefundPercent {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

public:
    // XP2 declaration 0x234d460
    static const char * GetTypeName();
    // XP2 declaration 0x234d470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431e60
    void Destruct();
    // XP2 declaration 0x248f600
    static void Construct();
};

struct AdjustPlayerFreeGreatPersonPoints {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

public:
    // XP2 declaration 0x234e770
    static const char * GetTypeName();
    // XP2 declaration 0x234e780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432080
    void Destruct();
    // XP2 declaration 0x24951a0
    static void Construct();
};

struct AdjustNoGreatPersonPoints {
    Int person_class = none;
    bool Initialize(Int type = none);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

public:
    // XP2 declaration 0x23d2290
    static const char * GetTypeName();
    // XP2 declaration 0x23d22a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437bc0
    void Destruct();
    // XP2 declaration 0x25f9410
    static void Construct();
};

struct AdjustGreatPersonGuarantee {
    Int person_class = none, era = none;
    bool Initialize(Int type = none, Int era_type = none);
    bool Apply(GreatPeople&, const Player&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x234cf70
    static const char * GetTypeName();
    // XP2 declaration 0x234cf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431de0
    void Destruct();
    // XP2 declaration 0x248e040
    static void Construct();
};

struct GrantFreeGreatPersonClassInCity {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeople&, const found_city::Record&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236ab40
    static const char * GetTypeName();
    // XP2 declaration 0x236ab50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24344d0
    void Destruct();
    // XP2 declaration 0x24e6030
    static void Construct();
};

struct AdjustCityGreatPersonPointsModifier {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(CityView&) const;
    bool Remove(CityView&) const;

public:
    // XP2 declaration 0x23a2e30
    static const char * GetTypeName();
    // XP2 declaration 0x23a2e40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435ab0
    void Destruct();
    // XP2 declaration 0x2579cf0
    static void Construct();
};

struct AdjustCityHappinessGreatPerson {
    Happiness level = Happiness::None;
    Int person_class = none, amount = 0;
    bool Initialize(Happiness state = Happiness::None, Int type = none, Q8 amount_q8 = 0);
    bool Apply(CityYields&) const;
    bool Remove(CityYields&) const;

public:
    // XP2 declaration 0x2346cd0
    static const char * GetTypeName();
    // XP2 declaration 0x2346ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24312e0
    void Destruct();
    // XP2 declaration 0x2473d10
    static void Construct();
};

struct AdjustDistrictGreatPersonPoints {
    Int person_class = none;
    Q8 amount = 0;
    bool multiplicative = false;
    bool Initialize(Int type = none, Q8 amount_q8 = 0, bool multiply = false);
    bool Apply(District&) const;
    bool Remove(District&) const;

public:
    // XP2 declaration 0x23a4a10
    static const char * GetTypeName();
    // XP2 declaration 0x23a4a20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435de0
    void Destruct();
    // XP2 declaration 0x2581ed0
    static void Construct();
};

struct AdjustUnitGreatPersonCharges {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(const GreatGrants&, initialization::StartingUnit&) const;
    bool Remove(const GreatGrants&, initialization::StartingUnit&) const;

public:
    // XP2 declaration 0x2357f80
    static const char * GetTypeName();
    // XP2 declaration 0x2357f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24330c0
    void Destruct();
    // XP2 declaration 0x24bbd70
    static void Construct();
};

struct AdjustUnitGreatPeoplePointsPerKill {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(ranged_operations::Actor*) const;
    bool Remove(ranged_operations::Actor*) const;

public:
    // XP2 declaration 0x2357cf0
    static const char * GetTypeName();
    // XP2 declaration 0x2357d00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433080
    void Destruct();
    // XP2 declaration 0x24bb2b0
    static void Construct();
};

struct AdjustUnitGreatPeoplePointsPerKillStrength {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(ranged_operations::Actor*) const;
    bool Remove(ranged_operations::Actor*) const;

public:
    // XP2 declaration 0x2357e60
    static const char * GetTypeName();
    // XP2 declaration 0x2357e70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24330a0
    void Destruct();
    // XP2 declaration 0x24bb810
    static void Construct();
};

} // namespace c6::great_people
