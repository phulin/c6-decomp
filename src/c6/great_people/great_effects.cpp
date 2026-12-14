#include "c6/great_people/great_effects.hpp"

#include "c6/found_city/found_city.hpp"
#include "c6/great_people/great_grants.hpp"
#include "c6/player_effects/player_effects.hpp"
#include "c6/ranged_operations/ranged_operations.hpp"

namespace c6::great_people {
namespace {
using player_effects::AsInt;

Int negate(Int amount) {
    return Int(0u - std::uint32_t(amount));
}
} // namespace

// Linux XP2 RVA 0x2352b10
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Initialize(Int yield_type, Q8 amount_q8) {
    yield = yield_type;
    amount = AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2352bd0
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Apply(GreatPeoplePoints& points) const {
    points.ChangeYieldModifierPerEarnedGreatPerson(yield, amount * 256);
    return true;
}

// Linux XP2 RVA 0x2352c20
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Remove(GreatPeoplePoints& points) const {
    points.ChangeYieldModifierPerEarnedGreatPerson(yield, negate(amount * 256));
    return true;
}

// Linux XP2 RVA 0x234d0c0
bool AdjustGreatPersonPatronageDiscountPercent::Initialize(Int yield_type, Q8 amount_q8) {
    amount = AsInt(amount_q8);
    yield = yield_type;
    return true;
}

// Linux XP2 RVA 0x234d180
bool AdjustGreatPersonPatronageDiscountPercent::Apply(GreatPeoplePoints& points) const {
    points.ChangePatronageDiscountPercent(yield, amount);
    return false;
}

// Linux XP2 RVA 0x234d1a0
bool AdjustGreatPersonPatronageDiscountPercent::Remove(GreatPeoplePoints& points) const {
    points.ChangePatronageDiscountPercent(yield, negate(amount));
    return false;
}

// Linux XP2 RVA 0x234d1e0
bool AdjustGreatPersonPointPercent::Initialize(Int type, Q8 amount_q8) {
    amount = AsInt(amount_q8);
    person_class = type;
    return true;
}

// Linux XP2 RVA 0x234d2a0
bool AdjustGreatPersonPointPercent::Apply(GreatPeoplePoints& points) const {
    points.ChangeBonusPointsPerTurnPercent(person_class, amount);
    return false;
}

// Linux XP2 RVA 0x234d2c0
bool AdjustGreatPersonPointPercent::Remove(GreatPeoplePoints& points) const {
    points.ChangeBonusPointsPerTurnPercent(person_class, negate(amount));
    return false;
}

// Linux XP2 RVA 0x234d300
bool AdjustGreatPersonPoints::Initialize(Int type, Q8 amount_q8) {
    amount = AsInt(amount_q8) * 256;
    person_class = type;
    return true;
}

// Linux XP2 RVA 0x234d3c0
bool AdjustGreatPersonPoints::Apply(GreatPeoplePoints& points) const {
    points.ChangeBonusPointsPerTurn(person_class, amount);
    return false;
}

// Linux XP2 RVA 0x234d410
bool AdjustGreatPersonPoints::Remove(GreatPeoplePoints& points) const {
    points.ChangeBonusPointsPerTurn(person_class, negate(amount));
    return false;
}

// Linux XP2 RVA 0x234d480
bool AdjustGreatPersonPointsRefundPercent::Initialize(Q8 amount_q8) {
    amount = AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x234d500
bool AdjustGreatPersonPointsRefundPercent::Apply(GreatPeoplePoints& points) const {
    points.ChangePointsRefundPercent(amount);
    return false;
}

// Linux XP2 RVA 0x234d520
bool AdjustGreatPersonPointsRefundPercent::Remove(GreatPeoplePoints& points) const {
    points.ChangePointsRefundPercent(negate(amount));
    return false;
}

// Linux XP2 RVA 0x234e7c0
bool AdjustPlayerFreeGreatPersonPoints::Initialize(Q8 amount_q8) {
    amount = AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x234e840
bool AdjustPlayerFreeGreatPersonPoints::Apply(GreatPeoplePoints& points) const {
    points.ChangeFreeGreatPersonPoints(amount);
    return true;
}

// Linux XP2 RVA 0x234e860
bool AdjustPlayerFreeGreatPersonPoints::Remove(GreatPeoplePoints& points) const {
    points.ChangeFreeGreatPersonPoints(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d22b0
bool AdjustNoGreatPersonPoints::Initialize(Int type) {
    person_class = type;
    return true;
}

// Linux XP2 RVA 0x23d2320
bool AdjustNoGreatPersonPoints::Apply(GreatPeoplePoints& points) const {
    points.SetGreatPersonClassNoPoints(person_class, true);
    return true;
}

// Linux XP2 RVA 0x23d2340
bool AdjustNoGreatPersonPoints::Remove(GreatPeoplePoints& points) const {
    points.SetGreatPersonClassNoPoints(person_class, false);
    return true;
}

// Linux XP2 RVA 0x234cf90
bool AdjustGreatPersonGuarantee::Initialize(Int type, Int era_type) {
    person_class = type;
    era = era_type;
    return true;
}

// Linux XP2 RVA 0x234d040
bool AdjustGreatPersonGuarantee::Apply(GreatPeople& game, const Player& owner) const {
    game.AddGuarantee(owner.id, person_class, era);
    return true;
}

// Linux XP2 RVA 0x234d080
bool AdjustGreatPersonGuarantee::Remove() const { return false; }

// Linux XP2 RVA 0x234d090
bool AdjustGreatPersonGuarantee::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236ab60
bool GrantFreeGreatPersonClassInCity::Initialize(Int type, Q8 amount_q8) {
    amount = AsInt(amount_q8);
    person_class = type;
    return true;
}

// Linux XP2 RVA 0x236ac20
bool GrantFreeGreatPersonClassInCity::Apply(GreatPeople& game, const found_city::Record& city) const {
    for (Int i = 0; i < amount; ++i) game.AwardFreePersonByClass(city.GetOwner(), person_class);
    return true;
}

// Linux XP2 RVA 0x236ac80
bool GrantFreeGreatPersonClassInCity::Remove() const { return false; }

// Linux XP2 RVA 0x236ac90
bool GrantFreeGreatPersonClassInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a2e50
bool AdjustCityGreatPersonPointsModifier::Initialize(Q8 amount_q8) {
    amount = AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a2ed0
bool AdjustCityGreatPersonPointsModifier::Apply(CityView& city) const {
    city.ChangeGreatPersonPointBonusPercent(amount);
    return true;
}

// Linux XP2 RVA 0x23a2ef0
bool AdjustCityGreatPersonPointsModifier::Remove(CityView& city) const {
    city.ChangeGreatPersonPointBonusPercent(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2346cf0
bool AdjustCityHappinessGreatPerson::Initialize(Happiness state, Int type, Q8 amount_q8) {
    level = state;
    person_class = type;
    amount = AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2346de0
bool AdjustCityHappinessGreatPerson::Apply(CityYields& city) const {
    city.AddCityHappinessModifier(level, none, person_class, 0, amount);
    return true;
}

// Linux XP2 RVA 0x2346e10
bool AdjustCityHappinessGreatPerson::Remove(CityYields& city) const {
    city.RemoveCityHappinessModifier(level, none, person_class, 0, amount);
    return true;
}

// Linux XP2 RVA 0x23a4a30
bool AdjustDistrictGreatPersonPoints::Initialize(Int type, Q8 amount_q8, bool multiply) {
    multiplicative = multiply;
    amount = amount_q8;
    person_class = type;
    return true;
}

// Linux XP2 RVA 0x23a4b20
bool AdjustDistrictGreatPersonPoints::Apply(District& district) const {
    if (person_class != none) district.ChangeGreatPersonPointChange(person_class, amount);
    else if (multiplicative) district.ChangeGreatPersonPointMultiplier(amount);
    else district.ChangeGreatPersonPointAdjuster(amount);
    return true;
}

// Linux XP2 RVA 0x23a4ba0
bool AdjustDistrictGreatPersonPoints::Remove(District& district) const {
    if (person_class != none) district.ChangeGreatPersonPointChange(person_class, negate(amount));
    else if (multiplicative) district.ChangeGreatPersonPointMultiplier(negate(amount));
    else district.ChangeGreatPersonPointAdjuster(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2357fa0
bool AdjustUnitGreatPersonCharges::Initialize(Q8 amount_q8) {
    amount = AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2358020
bool AdjustUnitGreatPersonCharges::Apply(const GreatGrants& grants, initialization::StartingUnit& unit) const {
    grants.ChangeActionCharges(unit, amount);
    return true;
}

// Linux XP2 RVA 0x2358040
bool AdjustUnitGreatPersonCharges::Remove(const GreatGrants& grants, initialization::StartingUnit& unit) const {
    grants.ChangeActionCharges(unit, negate(amount));
    return true;
}

// Linux XP2 RVA 0x2357d60
bool AdjustUnitGreatPeoplePointsPerKill::Initialize(Int type, Q8 amount_q8) {
    amount = AsInt(amount_q8);
    person_class = type;
    return type != none;
}

// Linux XP2 RVA 0x2357e20
bool AdjustUnitGreatPeoplePointsPerKill::Apply(ranged_operations::Actor* unit) const {
    if (unit) unit->ChangeBonusPointsPerKill(person_class, amount);
    return true;
}

// Linux XP2 RVA 0x2357e40
bool AdjustUnitGreatPeoplePointsPerKill::Remove(ranged_operations::Actor* unit) const {
    if (unit) unit->ChangeBonusPointsPerKill(person_class, negate(amount));
    return true;
}

// Linux XP2 RVA 0x2357e80
bool AdjustUnitGreatPeoplePointsPerKillStrength::Initialize(Int type, Q8 amount_q8) {
    amount = AsInt(amount_q8);
    person_class = type;
    return type != none;
}

// Linux XP2 RVA 0x2357f40
bool AdjustUnitGreatPeoplePointsPerKillStrength::Apply(ranged_operations::Actor* unit) const {
    if (unit) unit->ChangeBonusPointsPerKillStrength(person_class, amount);
    return true;
}

// Linux XP2 RVA 0x2357f60
bool AdjustUnitGreatPeoplePointsPerKillStrength::Remove(ranged_operations::Actor* unit) const {
    if (unit) unit->ChangeBonusPointsPerKillStrength(person_class, negate(amount));
    return true;
}

} // namespace c6::great_people
