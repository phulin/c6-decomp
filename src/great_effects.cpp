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
    /* XP2 assembly
    0x2435ab0: push   rbx
    0x2435ab1: mov    rbx,rdi
    0x2435ab4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435ab9: mov    rdi,rbx
    0x2435abc: pop    rbx
    0x2435abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435ab0";
}
// XP2 pending 0x2579cf0
c6::great_people::AdjustCityGreatPersonPointsModifier::AdjustCityGreatPersonPointsModifier() {
    /* XP2 assembly
    0x2579cf0: push   rbx
    0x2579cf1: mov    rbx,rdi
    0x2579cf4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2579cf9: mov    rax,QWORD PTR [rip+0x15a6670]        # 3b20370 <vtable for GameEffects::Effects::AdjustCityGreatPersonPointsModifier+0xcf9d8>
    0x2579d00: add    rax,0x10
    0x2579d04: mov    QWORD PTR [rbx],rax
    0x2579d07: pop    rbx
    0x2579d08: ret
    */
    throw "TODO: reconstruct 0x2579cf0";
}
// XP2 pending 0x23a2e30
const char * c6::great_people::AdjustCityGreatPersonPointsModifier::GetTypeName() {
    /* XP2 assembly
    0x23a2e30: lea    rax,[rip+0xa6f09d]        # 2e11ed4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x424>
    0x23a2e37: ret
    */
    throw "TODO: reconstruct 0x23a2e30";
}
// XP2 pending 0x23a2e40
void c6::great_people::AdjustCityGreatPersonPointsModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2e40: ret
    */
    throw "TODO: reconstruct 0x23a2e40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHappinessGreatPerson
// XP2 pending 0x24312e0
c6::great_people::AdjustCityHappinessGreatPerson::~AdjustCityHappinessGreatPerson() {
    /* XP2 assembly
    0x24312e0: push   rbx
    0x24312e1: mov    rbx,rdi
    0x24312e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24312e9: mov    rdi,rbx
    0x24312ec: pop    rbx
    0x24312ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24312e0";
}
// XP2 pending 0x2473d10
c6::great_people::AdjustCityHappinessGreatPerson::AdjustCityHappinessGreatPerson() {
    /* XP2 assembly
    0x2473d10: push   rbx
    0x2473d11: mov    rbx,rdi
    0x2473d14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2473d19: mov    rax,QWORD PTR [rip+0x169f340]        # 3b13060 <vtable for GameEffects::Effects::AdjustCityHappinessGreatPerson+0xd8288>
    0x2473d20: add    rax,0x10
    0x2473d24: mov    QWORD PTR [rbx],rax
    0x2473d27: pop    rbx
    0x2473d28: ret
    */
    throw "TODO: reconstruct 0x2473d10";
}
// XP2 pending 0x2346cd0
const char * c6::great_people::AdjustCityHappinessGreatPerson::GetTypeName() {
    /* XP2 assembly
    0x2346cd0: lea    rax,[rip+0xb50710]        # 2e973e7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1cb7>
    0x2346cd7: ret
    */
    throw "TODO: reconstruct 0x2346cd0";
}
// XP2 pending 0x2346ce0
void c6::great_people::AdjustCityHappinessGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346ce0: ret
    */
    throw "TODO: reconstruct 0x2346ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictGreatPersonPoints
// XP2 pending 0x2435de0
c6::great_people::AdjustDistrictGreatPersonPoints::~AdjustDistrictGreatPersonPoints() {
    /* XP2 assembly
    0x2435de0: push   rbx
    0x2435de1: mov    rbx,rdi
    0x2435de4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435de9: mov    rdi,rbx
    0x2435dec: pop    rbx
    0x2435ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435de0";
}
// XP2 pending 0x2581ed0
c6::great_people::AdjustDistrictGreatPersonPoints::AdjustDistrictGreatPersonPoints() {
    /* XP2 assembly
    0x2581ed0: push   rbx
    0x2581ed1: mov    rbx,rdi
    0x2581ed4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2581ed9: mov    rax,QWORD PTR [rip+0x1585fe0]        # 3b07ec0 <vtable for GameEffects::Effects::AdjustDistrictGreatPersonPoints+0xb6648>
    0x2581ee0: add    rax,0x10
    0x2581ee4: mov    QWORD PTR [rbx],rax
    0x2581ee7: add    rbx,0x8
    0x2581eeb: mov    rdi,rbx
    0x2581eee: pop    rbx
    0x2581eef: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x2581ed0";
}
// XP2 pending 0x23a4a10
const char * c6::great_people::AdjustDistrictGreatPersonPoints::GetTypeName() {
    /* XP2 assembly
    0x23a4a10: lea    rax,[rip+0xa6d95f]        # 2e12376 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8c6>
    0x23a4a17: ret
    */
    throw "TODO: reconstruct 0x23a4a10";
}
// XP2 pending 0x23a4a20
void c6::great_people::AdjustDistrictGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4a20: ret
    */
    throw "TODO: reconstruct 0x23a4a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonGuarantee
