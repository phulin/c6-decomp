#pragma once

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

};

struct AdjustGreatPersonPatronageDiscountPercent {
    Int yield = none, amount = 0;
    bool Initialize(Int yield_type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

};

struct AdjustGreatPersonPointPercent {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

};

struct AdjustGreatPersonPoints {
    Int person_class = none;
    Q8 amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

};

struct AdjustGreatPersonPointsRefundPercent {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

};

struct AdjustPlayerFreeGreatPersonPoints {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

};

struct AdjustNoGreatPersonPoints {
    Int person_class = none;
    bool Initialize(Int type = none);
    bool Apply(GreatPeoplePoints&) const;
    bool Remove(GreatPeoplePoints&) const;

};

struct AdjustGreatPersonGuarantee {
    Int person_class = none, era = none;
    bool Initialize(Int type = none, Int era_type = none);
    bool Apply(GreatPeople&, const Player&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantFreeGreatPersonClassInCity {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(GreatPeople&, const found_city::Record&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustCityGreatPersonPointsModifier {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(CityView&) const;
    bool Remove(CityView&) const;

};

struct AdjustCityHappinessGreatPerson {
    Happiness level = Happiness::None;
    Int person_class = none, amount = 0;
    bool Initialize(Happiness state = Happiness::None, Int type = none, Q8 amount_q8 = 0);
    bool Apply(CityYields&) const;
    bool Remove(CityYields&) const;

};

struct AdjustDistrictGreatPersonPoints {
    Int person_class = none;
    Q8 amount = 0;
    bool multiplicative = false;
    bool Initialize(Int type = none, Q8 amount_q8 = 0, bool multiply = false);
    bool Apply(District&) const;
    bool Remove(District&) const;

};

struct AdjustUnitGreatPersonCharges {
    Int amount = 0;
    bool Initialize(Q8 amount_q8 = 0);
    bool Apply(const GreatGrants&, initialization::StartingUnit&) const;
    bool Remove(const GreatGrants&, initialization::StartingUnit&) const;

};

struct AdjustUnitGreatPeoplePointsPerKill {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(ranged_operations::Actor*) const;
    bool Remove(ranged_operations::Actor*) const;

};

struct AdjustUnitGreatPeoplePointsPerKillStrength {
    Int person_class = none, amount = 0;
    bool Initialize(Int type = none, Q8 amount_q8 = 0);
    bool Apply(ranged_operations::Actor*) const;
    bool Remove(ranged_operations::Actor*) const;

};

} // namespace c6::great_people
