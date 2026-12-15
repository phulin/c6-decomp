#include "GameEffects/Effects/UnitHealing.hpp"

#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace Simulation {
namespace {

using Int = std::int32_t;

Int add(Int left, Int right) {
    return static_cast<Int>(static_cast<std::int64_t>(left) + right);
}

Int negate(Int value) {
    return static_cast<Int>(-static_cast<std::int64_t>(value));
}

} // namespace

} // namespace Simulation

namespace Simulation::Combat {
namespace {

bool read_territory(std::string_view type, Territory& result) {
    if (type == "ALL") result = Territory::all;
    else if (type == "FRIENDLY") result = Territory::friendly;
    else if (type == "NEUTRAL") result = Territory::neutral;
    else if (type == "ENEMY") result = Territory::enemy;
    else return false;
    return true;
}

} // namespace

} // namespace Simulation::Combat

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358080
bool AdjustUnitHeal::Initialize(std::optional<Simulation::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2358100
bool AdjustUnitHeal::Apply(Simulation::Combat::MeleeUnit& unit, Simulation::Combat::HealthEffects& effects) const {
    if (unit.damage > 0) unit.SetDamage(std::max(0, Simulation::add(unit.damage, Simulation::negate(amount))), effects);
    return false;
}

// Linux XP2 RVA 0x2358140
bool AdjustUnitHeal::Remove(Simulation::Combat::MeleeUnit&) const { return false; }

// Linux XP2 RVA 0x2358150
bool AdjustUnitHeal::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2358180
bool AdjustUnitHealingModifiers::Initialize(std::optional<Simulation::Int> amount_q8, std::string_view type) {
    amount = amount_q8.value_or(0) >> 8;
    return Simulation::Combat::read_territory(type, territory);
}

// Linux XP2 RVA 0x23583b0
bool AdjustUnitHealingModifiers::Apply(Simulation::Combat::MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealing(territory, amount);
    return true;
}

// Linux XP2 RVA 0x23583d0
bool AdjustUnitHealingModifiers::Remove(Simulation::Combat::MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealing(territory, Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2358410
bool AdjustUnitHealingReligionModifiers::Initialize(std::optional<Simulation::Int> amount_q8, std::string_view type) {
    amount = amount_q8.value_or(0) >> 8;
    return Simulation::Combat::read_territory(type, territory);
}

// Linux XP2 RVA 0x2358640
bool AdjustUnitHealingReligionModifiers::Apply(Simulation::Combat::MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealingReligion(territory, amount);
    return true;
}

// Linux XP2 RVA 0x2358660
bool AdjustUnitHealingReligionModifiers::Remove(Simulation::Combat::MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealingReligion(territory, Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a38e0
bool AdjustCityReligiousHeal::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a3960
bool AdjustCityReligiousHeal::Apply(CityReference city) {
    city->EditReligion().ChangeExtraReligiousHeal(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a3980
bool AdjustCityReligiousHeal::Remove(CityReference city) {
    city->EditReligion().ChangeExtraReligiousHeal(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a4600
bool AdjustDisableHealing::Initialize(std::optional<bool> disabled, std::optional<bool> abroad) {
    disable = disabled.value_or(false);
    foreign = abroad.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a4690
bool AdjustDisableHealing::Apply(Simulation::Combat::PlayerHealing& player) const {
    if (foreign) player.SetNoForeignHeal(disable);
    else player.SetNoNeutralHeal(disable);
    return true;
}

// Linux XP2 RVA 0x23a46d0
bool AdjustDisableHealing::Remove(Simulation::Combat::PlayerHealing& player) const {
    if (foreign) player.SetNoForeignHeal(!disable);
    else player.SetNoNeutralHeal(!disable);
    return true;
}

// Linux XP2 RVA 0x23a4720
bool AdjustDisableHealing::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x236b9c0
bool GrantHealAfterAction::Apply(Simulation::Movement::Unit& unit) const {
    Simulation::Combat::SetHealAfterAction(unit, true);
    return true;
}

// Linux XP2 RVA 0x236b9e0
bool GrantHealAfterAction::Remove(Simulation::Movement::Unit& unit) const {
    Simulation::Combat::SetHealAfterAction(unit, false);
    return true;
}

// Linux XP2 RVA 0x236ba00
bool GrantHealAfterAction::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235a150
bool AdjustUnitPostCombatHeal::Initialize(std::optional<Simulation::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x235a1d0
bool AdjustUnitPostCombatHeal::Apply(Simulation::RangedOperations::Actor& actor) const {
    Simulation::Combat::ChangePostCombatHeal(actor, amount);
    return true;
}

// Linux XP2 RVA 0x235a1f0
bool AdjustUnitPostCombatHeal::Remove(Simulation::RangedOperations::Actor& actor) const {
    Simulation::Combat::ChangePostCombatHeal(actor, Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a38c0
const char* AdjustCityReligiousHeal::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGIOUS_HEAL"; }

// Linux XP2 RVA 0x23a38d0
void AdjustCityReligiousHeal::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a45e0
const char* AdjustDisableHealing::GetTypeName() { return "EFFECT_ADJUST_DISABLE_HEALING"; }

// Linux XP2 RVA 0x23a45f0
void AdjustDisableHealing::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2580910
void AdjustDisableHealing::Construct() {
    /* XP2 assembly
    0x2580910: push   rbx
    0x2580911: mov    rbx,rdi
    0x2580914: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2580919: mov    rax,QWORD PTR [rip+0x15917f0]        # 3b12110 <vtable for GameEffects::Effects::AdjustDisableHealing+0xc0b18>
    0x2580920: add    rax,0x10
    0x2580924: mov    QWORD PTR [rbx],rax
    0x2580927: pop    rbx
    0x2580928: ret
    */
    ::xp2::unimplemented(0x2580910);
}

// Linux XP2 RVA 0x2358060
const char* AdjustUnitHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEAL"; }

// Linux XP2 RVA 0x2358070
void AdjustUnitHeal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bc2d0
void AdjustUnitHeal::Construct() {
    /* XP2 assembly
    0x24bc2d0: push   rbx
    0x24bc2d1: mov    rbx,rdi
    0x24bc2d4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bc2d9: mov    rax,QWORD PTR [rip+0x164ac28]        # 3b06f08 <vtable for GameEffects::Effects::AdjustUnitHeal+0xc3cf0>
    0x24bc2e0: add    rax,0x10
    0x24bc2e4: mov    QWORD PTR [rbx],rax
    0x24bc2e7: pop    rbx
    0x24bc2e8: ret
    */
    ::xp2::unimplemented(0x24bc2d0);
}

// Linux XP2 RVA 0x2358160
const char* AdjustUnitHealingModifiers::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEALING_MODIFIERS"; }

// Linux XP2 RVA 0x2358170
void AdjustUnitHealingModifiers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bc830
void AdjustUnitHealingModifiers::Construct() {
    /* XP2 assembly
    0x24bc830: push   rbx
    0x24bc831: mov    rbx,rdi
    0x24bc834: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bc839: mov    rax,QWORD PTR [rip+0x16590d0]        # 3b15910 <vtable for GameEffects::Effects::AdjustUnitHealingModifiers+0xd2658>
    0x24bc840: add    rax,0x10
    0x24bc844: mov    QWORD PTR [rbx],rax
    0x24bc847: pop    rbx
    0x24bc848: ret
    */
    ::xp2::unimplemented(0x24bc830);
}

// Linux XP2 RVA 0x23583f0
const char* AdjustUnitHealingReligionModifiers::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEALING_RELIGION_MODIFIERS"; }

// Linux XP2 RVA 0x2358400
void AdjustUnitHealingReligionModifiers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bcd90
void AdjustUnitHealingReligionModifiers::Construct() {
    /* XP2 assembly
    0x24bcd90: push   rbx
    0x24bcd91: mov    rbx,rdi
    0x24bcd94: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bcd99: mov    rax,QWORD PTR [rip+0x1654078]        # 3b10e18 <vtable for GameEffects::Effects::AdjustUnitHealingReligionModifiers+0xcdac0>
    0x24bcda0: add    rax,0x10
    0x24bcda4: mov    QWORD PTR [rbx],rax
    0x24bcda7: pop    rbx
    0x24bcda8: ret
    */
    ::xp2::unimplemented(0x24bcd90);
}

// Linux XP2 RVA 0x235a130
const char* AdjustUnitPostCombatHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_POST_COMBAT_HEAL"; }

// Linux XP2 RVA 0x235a140
void AdjustUnitPostCombatHeal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c5400
void AdjustUnitPostCombatHeal::Construct() {
    /* XP2 assembly
    0x24c5400: push   rbx
    0x24c5401: mov    rbx,rdi
    0x24c5404: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c5409: mov    rax,QWORD PTR [rip+0x1646790]        # 3b0bba0 <vtable for GameEffects::Effects::AdjustUnitPostCombatHeal+0xc78a8>
    0x24c5410: add    rax,0x10
    0x24c5414: mov    QWORD PTR [rbx],rax
    0x24c5417: pop    rbx
    0x24c5418: ret
    */
    ::xp2::unimplemented(0x24c5400);
}

// Linux XP2 RVA 0x236b9a0
const char* GrantHealAfterAction::GetTypeName() { return "EFFECT_GRANT_HEAL_AFTER_ACTION"; }

// Linux XP2 RVA 0x236b9b0
void GrantHealAfterAction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e8c50
void GrantHealAfterAction::Construct() {
    /* XP2 assembly
    0x24e8c50: push   rbx
    0x24e8c51: mov    rbx,rdi
    0x24e8c54: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e8c59: mov    rax,QWORD PTR [rip+0x1625370]        # 3b0dfd0 <vtable for GameEffects::Effects::GrantHealAfterAction+0xc57c8>
    0x24e8c60: add    rax,0x10
    0x24e8c64: mov    QWORD PTR [rbx],rax
    0x24e8c67: pop    rbx
    0x24e8c68: ret
    */
    ::xp2::unimplemented(0x24e8c50);
}

} // namespace GameEffects::Effects
