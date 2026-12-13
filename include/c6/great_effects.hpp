#pragma once

#include "c6/great_people.hpp"

namespace c6::initialization { struct StartingUnit; }
namespace c6::ranged_operations { struct Actor; }

namespace c6::great_people {

// Initialize receives definition collection indexes and signed Q8 Amounts.
struct AdjustPlayerYieldModifierPerEarnedGreatPerson {
    Int yield = 0, amount = 0;
    bool Initialize(Int yield_type = 0, Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson
public:
    // XP2 declaration 0x2432740
    virtual ~AdjustPlayerYieldModifierPerEarnedGreatPerson();  // virtual slot 0
    // XP2 declaration 0x24a60d0
    AdjustPlayerYieldModifierPerEarnedGreatPerson();
    // XP2 declaration 0x2352af0
    static const char * GetTypeName();
    // XP2 declaration 0x2352b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGreatPersonPatronageDiscountPercent {
    Int yield = none, amount = 0;
    bool Initialize(Int yield_type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent
public:
    // XP2 declaration 0x2431e00
    virtual ~AdjustGreatPersonPatronageDiscountPercent();  // virtual slot 0
    // XP2 declaration 0x248e5a0
    AdjustGreatPersonPatronageDiscountPercent();
    // XP2 declaration 0x234d0a0
    static const char * GetTypeName();
    // XP2 declaration 0x234d0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGreatPersonPointPercent {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPointPercent
public:
    // XP2 declaration 0x2431e20
    virtual ~AdjustGreatPersonPointPercent();  // virtual slot 0
    // XP2 declaration 0x248eb00
    AdjustGreatPersonPointPercent();
    // XP2 declaration 0x234d1c0
    static const char * GetTypeName();
    // XP2 declaration 0x234d1d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGreatPersonPoints {
    Int person_class = none;
    Q8 amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPoints
public:
    // XP2 declaration 0x2431e40
    virtual ~AdjustGreatPersonPoints();  // virtual slot 0
    // XP2 declaration 0x248f090
    AdjustGreatPersonPoints();
    // XP2 declaration 0x234d2e0
    static const char * GetTypeName();
    // XP2 declaration 0x234d2f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGreatPersonPointsRefundPercent {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPointsRefundPercent
public:
    // XP2 declaration 0x2431e60
    virtual ~AdjustGreatPersonPointsRefundPercent();  // virtual slot 0
    // XP2 declaration 0x248f600
    AdjustGreatPersonPointsRefundPercent();
    // XP2 declaration 0x234d460
    static const char * GetTypeName();
    // XP2 declaration 0x234d470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerFreeGreatPersonPoints {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints
public:
    // XP2 declaration 0x2432080
    virtual ~AdjustPlayerFreeGreatPersonPoints();  // virtual slot 0
    // XP2 declaration 0x24951a0
    AdjustPlayerFreeGreatPersonPoints();
    // XP2 declaration 0x234e770
    static const char * GetTypeName();
    // XP2 declaration 0x234e780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustNoGreatPersonPoints {
    Int person_class = none;
    bool Initialize(Int type = none);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNoGreatPersonPoints
public:
    // XP2 declaration 0x2437bc0
    virtual ~AdjustNoGreatPersonPoints();  // virtual slot 0
    // XP2 declaration 0x25f9410
    AdjustNoGreatPersonPoints();
    // XP2 declaration 0x23d2290
    static const char * GetTypeName();
    // XP2 declaration 0x23d22a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGreatPersonGuarantee {
    Int person_class = none, era = none;
    bool Initialize(Int type = none, Int era_type = none);
    bool Apply(GreatPeople&, const Player&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonGuarantee
public:
    // XP2 declaration 0x2431de0
    virtual ~AdjustGreatPersonGuarantee();  // virtual slot 0
    // XP2 declaration 0x248e040
    AdjustGreatPersonGuarantee();
    // XP2 declaration 0x234cf70
    static const char * GetTypeName();
    // XP2 declaration 0x234cf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantFreeGreatPersonClassInCity {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeople&, const found_city::Record&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeGreatPersonClassInCity
public:
    // XP2 declaration 0x24344d0
    virtual ~GrantFreeGreatPersonClassInCity();  // virtual slot 0
    // XP2 declaration 0x24e6030
    GrantFreeGreatPersonClassInCity();
    // XP2 declaration 0x236ab40
    static const char * GetTypeName();
    // XP2 declaration 0x236ab50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityGreatPersonPointsModifier {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(CityView&) const;
    bool Remove(CityView&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGreatPersonPointsModifier
public:
    // XP2 declaration 0x2435ab0
    virtual ~AdjustCityGreatPersonPointsModifier();  // virtual slot 0
    // XP2 declaration 0x2579cf0
    AdjustCityGreatPersonPointsModifier();
    // XP2 declaration 0x23a2e30
    static const char * GetTypeName();
    // XP2 declaration 0x23a2e40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityHappinessGreatPerson {
    Happiness level = Happiness::None;
    Int person_class = none, amount = 0;
    bool Initialize(Happiness state = Happiness::None, Int type = none, Q8 amount_q8 = 0);
    bool Apply(CityYields&) const;
    bool Remove(CityYields&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHappinessGreatPerson
public:
    // XP2 declaration 0x24312e0
    virtual ~AdjustCityHappinessGreatPerson();  // virtual slot 0
    // XP2 declaration 0x2473d10
    AdjustCityHappinessGreatPerson();
    // XP2 declaration 0x2346cd0
    static const char * GetTypeName();
    // XP2 declaration 0x2346ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictGreatPersonPoints {
    Int person_class = none;
    Q8 amount = 0;
    bool multiplicative = false;
    bool Initialize(Int type = none, Q8 amount_q8 = 0, bool multiply = false);
    bool Apply(District&) const;
    bool Remove(District&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictGreatPersonPoints
public:
    // XP2 declaration 0x2435de0
    virtual ~AdjustDistrictGreatPersonPoints();  // virtual slot 0
    // XP2 declaration 0x2581ed0
    AdjustDistrictGreatPersonPoints();
    // XP2 declaration 0x23a4a10
    static const char * GetTypeName();
    // XP2 declaration 0x23a4a20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitGreatPersonCharges {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(const GreatGrants&, initialization::StartingUnit&) const;
    bool Remove(const GreatGrants&, initialization::StartingUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPersonCharges
public:
    // XP2 declaration 0x24330c0
    virtual ~AdjustUnitGreatPersonCharges();  // virtual slot 0
    // XP2 declaration 0x24bbd70
    AdjustUnitGreatPersonCharges();
    // XP2 declaration 0x2357f80
    static const char * GetTypeName();
    // XP2 declaration 0x2357f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitGreatPeoplePointsPerKill {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(ranged_operations::Actor*) const;
    bool Remove(ranged_operations::Actor*) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill
public:
    // XP2 declaration 0x2433080
    virtual ~AdjustUnitGreatPeoplePointsPerKill();  // virtual slot 0
    // XP2 declaration 0x24bb2b0
    AdjustUnitGreatPeoplePointsPerKill();
    // XP2 declaration 0x2357cf0
    static const char * GetTypeName();
    // XP2 declaration 0x2357d00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitGreatPeoplePointsPerKillStrength {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(ranged_operations::Actor*) const;
    bool Remove(ranged_operations::Actor*) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength
public:
    // XP2 declaration 0x24330a0
    virtual ~AdjustUnitGreatPeoplePointsPerKillStrength();  // virtual slot 0
    // XP2 declaration 0x24bb810
    AdjustUnitGreatPeoplePointsPerKillStrength();
    // XP2 declaration 0x2357e60
    static const char * GetTypeName();
    // XP2 declaration 0x2357e70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::great_people