// XP2 pending 0x2431de0
c6::great_people::AdjustGreatPersonGuarantee::~AdjustGreatPersonGuarantee() {
    /* XP2 assembly
    0x2431de0: push   rbx
    0x2431de1: mov    rbx,rdi
    0x2431de4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431de9: mov    rdi,rbx
    0x2431dec: pop    rbx
    0x2431ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431de0";
}
// XP2 pending 0x248e040
c6::great_people::AdjustGreatPersonGuarantee::AdjustGreatPersonGuarantee() {
    /* XP2 assembly
    0x248e040: push   rbx
    0x248e041: mov    rbx,rdi
    0x248e044: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248e049: mov    rax,QWORD PTR [rip+0x167e7e8]        # 3b0c838 <vtable for GameEffects::Effects::AdjustGreatPersonGuarantee+0xcea30>
    0x248e050: add    rax,0x10
    0x248e054: mov    QWORD PTR [rbx],rax
    0x248e057: pop    rbx
    0x248e058: ret
    */
    throw "TODO: reconstruct 0x248e040";
}
// XP2 pending 0x234cf70
const char * c6::great_people::AdjustGreatPersonGuarantee::GetTypeName() {
    /* XP2 assembly
    0x234cf70: lea    rax,[rip+0xb4adc7]        # 2e97d3e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x260e>
    0x234cf77: ret
    */
    throw "TODO: reconstruct 0x234cf70";
}
// XP2 pending 0x234cf80
void c6::great_people::AdjustGreatPersonGuarantee::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234cf80: ret
    */
    throw "TODO: reconstruct 0x234cf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent
// XP2 pending 0x2431e00
c6::great_people::AdjustGreatPersonPatronageDiscountPercent::~AdjustGreatPersonPatronageDiscountPercent() {
    /* XP2 assembly
    0x2431e00: push   rbx
    0x2431e01: mov    rbx,rdi
    0x2431e04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431e09: mov    rdi,rbx
    0x2431e0c: pop    rbx
    0x2431e0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431e00";
}
// XP2 pending 0x248e5a0
c6::great_people::AdjustGreatPersonPatronageDiscountPercent::AdjustGreatPersonPatronageDiscountPercent() {
    /* XP2 assembly
    0x248e5a0: push   rbx
    0x248e5a1: mov    rbx,rdi
    0x248e5a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248e5a9: mov    rax,QWORD PTR [rip+0x16791f8]        # 3b077a8 <vtable for GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent+0xc9900>
    0x248e5b0: add    rax,0x10
    0x248e5b4: mov    QWORD PTR [rbx],rax
    0x248e5b7: pop    rbx
    0x248e5b8: ret
    */
    throw "TODO: reconstruct 0x248e5a0";
}
// XP2 pending 0x234d0a0
const char * c6::great_people::AdjustGreatPersonPatronageDiscountPercent::GetTypeName() {
    /* XP2 assembly
    0x234d0a0: lea    rax,[rip+0xac5467]        # 2e1250e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa5e>
    0x234d0a7: ret
    */
    throw "TODO: reconstruct 0x234d0a0";
}
// XP2 pending 0x234d0b0
void c6::great_people::AdjustGreatPersonPatronageDiscountPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d0b0: ret
    */
    throw "TODO: reconstruct 0x234d0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPointPercent
