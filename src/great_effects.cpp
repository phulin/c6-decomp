#include "c6/great_effects.hpp"

#include "c6/found_city.hpp"
#include "c6/great_grants.hpp"
#include "c6/player_effects.hpp"
#include "c6/ranged_operations.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGreatPersonPointsModifier
// XP2 pending 0x2435ab0
c6::great_people::AdjustCityGreatPersonPointsModifier::~AdjustCityGreatPersonPointsModifier() {
    throw "TODO: reconstruct 0x2435ab0";
}
// XP2 pending 0x2579cf0
c6::great_people::AdjustCityGreatPersonPointsModifier::AdjustCityGreatPersonPointsModifier() {
    throw "TODO: reconstruct 0x2579cf0";
}
// XP2 pending 0x23a2e30
const char * c6::great_people::AdjustCityGreatPersonPointsModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a2e30";
}
// XP2 pending 0x23a2e40
void c6::great_people::AdjustCityGreatPersonPointsModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a2e40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHappinessGreatPerson
// XP2 pending 0x24312e0
c6::great_people::AdjustCityHappinessGreatPerson::~AdjustCityHappinessGreatPerson() {
    throw "TODO: reconstruct 0x24312e0";
}
// XP2 pending 0x2473d10
c6::great_people::AdjustCityHappinessGreatPerson::AdjustCityHappinessGreatPerson() {
    throw "TODO: reconstruct 0x2473d10";
}
// XP2 pending 0x2346cd0
const char * c6::great_people::AdjustCityHappinessGreatPerson::GetTypeName() {
    throw "TODO: reconstruct 0x2346cd0";
}
// XP2 pending 0x2346ce0
void c6::great_people::AdjustCityHappinessGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2346ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictGreatPersonPoints
// XP2 pending 0x2435de0
c6::great_people::AdjustDistrictGreatPersonPoints::~AdjustDistrictGreatPersonPoints() {
    throw "TODO: reconstruct 0x2435de0";
}
// XP2 pending 0x2581ed0
c6::great_people::AdjustDistrictGreatPersonPoints::AdjustDistrictGreatPersonPoints() {
    throw "TODO: reconstruct 0x2581ed0";
}
// XP2 pending 0x23a4a10
const char * c6::great_people::AdjustDistrictGreatPersonPoints::GetTypeName() {
    throw "TODO: reconstruct 0x23a4a10";
}
// XP2 pending 0x23a4a20
void c6::great_people::AdjustDistrictGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a4a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonGuarantee
// XP2 pending 0x2431de0
c6::great_people::AdjustGreatPersonGuarantee::~AdjustGreatPersonGuarantee() {
    throw "TODO: reconstruct 0x2431de0";
}
// XP2 pending 0x248e040
c6::great_people::AdjustGreatPersonGuarantee::AdjustGreatPersonGuarantee() {
    throw "TODO: reconstruct 0x248e040";
}
// XP2 pending 0x234cf70
const char * c6::great_people::AdjustGreatPersonGuarantee::GetTypeName() {
    throw "TODO: reconstruct 0x234cf70";
}
// XP2 pending 0x234cf80
void c6::great_people::AdjustGreatPersonGuarantee::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234cf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent
// XP2 pending 0x2431e00
c6::great_people::AdjustGreatPersonPatronageDiscountPercent::~AdjustGreatPersonPatronageDiscountPercent() {
    throw "TODO: reconstruct 0x2431e00";
}
// XP2 pending 0x248e5a0
c6::great_people::AdjustGreatPersonPatronageDiscountPercent::AdjustGreatPersonPatronageDiscountPercent() {
    throw "TODO: reconstruct 0x248e5a0";
}
// XP2 pending 0x234d0a0
const char * c6::great_people::AdjustGreatPersonPatronageDiscountPercent::GetTypeName() {
    throw "TODO: reconstruct 0x234d0a0";
}
// XP2 pending 0x234d0b0
void c6::great_people::AdjustGreatPersonPatronageDiscountPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234d0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPointPercent
// XP2 pending 0x2431e20
c6::great_people::AdjustGreatPersonPointPercent::~AdjustGreatPersonPointPercent() {
    throw "TODO: reconstruct 0x2431e20";
}
// XP2 pending 0x248eb00
c6::great_people::AdjustGreatPersonPointPercent::AdjustGreatPersonPointPercent() {
    throw "TODO: reconstruct 0x248eb00";
}
// XP2 pending 0x234d1c0
const char * c6::great_people::AdjustGreatPersonPointPercent::GetTypeName() {
    throw "TODO: reconstruct 0x234d1c0";
}
// XP2 pending 0x234d1d0
void c6::great_people::AdjustGreatPersonPointPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234d1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPoints
// XP2 pending 0x2431e40
c6::great_people::AdjustGreatPersonPoints::~AdjustGreatPersonPoints() {
    throw "TODO: reconstruct 0x2431e40";
}
// XP2 pending 0x248f090
c6::great_people::AdjustGreatPersonPoints::AdjustGreatPersonPoints() {
    throw "TODO: reconstruct 0x248f090";
}
// XP2 pending 0x234d2e0
const char * c6::great_people::AdjustGreatPersonPoints::GetTypeName() {
    throw "TODO: reconstruct 0x234d2e0";
}
// XP2 pending 0x234d2f0
void c6::great_people::AdjustGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234d2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPointsRefundPercent
// XP2 pending 0x2431e60
c6::great_people::AdjustGreatPersonPointsRefundPercent::~AdjustGreatPersonPointsRefundPercent() {
    throw "TODO: reconstruct 0x2431e60";
}
// XP2 pending 0x248f600
c6::great_people::AdjustGreatPersonPointsRefundPercent::AdjustGreatPersonPointsRefundPercent() {
    throw "TODO: reconstruct 0x248f600";
}
// XP2 pending 0x234d460
const char * c6::great_people::AdjustGreatPersonPointsRefundPercent::GetTypeName() {
    throw "TODO: reconstruct 0x234d460";
}
// XP2 pending 0x234d470
void c6::great_people::AdjustGreatPersonPointsRefundPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234d470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNoGreatPersonPoints
// XP2 pending 0x2437bc0
c6::great_people::AdjustNoGreatPersonPoints::~AdjustNoGreatPersonPoints() {
    throw "TODO: reconstruct 0x2437bc0";
}
// XP2 pending 0x25f9410
c6::great_people::AdjustNoGreatPersonPoints::AdjustNoGreatPersonPoints() {
    throw "TODO: reconstruct 0x25f9410";
}
// XP2 pending 0x23d2290
const char * c6::great_people::AdjustNoGreatPersonPoints::GetTypeName() {
    throw "TODO: reconstruct 0x23d2290";
}
// XP2 pending 0x23d22a0
void c6::great_people::AdjustNoGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d22a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints
// XP2 pending 0x2432080
c6::great_people::AdjustPlayerFreeGreatPersonPoints::~AdjustPlayerFreeGreatPersonPoints() {
    throw "TODO: reconstruct 0x2432080";
}
// XP2 pending 0x24951a0
c6::great_people::AdjustPlayerFreeGreatPersonPoints::AdjustPlayerFreeGreatPersonPoints() {
    throw "TODO: reconstruct 0x24951a0";
}
// XP2 pending 0x234e770
const char * c6::great_people::AdjustPlayerFreeGreatPersonPoints::GetTypeName() {
    throw "TODO: reconstruct 0x234e770";
}
// XP2 pending 0x234e780
void c6::great_people::AdjustPlayerFreeGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234e780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson
// XP2 pending 0x2432740
c6::great_people::AdjustPlayerYieldModifierPerEarnedGreatPerson::~AdjustPlayerYieldModifierPerEarnedGreatPerson() {
    throw "TODO: reconstruct 0x2432740";
}
// XP2 pending 0x24a60d0
c6::great_people::AdjustPlayerYieldModifierPerEarnedGreatPerson::AdjustPlayerYieldModifierPerEarnedGreatPerson() {
    throw "TODO: reconstruct 0x24a60d0";
}
// XP2 pending 0x2352af0
const char * c6::great_people::AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeName() {
    throw "TODO: reconstruct 0x2352af0";
}
// XP2 pending 0x2352b00
void c6::great_people::AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2352b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill
// XP2 pending 0x2433080
c6::great_people::AdjustUnitGreatPeoplePointsPerKill::~AdjustUnitGreatPeoplePointsPerKill() {
    throw "TODO: reconstruct 0x2433080";
}
// XP2 pending 0x24bb2b0
c6::great_people::AdjustUnitGreatPeoplePointsPerKill::AdjustUnitGreatPeoplePointsPerKill() {
    throw "TODO: reconstruct 0x24bb2b0";
}
// XP2 pending 0x2357cf0
const char * c6::great_people::AdjustUnitGreatPeoplePointsPerKill::GetTypeName() {
    throw "TODO: reconstruct 0x2357cf0";
}
// XP2 pending 0x2357d00
void c6::great_people::AdjustUnitGreatPeoplePointsPerKill::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2357d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength
// XP2 pending 0x24330a0
c6::great_people::AdjustUnitGreatPeoplePointsPerKillStrength::~AdjustUnitGreatPeoplePointsPerKillStrength() {
    throw "TODO: reconstruct 0x24330a0";
}
// XP2 pending 0x24bb810
c6::great_people::AdjustUnitGreatPeoplePointsPerKillStrength::AdjustUnitGreatPeoplePointsPerKillStrength() {
    throw "TODO: reconstruct 0x24bb810";
}
// XP2 pending 0x2357e60
const char * c6::great_people::AdjustUnitGreatPeoplePointsPerKillStrength::GetTypeName() {
    throw "TODO: reconstruct 0x2357e60";
}
// XP2 pending 0x2357e70
void c6::great_people::AdjustUnitGreatPeoplePointsPerKillStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2357e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPersonCharges
// XP2 pending 0x24330c0
c6::great_people::AdjustUnitGreatPersonCharges::~AdjustUnitGreatPersonCharges() {
    throw "TODO: reconstruct 0x24330c0";
}
// XP2 pending 0x24bbd70
c6::great_people::AdjustUnitGreatPersonCharges::AdjustUnitGreatPersonCharges() {
    throw "TODO: reconstruct 0x24bbd70";
}
// XP2 pending 0x2357f80
const char * c6::great_people::AdjustUnitGreatPersonCharges::GetTypeName() {
    throw "TODO: reconstruct 0x2357f80";
}
// XP2 pending 0x2357f90
void c6::great_people::AdjustUnitGreatPersonCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2357f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeGreatPersonClassInCity
// XP2 pending 0x24344d0
c6::great_people::GrantFreeGreatPersonClassInCity::~GrantFreeGreatPersonClassInCity() {
    throw "TODO: reconstruct 0x24344d0";
}
// XP2 pending 0x24e6030
c6::great_people::GrantFreeGreatPersonClassInCity::GrantFreeGreatPersonClassInCity() {
    throw "TODO: reconstruct 0x24e6030";
}
// XP2 pending 0x236ab40
const char * c6::great_people::GrantFreeGreatPersonClassInCity::GetTypeName() {
    throw "TODO: reconstruct 0x236ab40";
}
// XP2 pending 0x236ab50
void c6::great_people::GrantFreeGreatPersonClassInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236ab50";
}
#endif // XP2 scaffold
