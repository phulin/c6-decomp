#include "Data/TypedVariant.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/City/Founding.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Manager.hpp"

#include "GameCore/City/Districts.hpp"
#include "GameCore/Types/Functions.hpp"

#include <algorithm>

namespace GameCore::Combat {

// The native constructor leaves the two strength words untouched. Use the
// damage calculation's deterministic zero until the first strength write.
// Linux XP2 RVA 0x28e3d60
Member::Member() : id(Simulation::UnitLifetime::empty), location(Simulation::PlotCoord::Default()), sub_type(UINT32_MAX), flags(0) {}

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
Simulation::RangedOperations::Id Member::GetPlayer() const {
    return int(id.GetOwner());
}

// Linux XP2 RVA 0x28e0820
const GameCore::Player::ComponentID& Member::GetID() const {
    return id;
}

// Linux XP2 RVA 0x28e0540
GameCore::Player::ComponentID Member::GetUnitID() const {
    return IsUnit() ? id : Simulation::UnitLifetime::empty;
}

// Linux XP2 RVA 0x28e3eb0
GameCore::Player::ComponentID Member::GetDistrictID() const {
    return IsDistrict() ? id : Simulation::UnitLifetime::empty;
}

// Linux XP2 RVA 0x28e3e60
void Member::SetID(const GameCore::Player::ComponentID& value) {
    id = value;
}

// Linux XP2 RVA 0x28e3d10
void Member::SetID(const GameCore::Player::ComponentID* pid) {
    if (pid) id = *pid;
}

// Linux XP2 RVA 0x28e3e70
void Member::SetLocation(const Simulation::PlotCoord& value) {
    location = value;
}

// Linux XP2 RVA 0x28e3d20
void Member::SetLocation(const GameCore::PlotCoord* pkLocation) {
    if (pkLocation) location = *pkLocation;
}

// Linux XP2 RVA 0x28e3cc0
const Simulation::PlotCoord& Member::GetLocation() const {
    return location;
}

// Linux XP2 RVA 0x28e3cd0
Simulation::RangedOperations::Hash Member::GetCombatSubType() const {
    return sub_type;
}

// Linux XP2 RVA 0x28e3d50
void Member::SetCombatSubType(Simulation::RangedOperations::Hash value) {
    sub_type = value;
}

// Linux XP2 RVA 0x28e0440
bool Member::GetFlag(Simulation::RangedOperations::Hash bit) const {
    return bit < 16 && (flags & (1u << bit));
}

// Linux XP2 RVA 0x28e05b0
void Member::SetFlag(Simulation::RangedOperations::Hash bit, bool value) {
    if (bit >= 16) return;
    const auto mask = 1u << bit;
    flags = std::uint16_t((flags & ~mask) | (value ? mask : 0));
}

// Linux XP2 RVA 0x2168330
Simulation::RangedOperations::Id Member::GetDamageTo() const {
    return std::int16_t(damage_to);
}

// Linux XP2 RVA 0x28e05d0
void Member::SetDamageTo(Simulation::RangedOperations::Id value) {
    damage_to = std::int16_t(value);
}

// Linux XP2 RVA 0x2429c80
Simulation::RangedOperations::Id Member::GetFinalDamageTo() const {
    return std::int16_t(final_damage_to);
}

// Linux XP2 RVA 0x28e05e0
void Member::SetFinalDamageTo(Simulation::RangedOperations::Id value) {
    final_damage_to = std::int16_t(value);
}

// Linux XP2 RVA 0x28e15b0
Simulation::RangedOperations::Id Member::GetDamageFrom() const {
    return damage_from;
}

// Linux XP2 RVA 0x28e05f0
void Member::SetDamageFrom(Simulation::RangedOperations::Id value) {
    damage_from = std::int16_t(value);
}

// Linux XP2 RVA 0x2168340
Simulation::RangedOperations::Id Member::GetDefenseDamageTo() const {
    return outer;
}

// Linux XP2 RVA 0x28e1560
void Member::SetDefenseDamageTo(Simulation::RangedOperations::Id value) {
    outer = std::int16_t(value);
}

// Linux XP2 RVA 0x28e3c70
Simulation::RangedOperations::Id Member::GetFinalDefenseDamageTo() const {
    return final_outer;
}

// Linux XP2 RVA 0x28e1570
void Member::SetFinalDefenseDamageTo(Simulation::RangedOperations::Id value) {
    final_outer = std::int16_t(value);
}

// Linux XP2 RVA 0x2429c70
Simulation::RangedOperations::Id Member::GetMaxHitPoints() const {
    return maximum;
}

// Linux XP2 RVA 0x28e1540
void Member::SetMaxHitPoints(Simulation::RangedOperations::Id value) {
    maximum = std::int16_t(value);
}

// Linux XP2 RVA 0x28e3c80
Simulation::RangedOperations::Id Member::GetMaxDefenseHitPoints() const {
    return outer_max;
}

// Linux XP2 RVA 0x28e1580
void Member::SetMaxDefenseHitPoints(Simulation::RangedOperations::Id value) {
    outer_max = std::int16_t(value);
}

// Linux XP2 RVA 0x28e15a0
Simulation::RangedOperations::Id Member::GetExperience() const {
    return xp;
}

// Linux XP2 RVA 0x28e1550
void Member::SetExperience(Simulation::RangedOperations::Id value) {
    xp = std::int16_t(value);
}

// Linux XP2 RVA 0x28e0830
Simulation::RangedOperations::Id Member::GetCombatStrength() const {
    return std::int16_t(strength.base_q8 >> 8);
}

// Linux XP2 RVA 0x28e1520
void Member::SetCombatStrength(Simulation::RangedOperations::Id value) {
    strength.base_q8 = std::int16_t(value) * 256;
}

// Linux XP2 RVA 0x28e0840
Simulation::RangedOperations::Id Member::GetStrengthModifier() const {
    return std::int16_t(strength.modifier_q8 >> 8);
}

// Linux XP2 RVA 0x28e1530
void Member::SetStrengthModifier(Simulation::RangedOperations::Id value) {
    strength.modifier_q8 = std::int16_t(value) * 256;
}

// Linux XP2 RVA 0x28e3ce0
Simulation::RangedOperations::Id Member::GetEra() const {
    return era;
}

// Linux XP2 RVA 0x28e1590
void Member::SetEra(Simulation::RangedOperations::Id value) {
    era = value;
}

void Member::StoreHit(Simulation::Combat::MemberDamage hit) {
    SetDamageTo(hit.damage_to);
    SetFinalDamageTo(hit.final_damage_to);
    SetCombatStrength(hit.strength.base_q8 >> 8);
    SetStrengthModifier(hit.strength.RoundedModifier());
}

// Linux XP2 RVA 0x28e2eb0
Results::Results() = default;

// Linux XP2 RVA 0x28e3000
Results& Results::operator=(const Results& rhs) {
    if (this == &rhs) return *this;
    location = rhs.location;
    alt_source = rhs.alt_source;
    type = rhs.type;
    advances = rhs.advances;
    captured = rhs.captured;
    location_pillaged = rhs.location_pillaged;
    retaliates = rhs.retaliates;
    individual_placement = rhs.individual_placement;
    district_major = rhs.district_major;
    execution = rhs.execution;
    visualize = rhs.visualize;
    attacker_advanced_vis = rhs.attacker_advanced_vis;
    wmd = rhs.wmd;
    wmd_strike_range = rhs.wmd_strike_range;
    wmd_status = rhs.wmd_status;
    defense_type = rhs.defense_type;
    attacker = rhs.attacker;
    defender = rhs.defender;
    attacking_district = rhs.attacking_district;
    district = rhs.district;
    attack = rhs.attack;
    defense = rhs.defense;
    interceptor = rhs.interceptor;
    anti_air = rhs.anti_air;
    damage_member_count = rhs.damage_member_count;
    const auto count = std::min<Simulation::RangedOperations::Id>(
        damage_member_count, Simulation::RangedOperations::Id(damage_members.size()));
    for (Simulation::RangedOperations::Id i = 0; i < count; ++i) {
        damage_members[i] = rhs.damage_members[i];
    }
    return *this;
}

Results::Results(Simulation::RangedOperations::Actor* source, Simulation::RangedOperations::Actor* target, Simulation::RangedOperations::District* site, Simulation::PlotCoord plot, Simulation::RangedOperations::Type kind) : Results() {
    SetUnit(Simulation::RangedOperations::Slot::attacker, source);
    SetUnit(Simulation::RangedOperations::Slot::defender, target);
    if (site) SetDistrict(Simulation::RangedOperations::Slot::defender, site);
    SetLocation(plot);
    SetType(kind);
}

// Linux XP2 RVA 0x21009e0
const Member* Results::GetCombatMember(Simulation::RangedOperations::Slot slot) const {
    const std::array members{&attack, &defense, &interceptor.hit, &anti_air.hit};
    return Simulation::RangedOperations::Hash(slot) < members.size() ? members[Simulation::RangedOperations::Hash(slot)] : nullptr;
}

// Linux XP2 RVA 0x28e0520
Member* Results::EditCombatMember(Simulation::RangedOperations::Slot slot) {
    const std::array members{&attack, &defense, &interceptor.hit, &anti_air.hit};
    return Simulation::RangedOperations::Hash(slot) < members.size() ? members[Simulation::RangedOperations::Hash(slot)] : nullptr;
}

// Linux XP2 RVA 0x21009d0
Simulation::RangedOperations::Actor* Results::GetUnit(Simulation::RangedOperations::Slot slot) const {
    return std::array{attacker, defender, interceptor.actor, anti_air.actor}[Simulation::RangedOperations::Hash(slot)];
}

// Linux XP2 RVA 0x28e31d0
void Results::SetUnit(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Actor* unit) {
    *std::array{&attacker, &defender, &interceptor.actor, &anti_air.actor}[Simulation::RangedOperations::Hash(slot)] = unit;
    auto& member = *EditCombatMember(slot);
    member.SetID(unit ? Simulation::UnitLifetime::GetComponentID(unit->xp.state.unit) : Simulation::UnitLifetime::empty);
    member.SetLocation(unit ? unit->orders.operations.location : Simulation::PlotCoord::Default());
}

// Linux XP2 RVA 0x28e3280
Simulation::RangedOperations::District* Results::GetDistrict(Simulation::RangedOperations::Slot slot) const {
    return std::array{attacking_district, district, interceptor.district, anti_air.district}[Simulation::RangedOperations::Hash(slot)];
}

// Linux XP2 RVA 0x28e3910
void Results::SetDistrict(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::District* site) {
    *std::array{&attacking_district, &district, &interceptor.district, &anti_air.district}[Simulation::RangedOperations::Hash(slot)] = site;
    auto& member = *EditCombatMember(slot);
    member.SetID(site ? GameCore::Player::ComponentID{GameCore::PlayerTypes(site->site.owner), site->damage.id, GameCore::Player::ComponentID::DISTRICT} : Simulation::UnitLifetime::empty);
    member.SetLocation(site ? site->location : Simulation::PlotCoord::Default());
}

// Linux XP2 RVA 0x28e31b0
void Results::ClearSupportMembers() {
    SetUnit(Simulation::RangedOperations::Slot::anti_air, nullptr);
    SetUnit(Simulation::RangedOperations::Slot::interceptor, nullptr);
}

// Linux XP2 RVA 0x28e3290
void Results::SetDamageMemberCount(Simulation::RangedOperations::Id count) {
    damage_member_count = std::min(count, Simulation::RangedOperations::Id(damage_members.size()));
}

// Linux XP2 RVA 0x28e3a70
Simulation::PlotCoord Results::GetLocation(Simulation::RangedOperations::Slot slot) const {
    const auto* member = GetCombatMember(slot);
    return member ? member->GetLocation() : Simulation::PlotCoord::Default();
}

// Linux XP2 RVA 0x2100a10
const Simulation::PlotCoord& Results::GetLocation() const {
    return location;
}

// Linux XP2 RVA 0x21b9920
void Results::SetLocation(const Simulation::PlotCoord& value) {
    location = value;
}

// Linux XP2 RVA 0x28e07d0
const Simulation::PlotCoord& Results::GetAltSourceLocation() const {
    return alt_source;
}

// Linux XP2 RVA 0x28e0490
void Results::SetAltSourceLocation(const Simulation::PlotCoord& value) {
    alt_source = value;
}

// Linux XP2 RVA 0x21b9930
Simulation::RangedOperations::Type Results::GetType() const {
    return type;
}

// Linux XP2 RVA 0x26de520
void Results::SetType(Simulation::RangedOperations::Type value) {
    type = value;
}

// Linux XP2 RVA 0x28e09d0
Simulation::RangedOperations::Hash Results::GetDefenseType() const {
    return defense_type;
}

// Linux XP2 RVA 0x28e0750
void Results::SetDefenseType(Simulation::RangedOperations::Hash value) {
    defense_type = value;
}

// Linux XP2 RVA 0x28e0a00
bool Results::GetAttackIsRanged() const {
    return type == Simulation::RangedOperations::Type::ranged;
}

// Linux XP2 RVA 0x28e0a10
bool Results::GetAttackIsBombard() const {
    return type == Simulation::RangedOperations::Type::bombard;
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
Simulation::RangedOperations::Id Results::GetDamageTo(Simulation::RangedOperations::Slot slot) const {
    return GetCombatMember(slot)->GetDamageTo();
}

// Linux XP2 RVA 0x28e0610
void Results::SetDamageTo(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Id value) {
    EditCombatMember(slot)->SetDamageTo(value);
}

// Linux XP2 RVA 0x265afe0
Simulation::RangedOperations::Id Results::GetFinalDamageTo(Simulation::RangedOperations::Slot slot) const {
    return GetCombatMember(slot)->GetFinalDamageTo();
}

// Linux XP2 RVA 0x28e0650
void Results::SetFinalDamageTo(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Id value) {
    EditCombatMember(slot)->SetFinalDamageTo(value);
}

// Linux XP2 RVA 0x28e09e0
Simulation::RangedOperations::Id Results::GetDamageFrom(Simulation::RangedOperations::Slot slot) const {
    return GetCombatMember(slot)->GetDamageFrom();
}

// Linux XP2 RVA 0x28e0630
void Results::SetDamageFrom(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Id value) {
    EditCombatMember(slot)->SetDamageFrom(value);
}

// Linux XP2 RVA 0x21678c0
Simulation::RangedOperations::Id Results::GetDefenseDamageTo(Simulation::RangedOperations::Slot slot) const {
    return GetCombatMember(slot)->GetDefenseDamageTo();
}

// Linux XP2 RVA 0x28e0710
void Results::SetDefenseDamageTo(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Id value) {
    EditCombatMember(slot)->SetDefenseDamageTo(value);
}

// Linux XP2 RVA 0x28e0730
void Results::SetFinalDefenseDamageTo(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Id value) {
    EditCombatMember(slot)->SetFinalDefenseDamageTo(value);
}

// Linux XP2 RVA 0x28e06b0
void Results::SetMaxHitPoints(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Id value) {
    EditCombatMember(slot)->SetMaxHitPoints(value);
}

// Linux XP2 RVA 0x28e0760
void Results::SetMaxDefenseHitPoints(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Id value) {
    EditCombatMember(slot)->SetMaxDefenseHitPoints(value);
}

// Linux XP2 RVA 0x28e0970
Simulation::RangedOperations::Id Results::GetExperience(Simulation::RangedOperations::Slot slot) const {
    return GetCombatMember(slot)->GetExperience();
}

// Linux XP2 RVA 0x28e06d0
void Results::SetExperience(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Id value) {
    EditCombatMember(slot)->SetExperience(value);
}

// Linux XP2 RVA 0x28e1320
Simulation::RangedOperations::Id Results::GetCombatStrength(Simulation::RangedOperations::Slot slot) const {
    return GetCombatMember(slot)->GetCombatStrength();
}

// Linux XP2 RVA 0x28e0670
void Results::SetCombatStrength(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Id value) {
    EditCombatMember(slot)->SetCombatStrength(value);
}

// Linux XP2 RVA 0x28e1340
Simulation::RangedOperations::Id Results::GetStrengthModifier(Simulation::RangedOperations::Slot slot) const {
    return GetCombatMember(slot)->GetStrengthModifier();
}

// Linux XP2 RVA 0x28e0690
void Results::SetStrengthModifier(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Id value) {
    EditCombatMember(slot)->SetStrengthModifier(value);
}

// Linux XP2 RVA 0x28e0780
void Results::SetEra(Simulation::RangedOperations::Slot slot, Simulation::RangedOperations::Id value) {
    EditCombatMember(slot)->SetEra(value);
}

// Linux XP2 RVA 0x28e27b0
void Member::Clear() {
    id.Reset();
    static_cast<Simulation::Combat::MemberDamage&>(*this) = {};
    damage_from = outer = final_outer = maximum = outer_max = xp = 0;
    sub_type = UINT32_MAX;
    era = -1;
    location.SetInvalid();
    flags = 0;
}

// Linux XP2 RVA 0x28e3120
void Results::Clear() {
    location.SetInvalid();
    alt_source.SetInvalid();
    type = Simulation::RangedOperations::Type::none;
    defense_type = wmd = UINT32_MAX;
    wmd_strike_range = 0;
    advances = retaliates = captured = location_pillaged = false;
    wmd_status = Simulation::RangedOperations::WMDStatus::none;
    visualize = attacker_advanced_vis = false;
    individual_placement = district_major = false;
    execution = true;
    // Clear resets retaliation, unlike construction. Inactive damage entries survive.
    attacker = nullptr;
    attacking_district = nullptr;
    attack.Clear();
    defender = nullptr;
    district = nullptr;
    defense.Clear();
    interceptor.actor = nullptr;
    interceptor.district = nullptr;
    interceptor.hit.Clear();
    anti_air.actor = nullptr;
    anti_air.district = nullptr;
    anti_air.hit.Clear();
    damage_member_count = 0;
}

// Linux XP2 RVA 0x28e3df0
void Results::SetLocation(const Simulation::PlotCoord* value) {
    if (value) location = *value;
}

// Linux XP2 RVA 0x28e3e00
void Results::SetAltSourceLocation(const Simulation::PlotCoord* value) {
    if (value) alt_source = *value;
}

// Linux XP2 RVA 0x28e3ab0
const char* Results::GetCombatName() const {
    return GetCombatName(type);
}

// Linux XP2 RVA 0x28e3ac0
const char* Results::GetCombatName(Simulation::RangedOperations::Type value) {
    switch (value) {
    case Simulation::RangedOperations::Type::none: return "NO_COMBAT";
    case Simulation::RangedOperations::Type::melee: return "COMBAT_MELEE";
    case Simulation::RangedOperations::Type::ranged: return "COMBAT_RANGED";
    case Simulation::RangedOperations::Type::air: return "COMBAT_AIR";
    case Simulation::RangedOperations::Type::bombard: return "COMBAT_BOMBARD";
    case Simulation::RangedOperations::Type::religious: return "COMBAT_RELIGIOUS";
    case Simulation::RangedOperations::Type::icbm: return "COMBAT_ICBM";
    default: return "Unknown";
    }
}

// Linux XP2 RVA 0x28e3b50
const char* Results::GetDefenseName() const {
    return GetDefenseName(defense_type);
}

// Linux XP2 RVA 0x28e3b60
const char* Results::GetDefenseName(Simulation::RangedOperations::Hash value) {
    switch (value) {
    case UINT32_MAX: return "NO_DEFENSE";
    case Simulation::TurnDistrict::garrison: return "DISTRICT_DEFENSE_GARRISON";
    case Simulation::TurnDistrict::outer: return "DISTRICT_DEFENSE_OUTER";
    default: return "Unknown";
    }
}

// Linux XP2 RVA 0x28e3ba0
const char* Results::GetCombatVsName() const {
    return GetCombatVsName(GetVersusType());
}

// Linux XP2 RVA 0x28e3bb0
const char* Results::GetCombatVsName(Simulation::RangedOperations::Hash value) {
    switch (value) {
    case 0xc6867715: return "COMBAT_VS_UNKNOWN";
    case 0x58e7998b: return "COMBAT_UNIT_VS_UNIT";
    case 0xc2f3d823: return "COMBAT_UNIT_VS_DISTRICT";
    case 0x068286ea: return "COMBAT_DISTRICT_VS_UNIT";
    case 0xc24a4f19: return "COMBAT_DISTRICT_VS_DISTRICT";
    case 0xadac056f: return "COMBAT_UNIT_VS_LOCATION";
    case 0xad159255: return "COMBAT_DISTRICT_VS_LOCATION";
    default: return "Unknown";
    }
}

// Linux XP2 RVA 0x28e39c0
const char* Results::GetMemberTypeName(Simulation::RangedOperations::Slot slot, const Simulation::DistrictConstruction::World& sites) const {
    const auto* member = GetCombatMember(slot);
    if (!member || !member->IsValid()) return "Unknown";
    if (member->IsUnit()) {
        const auto key = member->GetUnitID();
        auto& players = sites.terrain.builder.game.grants.players;
        const auto player = players.find(int(key.GetOwner()));
        if (player != players.end())
            if (const auto* unit = player->second.FindByID(key.GetID()))
                return GameCore::Types::GetName(GameCore::UnitTypes(unit->GetType()));
    } else if (member->IsDistrict()) {
        if (const auto* site = sites.EditDistrict(member->GetDistrictID()))
            return GameCore::Types::GetName(GameCore::DistrictTypes(site->GetType()));
    }
    return "Unknown";
}

// Linux XP2 RVA 0x26acd50
void Member::AddPreviewText(Member::PreviewTextType eType, const Localization::String & str) {
    if (!str.base.length) return;
    auto* group = FindPreviewText(eType);
    if (!group) {
        preview_text.emplace_back(eType);
        group = &preview_text.back();
    }
    group->aTextStrings.push_back(str);
}

// Linux XP2 RVA 0x26acdf0
Member::PreviewText * Member::FindPreviewText(Member::PreviewTextType eType) {
    for (auto& group : preview_text)
        if (group.eType == eType) return &group;
    return nullptr;
}

// Reporting::AddString (0x2d4c7f0) appends only to vector values.
// The simulator keeps supplied text without running host localization.
static void appendPreviewString(Data::TypedVariantMap& map, unsigned key, const Localization::String& text) {
    auto* value = map.FindVariant(key);
    if (!value)
        value = map.SetVariant(key, Data::TypedVariant{11, 0, 0x11000000, std::make_shared<Data::TypedVariantMap>()});
    if (value->GetType() != Data::VariantValueType::dvt_TypedVariantVector || !value->entries) return;
    const auto& source = text.composed.buffer ? text.composed : text.base;
    const std::string utf8 = source.buffer ? std::string(source.buffer.get() + source.offset, source.length) : "";
    value->entries->SetVariant(value->entries->GetSize(), utf8.c_str());
}

// Linux XP2 RVA 0x28e27e0
void Member::Write(::Data::TypedVariantMap & kTo) {
    using Data::VariantValueType;
    kTo.SetVariant(0x57c6ed30, id, VariantValueType::dvt_UserType, 0x01000000);
    kTo.SetVariant(0x730c22a7, GetDamageTo());
    kTo.SetVariant(0xa544d916, GetDamageFrom());
    kTo.SetVariant(0xc6d9cb06, GetFinalDamageTo());
    kTo.SetVariant(0x6d8dcc3e, GetDefenseDamageTo());
    kTo.SetVariant(0x0786c210, GetFinalDefenseDamageTo());
    kTo.SetVariant(0xb223c62d, GetCombatStrength());
    kTo.SetVariant(0x4292e3cf, GetStrengthModifier());
    kTo.SetVariant(0xd385cd83, GetMaxHitPoints());
    kTo.SetVariant(0xb4b611cf, GetMaxDefenseHitPoints());
    kTo.SetVariant(0xaf6eeeff, GetExperience());
    kTo.SetVariant(0x95f2cf6e, GetLocation(), VariantValueType::dvt_Coord2DInt32, 0x01000000);
    kTo.SetVariant(0x0e13c019, int(GetCombatSubType()));
    kTo.SetVariant(0x32d7cbf4, GetEra());

    const auto append = [&](PreviewTextType category, unsigned key) {
        if (const auto* group = FindPreviewText(category))
            for (const auto& text : group->aTextStrings)
                appendPreviewString(kTo, key, text);
    };
    append(TERRAIN, 0x240b41bc);
    append(OPPONENT, 0x3e03e415);
    append(MODIFIER, 0x3c8e1717);
    append(ASSIST, 0xb064dc49);
    append(INTERCEPTOR, 0xb3ac66b4);
    append(ANTI_AIR, 0x41370dd6);
    append(HEALTH, 0xdf5078d4);
    append(PROMOTION, 0x6839883c);
    append(DEFENSES, 0xac8b21a7);
    append(RESOURCES, 0x46421e43);
}

// XP2 pending 0x28e2cd0
bool Member::Read(const ::Data::TypedVariantMap & kFrom) {
    /* XP2 assembly
    0x28e2cd0: push   r14
    0x28e2cd2: push   rbx
    0x28e2cd3: push   rax
    0x28e2cd4: mov    rbx,rsi
    0x28e2cd7: mov    r14,rdi
    0x28e2cda: mov    rax,QWORD PTR [rbx]
    0x28e2cdd: mov    esi,0x57c6ed30
    0x28e2ce2: mov    rdi,rbx
    0x28e2ce5: call   QWORD PTR [rax+0x70]
    0x28e2ce8: mov    rdi,rax
    0x28e2ceb: call   1f59790 <GameCore::Player::ComponentID const* Data::TypedVariant::GetAs<GameCore::Player::ComponentID>() const@plt>
    0x28e2cf0: mov    rdi,r14
    0x28e2cf3: mov    rsi,rax
    0x28e2cf6: call   1ee5d40 <GameCore::Combat::Member::SetID(GameCore::Player::ComponentID const*)@plt>
    0x28e2cfb: mov    rax,QWORD PTR [rbx]
    0x28e2cfe: mov    esi,0x730c22a7
    0x28e2d03: mov    rdi,rbx
    0x28e2d06: call   QWORD PTR [rax+0x70]
    0x28e2d09: mov    rdi,rax
    0x28e2d0c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2d11: mov    rdi,r14
    0x28e2d14: mov    esi,eax
    0x28e2d16: call   1e55670 <GameCore::Combat::Member::SetDamageTo(int)@plt>
    0x28e2d1b: mov    rax,QWORD PTR [rbx]
    0x28e2d1e: mov    esi,0xa544d916
    0x28e2d23: mov    rdi,rbx
    0x28e2d26: call   QWORD PTR [rax+0x70]
    0x28e2d29: mov    rdi,rax
    0x28e2d2c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2d31: mov    rdi,r14
    0x28e2d34: mov    esi,eax
    0x28e2d36: call   1f1b0d0 <GameCore::Combat::Member::SetDamageFrom(int)@plt>
    0x28e2d3b: mov    rax,QWORD PTR [rbx]
    0x28e2d3e: mov    esi,0xc6d9cb06
    0x28e2d43: mov    rdi,rbx
    0x28e2d46: call   QWORD PTR [rax+0x70]
    0x28e2d49: mov    rdi,rax
    0x28e2d4c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2d51: mov    rdi,r14
    0x28e2d54: mov    esi,eax
    0x28e2d56: call   1f8efb0 <GameCore::Combat::Member::SetFinalDamageTo(int)@plt>
    0x28e2d5b: mov    rax,QWORD PTR [rbx]
    0x28e2d5e: mov    esi,0x6d8dcc3e
    0x28e2d63: mov    rdi,rbx
    0x28e2d66: call   QWORD PTR [rax+0x70]
    0x28e2d69: mov    rdi,rax
    0x28e2d6c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2d71: mov    rdi,r14
    0x28e2d74: mov    esi,eax
    0x28e2d76: call   1f61a80 <GameCore::Combat::Member::SetDefenseDamageTo(int)@plt>
    0x28e2d7b: mov    rax,QWORD PTR [rbx]
    0x28e2d7e: mov    esi,0x786c210
    0x28e2d83: mov    rdi,rbx
    0x28e2d86: call   QWORD PTR [rax+0x70]
    0x28e2d89: mov    rdi,rax
    0x28e2d8c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2d91: mov    rdi,r14
    0x28e2d94: mov    esi,eax
    0x28e2d96: call   1e63960 <GameCore::Combat::Member::SetFinalDefenseDamageTo(int)@plt>
    0x28e2d9b: mov    rax,QWORD PTR [rbx]
    0x28e2d9e: mov    esi,0xb223c62d
    0x28e2da3: mov    rdi,rbx
    0x28e2da6: call   QWORD PTR [rax+0x70]
    0x28e2da9: mov    rdi,rax
    0x28e2dac: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2db1: mov    rdi,r14
    0x28e2db4: mov    esi,eax
    0x28e2db6: call   1e47190 <GameCore::Combat::Member::SetCombatStrength(int)@plt>
    0x28e2dbb: mov    rax,QWORD PTR [rbx]
    0x28e2dbe: mov    esi,0x4292e3cf
    0x28e2dc3: mov    rdi,rbx
    0x28e2dc6: call   QWORD PTR [rax+0x70]
    0x28e2dc9: mov    rdi,rax
    0x28e2dcc: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2dd1: mov    rdi,r14
    0x28e2dd4: mov    esi,eax
    0x28e2dd6: call   1ebd700 <GameCore::Combat::Member::SetStrengthModifier(int)@plt>
    0x28e2ddb: mov    rax,QWORD PTR [rbx]
    0x28e2dde: mov    esi,0xd385cd83
    0x28e2de3: mov    rdi,rbx
    0x28e2de6: call   QWORD PTR [rax+0x70]
    0x28e2de9: mov    rdi,rax
    0x28e2dec: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2df1: mov    rdi,r14
    0x28e2df4: mov    esi,eax
    0x28e2df6: call   1e0f360 <GameCore::Combat::Member::SetMaxHitPoints(int)@plt>
    0x28e2dfb: mov    rax,QWORD PTR [rbx]
    0x28e2dfe: mov    esi,0xb4b611cf
    0x28e2e03: mov    rdi,rbx
    0x28e2e06: call   QWORD PTR [rax+0x70]
    0x28e2e09: mov    rdi,rax
    0x28e2e0c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2e11: mov    rdi,r14
    0x28e2e14: mov    esi,eax
    0x28e2e16: call   1f84480 <GameCore::Combat::Member::SetMaxDefenseHitPoints(int)@plt>
    0x28e2e1b: mov    rax,QWORD PTR [rbx]
    0x28e2e1e: mov    esi,0xaf6eeeff
    0x28e2e23: mov    rdi,rbx
    0x28e2e26: call   QWORD PTR [rax+0x70]
    0x28e2e29: mov    rdi,rax
    0x28e2e2c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2e31: mov    rdi,r14
    0x28e2e34: mov    esi,eax
    0x28e2e36: call   1e9af70 <GameCore::Combat::Member::SetExperience(int)@plt>
    0x28e2e3b: mov    rax,QWORD PTR [rbx]
    0x28e2e3e: mov    esi,0x95f2cf6e
    0x28e2e43: mov    rdi,rbx
    0x28e2e46: call   QWORD PTR [rax+0x70]
    0x28e2e49: mov    rdi,rax
    0x28e2e4c: call   1e92830 <GameCore::PlotCoord const* Data::TypedVariant::GetAs<GameCore::PlotCoord>() const@plt>
    0x28e2e51: mov    rdi,r14
    0x28e2e54: mov    rsi,rax
    0x28e2e57: call   1f38c90 <GameCore::Combat::Member::SetLocation(GameCore::PlotCoord const*)@plt>
    0x28e2e5c: mov    rax,QWORD PTR [rbx]
    0x28e2e5f: mov    esi,0xe13c019
    0x28e2e64: mov    rdi,rbx
    0x28e2e67: call   QWORD PTR [rax+0x70]
    0x28e2e6a: mov    rdi,rax
    0x28e2e6d: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2e72: mov    rdi,r14
    0x28e2e75: mov    esi,eax
    0x28e2e77: call   1f36e30 <GameCore::Combat::Member::SetCombatSubType(GameCore::CombatSubTypes)@plt>
    0x28e2e7c: mov    rax,QWORD PTR [rbx]
    0x28e2e7f: mov    esi,0x32d7cbf4
    0x28e2e84: mov    rdi,rbx
    0x28e2e87: call   QWORD PTR [rax+0x70]
    0x28e2e8a: mov    rdi,rax
    0x28e2e8d: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2e92: mov    rdi,r14
    0x28e2e95: mov    esi,eax
    0x28e2e97: call   1e87750 <GameCore::Combat::Member::SetEra(GameCore::EraTypes)@plt>
    0x28e2e9c: mov    al,0x1
    0x28e2e9e: add    rsp,0x8
    0x28e2ea2: pop    rbx
    0x28e2ea3: pop    r14
    0x28e2ea5: ret
    */
    ::xp2::unimplemented(0x28e2cd0);
}

// Linux XP2 RVA 0x26acd10
void Results::AddPreviewText(GameCore::Combat::CombatMemberTypes memberType, Member::PreviewTextType eType, const Localization::String & str) {
    EditCombatMember(Simulation::RangedOperations::Slot(memberType))->AddPreviewText(eType, str);
}

// Linux XP2 RVA 0x28e0480
void Results::SetWMDType(GameCore::WMDTypes eWMD) {
    wmd = static_cast<std::uint32_t>(eWMD);
}

// Linux XP2 RVA 0x28e0510
GameCore::WMDTypes Results::GetWMDType() const {
    return GameCore::WMDTypes(wmd);
}

// Linux XP2 RVA 0x28e07e0
void Results::SetVisualizeCombat(bool bVisualize) {
    visualize = bVisualize;
}

// Linux XP2 RVA 0x28e07f0
void Results::SetAttackerAdvancedVisualization(bool bAdvance) {
    attacker_advanced_vis = bAdvance;
}

// Linux XP2 RVA 0x28e09c0
bool Results::GetAttackerAdvancedVisualization() const {
    return attacker_advanced_vis;
}

// Linux XP2 RVA 0x28e0a30
GameCore::WMDStatus Results::GetWMDStatus() const {
    return GameCore::WMDStatus(wmd_status);
}

// Linux XP2 RVA 0x28e3350
void Results::Write(::Data::TypedVariantMap & kTo) {
    using Data::VariantValueType;
    kTo.SetVariant(0x95f2cf6e, location, VariantValueType::dvt_Coord2DInt32, 0x01000000);
    kTo.SetVariant(0xfb690aab, alt_source, VariantValueType::dvt_Coord2DInt32, 0x01000000);
    kTo.SetVariant(0x82a7e998, int(type));
    kTo.SetVariant(0x3399a202, advances);
    kTo.SetVariant(0x23adddf8, retaliates);
    kTo.SetVariant(0x38e3f060, captured);
    kTo.SetVariant(0xef680bed, location_pillaged);
    kTo.SetVariant(0x19cc5583, visualize);
    kTo.SetVariant(0xffa71056, attacker_advanced_vis);
    kTo.SetVariant(0xf142173d, int(defense_type));
    kTo.SetVariant(0xa7c79e07, int(wmd));
    kTo.SetVariant(0x1bf8bff0, wmd_strike_range);
    kTo.SetVariant(0x2a10b898, int(wmd_status));

    const auto writeMember = [&](unsigned key, Member& member) {
        auto contents = std::make_shared<Data::TypedVariantMap>();
        member.Write(*contents);
        kTo.SetVariant(key, Data::TypedVariant{10, 0, 0x05000000, std::move(contents)});
    };
    writeMember(0x55592f25, attack);
    writeMember(0x9eb82c8b, defense);
    writeMember(0x2eea931f, interceptor.hit);
    writeMember(0x1d6a8599, anti_air.hit);
    kTo.SetVariant(0x19d2b3f6, 0);
}

// XP2 pending 0x28e3660
bool Results::Read(const ::Data::TypedVariantMap & kFrom) {
    /* XP2 assembly
    0x28e3660: push   r15
    0x28e3662: push   r14
    0x28e3664: push   rbx
    0x28e3665: mov    rbx,rsi
    0x28e3668: mov    r14,rdi
    0x28e366b: mov    rax,QWORD PTR [rbx]
    0x28e366e: mov    esi,0x95f2cf6e
    0x28e3673: mov    rdi,rbx
    0x28e3676: call   QWORD PTR [rax+0x70]
    0x28e3679: mov    rdi,rax
    0x28e367c: call   1e92830 <GameCore::PlotCoord const* Data::TypedVariant::GetAs<GameCore::PlotCoord>() const@plt>
    0x28e3681: mov    rdi,r14
    0x28e3684: mov    rsi,rax
    0x28e3687: call   1e73a00 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const*)@plt>
    0x28e368c: mov    rax,QWORD PTR [rbx]
    0x28e368f: mov    esi,0xfb690aab
    0x28e3694: mov    rdi,rbx
    0x28e3697: call   QWORD PTR [rax+0x70]
    0x28e369a: mov    rdi,rax
    0x28e369d: call   1e92830 <GameCore::PlotCoord const* Data::TypedVariant::GetAs<GameCore::PlotCoord>() const@plt>
    0x28e36a2: mov    rdi,r14
    0x28e36a5: mov    rsi,rax
    0x28e36a8: call   1f04380 <GameCore::Combat::Results::SetAltSourceLocation(GameCore::PlotCoord const*)@plt>
    0x28e36ad: mov    rax,QWORD PTR [rbx]
    0x28e36b0: mov    esi,0x82a7e998
    0x28e36b5: mov    rdi,rbx
    0x28e36b8: call   QWORD PTR [rax+0x70]
    0x28e36bb: mov    rdi,rax
    0x28e36be: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e36c3: mov    rdi,r14
    0x28e36c6: mov    esi,eax
    0x28e36c8: call   1e7b4c0 <GameCore::Combat::Results::SetType(GameCore::CombatTypes)@plt>
    0x28e36cd: mov    rax,QWORD PTR [rbx]
    0x28e36d0: mov    esi,0x3399a202
    0x28e36d5: mov    rdi,rbx
    0x28e36d8: call   QWORD PTR [rax+0x70]
    0x28e36db: mov    rdi,rax
    0x28e36de: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e36e3: movzx  esi,al
    0x28e36e6: mov    rdi,r14
    0x28e36e9: call   1f83370 <GameCore::Combat::Results::SetAttackerAdvances(bool)@plt>
    0x28e36ee: mov    rax,QWORD PTR [rbx]
    0x28e36f1: mov    esi,0x23adddf8
    0x28e36f6: mov    rdi,rbx
    0x28e36f9: call   QWORD PTR [rax+0x70]
    0x28e36fc: mov    rdi,rax
    0x28e36ff: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e3704: movzx  esi,al
    0x28e3707: mov    rdi,r14
    0x28e370a: call   1e88380 <GameCore::Combat::Results::SetDefenderRetaliates(bool)@plt>
    0x28e370f: mov    rax,QWORD PTR [rbx]
    0x28e3712: mov    esi,0x38e3f060
    0x28e3717: mov    rdi,rbx
    0x28e371a: call   QWORD PTR [rax+0x70]
    0x28e371d: mov    rdi,rax
    0x28e3720: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e3725: movzx  esi,al
    0x28e3728: mov    rdi,r14
    0x28e372b: call   1e1d2f0 <GameCore::Combat::Results::SetDefenderCaptured(bool)@plt>
    0x28e3730: mov    rax,QWORD PTR [rbx]
    0x28e3733: mov    esi,0xef680bed
    0x28e3738: mov    rdi,rbx
    0x28e373b: call   QWORD PTR [rax+0x70]
    0x28e373e: mov    rdi,rax
    0x28e3741: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e3746: movzx  esi,al
    0x28e3749: mov    rdi,r14
    0x28e374c: call   1e3df20 <GameCore::Combat::Results::SetLocationIsPillaged(bool)@plt>
    0x28e3751: mov    rax,QWORD PTR [rbx]
    0x28e3754: mov    esi,0xa7c79e07
    0x28e3759: mov    rdi,rbx
    0x28e375c: call   QWORD PTR [rax+0x70]
    0x28e375f: mov    rdi,rax
    0x28e3762: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e3767: mov    rdi,r14
    0x28e376a: mov    esi,eax
    0x28e376c: call   1e636d0 <GameCore::Combat::Results::SetWMDType(GameCore::WMDTypes)@plt>
    0x28e3771: mov    rax,QWORD PTR [rbx]
    0x28e3774: mov    esi,0x1bf8bff0
    0x28e3779: mov    rdi,rbx
    0x28e377c: call   QWORD PTR [rax+0x70]
    0x28e377f: mov    rdi,rax
    0x28e3782: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e3787: mov    rdi,r14
    0x28e378a: mov    esi,eax
    0x28e378c: call   1f6b5d0 <GameCore::Combat::Results::SetWMDStrikeRange(int)@plt>
    0x28e3791: mov    rax,QWORD PTR [rbx]
    0x28e3794: mov    esi,0x2a10b898
    0x28e3799: mov    rdi,rbx
    0x28e379c: call   QWORD PTR [rax+0x70]
    0x28e379f: mov    rdi,rax
    0x28e37a2: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e37a7: mov    rdi,r14
    0x28e37aa: mov    esi,eax
    0x28e37ac: call   1f1b9b0 <GameCore::Combat::Results::SetWMDStatus(GameCore::WMDStatus)@plt>
    0x28e37b1: mov    rax,QWORD PTR [rbx]
    0x28e37b4: mov    esi,0x19cc5583
    0x28e37b9: mov    rdi,rbx
    0x28e37bc: call   QWORD PTR [rax+0x70]
    0x28e37bf: mov    rdi,rax
    0x28e37c2: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e37c7: movzx  esi,al
    0x28e37ca: mov    rdi,r14
    0x28e37cd: call   1e231b0 <GameCore::Combat::Results::SetVisualizeCombat(bool)@plt>
    0x28e37d2: mov    rax,QWORD PTR [rbx]
    0x28e37d5: mov    esi,0xffa71056
    0x28e37da: mov    rdi,rbx
    0x28e37dd: call   QWORD PTR [rax+0x70]
    0x28e37e0: mov    rdi,rax
    0x28e37e3: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x28e37e8: movzx  esi,al
    0x28e37eb: mov    rdi,r14
    0x28e37ee: call   1e788e0 <GameCore::Combat::Results::SetAttackerAdvancedVisualization(bool)@plt>
    0x28e37f3: mov    rax,QWORD PTR [rbx]
    0x28e37f6: mov    esi,0xf142173d
    0x28e37fb: mov    rdi,rbx
    0x28e37fe: call   QWORD PTR [rax+0x70]
    0x28e3801: mov    rdi,rax
    0x28e3804: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e3809: mov    rdi,r14
    0x28e380c: mov    esi,eax
    0x28e380e: call   1ecd040 <GameCore::Combat::Results::SetDefenseType(GameCore::DefenseTypes)@plt>
    0x28e3813: lea    r15,[r14+0x70]
    0x28e3817: mov    rdi,r15
    0x28e381a: call   1f8f010 <GameCore::Combat::Member::Clear()@plt>
    0x28e381f: mov    rax,QWORD PTR [rbx]
    0x28e3822: mov    esi,0x55592f25
    0x28e3827: mov    rdi,rbx
    0x28e382a: call   QWORD PTR [rax+0x70]
    0x28e382d: mov    rdi,rax
    0x28e3830: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e3835: test   rax,rax
    0x28e3838: je     28e3845
    0x28e383a: mov    rdi,r15
    0x28e383d: mov    rsi,rax
    0x28e3840: call   1f94890 <GameCore::Combat::Member::Read(Data::TypedVariantMap const&)@plt>
    0x28e3845: lea    r15,[r14+0xb8]
    0x28e384c: mov    rdi,r15
    0x28e384f: call   1f8f010 <GameCore::Combat::Member::Clear()@plt>
    0x28e3854: mov    rax,QWORD PTR [rbx]
    0x28e3857: mov    esi,0x9eb82c8b
    0x28e385c: mov    rdi,rbx
    0x28e385f: call   QWORD PTR [rax+0x70]
    0x28e3862: mov    rdi,rax
    0x28e3865: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e386a: test   rax,rax
    0x28e386d: je     28e387a
    0x28e386f: mov    rdi,r15
    0x28e3872: mov    rsi,rax
    0x28e3875: call   1f94890 <GameCore::Combat::Member::Read(Data::TypedVariantMap const&)@plt>
    0x28e387a: lea    r15,[r14+0x100]
    0x28e3881: mov    rdi,r15
    0x28e3884: call   1f8f010 <GameCore::Combat::Member::Clear()@plt>
    0x28e3889: mov    rax,QWORD PTR [rbx]
    0x28e388c: mov    esi,0x2eea931f
    0x28e3891: mov    rdi,rbx
    0x28e3894: call   QWORD PTR [rax+0x70]
    0x28e3897: mov    rdi,rax
    0x28e389a: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e389f: test   rax,rax
    0x28e38a2: je     28e38af
    0x28e38a4: mov    rdi,r15
    0x28e38a7: mov    rsi,rax
    0x28e38aa: call   1f94890 <GameCore::Combat::Member::Read(Data::TypedVariantMap const&)@plt>
    0x28e38af: lea    r15,[r14+0x148]
    0x28e38b6: mov    rdi,r15
    0x28e38b9: call   1f8f010 <GameCore::Combat::Member::Clear()@plt>
    0x28e38be: mov    rax,QWORD PTR [rbx]
    0x28e38c1: mov    esi,0x1d6a8599
    0x28e38c6: mov    rdi,rbx
    0x28e38c9: call   QWORD PTR [rax+0x70]
    0x28e38cc: mov    rdi,rax
    0x28e38cf: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e38d4: test   rax,rax
    0x28e38d7: je     28e38e4
    0x28e38d9: mov    rdi,r15
    0x28e38dc: mov    rsi,rax
    0x28e38df: call   1f94890 <GameCore::Combat::Member::Read(Data::TypedVariantMap const&)@plt>
    0x28e38e4: mov    rax,QWORD PTR [rbx]
    0x28e38e7: mov    esi,0x19d2b3f6
    0x28e38ec: mov    rdi,rbx
    0x28e38ef: call   QWORD PTR [rax+0x70]
    0x28e38f2: mov    rdi,rax
    0x28e38f5: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e38fa: mov    DWORD PTR [r14+0x190],eax
    0x28e3901: mov    al,0x1
    0x28e3903: pop    rbx
    0x28e3904: pop    r14
    0x28e3906: pop    r15
    0x28e3908: ret
    */
    ::xp2::unimplemented(0x28e3660);
}

// Linux XP2 RVA 0x28e3e20
void Results::SetWMDStrikeRange(int iRange) {
    wmd_strike_range = iRange;
}

// Linux XP2 RVA 0x28e3e30
void Results::SetWMDStatus(GameCore::WMDStatus eWMDStatus) {
    wmd_status = Simulation::RangedOperations::WMDStatus(eWMDStatus);
}

} // namespace GameCore::Combat