// XP2 pending 0x2431e20
c6::great_people::AdjustGreatPersonPointPercent::~AdjustGreatPersonPointPercent() {
    /* XP2 assembly
    0x2431e20: push   rbx
    0x2431e21: mov    rbx,rdi
    0x2431e24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431e29: mov    rdi,rbx
    0x2431e2c: pop    rbx
    0x2431e2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431e20";
}
// XP2 pending 0x248eb00
c6::great_people::AdjustGreatPersonPointPercent::AdjustGreatPersonPointPercent() {
    /* XP2 assembly
    0x248eb00: push   rbx
    0x248eb01: mov    rbx,rdi
    0x248eb04: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248eb09: mov    rax,QWORD PTR [rip+0x1677cf8]        # 3b06808 <vtable for GameEffects::Effects::AdjustGreatPersonPointPercent+0xc88c0>
    0x248eb10: add    rax,0x10
    0x248eb14: mov    QWORD PTR [rbx],rax
    0x248eb17: pop    rbx
    0x248eb18: ret
    */
    throw "TODO: reconstruct 0x248eb00";
}
// XP2 pending 0x234d1c0
const char * c6::great_people::AdjustGreatPersonPointPercent::GetTypeName() {
    /* XP2 assembly
    0x234d1c0: lea    rax,[rip+0xac54f7]        # 2e126be <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc0e>
    0x234d1c7: ret
    */
    throw "TODO: reconstruct 0x234d1c0";
}
// XP2 pending 0x234d1d0
void c6::great_people::AdjustGreatPersonPointPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d1d0: ret
    */
    throw "TODO: reconstruct 0x234d1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPoints
// XP2 pending 0x2431e40
c6::great_people::AdjustGreatPersonPoints::~AdjustGreatPersonPoints() {
    /* XP2 assembly
    0x2431e40: push   rbx
    0x2431e41: mov    rbx,rdi
    0x2431e44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431e49: mov    rdi,rbx
    0x2431e4c: pop    rbx
    0x2431e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431e40";
}
// XP2 pending 0x248f090
c6::great_people::AdjustGreatPersonPoints::AdjustGreatPersonPoints() {
    /* XP2 assembly
    0x248f090: push   rbx
    0x248f091: mov    rbx,rdi
    0x248f094: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248f099: mov    rax,QWORD PTR [rip+0x168b140]        # 3b1a1e0 <vtable for GameEffects::Effects::AdjustGreatPersonPoints+0xdc1f8>
    0x248f0a0: add    rax,0x10
    0x248f0a4: mov    QWORD PTR [rbx],rax
    0x248f0a7: add    rbx,0xc
    0x248f0ab: mov    rdi,rbx
    0x248f0ae: pop    rbx
    0x248f0af: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x248f090";
}
// XP2 pending 0x234d2e0
const char * c6::great_people::AdjustGreatPersonPoints::GetTypeName() {
    /* XP2 assembly
    0x234d2e0: lea    rax,[rip+0xac53b5]        # 2e1269c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xbec>
    0x234d2e7: ret
    */
    throw "TODO: reconstruct 0x234d2e0";
}
// XP2 pending 0x234d2f0
void c6::great_people::AdjustGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d2f0: ret
    */
    throw "TODO: reconstruct 0x234d2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGreatPersonPointsRefundPercent
// XP2 pending 0x2431e60
c6::great_people::AdjustGreatPersonPointsRefundPercent::~AdjustGreatPersonPointsRefundPercent() {
    /* XP2 assembly
    0x2431e60: push   rbx
    0x2431e61: mov    rbx,rdi
    0x2431e64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431e69: mov    rdi,rbx
    0x2431e6c: pop    rbx
    0x2431e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431e60";
}
// XP2 pending 0x248f600
c6::great_people::AdjustGreatPersonPointsRefundPercent::AdjustGreatPersonPointsRefundPercent() {
    /* XP2 assembly
    0x248f600: push   rbx
    0x248f601: mov    rbx,rdi
    0x248f604: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248f609: mov    rax,QWORD PTR [rip+0x1683758]        # 3b12d68 <vtable for GameEffects::Effects::AdjustGreatPersonPointsRefundPercent+0xd4ce0>
    0x248f610: add    rax,0x10
    0x248f614: mov    QWORD PTR [rbx],rax
    0x248f617: pop    rbx
    0x248f618: ret
    */
    throw "TODO: reconstruct 0x248f600";
}
// XP2 pending 0x234d460
const char * c6::great_people::AdjustGreatPersonPointsRefundPercent::GetTypeName() {
    /* XP2 assembly
    0x234d460: lea    rax,[rip+0xb4a8fc]        # 2e97d63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2633>
    0x234d467: ret
    */
    throw "TODO: reconstruct 0x234d460";
}
// XP2 pending 0x234d470
void c6::great_people::AdjustGreatPersonPointsRefundPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d470: ret
    */
    throw "TODO: reconstruct 0x234d470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNoGreatPersonPoints
