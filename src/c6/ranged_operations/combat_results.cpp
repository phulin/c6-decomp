#include "c6/ranged_operations/combat_results.hpp"

#include "c6/ranged_operations/ranged_operations.hpp"
#include "c6/unit_lifetime/unit_lifetime.hpp"

#include <algorithm>

namespace c6::ranged_operations {

// The native constructor leaves the two strength words untouched. Use the
// damage calculation's deterministic zero until the first strength write.
// Linux XP2 RVA 0x28e3d60
Member::Member() : id(unit_lifetime::empty), location(PlotCoord::Default()), sub_type(UINT32_MAX), flags(0) {}

// Linux XP2 RVA 0x243c650
bool Member::IsValid() const {
    return id.IsValid();
}

// Linux XP2 RVA 0x2429c40
bool Member::IsUnit() const {
    return IsValid() && id.GetType() == 1;
}

// Linux XP2 RVA 0x28e3e80
bool Member::IsDistrict() const {
    return IsValid() && id.GetType() == 3;
}

// Linux XP2 RVA 0x2100a00
Id Member::GetPlayer() const {
    return id.GetOwner();
}

// Linux XP2 RVA 0x28e0820
const NotificationTarget& Member::GetID() const {
    return id;
}

// Linux XP2 RVA 0x28e0540
NotificationTarget Member::GetUnitID() const {
    return IsUnit() ? id : unit_lifetime::empty;
}

// Linux XP2 RVA 0x28e3eb0
NotificationTarget Member::GetDistrictID() const {
    return IsDistrict() ? id : unit_lifetime::empty;
}

// Linux XP2 RVA 0x28e3e60
void Member::SetID(const NotificationTarget& value) {
    id = value;
}

// Linux XP2 RVA 0x28e3e70
void Member::SetLocation(const PlotCoord& value) {
    location = value;
}

// Linux XP2 RVA 0x28e3cc0
const PlotCoord& Member::GetLocation() const {
    return location;
}

// Linux XP2 RVA 0x28e3cd0
Hash Member::GetCombatSubType() const {
    return sub_type;
}

// Linux XP2 RVA 0x28e3d50
void Member::SetCombatSubType(Hash value) {
    sub_type = value;
}

// Linux XP2 RVA 0x28e0440
bool Member::GetFlag(Hash bit) const {
    return bit < 16 && (flags & (1u << bit));
}

// Linux XP2 RVA 0x28e05b0
void Member::SetFlag(Hash bit, bool value) {
    if (bit >= 16) return;
    const auto mask = 1u << bit;
    flags = std::uint16_t((flags & ~mask) | (value ? mask : 0));
}

// Linux XP2 RVA 0x2168330
Id Member::GetDamageTo() const {
    return std::int16_t(damage_to);
}

// Linux XP2 RVA 0x28e05d0
void Member::SetDamageTo(Id value) {
    damage_to = std::int16_t(value);
}

// Linux XP2 RVA 0x2429c80
Id Member::GetFinalDamageTo() const {
    return std::int16_t(final_damage_to);
}

// Linux XP2 RVA 0x28e05e0
void Member::SetFinalDamageTo(Id value) {
    final_damage_to = std::int16_t(value);
}

// Linux XP2 RVA 0x28e15b0
Id Member::GetDamageFrom() const {
    return damage_from;
}

// Linux XP2 RVA 0x28e05f0
void Member::SetDamageFrom(Id value) {
    damage_from = std::int16_t(value);
}

// Linux XP2 RVA 0x2168340
Id Member::GetDefenseDamageTo() const {
    return outer;
}

// Linux XP2 RVA 0x28e1560
void Member::SetDefenseDamageTo(Id value) {
    outer = std::int16_t(value);
}

// Linux XP2 RVA 0x28e3c70
Id Member::GetFinalDefenseDamageTo() const {
    return final_outer;
}

// Linux XP2 RVA 0x28e1570
void Member::SetFinalDefenseDamageTo(Id value) {
    final_outer = std::int16_t(value);
}

// Linux XP2 RVA 0x2429c70
Id Member::GetMaxHitPoints() const {
    return maximum;
}

// Linux XP2 RVA 0x28e1540
void Member::SetMaxHitPoints(Id value) {
    maximum = std::int16_t(value);
}

// Linux XP2 RVA 0x28e3c80
Id Member::GetMaxDefenseHitPoints() const {
    return outer_max;
}

// Linux XP2 RVA 0x28e1580
void Member::SetMaxDefenseHitPoints(Id value) {
    outer_max = std::int16_t(value);
}

// Linux XP2 RVA 0x28e15a0
Id Member::GetExperience() const {
    return xp;
}

// Linux XP2 RVA 0x28e1550
void Member::SetExperience(Id value) {
    xp = std::int16_t(value);
}

// Linux XP2 RVA 0x28e0830
Id Member::GetCombatStrength() const {
    return std::int16_t(strength.base_q8 >> 8);
}

// Linux XP2 RVA 0x28e1520
void Member::SetCombatStrength(Id value) {
    strength.base_q8 = std::int16_t(value) * 256;
}

// Linux XP2 RVA 0x28e0840
Id Member::GetStrengthModifier() const {
    return std::int16_t(strength.modifier_q8 >> 8);
}

// Linux XP2 RVA 0x28e1530
void Member::SetStrengthModifier(Id value) {
    strength.modifier_q8 = std::int16_t(value) * 256;
}

// Linux XP2 RVA 0x28e3ce0
Id Member::GetEra() const {
    return era;
}

// Linux XP2 RVA 0x28e1590
void Member::SetEra(Id value) {
    era = value;
}

void Member::StoreHit(combat::MemberDamage hit) {
    SetDamageTo(hit.damage_to);
    SetFinalDamageTo(hit.final_damage_to);
    SetCombatStrength(hit.strength.base_q8 >> 8);
    SetStrengthModifier(hit.strength.RoundedModifier());
}

// Linux XP2 RVA 0x28e2eb0
Results::Results() = default;

Results::Results(Actor* source, Actor* target, District* site, PlotCoord plot, Type kind) : Results() {
    SetUnit(Slot::attacker, source);
    SetUnit(Slot::defender, target);
    if (site) SetDistrict(Slot::defender, site);
    SetLocation(plot);
    SetType(kind);
}

// Linux XP2 RVA 0x21009e0
const Member* Results::GetCombatMember(Slot slot) const {
    const std::array members{&attack, &defense, &interceptor.hit, &anti_air.hit};
    return Hash(slot) < members.size() ? members[Hash(slot)] : nullptr;
}

// Linux XP2 RVA 0x28e0520
Member* Results::EditCombatMember(Slot slot) {
    const std::array members{&attack, &defense, &interceptor.hit, &anti_air.hit};
    return Hash(slot) < members.size() ? members[Hash(slot)] : nullptr;
}

// Linux XP2 RVA 0x21009d0
Actor* Results::GetUnit(Slot slot) const {
    return std::array{attacker, defender, interceptor.actor, anti_air.actor}[Hash(slot)];
}

// Linux XP2 RVA 0x28e31d0
void Results::SetUnit(Slot slot, Actor* unit) {
    *std::array{&attacker, &defender, &interceptor.actor, &anti_air.actor}[Hash(slot)] = unit;
    auto& member = *EditCombatMember(slot);
    member.SetID(unit ? unit_lifetime::GetComponentID(unit->xp.state.unit) : unit_lifetime::empty);
    member.SetLocation(unit ? unit->orders.operations.location : PlotCoord::Default());
}

// Linux XP2 RVA 0x28e3280
District* Results::GetDistrict(Slot slot) const {
    return std::array{attacking_district, district, interceptor.district, anti_air.district}[Hash(slot)];
}

// Linux XP2 RVA 0x28e3910
void Results::SetDistrict(Slot slot, District* site) {
    *std::array{&attacking_district, &district, &interceptor.district, &anti_air.district}[Hash(slot)] = site;
    auto& member = *EditCombatMember(slot);
    member.SetID(site ? NotificationTarget{std::int16_t(site->site.owner), 3, site->damage.id} : unit_lifetime::empty);
    member.SetLocation(site ? site->location : PlotCoord::Default());
}

// Linux XP2 RVA 0x28e31b0
void Results::ClearSupportMembers() {
    SetUnit(Slot::anti_air, nullptr);
    SetUnit(Slot::interceptor, nullptr);
}

// Linux XP2 RVA 0x28e3290
void Results::SetDamageMemberCount(Id count) {
    damage_member_count = std::min(count, Id(damage_members.size()));
}

// Linux XP2 RVA 0x28e3a70
PlotCoord Results::GetLocation(Slot slot) const {
    const auto* member = GetCombatMember(slot);
    return member ? member->GetLocation() : PlotCoord::Default();
}

// Linux XP2 RVA 0x2100a10
const PlotCoord& Results::GetLocation() const {
    return location;
}

// Linux XP2 RVA 0x21b9920
void Results::SetLocation(const PlotCoord& value) {
    location = value;
}

// Linux XP2 RVA 0x28e07d0
const PlotCoord& Results::GetAltSourceLocation() const {
    return alt_source;
}

// Linux XP2 RVA 0x28e0490
void Results::SetAltSourceLocation(const PlotCoord& value) {
    alt_source = value;
}

// Linux XP2 RVA 0x21b9930
Type Results::GetType() const {
    return type;
}

// Linux XP2 RVA 0x26de520
void Results::SetType(Type value) {
    type = value;
}

// Linux XP2 RVA 0x28e09d0
Hash Results::GetDefenseType() const {
    return defense_type;
}

// Linux XP2 RVA 0x28e0750
void Results::SetDefenseType(Hash value) {
    defense_type = value;
}

// Linux XP2 RVA 0x28e0a00
bool Results::GetAttackIsRanged() const {
    return type == Type::ranged;
}

// Linux XP2 RVA 0x28e0a10
bool Results::GetAttackIsBombard() const {
    return type == Type::bombard;
}

// Linux XP2 RVA 0x28e06f0
void Results::SetAttackerAdvances(bool value) {
    advances = value;
}

// Linux XP2 RVA 0x28e0a20
bool Results::GetDefenderRetaliates() const {
    return retaliates;
}

// Linux XP2 RVA 0x28e0700
void Results::SetDefenderRetaliates(bool value) {
    retaliates = value;
}

// Linux XP2 RVA 0x28e3e10
void Results::SetDefenderCaptured(bool value) {
    captured = value;
}

// Linux XP2 RVA 0x28e0a40
bool Results::GetLocationIsPillaged() const {
    return location_pillaged;
}

// Linux XP2 RVA 0x28e07c0
void Results::SetLocationIsPillaged(bool value) {
    location_pillaged = value;
}

// Linux XP2 RVA 0x21678a0
Id Results::GetDamageTo(Slot slot) const {
    return GetCombatMember(slot)->GetDamageTo();
}

// Linux XP2 RVA 0x28e0610
void Results::SetDamageTo(Slot slot, Id value) {
    EditCombatMember(slot)->SetDamageTo(value);
}

// Linux XP2 RVA 0x265afe0
Id Results::GetFinalDamageTo(Slot slot) const {
    return GetCombatMember(slot)->GetFinalDamageTo();
}

// Linux XP2 RVA 0x28e0650
void Results::SetFinalDamageTo(Slot slot, Id value) {
    EditCombatMember(slot)->SetFinalDamageTo(value);
}

// Linux XP2 RVA 0x28e09e0
Id Results::GetDamageFrom(Slot slot) const {
    return GetCombatMember(slot)->GetDamageFrom();
}

// Linux XP2 RVA 0x28e0630
void Results::SetDamageFrom(Slot slot, Id value) {
    EditCombatMember(slot)->SetDamageFrom(value);
}

// Linux XP2 RVA 0x21678c0
Id Results::GetDefenseDamageTo(Slot slot) const {
    return GetCombatMember(slot)->GetDefenseDamageTo();
}

// Linux XP2 RVA 0x28e0710
void Results::SetDefenseDamageTo(Slot slot, Id value) {
    EditCombatMember(slot)->SetDefenseDamageTo(value);
}

// Linux XP2 RVA 0x28e0730
void Results::SetFinalDefenseDamageTo(Slot slot, Id value) {
    EditCombatMember(slot)->SetFinalDefenseDamageTo(value);
}

// Linux XP2 RVA 0x28e06b0
void Results::SetMaxHitPoints(Slot slot, Id value) {
    EditCombatMember(slot)->SetMaxHitPoints(value);
}

// Linux XP2 RVA 0x28e0760
void Results::SetMaxDefenseHitPoints(Slot slot, Id value) {
    EditCombatMember(slot)->SetMaxDefenseHitPoints(value);
}

// Linux XP2 RVA 0x28e0970
Id Results::GetExperience(Slot slot) const {
    return GetCombatMember(slot)->GetExperience();
}

// Linux XP2 RVA 0x28e06d0
void Results::SetExperience(Slot slot, Id value) {
    EditCombatMember(slot)->SetExperience(value);
}

// Linux XP2 RVA 0x28e1320
Id Results::GetCombatStrength(Slot slot) const {
    return GetCombatMember(slot)->GetCombatStrength();
}

// Linux XP2 RVA 0x28e0670
void Results::SetCombatStrength(Slot slot, Id value) {
    EditCombatMember(slot)->SetCombatStrength(value);
}

// Linux XP2 RVA 0x28e1340
Id Results::GetStrengthModifier(Slot slot) const {
    return GetCombatMember(slot)->GetStrengthModifier();
}

// Linux XP2 RVA 0x28e0690
void Results::SetStrengthModifier(Slot slot, Id value) {
    EditCombatMember(slot)->SetStrengthModifier(value);
}

// Linux XP2 RVA 0x28e0780
void Results::SetEra(Slot slot, Id value) {
    EditCombatMember(slot)->SetEra(value);
}

} // namespace c6::ranged_operations