// XP2 pending 0x2437bc0
c6::great_people::AdjustNoGreatPersonPoints::~AdjustNoGreatPersonPoints() {
    /* XP2 assembly
    0x2437bc0: push   rbx
    0x2437bc1: mov    rbx,rdi
    0x2437bc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437bc9: mov    rdi,rbx
    0x2437bcc: pop    rbx
    0x2437bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437bc0";
}
// XP2 pending 0x25f9410
c6::great_people::AdjustNoGreatPersonPoints::AdjustNoGreatPersonPoints() {
    /* XP2 assembly
    0x25f9410: push   rbx
    0x25f9411: mov    rbx,rdi
    0x25f9414: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f9419: mov    rax,QWORD PTR [rip+0x1518900]        # 3b11d20 <vtable for GameEffects::Effects::AdjustNoGreatPersonPoints+0xb7738>
    0x25f9420: add    rax,0x10
    0x25f9424: mov    QWORD PTR [rbx],rax
    0x25f9427: pop    rbx
    0x25f9428: ret
    */
    throw "TODO: reconstruct 0x25f9410";
}
// XP2 pending 0x23d2290
const char * c6::great_people::AdjustNoGreatPersonPoints::GetTypeName() {
    /* XP2 assembly
    0x23d2290: lea    rax,[rip+0xa404ff]        # 2e12796 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xce6>
    0x23d2297: ret
    */
    throw "TODO: reconstruct 0x23d2290";
}
// XP2 pending 0x23d22a0
void c6::great_people::AdjustNoGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d22a0: ret
    */
    throw "TODO: reconstruct 0x23d22a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints
// XP2 pending 0x2432080
c6::great_people::AdjustPlayerFreeGreatPersonPoints::~AdjustPlayerFreeGreatPersonPoints() {
    /* XP2 assembly
    0x2432080: push   rbx
    0x2432081: mov    rbx,rdi
    0x2432084: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432089: mov    rdi,rbx
    0x243208c: pop    rbx
    0x243208d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432080";
}
// XP2 pending 0x24951a0
c6::great_people::AdjustPlayerFreeGreatPersonPoints::AdjustPlayerFreeGreatPersonPoints() {
    /* XP2 assembly
    0x24951a0: push   rbx
    0x24951a1: mov    rbx,rdi
    0x24951a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24951a9: mov    rax,QWORD PTR [rip+0x167aa38]        # 3b0fbe8 <vtable for GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints+0xd10d0>
    0x24951b0: add    rax,0x10
    0x24951b4: mov    QWORD PTR [rbx],rax
    0x24951b7: pop    rbx
    0x24951b8: ret
    */
    throw "TODO: reconstruct 0x24951a0";
}
// XP2 pending 0x234e770
const char * c6::great_people::AdjustPlayerFreeGreatPersonPoints::GetTypeName() {
    /* XP2 assembly
    0x234e770: lea    rax,[rip+0xb497e5]        # 2e97f5c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x282c>
    0x234e777: ret
    */
    throw "TODO: reconstruct 0x234e770";
}
// XP2 pending 0x234e780
void c6::great_people::AdjustPlayerFreeGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e780: push   rbx
    0x234e781: mov    rbx,rdi
    0x234e784: lea    rsi,[rip+0xb497ff]        # 2e97f8a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x285a>
    0x234e78b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x234e790: lea    rsi,[rip+0xb4a41f]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x234e797: mov    rdi,rbx
    0x234e79a: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x234e79f: lea    rsi,[rip+0xc31d46]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x234e7a6: mov    rdi,rax
    0x234e7a9: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x234e7ae: mov    rdi,rax
    0x234e7b1: pop    rbx
    0x234e7b2: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x234e780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson
// XP2 pending 0x2432740
c6::great_people::AdjustPlayerYieldModifierPerEarnedGreatPerson::~AdjustPlayerYieldModifierPerEarnedGreatPerson() {
    /* XP2 assembly
    0x2432740: push   rbx
    0x2432741: mov    rbx,rdi
    0x2432744: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432749: mov    rdi,rbx
    0x243274c: pop    rbx
    0x243274d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432740";
}
// XP2 pending 0x24a60d0
c6::great_people::AdjustPlayerYieldModifierPerEarnedGreatPerson::AdjustPlayerYieldModifierPerEarnedGreatPerson() {
    /* XP2 assembly
    0x24a60d0: push   rbx
    0x24a60d1: mov    rbx,rdi
    0x24a60d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a60d9: mov    rax,QWORD PTR [rip+0x1677878]        # 3b1d958 <vtable for GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson+0xdcfb0>
    0x24a60e0: add    rax,0x10
    0x24a60e4: mov    QWORD PTR [rbx],rax
    0x24a60e7: pop    rbx
    0x24a60e8: ret
    */
    throw "TODO: reconstruct 0x24a60d0";
}
// XP2 pending 0x2352af0
const char * c6::great_people::AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeName() {
    /* XP2 assembly
    0x2352af0: lea    rax,[rip+0xb45b31]        # 2e98628 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2ef8>
    0x2352af7: ret
    */
    throw "TODO: reconstruct 0x2352af0";
}
// XP2 pending 0x2352b00
void c6::great_people::AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352b00: ret
    */
    throw "TODO: reconstruct 0x2352b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill
// XP2 pending 0x2433080
c6::great_people::AdjustUnitGreatPeoplePointsPerKill::~AdjustUnitGreatPeoplePointsPerKill() {
    /* XP2 assembly
    0x2433080: push   rbx
    0x2433081: mov    rbx,rdi
    0x2433084: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433089: mov    rdi,rbx
    0x243308c: pop    rbx
    0x243308d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433080";
}
// XP2 pending 0x24bb2b0
c6::great_people::AdjustUnitGreatPeoplePointsPerKill::AdjustUnitGreatPeoplePointsPerKill() {
    /* XP2 assembly
    0x24bb2b0: push   rbx
    0x24bb2b1: mov    rbx,rdi
    0x24bb2b4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bb2b9: mov    rax,QWORD PTR [rip+0x16640f0]        # 3b1f3b0 <vtable for GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill+0xdc378>
    0x24bb2c0: add    rax,0x10
    0x24bb2c4: mov    QWORD PTR [rbx],rax
    0x24bb2c7: pop    rbx
    0x24bb2c8: ret
    */
    throw "TODO: reconstruct 0x24bb2b0";
}
// XP2 pending 0x2357cf0
const char * c6::great_people::AdjustUnitGreatPeoplePointsPerKill::GetTypeName() {
    /* XP2 assembly
    0x2357cf0: lea    rax,[rip+0xb41195]        # 2e98e8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x375c>
    0x2357cf7: ret
    */
    throw "TODO: reconstruct 0x2357cf0";
}
// XP2 pending 0x2357d00
void c6::great_people::AdjustUnitGreatPeoplePointsPerKill::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357d00: push   rbx
    0x2357d01: mov    rbx,rdi
    0x2357d04: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x2357d09: lea    rsi,[rip+0xb40ea6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2357d10: mov    rdi,rbx
    0x2357d13: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2357d18: lea    rsi,[rip+0xc287cd]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x2357d1f: mov    rdi,rax
    0x2357d22: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2357d27: lea    rsi,[rip+0xab3186]        # 2e0aeb4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x114>
    0x2357d2e: mov    rdi,rbx
    0x2357d31: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2357d36: lea    rsi,[rip+0xb409a0]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x2357d3d: mov    rdi,rax
    0x2357d40: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2357d45: lea    rsi,[rip+0xb4116b]        # 2e98eb7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3787>
    0x2357d4c: mov    rdi,rax
    0x2357d4f: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x2357d54: mov    rdi,rax
    0x2357d57: pop    rbx
    0x2357d58: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x2357d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength
// XP2 pending 0x24330a0
c6::great_people::AdjustUnitGreatPeoplePointsPerKillStrength::~AdjustUnitGreatPeoplePointsPerKillStrength() {
    /* XP2 assembly
    0x24330a0: push   rbx
    0x24330a1: mov    rbx,rdi
    0x24330a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24330a9: mov    rdi,rbx
    0x24330ac: pop    rbx
    0x24330ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24330a0";
}
// XP2 pending 0x24bb810
c6::great_people::AdjustUnitGreatPeoplePointsPerKillStrength::AdjustUnitGreatPeoplePointsPerKillStrength() {
    /* XP2 assembly
    0x24bb810: push   rbx
    0x24bb811: mov    rbx,rdi
    0x24bb814: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bb819: mov    rax,QWORD PTR [rip+0x164a4e0]        # 3b05d00 <vtable for GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength+0xc2c28>
    0x24bb820: add    rax,0x10
    0x24bb824: mov    QWORD PTR [rbx],rax
    0x24bb827: pop    rbx
    0x24bb828: ret
    */
    throw "TODO: reconstruct 0x24bb810";
}
// XP2 pending 0x2357e60
const char * c6::great_people::AdjustUnitGreatPeoplePointsPerKillStrength::GetTypeName() {
    /* XP2 assembly
    0x2357e60: lea    rax,[rip+0xb41068]        # 2e98ecf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x379f>
    0x2357e67: ret
    */
    throw "TODO: reconstruct 0x2357e60";
}
// XP2 pending 0x2357e70
void c6::great_people::AdjustUnitGreatPeoplePointsPerKillStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357e70: ret
    */
    throw "TODO: reconstruct 0x2357e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGreatPersonCharges
// XP2 pending 0x24330c0
c6::great_people::AdjustUnitGreatPersonCharges::~AdjustUnitGreatPersonCharges() {
    /* XP2 assembly
    0x24330c0: push   rbx
    0x24330c1: mov    rbx,rdi
    0x24330c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24330c9: mov    rdi,rbx
    0x24330cc: pop    rbx
    0x24330cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24330c0";
}
// XP2 pending 0x24bbd70
c6::great_people::AdjustUnitGreatPersonCharges::AdjustUnitGreatPersonCharges() {
    /* XP2 assembly
    0x24bbd70: push   rbx
    0x24bbd71: mov    rbx,rdi
    0x24bbd74: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bbd79: mov    rax,QWORD PTR [rip+0x1650508]        # 3b0c288 <vtable for GameEffects::Effects::AdjustUnitGreatPersonCharges+0xc9110>
    0x24bbd80: add    rax,0x10
    0x24bbd84: mov    QWORD PTR [rbx],rax
    0x24bbd87: pop    rbx
    0x24bbd88: ret
    */
    throw "TODO: reconstruct 0x24bbd70";
}
// XP2 pending 0x2357f80
const char * c6::great_people::AdjustUnitGreatPersonCharges::GetTypeName() {
    /* XP2 assembly
    0x2357f80: lea    rax,[rip+0xb40f88]        # 2e98f0f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x37df>
    0x2357f87: ret
    */
    throw "TODO: reconstruct 0x2357f80";
}
// XP2 pending 0x2357f90
void c6::great_people::AdjustUnitGreatPersonCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357f90: ret
    */
    throw "TODO: reconstruct 0x2357f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeGreatPersonClassInCity
// XP2 pending 0x24344d0
c6::great_people::GrantFreeGreatPersonClassInCity::~GrantFreeGreatPersonClassInCity() {
    /* XP2 assembly
    0x24344d0: push   rbx
    0x24344d1: mov    rbx,rdi
    0x24344d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24344d9: mov    rdi,rbx
    0x24344dc: pop    rbx
    0x24344dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24344d0";
}
// XP2 pending 0x24e6030
c6::great_people::GrantFreeGreatPersonClassInCity::GrantFreeGreatPersonClassInCity() {
    /* XP2 assembly
    0x24e6030: push   rbx
    0x24e6031: mov    rbx,rdi
    0x24e6034: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e6039: mov    rax,QWORD PTR [rip+0x1630e18]        # 3b16e58 <vtable for GameEffects::Effects::GrantFreeGreatPersonClassInCity+0xceb40>
    0x24e6040: add    rax,0x10
    0x24e6044: mov    QWORD PTR [rbx],rax
    0x24e6047: pop    rbx
    0x24e6048: ret
    */
    throw "TODO: reconstruct 0x24e6030";
}
// XP2 pending 0x236ab40
const char * c6::great_people::GrantFreeGreatPersonClassInCity::GetTypeName() {
    /* XP2 assembly
    0x236ab40: lea    rax,[rip+0xaa8e60]        # 2e139a7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ef7>
    0x236ab47: ret
    */
    throw "TODO: reconstruct 0x236ab40";
}
// XP2 pending 0x236ab50
void c6::great_people::GrantFreeGreatPersonClassInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ab50: ret
    */
    throw "TODO: reconstruct 0x236ab50";
}
#endif // XP2 scaffold
