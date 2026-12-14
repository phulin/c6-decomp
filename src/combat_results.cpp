#include "c6/combat_results.hpp"

#include "c6/ranged_operations.hpp"
#include "c6/unit_lifetime.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Combat::Member
// XP2 pending 0x2168350
c6::ranged_operations::Member::~Member() {
    /* XP2 assembly
    0x2168350: add    rdi,0x30
    0x2168354: jmp    1f0d9e0 <eastl::ListBase<GameCore::Combat::Member::PreviewText, eastl::allocator>::~ListBase()@plt>
    */
    throw "TODO: reconstruct 0x2168350";
}
// XP2 pending 0x28e3da0
GameCore::Combat::Member & c6::ranged_operations::Member::operator=(const GameCore::Combat::Member &) {
    /* XP2 assembly
    0x28e3da0: push   r14
    0x28e3da2: push   rbx
    0x28e3da3: push   rax
    0x28e3da4: mov    rbx,rsi
    0x28e3da7: mov    r14,rdi
    0x28e3daa: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x28e3daf: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x28e3db3: movups xmm1,XMMWORD PTR [rbx+0x18]
    0x28e3db7: movups XMMWORD PTR [r14+0x8],xmm0
    0x28e3dbc: movups XMMWORD PTR [r14+0x18],xmm1
    0x28e3dc1: mov    rax,QWORD PTR [rbx+0x28]
    0x28e3dc5: mov    QWORD PTR [r14+0x28],rax
    0x28e3dc9: lea    rdi,[r14+0x30]
    0x28e3dcd: add    rbx,0x30
    0x28e3dd1: mov    rsi,rbx
    0x28e3dd4: call   1ed2fa0 <eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator>::operator=(eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator> const&)@plt>
    0x28e3dd9: mov    rax,r14
    0x28e3ddc: add    rsp,0x8
    0x28e3de0: pop    rbx
    0x28e3de1: pop    r14
    0x28e3de3: ret
    */
    throw "TODO: reconstruct 0x28e3da0";
}
// XP2 pending 0x28e27b0
void c6::ranged_operations::Member::Clear() {
    /* XP2 assembly
    0x28e27b0: push   rbx
    0x28e27b1: mov    rbx,rdi
    0x28e27b4: call   1ec5f80 <GameCore::Player::ComponentID::Reset()@plt>
    0x28e27b9: mov    DWORD PTR [rbx+0x1a],0x0
    0x28e27c0: xorps  xmm0,xmm0
    0x28e27c3: movups XMMWORD PTR [rbx+0x8],xmm0
    0x28e27c7: mov    QWORD PTR [rbx+0x28],0xffffffffffffffff
    0x28e27cf: lea    rdi,[rbx+0x20]
    0x28e27d3: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x28e27d8: mov    WORD PTR [rbx+0x18],0x0
    0x28e27de: pop    rbx
    0x28e27df: ret
    */
    throw "TODO: reconstruct 0x28e27b0";
}
// XP2 pending 0x28e3d10
void c6::ranged_operations::Member::SetID(const GameCore::Player::ComponentID * pid) {
    /* XP2 assembly
    0x28e3d10: push   rax
    0x28e3d11: test   rsi,rsi
    0x28e3d14: je     28e3d1b
    0x28e3d16: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x28e3d1b: pop    rax
    0x28e3d1c: ret
    */
    throw "TODO: reconstruct 0x28e3d10";
}
// XP2 pending 0x28e3d20
void c6::ranged_operations::Member::SetLocation(const GameCore::PlotCoord * pkLocation) {
    /* XP2 assembly
    0x28e3d20: test   rsi,rsi
    0x28e3d23: je     28e3d2c
    0x28e3d25: mov    rax,QWORD PTR [rsi]
    0x28e3d28: mov    QWORD PTR [rdi+0x20],rax
    0x28e3d2c: ret
    */
    throw "TODO: reconstruct 0x28e3d20";
}
// XP2 pending 0x26acdf0
c6::ranged_operations::Member::PreviewText * c6::ranged_operations::Member::FindPreviewText(c6::ranged_operations::Member::PreviewTextType eType) {
    /* XP2 assembly
    0x26acdf0: push   rbp
    0x26acdf1: push   r15
    0x26acdf3: push   r14
    0x26acdf5: push   rbx
    0x26acdf6: sub    rsp,0x18
    0x26acdfa: mov    ebp,esi
    0x26acdfc: mov    rbx,rdi
    0x26acdff: add    rbx,0x30
    0x26ace03: lea    r14,[rsp+0x10]
    0x26ace08: mov    rdi,r14
    0x26ace0b: mov    rsi,rbx
    0x26ace0e: call   1efaf60 <eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator>::begin()@plt>
    0x26ace13: lea    r15,[rsp+0x8]
    0x26ace18: mov    rdi,r15
    0x26ace1b: mov    rsi,rbx
    0x26ace1e: call   1e38180 <eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator>::end()@plt>
    0x26ace23: mov    rdi,r14
    0x26ace26: mov    rsi,r15
    0x26ace29: call   1e3d4c0 <bool eastl::operator!=<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&>(eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&> const&, eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&> const&)@plt>
    0x26ace2e: test   al,al
    0x26ace30: je     26ace63
    0x26ace32: lea    rbx,[rsp+0x10]
    0x26ace37: lea    r14,[rsp+0x8]
    0x26ace3c: nop    DWORD PTR [rax+0x0]
    0x26ace40: mov    rdi,rbx
    0x26ace43: call   1f87670 <eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&>::operator*() const@plt>
    0x26ace48: cmp    DWORD PTR [rax],ebp
    0x26ace4a: je     26ace65
    0x26ace4c: mov    rdi,rbx
    0x26ace4f: call   1f660f0 <eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&>::operator++()@plt>
    0x26ace54: mov    rdi,rbx
    0x26ace57: mov    rsi,r14
    0x26ace5a: call   1e3d4c0 <bool eastl::operator!=<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&>(eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&> const&, eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&> const&)@plt>
    0x26ace5f: test   al,al
    0x26ace61: jne    26ace40
    0x26ace63: xor    eax,eax
    0x26ace65: add    rsp,0x18
    0x26ace69: pop    rbx
    0x26ace6a: pop    r14
    0x26ace6c: pop    r15
    0x26ace6e: pop    rbp
    0x26ace6f: ret
    */
    throw "TODO: reconstruct 0x26acdf0";
}
// XP2 pending 0x26acd50
void c6::ranged_operations::Member::AddPreviewText(c6::ranged_operations::Member::PreviewTextType eType, const Localization::String & str) {
    /* XP2 assembly
    0x26acd50: push   rbp
    0x26acd51: push   r15
    0x26acd53: push   r14
    0x26acd55: push   rbx
    0x26acd56: sub    rsp,0x28
    0x26acd5a: mov    r14,rdx
    0x26acd5d: mov    ebp,esi
    0x26acd5f: mov    rbx,rdi
    0x26acd62: mov    rdi,r14
    0x26acd65: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x26acd6a: test   al,al
    0x26acd6c: jne    26acdce
    0x26acd6e: mov    rdi,rbx
    0x26acd71: mov    esi,ebp
    0x26acd73: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x26acd78: test   rax,rax
    0x26acd7b: je     26acd96
    0x26acd7d: add    rax,0x8
    0x26acd81: mov    rdi,rax
    0x26acd84: mov    rsi,r14
    0x26acd87: add    rsp,0x28
    0x26acd8b: pop    rbx
    0x26acd8c: pop    r14
    0x26acd8e: pop    r15
    0x26acd90: pop    rbp
    0x26acd91: jmp    1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x26acd96: add    rbx,0x30
    0x26acd9a: mov    r15,rsp
    0x26acd9d: mov    rdi,r15
    0x26acda0: mov    esi,ebp
    0x26acda2: call   1ea3980 <GameCore::Combat::Member::PreviewText::PreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x26acda7: mov    rdi,rbx
    0x26acdaa: mov    rsi,r15
    0x26acdad: call   1dfe5a0 <eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator>::push_back(GameCore::Combat::Member::PreviewText const&)@plt>
    0x26acdb2: mov    rdi,rsp
    0x26acdb5: call   1f9d540 <GameCore::Combat::Member::PreviewText::~PreviewText()@plt>
    0x26acdba: mov    rdi,rbx
    0x26acdbd: call   1e94410 <eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator>::back()@plt>
    0x26acdc2: lea    rdi,[rax+0x8]
    0x26acdc6: mov    rsi,r14
    0x26acdc9: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x26acdce: add    rsp,0x28
    0x26acdd2: pop    rbx
    0x26acdd3: pop    r14
    0x26acdd5: pop    r15
    0x26acdd7: pop    rbp
    0x26acdd8: ret
    0x26acdd9: mov    rbx,rax
    0x26acddc: mov    rdi,rsp
    0x26acddf: call   1f9d540 <GameCore::Combat::Member::PreviewText::~PreviewText()@plt>
    0x26acde4: mov    rdi,rbx
    0x26acde7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26acd50";
}
// XP2 pending 0x28e27e0
void c6::ranged_operations::Member::Write(Data::TypedVariantMap & kTo) {
    /* XP2 assembly
    0x28e27e0: push   r15
    0x28e27e2: push   r14
    0x28e27e4: push   r12
    0x28e27e6: push   rbx
    0x28e27e7: push   rax
    0x28e27e8: mov    r15,rsi
    0x28e27eb: mov    r14,rdi
    0x28e27ee: mov    esi,0x57c6ed30
    0x28e27f3: mov    ecx,0x400
    0x28e27f8: mov    r8d,0x1000000
    0x28e27fe: mov    rdi,r15
    0x28e2801: mov    rdx,r14
    0x28e2804: call   1e4fe60 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::Player::ComponentID>(unsigned int, GameCore::Player::ComponentID const&, Data::VariantValueType, unsigned int)@plt>
    0x28e2809: mov    rax,QWORD PTR [r15]
    0x28e280c: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2813: mov    rdi,r14
    0x28e2816: call   1f1d0b0 <GameCore::Combat::Member::GetDamageTo() const@plt>
    0x28e281b: mov    esi,0x730c22a7
    0x28e2820: mov    rdi,r15
    0x28e2823: mov    edx,eax
    0x28e2825: call   rbx
    0x28e2827: mov    rax,QWORD PTR [r15]
    0x28e282a: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2831: mov    rdi,r14
    0x28e2834: call   1e65ec0 <GameCore::Combat::Member::GetDamageFrom() const@plt>
    0x28e2839: mov    esi,0xa544d916
    0x28e283e: mov    rdi,r15
    0x28e2841: mov    edx,eax
    0x28e2843: call   rbx
    0x28e2845: mov    rax,QWORD PTR [r15]
    0x28e2848: mov    rbx,QWORD PTR [rax+0x90]
    0x28e284f: mov    rdi,r14
    0x28e2852: call   1ed5830 <GameCore::Combat::Member::GetFinalDamageTo() const@plt>
    0x28e2857: mov    esi,0xc6d9cb06
    0x28e285c: mov    rdi,r15
    0x28e285f: mov    edx,eax
    0x28e2861: call   rbx
    0x28e2863: mov    rax,QWORD PTR [r15]
    0x28e2866: mov    rbx,QWORD PTR [rax+0x90]
    0x28e286d: mov    rdi,r14
    0x28e2870: call   1fa22a0 <GameCore::Combat::Member::GetDefenseDamageTo() const@plt>
    0x28e2875: mov    esi,0x6d8dcc3e
    0x28e287a: mov    rdi,r15
    0x28e287d: mov    edx,eax
    0x28e287f: call   rbx
    0x28e2881: mov    rax,QWORD PTR [r15]
    0x28e2884: mov    rbx,QWORD PTR [rax+0x90]
    0x28e288b: mov    rdi,r14
    0x28e288e: call   1f2a210 <GameCore::Combat::Member::GetFinalDefenseDamageTo() const@plt>
    0x28e2893: mov    esi,0x786c210
    0x28e2898: mov    rdi,r15
    0x28e289b: mov    edx,eax
    0x28e289d: call   rbx
    0x28e289f: mov    rax,QWORD PTR [r15]
    0x28e28a2: mov    rbx,QWORD PTR [rax+0x90]
    0x28e28a9: mov    rdi,r14
    0x28e28ac: call   1ecf890 <GameCore::Combat::Member::GetCombatStrength() const@plt>
    0x28e28b1: mov    esi,0xb223c62d
    0x28e28b6: mov    rdi,r15
    0x28e28b9: mov    edx,eax
    0x28e28bb: call   rbx
    0x28e28bd: mov    rax,QWORD PTR [r15]
    0x28e28c0: mov    rbx,QWORD PTR [rax+0x90]
    0x28e28c7: mov    rdi,r14
    0x28e28ca: call   1fb5af0 <GameCore::Combat::Member::GetStrengthModifier() const@plt>
    0x28e28cf: mov    esi,0x4292e3cf
    0x28e28d4: mov    rdi,r15
    0x28e28d7: mov    edx,eax
    0x28e28d9: call   rbx
    0x28e28db: mov    rax,QWORD PTR [r15]
    0x28e28de: mov    rbx,QWORD PTR [rax+0x90]
    0x28e28e5: mov    rdi,r14
    0x28e28e8: call   1edb840 <GameCore::Combat::Member::GetMaxHitPoints() const@plt>
    0x28e28ed: mov    esi,0xd385cd83
    0x28e28f2: mov    rdi,r15
    0x28e28f5: mov    edx,eax
    0x28e28f7: call   rbx
    0x28e28f9: mov    rax,QWORD PTR [r15]
    0x28e28fc: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2903: mov    rdi,r14
    0x28e2906: call   1f18670 <GameCore::Combat::Member::GetMaxDefenseHitPoints() const@plt>
    0x28e290b: mov    esi,0xb4b611cf
    0x28e2910: mov    rdi,r15
    0x28e2913: mov    edx,eax
    0x28e2915: call   rbx
    0x28e2917: mov    rax,QWORD PTR [r15]
    0x28e291a: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2921: mov    rdi,r14
    0x28e2924: call   1f0d1d0 <GameCore::Combat::Member::GetExperience() const@plt>
    0x28e2929: mov    esi,0xaf6eeeff
    0x28e292e: mov    rdi,r15
    0x28e2931: mov    edx,eax
    0x28e2933: call   rbx
    0x28e2935: mov    rdi,r14
    0x28e2938: call   1ebd640 <GameCore::Combat::Member::GetLocation() const@plt>
    0x28e293d: mov    esi,0x95f2cf6e
    0x28e2942: mov    ecx,0xd
    0x28e2947: mov    r8d,0x1000000
    0x28e294d: mov    rdi,r15
    0x28e2950: mov    rdx,rax
    0x28e2953: call   1f72030 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::PlotCoord>(unsigned int, GameCore::PlotCoord const&, Data::VariantValueType, unsigned int)@plt>
    0x28e2958: mov    rax,QWORD PTR [r15]
    0x28e295b: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2962: mov    rdi,r14
    0x28e2965: call   1f800f0 <GameCore::Combat::Member::GetCombatSubType() const@plt>
    0x28e296a: mov    esi,0xe13c019
    0x28e296f: mov    rdi,r15
    0x28e2972: mov    edx,eax
    0x28e2974: call   rbx
    0x28e2976: mov    rax,QWORD PTR [r15]
    0x28e2979: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2980: mov    rdi,r14
    0x28e2983: call   1f76090 <GameCore::Combat::Member::GetEra() const@plt>
    0x28e2988: mov    esi,0x32d7cbf4
    0x28e298d: mov    rdi,r15
    0x28e2990: mov    edx,eax
    0x28e2992: call   rbx
    0x28e2994: xor    esi,esi
    0x28e2996: mov    rdi,r14
    0x28e2999: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e299e: mov    r12,rax
    0x28e29a1: test   r12,r12
    0x28e29a4: je     28e29e9
    0x28e29a6: add    r12,0x8
    0x28e29aa: mov    rdi,r12
    0x28e29ad: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e29b2: mov    rbx,rax
    0x28e29b5: mov    rdi,r12
    0x28e29b8: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e29bd: mov    r12,rax
    0x28e29c0: cmp    rbx,r12
    0x28e29c3: je     28e29e9
    0x28e29c5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28e29d0: mov    esi,0x240b41bc
    0x28e29d5: mov    rdi,r15
    0x28e29d8: mov    rdx,rbx
    0x28e29db: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e29e0: sub    rbx,0xffffffffffffff80
    0x28e29e4: cmp    r12,rbx
    0x28e29e7: jne    28e29d0
    0x28e29e9: mov    esi,0x3
    0x28e29ee: mov    rdi,r14
    0x28e29f1: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e29f6: mov    r12,rax
    0x28e29f9: test   r12,r12
    0x28e29fc: je     28e2a39
    0x28e29fe: add    r12,0x8
    0x28e2a02: mov    rdi,r12
    0x28e2a05: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2a0a: mov    rbx,rax
    0x28e2a0d: mov    rdi,r12
    0x28e2a10: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2a15: mov    r12,rax
    0x28e2a18: cmp    rbx,r12
    0x28e2a1b: je     28e2a39
    0x28e2a1d: nop    DWORD PTR [rax]
    0x28e2a20: mov    esi,0x3e03e415
    0x28e2a25: mov    rdi,r15
    0x28e2a28: mov    rdx,rbx
    0x28e2a2b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2a30: sub    rbx,0xffffffffffffff80
    0x28e2a34: cmp    r12,rbx
    0x28e2a37: jne    28e2a20
    0x28e2a39: mov    esi,0x1
    0x28e2a3e: mov    rdi,r14
    0x28e2a41: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2a46: mov    r12,rax
    0x28e2a49: test   r12,r12
    0x28e2a4c: je     28e2a89
    0x28e2a4e: add    r12,0x8
    0x28e2a52: mov    rdi,r12
    0x28e2a55: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2a5a: mov    rbx,rax
    0x28e2a5d: mov    rdi,r12
    0x28e2a60: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2a65: mov    r12,rax
    0x28e2a68: cmp    rbx,r12
    0x28e2a6b: je     28e2a89
    0x28e2a6d: nop    DWORD PTR [rax]
    0x28e2a70: mov    esi,0x3c8e1717
    0x28e2a75: mov    rdi,r15
    0x28e2a78: mov    rdx,rbx
    0x28e2a7b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2a80: sub    rbx,0xffffffffffffff80
    0x28e2a84: cmp    r12,rbx
    0x28e2a87: jne    28e2a70
    0x28e2a89: mov    esi,0x4
    0x28e2a8e: mov    rdi,r14
    0x28e2a91: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2a96: mov    r12,rax
    0x28e2a99: test   r12,r12
    0x28e2a9c: je     28e2ad9
    0x28e2a9e: add    r12,0x8
    0x28e2aa2: mov    rdi,r12
    0x28e2aa5: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2aaa: mov    rbx,rax
    0x28e2aad: mov    rdi,r12
    0x28e2ab0: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2ab5: mov    r12,rax
    0x28e2ab8: cmp    rbx,r12
    0x28e2abb: je     28e2ad9
    0x28e2abd: nop    DWORD PTR [rax]
    0x28e2ac0: mov    esi,0xb064dc49
    0x28e2ac5: mov    rdi,r15
    0x28e2ac8: mov    rdx,rbx
    0x28e2acb: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2ad0: sub    rbx,0xffffffffffffff80
    0x28e2ad4: cmp    r12,rbx
    0x28e2ad7: jne    28e2ac0
    0x28e2ad9: mov    esi,0x7
    0x28e2ade: mov    rdi,r14
    0x28e2ae1: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2ae6: mov    r12,rax
    0x28e2ae9: test   r12,r12
    0x28e2aec: je     28e2b29
    0x28e2aee: add    r12,0x8
    0x28e2af2: mov    rdi,r12
    0x28e2af5: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2afa: mov    rbx,rax
    0x28e2afd: mov    rdi,r12
    0x28e2b00: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2b05: mov    r12,rax
    0x28e2b08: cmp    rbx,r12
    0x28e2b0b: je     28e2b29
    0x28e2b0d: nop    DWORD PTR [rax]
    0x28e2b10: mov    esi,0xb3ac66b4
    0x28e2b15: mov    rdi,r15
    0x28e2b18: mov    rdx,rbx
    0x28e2b1b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2b20: sub    rbx,0xffffffffffffff80
    0x28e2b24: cmp    r12,rbx
    0x28e2b27: jne    28e2b10
    0x28e2b29: mov    esi,0x8
    0x28e2b2e: mov    rdi,r14
    0x28e2b31: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2b36: mov    r12,rax
    0x28e2b39: test   r12,r12
    0x28e2b3c: je     28e2b79
    0x28e2b3e: add    r12,0x8
    0x28e2b42: mov    rdi,r12
    0x28e2b45: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2b4a: mov    rbx,rax
    0x28e2b4d: mov    rdi,r12
    0x28e2b50: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2b55: mov    r12,rax
    0x28e2b58: cmp    rbx,r12
    0x28e2b5b: je     28e2b79
    0x28e2b5d: nop    DWORD PTR [rax]
    0x28e2b60: mov    esi,0x41370dd6
    0x28e2b65: mov    rdi,r15
    0x28e2b68: mov    rdx,rbx
    0x28e2b6b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2b70: sub    rbx,0xffffffffffffff80
    0x28e2b74: cmp    r12,rbx
    0x28e2b77: jne    28e2b60
    0x28e2b79: mov    esi,0x5
    0x28e2b7e: mov    rdi,r14
    0x28e2b81: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2b86: mov    r12,rax
    0x28e2b89: test   r12,r12
    0x28e2b8c: je     28e2bc9
    0x28e2b8e: add    r12,0x8
    0x28e2b92: mov    rdi,r12
    0x28e2b95: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2b9a: mov    rbx,rax
    0x28e2b9d: mov    rdi,r12
    0x28e2ba0: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2ba5: mov    r12,rax
    0x28e2ba8: cmp    rbx,r12
    0x28e2bab: je     28e2bc9
    0x28e2bad: nop    DWORD PTR [rax]
    0x28e2bb0: mov    esi,0xdf5078d4
    0x28e2bb5: mov    rdi,r15
    0x28e2bb8: mov    rdx,rbx
    0x28e2bbb: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2bc0: sub    rbx,0xffffffffffffff80
    0x28e2bc4: cmp    r12,rbx
    0x28e2bc7: jne    28e2bb0
    0x28e2bc9: mov    esi,0x2
    0x28e2bce: mov    rdi,r14
    0x28e2bd1: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2bd6: mov    r12,rax
    0x28e2bd9: test   r12,r12
    0x28e2bdc: je     28e2c19
    0x28e2bde: add    r12,0x8
    0x28e2be2: mov    rdi,r12
    0x28e2be5: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2bea: mov    rbx,rax
    0x28e2bed: mov    rdi,r12
    0x28e2bf0: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2bf5: mov    r12,rax
    0x28e2bf8: cmp    rbx,r12
    0x28e2bfb: je     28e2c19
    0x28e2bfd: nop    DWORD PTR [rax]
    0x28e2c00: mov    esi,0x6839883c
    0x28e2c05: mov    rdi,r15
    0x28e2c08: mov    rdx,rbx
    0x28e2c0b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2c10: sub    rbx,0xffffffffffffff80
    0x28e2c14: cmp    r12,rbx
    0x28e2c17: jne    28e2c00
    0x28e2c19: mov    esi,0x6
    0x28e2c1e: mov    rdi,r14
    0x28e2c21: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2c26: mov    r12,rax
    0x28e2c29: test   r12,r12
    0x28e2c2c: je     28e2c69
    0x28e2c2e: add    r12,0x8
    0x28e2c32: mov    rdi,r12
    0x28e2c35: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2c3a: mov    rbx,rax
    0x28e2c3d: mov    rdi,r12
    0x28e2c40: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2c45: mov    r12,rax
    0x28e2c48: cmp    rbx,r12
    0x28e2c4b: je     28e2c69
    0x28e2c4d: nop    DWORD PTR [rax]
    0x28e2c50: mov    esi,0xac8b21a7
    0x28e2c55: mov    rdi,r15
    0x28e2c58: mov    rdx,rbx
    0x28e2c5b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2c60: sub    rbx,0xffffffffffffff80
    0x28e2c64: cmp    r12,rbx
    0x28e2c67: jne    28e2c50
    0x28e2c69: mov    esi,0x9
    0x28e2c6e: mov    rdi,r14
    0x28e2c71: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2c76: mov    r14,rax
    0x28e2c79: test   r14,r14
    0x28e2c7c: je     28e2cb9
    0x28e2c7e: add    r14,0x8
    0x28e2c82: mov    rdi,r14
    0x28e2c85: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2c8a: mov    rbx,rax
    0x28e2c8d: mov    rdi,r14
    0x28e2c90: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2c95: mov    r14,rax
    0x28e2c98: cmp    rbx,r14
    0x28e2c9b: je     28e2cb9
    0x28e2c9d: nop    DWORD PTR [rax]
    0x28e2ca0: mov    esi,0x46421e43
    0x28e2ca5: mov    rdi,r15
    0x28e2ca8: mov    rdx,rbx
    0x28e2cab: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2cb0: sub    rbx,0xffffffffffffff80
    0x28e2cb4: cmp    r14,rbx
    0x28e2cb7: jne    28e2ca0
    0x28e2cb9: add    rsp,0x8
    0x28e2cbd: pop    rbx
    0x28e2cbe: pop    r12
    0x28e2cc0: pop    r14
    0x28e2cc2: pop    r15
    0x28e2cc4: ret
    */
    throw "TODO: reconstruct 0x28e27e0";
}
// XP2 pending 0x28e2cd0
bool c6::ranged_operations::Member::Read(const Data::TypedVariantMap & kFrom) {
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
    throw "TODO: reconstruct 0x28e2cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Combat::Member::PreviewText
// XP2 pending 0x21683e0
GameCore::Combat::Member::PreviewText::~PreviewText() {
    /* XP2 assembly
    0x21683e0: add    rdi,0x8
    0x21683e4: jmp    1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x21683e0";
}
// XP2 pending 0x26ad350
GameCore::Combat::Member::PreviewText::PreviewText(const GameCore::Combat::Member::PreviewText &) {
    /* XP2 assembly
    0x26ad350: mov    eax,DWORD PTR [rsi]
    0x26ad352: mov    DWORD PTR [rdi],eax
    0x26ad354: add    rdi,0x8
    0x26ad358: add    rsi,0x8
    0x26ad35c: jmp    1e0d500 <eastl::vector<Localization::String, eastl::allocator>::vector(eastl::vector<Localization::String, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x26ad350";
}
// XP2 pending 0x28e40a0
GameCore::Combat::Member::PreviewText & GameCore::Combat::Member::PreviewText::operator=(const GameCore::Combat::Member::PreviewText &) {
    /* XP2 assembly
    0x28e40a0: push   rbx
    0x28e40a1: mov    rbx,rdi
    0x28e40a4: mov    eax,DWORD PTR [rsi]
    0x28e40a6: mov    DWORD PTR [rbx],eax
    0x28e40a8: lea    rdi,[rbx+0x8]
    0x28e40ac: add    rsi,0x8
    0x28e40b0: call   1f21fc0 <eastl::vector<Localization::String, eastl::allocator>::operator=(eastl::vector<Localization::String, eastl::allocator> const&)@plt>
    0x28e40b5: mov    rax,rbx
    0x28e40b8: pop    rbx
    0x28e40b9: ret
    */
    throw "TODO: reconstruct 0x28e40a0";
}
// XP2 pending 0x26aceb0
GameCore::Combat::Member::PreviewText::PreviewText(GameCore::Combat::Member::PreviewTextType eTypeIn) {
    /* XP2 assembly
    0x26aceb0: mov    DWORD PTR [rdi],esi
    0x26aceb2: add    rdi,0x8
    0x26aceb6: jmp    1e2cbe0 <eastl::vector<Localization::String, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x26aceb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Combat::Results
// XP2 pending 0x21678e0
c6::ranged_operations::Results::~Results() {
    /* XP2 assembly
    0x21678e0: push   r15
    0x21678e2: push   r14
    0x21678e4: push   rbx
    0x21678e5: mov    r14,rdi
    0x21678e8: lea    rbx,[r14+0xf60]
    0x21678ef: mov    r15,0xfffffffffffff1f0
    0x21678f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2167900: mov    rdi,rbx
    0x2167903: call   1ee7570 <GameCore::Combat::Member::~Member()@plt>
    0x2167908: add    rbx,0xffffffffffffffb8
    0x216790c: add    r15,0x48
    0x2167910: jne    2167900
    0x2167912: add    r14,0x148
    0x2167919: mov    rbx,0xfffffffffffffee0
    0x2167920: mov    rdi,r14
    0x2167923: call   1ee7570 <GameCore::Combat::Member::~Member()@plt>
    0x2167928: add    r14,0xffffffffffffffb8
    0x216792c: add    rbx,0x48
    0x2167930: jne    2167920
    0x2167932: pop    rbx
    0x2167933: pop    r14
    0x2167935: pop    r15
    0x2167937: ret
    */
    throw "TODO: reconstruct 0x21678e0";
}
// XP2 pending 0x28e3000
GameCore::Combat::Results & c6::ranged_operations::Results::operator=(const GameCore::Combat::Results & rhs) {
    /* XP2 assembly
    0x28e3000: push   r15
    0x28e3002: push   r14
    0x28e3004: push   r12
    0x28e3006: push   rbx
    0x28e3007: push   rax
    0x28e3008: mov    r15,rsi
    0x28e300b: mov    r14,rdi
    0x28e300e: mov    rax,QWORD PTR [r15+0x48]
    0x28e3012: mov    QWORD PTR [r14+0x48],rax
    0x28e3016: mov    rax,QWORD PTR [r15+0x40]
    0x28e301a: mov    QWORD PTR [r14+0x40],rax
    0x28e301e: mov    eax,DWORD PTR [r15+0x50]
    0x28e3022: mov    DWORD PTR [r14+0x50],eax
    0x28e3026: mov    al,BYTE PTR [r15+0x58]
    0x28e302a: mov    BYTE PTR [r14+0x58],al
    0x28e302e: mov    al,BYTE PTR [r15+0x5a]
    0x28e3032: mov    BYTE PTR [r14+0x5a],al
    0x28e3036: mov    al,BYTE PTR [r15+0x5b]
    0x28e303a: mov    BYTE PTR [r14+0x5b],al
    0x28e303e: mov    al,BYTE PTR [r15+0x59]
    0x28e3042: mov    BYTE PTR [r14+0x59],al
    0x28e3046: mov    al,BYTE PTR [r15+0x68]
    0x28e304a: mov    BYTE PTR [r14+0x68],al
    0x28e304e: mov    al,BYTE PTR [r15+0x69]
    0x28e3052: mov    BYTE PTR [r14+0x69],al
    0x28e3056: mov    eax,DWORD PTR [r15+0x5c]
    0x28e305a: mov    DWORD PTR [r14+0x5c],eax
    0x28e305e: mov    eax,DWORD PTR [r15+0x60]
    0x28e3062: mov    DWORD PTR [r14+0x60],eax
    0x28e3066: mov    eax,DWORD PTR [r15+0x64]
    0x28e306a: mov    DWORD PTR [r14+0x64],eax
    0x28e306e: mov    eax,DWORD PTR [r15+0x54]
    0x28e3072: mov    DWORD PTR [r14+0x54],eax
    0x28e3076: mov    rbx,0xfffffffffffffffc
    0x28e307d: mov    r12d,0x70
    0x28e3083: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28e3090: mov    rax,QWORD PTR [r15+rbx*8+0x20]
    0x28e3095: mov    QWORD PTR [r14+rbx*8+0x20],rax
    0x28e309a: mov    rax,QWORD PTR [r15+rbx*8+0x40]
    0x28e309f: mov    QWORD PTR [r14+rbx*8+0x40],rax
    0x28e30a4: lea    rsi,[r15+r12*1]
    0x28e30a8: lea    rdi,[r14+r12*1]
    0x28e30ac: call   1e97110 <GameCore::Combat::Member::operator=(GameCore::Combat::Member const&)@plt>
    0x28e30b1: add    r12,0x48
    0x28e30b5: add    rbx,0x1
    0x28e30b9: jne    28e3090
    0x28e30bb: mov    eax,DWORD PTR [r15+0x190]
    0x28e30c2: mov    DWORD PTR [r14+0x190],eax
    0x28e30c9: test   eax,eax
    0x28e30cb: jle    28e3103
    0x28e30cd: add    r15,0x198
    0x28e30d4: lea    r12,[r14+0x198]
    0x28e30db: xor    ebx,ebx
    0x28e30dd: nop    DWORD PTR [rax]
    0x28e30e0: mov    rdi,r12
    0x28e30e3: mov    rsi,r15
    0x28e30e6: call   1e97110 <GameCore::Combat::Member::operator=(GameCore::Combat::Member const&)@plt>
    0x28e30eb: add    rbx,0x1
    0x28e30ef: movsxd rax,DWORD PTR [r14+0x190]
    0x28e30f6: add    r15,0x48
    0x28e30fa: add    r12,0x48
    0x28e30fe: cmp    rbx,rax
    0x28e3101: jl     28e30e0
    0x28e3103: mov    rax,r14
    0x28e3106: add    rsp,0x8
    0x28e310a: pop    rbx
    0x28e310b: pop    r12
    0x28e310d: pop    r14
    0x28e310f: pop    r15
    0x28e3111: ret
    */
    throw "TODO: reconstruct 0x28e3000";
}
// XP2 pending 0x28e3df0
void c6::ranged_operations::Results::SetLocation(const GameCore::PlotCoord * pkLocation) {
    /* XP2 assembly
    0x28e3df0: test   rsi,rsi
    0x28e3df3: je     28e3dfc
    0x28e3df5: mov    rax,QWORD PTR [rsi]
    0x28e3df8: mov    QWORD PTR [rdi+0x48],rax
    0x28e3dfc: ret
    */
    throw "TODO: reconstruct 0x28e3df0";
}
// XP2 pending 0x28e3e00
void c6::ranged_operations::Results::SetAltSourceLocation(const GameCore::PlotCoord * pkLocation) {
    /* XP2 assembly
    0x28e3e00: test   rsi,rsi
    0x28e3e03: je     28e3e0c
    0x28e3e05: mov    rax,QWORD PTR [rsi]
    0x28e3e08: mov    QWORD PTR [rdi+0x40],rax
    0x28e3e0c: ret
    */
    throw "TODO: reconstruct 0x28e3e00";
}
// XP2 pending 0x28e0510
GameCore::WMDTypes c6::ranged_operations::Results::GetWMDType() const {
    /* XP2 assembly
    0x28e0510: mov    eax,DWORD PTR [rdi+0x5c]
    0x28e0513: ret
    */
    throw "TODO: reconstruct 0x28e0510";
}
// XP2 pending 0x28e0480
void c6::ranged_operations::Results::SetWMDType(GameCore::WMDTypes eWMD) {
    /* XP2 assembly
    0x28e0480: mov    DWORD PTR [rdi+0x5c],esi
    0x28e0483: ret
    */
    throw "TODO: reconstruct 0x28e0480";
}
// XP2 pending 0x28e3e20
void c6::ranged_operations::Results::SetWMDStrikeRange(int iRange) {
    /* XP2 assembly
    0x28e3e20: mov    DWORD PTR [rdi+0x60],esi
    0x28e3e23: ret
    */
    throw "TODO: reconstruct 0x28e3e20";
}
// XP2 pending 0x28e0a30
GameCore::WMDStatus c6::ranged_operations::Results::GetWMDStatus() const {
    /* XP2 assembly
    0x28e0a30: mov    eax,DWORD PTR [rdi+0x64]
    0x28e0a33: ret
    */
    throw "TODO: reconstruct 0x28e0a30";
}
// XP2 pending 0x28e3e30
void c6::ranged_operations::Results::SetWMDStatus(GameCore::WMDStatus eWMDStatus) {
    /* XP2 assembly
    0x28e3e30: mov    DWORD PTR [rdi+0x64],esi
    0x28e3e33: ret
    */
    throw "TODO: reconstruct 0x28e3e30";
}
// XP2 pending 0x26acd10
void c6::ranged_operations::Results::AddPreviewText(GameCore::Combat::CombatMemberTypes memberType, GameCore::Combat::Member::PreviewTextType eType, const Localization::String & str) {
    /* XP2 assembly
    0x26acd10: mov    eax,esi
    0x26acd12: lea    rax,[rax+rax*8]
    0x26acd16: lea    rdi,[rdi+rax*8]
    0x26acd1a: add    rdi,0x70
    0x26acd1e: mov    esi,edx
    0x26acd20: mov    rdx,rcx
    0x26acd23: jmp    1f0b090 <GameCore::Combat::Member::AddPreviewText(GameCore::Combat::Member::PreviewTextType, Localization::String const&)@plt>
    */
    throw "TODO: reconstruct 0x26acd10";
}
// XP2 pending 0x28e07e0
void c6::ranged_operations::Results::SetVisualizeCombat(bool bVisualize) {
    /* XP2 assembly
    0x28e07e0: mov    BYTE PTR [rdi+0x68],sil
    0x28e07e4: ret
    */
    throw "TODO: reconstruct 0x28e07e0";
}
// XP2 pending 0x28e09c0
bool c6::ranged_operations::Results::GetAttackerAdvancedVisualization() const {
    /* XP2 assembly
    0x28e09c0: mov    al,BYTE PTR [rdi+0x69]
    0x28e09c3: ret
    */
    throw "TODO: reconstruct 0x28e09c0";
}
// XP2 pending 0x28e07f0
void c6::ranged_operations::Results::SetAttackerAdvancedVisualization(bool bAdvance) {
    /* XP2 assembly
    0x28e07f0: mov    BYTE PTR [rdi+0x69],sil
    0x28e07f4: ret
    */
    throw "TODO: reconstruct 0x28e07f0";
}
// XP2 pending 0x28e3120
void c6::ranged_operations::Results::Clear() {
    /* XP2 assembly
    0x28e3120: push   r15
    0x28e3122: push   r14
    0x28e3124: push   rbx
    0x28e3125: mov    r14,rdi
    0x28e3128: lea    rdi,[r14+0x48]
    0x28e312c: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x28e3131: lea    rdi,[r14+0x40]
    0x28e3135: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x28e313a: movaps xmm0,XMMWORD PTR [rip+0x64232f]        # 2f25470 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x980>
    0x28e3141: movups XMMWORD PTR [r14+0x50],xmm0
    0x28e3146: mov    WORD PTR [r14+0x68],0x0
    0x28e314d: movabs rax,0xa629ecf700000000
    0x28e3157: mov    QWORD PTR [r14+0x60],rax
    0x28e315b: lea    r15,[r14+0x70]
    0x28e315f: mov    rbx,0xffffffffffffffe0
    0x28e3166: cs nop WORD PTR [rax+rax*1+0x0]
    0x28e3170: mov    QWORD PTR [r14+rbx*1+0x20],0x0
    0x28e3179: mov    QWORD PTR [r14+rbx*1+0x40],0x0
    0x28e3182: mov    rdi,r15
    0x28e3185: call   1f8f010 <GameCore::Combat::Member::Clear()@plt>
    0x28e318a: add    r15,0x48
    0x28e318e: add    rbx,0x8
    0x28e3192: jne    28e3170
    0x28e3194: mov    DWORD PTR [r14+0x190],0x0
    0x28e319f: pop    rbx
    0x28e31a0: pop    r14
    0x28e31a2: pop    r15
    0x28e31a4: ret
    */
    throw "TODO: reconstruct 0x28e3120";
}
// XP2 pending 0x28e3350
void c6::ranged_operations::Results::Write(Data::TypedVariantMap & kTo) {
    /* XP2 assembly
    0x28e3350: push   rbp
    0x28e3351: push   r15
    0x28e3353: push   r14
    0x28e3355: push   rbx
    0x28e3356: push   rax
    0x28e3357: mov    rbx,rsi
    0x28e335a: mov    r14,rdi
    0x28e335d: lea    rdx,[r14+0x48]
    0x28e3361: mov    esi,0x95f2cf6e
    0x28e3366: mov    ecx,0xd
    0x28e336b: mov    r8d,0x1000000
    0x28e3371: mov    rdi,rbx
    0x28e3374: call   1f72030 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::PlotCoord>(unsigned int, GameCore::PlotCoord const&, Data::VariantValueType, unsigned int)@plt>
    0x28e3379: lea    rdx,[r14+0x40]
    0x28e337d: mov    esi,0xfb690aab
    0x28e3382: mov    ecx,0xd
    0x28e3387: mov    r8d,0x1000000
    0x28e338d: mov    rdi,rbx
    0x28e3390: call   1f72030 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::PlotCoord>(unsigned int, GameCore::PlotCoord const&, Data::VariantValueType, unsigned int)@plt>
    0x28e3395: mov    rax,QWORD PTR [rbx]
    0x28e3398: mov    edx,DWORD PTR [r14+0x50]
    0x28e339c: mov    esi,0x82a7e998
    0x28e33a1: mov    rdi,rbx
    0x28e33a4: call   QWORD PTR [rax+0x90]
    0x28e33aa: mov    rax,QWORD PTR [rbx]
    0x28e33ad: movzx  edx,BYTE PTR [r14+0x58]
    0x28e33b2: mov    esi,0x3399a202
    0x28e33b7: mov    rdi,rbx
    0x28e33ba: call   QWORD PTR [rax+0x88]
    0x28e33c0: mov    rax,QWORD PTR [rbx]
    0x28e33c3: movzx  edx,BYTE PTR [r14+0x59]
    0x28e33c8: mov    esi,0x23adddf8
    0x28e33cd: mov    rdi,rbx
    0x28e33d0: call   QWORD PTR [rax+0x88]
    0x28e33d6: mov    rax,QWORD PTR [rbx]
    0x28e33d9: movzx  edx,BYTE PTR [r14+0x5a]
    0x28e33de: mov    esi,0x38e3f060
    0x28e33e3: mov    rdi,rbx
    0x28e33e6: call   QWORD PTR [rax+0x88]
    0x28e33ec: mov    rax,QWORD PTR [rbx]
    0x28e33ef: movzx  edx,BYTE PTR [r14+0x5b]
    0x28e33f4: mov    esi,0xef680bed
    0x28e33f9: mov    rdi,rbx
    0x28e33fc: call   QWORD PTR [rax+0x88]
    0x28e3402: mov    rax,QWORD PTR [rbx]
    0x28e3405: movzx  edx,BYTE PTR [r14+0x68]
    0x28e340a: mov    esi,0x19cc5583
    0x28e340f: mov    rdi,rbx
    0x28e3412: call   QWORD PTR [rax+0x88]
    0x28e3418: mov    rax,QWORD PTR [rbx]
    0x28e341b: movzx  edx,BYTE PTR [r14+0x69]
    0x28e3420: mov    esi,0xffa71056
    0x28e3425: mov    rdi,rbx
    0x28e3428: call   QWORD PTR [rax+0x88]
    0x28e342e: mov    rax,QWORD PTR [rbx]
    0x28e3431: mov    edx,DWORD PTR [r14+0x54]
    0x28e3435: mov    esi,0xf142173d
    0x28e343a: mov    rdi,rbx
    0x28e343d: call   QWORD PTR [rax+0x90]
    0x28e3443: mov    rax,QWORD PTR [rbx]
    0x28e3446: mov    edx,DWORD PTR [r14+0x5c]
    0x28e344a: mov    esi,0xa7c79e07
    0x28e344f: mov    rdi,rbx
    0x28e3452: call   QWORD PTR [rax+0x90]
    0x28e3458: mov    rax,QWORD PTR [rbx]
    0x28e345b: mov    edx,DWORD PTR [r14+0x60]
    0x28e345f: mov    esi,0x1bf8bff0
    0x28e3464: mov    rdi,rbx
    0x28e3467: call   QWORD PTR [rax+0x90]
    0x28e346d: mov    rax,QWORD PTR [rbx]
    0x28e3470: mov    edx,DWORD PTR [r14+0x64]
    0x28e3474: mov    esi,0x2a10b898
    0x28e3479: mov    rdi,rbx
    0x28e347c: call   QWORD PTR [rax+0x90]
    0x28e3482: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28e3487: mov    r15d,eax
    0x28e348a: lea    rdx,[rip+0x641fef]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e3491: mov    edi,0x58
    0x28e3496: mov    ecx,0x143
    0x28e349b: mov    r8d,0x33
    0x28e34a1: xor    r9d,r9d
    0x28e34a4: mov    esi,r15d
    0x28e34a7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28e34ac: mov    rbp,rax
    0x28e34af: mov    rdi,rbp
    0x28e34b2: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x28e34b7: lea    rdi,[r14+0x70]
    0x28e34bb: mov    rsi,rbp
    0x28e34be: call   1e3afd0 <GameCore::Combat::Member::Write(Data::TypedVariantMap&)@plt>
    0x28e34c3: mov    rax,QWORD PTR [rbx]
    0x28e34c6: mov    esi,0x55592f25
    0x28e34cb: mov    rdi,rbx
    0x28e34ce: mov    rdx,rbp
    0x28e34d1: call   QWORD PTR [rax+0x118]
    0x28e34d7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28e34dc: mov    r15d,eax
    0x28e34df: lea    rdx,[rip+0x641f9a]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e34e6: mov    edi,0x58
    0x28e34eb: mov    ecx,0x147
    0x28e34f0: mov    r8d,0x33
    0x28e34f6: xor    r9d,r9d
    0x28e34f9: mov    esi,r15d
    0x28e34fc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28e3501: mov    rbp,rax
    0x28e3504: mov    rdi,rbp
    0x28e3507: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x28e350c: lea    rdi,[r14+0xb8]
    0x28e3513: mov    rsi,rbp
    0x28e3516: call   1e3afd0 <GameCore::Combat::Member::Write(Data::TypedVariantMap&)@plt>
    0x28e351b: mov    rax,QWORD PTR [rbx]
    0x28e351e: mov    esi,0x9eb82c8b
    0x28e3523: mov    rdi,rbx
    0x28e3526: mov    rdx,rbp
    0x28e3529: call   QWORD PTR [rax+0x118]
    0x28e352f: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28e3534: mov    r15d,eax
    0x28e3537: lea    rdx,[rip+0x641f42]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e353e: mov    edi,0x58
    0x28e3543: mov    ecx,0x14b
    0x28e3548: mov    r8d,0x33
    0x28e354e: xor    r9d,r9d
    0x28e3551: mov    esi,r15d
    0x28e3554: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28e3559: mov    rbp,rax
    0x28e355c: mov    rdi,rbp
    0x28e355f: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x28e3564: lea    rdi,[r14+0x100]
    0x28e356b: mov    rsi,rbp
    0x28e356e: call   1e3afd0 <GameCore::Combat::Member::Write(Data::TypedVariantMap&)@plt>
    0x28e3573: mov    rax,QWORD PTR [rbx]
    0x28e3576: mov    esi,0x2eea931f
    0x28e357b: mov    rdi,rbx
    0x28e357e: mov    rdx,rbp
    0x28e3581: call   QWORD PTR [rax+0x118]
    0x28e3587: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28e358c: mov    r15d,eax
    0x28e358f: lea    rdx,[rip+0x641eea]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e3596: mov    edi,0x58
    0x28e359b: mov    ecx,0x14f
    0x28e35a0: mov    r8d,0x33
    0x28e35a6: xor    r9d,r9d
    0x28e35a9: mov    esi,r15d
    0x28e35ac: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28e35b1: mov    rbp,rax
    0x28e35b4: mov    rdi,rbp
    0x28e35b7: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x28e35bc: add    r14,0x148
    0x28e35c3: mov    rdi,r14
    0x28e35c6: mov    rsi,rbp
    0x28e35c9: call   1e3afd0 <GameCore::Combat::Member::Write(Data::TypedVariantMap&)@plt>
    0x28e35ce: mov    rax,QWORD PTR [rbx]
    0x28e35d1: mov    esi,0x1d6a8599
    0x28e35d6: mov    rdi,rbx
    0x28e35d9: mov    rdx,rbp
    0x28e35dc: call   QWORD PTR [rax+0x118]
    0x28e35e2: mov    rax,QWORD PTR [rbx]
    0x28e35e5: mov    rax,QWORD PTR [rax+0x90]
    0x28e35ec: mov    esi,0x19d2b3f6
    0x28e35f1: xor    edx,edx
    0x28e35f3: mov    rdi,rbx
    0x28e35f6: add    rsp,0x8
    0x28e35fa: pop    rbx
    0x28e35fb: pop    r14
    0x28e35fd: pop    r15
    0x28e35ff: pop    rbp
    0x28e3600: jmp    rax
    0x28e3602: mov    rbx,rax
    0x28e3605: lea    rdx,[rip+0x641e74]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e360c: mov    ecx,0x14f
    0x28e3611: jmp    28e3644
    0x28e3613: mov    rbx,rax
    0x28e3616: lea    rdx,[rip+0x641e63]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e361d: mov    ecx,0x14b
    0x28e3622: jmp    28e3644
    0x28e3624: mov    rbx,rax
    0x28e3627: lea    rdx,[rip+0x641e52]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e362e: mov    ecx,0x147
    0x28e3633: jmp    28e3644
    0x28e3635: mov    rbx,rax
    0x28e3638: lea    rdx,[rip+0x641e41]        # 2f25480 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x990>
    0x28e363f: mov    ecx,0x143
    0x28e3644: mov    r8d,0x33
    0x28e364a: xor    r9d,r9d
    0x28e364d: mov    rdi,rbp
    0x28e3650: mov    esi,r15d
    0x28e3653: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x28e3658: mov    rdi,rbx
    0x28e365b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28e3350";
}
// XP2 pending 0x28e3660
bool c6::ranged_operations::Results::Read(const Data::TypedVariantMap & kFrom) {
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
    throw "TODO: reconstruct 0x28e3660";
}
// XP2 pending 0x28e39c0
const char * c6::ranged_operations::Results::GetMemberTypeName(GameCore::Combat::CombatMemberTypes eMemberType) const {
    /* XP2 assembly
    0x28e39c0: push   r15
    0x28e39c2: push   r14
    0x28e39c4: push   rbx
    0x28e39c5: sub    rsp,0x10
    0x28e39c9: call   1eab5d0 <GameCore::Combat::Results::GetCombatMember(GameCore::Combat::CombatMemberTypes) const@plt>
    0x28e39ce: mov    rbx,rax
    0x28e39d1: lea    r14,[rip+0x51a599]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x28e39d8: test   rbx,rbx
    0x28e39db: je     28e3a62
    0x28e39e1: mov    rdi,rbx
    0x28e39e4: call   1edbb40 <GameCore::Combat::Member::IsValid() const@plt>
    0x28e39e9: test   al,al
    0x28e39eb: je     28e3a62
    0x28e39ed: mov    rdi,rbx
    0x28e39f0: call   1e67ec0 <GameCore::Combat::Member::IsUnit() const@plt>
    0x28e39f5: test   al,al
    0x28e39f7: je     28e3a27
    0x28e39f9: lea    r15,[rsp+0x8]
    0x28e39fe: mov    rdi,r15
    0x28e3a01: mov    rsi,rbx
    0x28e3a04: call   1e83de0 <GameCore::Combat::Member::GetUnitID() const@plt>
    0x28e3a09: mov    rdi,r15
    0x28e3a0c: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x28e3a11: test   rax,rax
    0x28e3a14: je     28e3a62
    0x28e3a16: mov    rdi,rax
    0x28e3a19: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x28e3a1e: mov    edi,eax
    0x28e3a20: call   1e96810 <GameCore::Types::GetName(GameCore::UnitTypes)@plt>
    0x28e3a25: jmp    28e3a5f
    0x28e3a27: mov    rdi,rbx
    0x28e3a2a: call   1fb7cd0 <GameCore::Combat::Member::IsDistrict() const@plt>
    0x28e3a2f: test   al,al
    0x28e3a31: je     28e3a62
    0x28e3a33: lea    r15,[rsp+0x8]
    0x28e3a38: mov    rdi,r15
    0x28e3a3b: mov    rsi,rbx
    0x28e3a3e: call   1f1bfc0 <GameCore::Combat::Member::GetDistrictID() const@plt>
    0x28e3a43: mov    rdi,r15
    0x28e3a46: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x28e3a4b: test   rax,rax
    0x28e3a4e: je     28e3a62
    0x28e3a50: mov    rdi,rax
    0x28e3a53: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x28e3a58: mov    edi,eax
    0x28e3a5a: call   1ec4cb0 <GameCore::Types::GetName(GameCore::DistrictTypes)@plt>
    0x28e3a5f: mov    r14,rax
    0x28e3a62: mov    rax,r14
    0x28e3a65: add    rsp,0x10
    0x28e3a69: pop    rbx
    0x28e3a6a: pop    r14
    0x28e3a6c: pop    r15
    0x28e3a6e: ret
    */
    throw "TODO: reconstruct 0x28e39c0";
}
// XP2 pending 0x28e3ab0
const char * c6::ranged_operations::Results::GetCombatName() const {
    /* XP2 assembly
    0x28e3ab0: mov    edi,DWORD PTR [rdi+0x50]
    0x28e3ab3: jmp    1f0ee20 <GameCore::Combat::Results::GetCombatName(GameCore::CombatTypes)@plt>
    */
    throw "TODO: reconstruct 0x28e3ab0";
}
// XP2 pending 0x28e3ac0
const char * c6::ranged_operations::Results::GetCombatName(GameCore::CombatTypes eType) {
    /* XP2 assembly
    0x28e3ac0: cmp    edi,0x46a0d8c4
    0x28e3ac6: jle    28e3ae8
    0x28e3ac8: cmp    edi,0x5e2f7467
    0x28e3ace: jg     28e3b05
    0x28e3ad0: cmp    edi,0x46a0d8c5
    0x28e3ad6: je     28e3b1d
    0x28e3ad8: cmp    edi,0x4fc9163d
    0x28e3ade: jne    28e3b35
    0x28e3ae0: lea    rax,[rip+0x6419fa]        # 2f254e1 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x9f1>
    0x28e3ae7: ret
    0x28e3ae8: cmp    edi,0xffffffff
    0x28e3aeb: je     28e3b25
    0x28e3aed: cmp    edi,0x2ca3edd1
    0x28e3af3: je     28e3b3d
    0x28e3af5: cmp    edi,0x2ec4ce4d
    0x28e3afb: jne    28e3b35
    0x28e3afd: lea    rax,[rip+0x658f61]        # 2f3ca65 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x19a5>
    0x28e3b04: ret
    0x28e3b05: cmp    edi,0x5e2f7468
    0x28e3b0b: je     28e3b2d
    0x28e3b0d: cmp    edi,0x61c414a2
    0x28e3b13: jne    28e3b35
    0x28e3b15: lea    rax,[rip+0x6419df]        # 2f254fb <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa0b>
    0x28e3b1c: ret
    0x28e3b1d: lea    rax,[rip+0x6419cc]        # 2f254f0 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa00>
    0x28e3b24: ret
    0x28e3b25: lea    rax,[rip+0x64199e]        # 2f254ca <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x9da>
    0x28e3b2c: ret
    0x28e3b2d: lea    rax,[rip+0x6419d3]        # 2f25507 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa17>
    0x28e3b34: ret
    0x28e3b35: lea    rax,[rip+0x51a435]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x28e3b3c: ret
    0x28e3b3d: lea    rax,[rip+0x641990]        # 2f254d4 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x9e4>
    0x28e3b44: ret
    */
    throw "TODO: reconstruct 0x28e3ac0";
}
// XP2 pending 0x28e3ba0
const char * c6::ranged_operations::Results::GetCombatVsName() const {
    /* XP2 assembly
    0x28e3ba0: push   rax
    0x28e3ba1: call   1e90870 <GameCore::Combat::Results::GetVersusType() const@plt>
    0x28e3ba6: mov    edi,eax
    0x28e3ba8: pop    rax
    0x28e3ba9: jmp    1f5d370 <GameCore::Combat::Results::GetCombatVsName(GameCore::CombatVersusTypes)@plt>
    */
    throw "TODO: reconstruct 0x28e3ba0";
}
// XP2 pending 0x28e3bb0
const char * c6::ranged_operations::Results::GetCombatVsName(GameCore::CombatVersusTypes eType) {
    /* XP2 assembly
    0x28e3bb0: cmp    edi,0xc2f3d822
    0x28e3bb6: jle    28e3bd8
    0x28e3bb8: cmp    edi,0x68286e9
    0x28e3bbe: jg     28e3bf8
    0x28e3bc0: cmp    edi,0xc2f3d823
    0x28e3bc6: je     28e3c10
    0x28e3bc8: cmp    edi,0xc6867715
    0x28e3bce: jne    28e3c28
    0x28e3bd0: lea    rax,[rip+0x64197d]        # 2f25554 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa64>
    0x28e3bd7: ret
    0x28e3bd8: cmp    edi,0xad159255
    0x28e3bde: je     28e3c18
    0x28e3be0: cmp    edi,0xadac056f
    0x28e3be6: je     28e3c30
    0x28e3be8: cmp    edi,0xc24a4f19
    0x28e3bee: jne    28e3c28
    0x28e3bf0: lea    rax,[rip+0x6419b3]        # 2f255aa <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xaba>
    0x28e3bf7: ret
    0x28e3bf8: cmp    edi,0x68286ea
    0x28e3bfe: je     28e3c20
    0x28e3c00: cmp    edi,0x58e7998b
    0x28e3c06: jne    28e3c28
    0x28e3c08: lea    rax,[rip+0x641957]        # 2f25566 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa76>
    0x28e3c0f: ret
    0x28e3c10: lea    rax,[rip+0x641963]        # 2f2557a <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa8a>
    0x28e3c17: ret
    0x28e3c18: lea    rax,[rip+0x6419bf]        # 2f255de <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xaee>
    0x28e3c1f: ret
    0x28e3c20: lea    rax,[rip+0x64196b]        # 2f25592 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xaa2>
    0x28e3c27: ret
    0x28e3c28: lea    rax,[rip+0x51a342]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x28e3c2f: ret
    0x28e3c30: lea    rax,[rip+0x64198f]        # 2f255c6 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xad6>
    0x28e3c37: ret
    */
    throw "TODO: reconstruct 0x28e3bb0";
}
// XP2 pending 0x28e3b50
const char * c6::ranged_operations::Results::GetDefenseName() const {
    /* XP2 assembly
    0x28e3b50: mov    edi,DWORD PTR [rdi+0x54]
    0x28e3b53: jmp    1eaefa0 <GameCore::Combat::Results::GetDefenseName(GameCore::DefenseTypes)@plt>
    */
    throw "TODO: reconstruct 0x28e3b50";
}
// XP2 pending 0x28e3b60
const char * c6::ranged_operations::Results::GetDefenseName(GameCore::DefenseTypes eType) {
    /* XP2 assembly
    0x28e3b60: cmp    edi,0xffffffff
    0x28e3b63: je     28e3b7d
    0x28e3b65: cmp    edi,0x5e97d629
    0x28e3b6b: je     28e3b85
    0x28e3b6d: cmp    edi,0x6da56a3d
    0x28e3b73: jne    28e3b8d
    0x28e3b75: lea    rax,[rip+0x6419a7]        # 2f25523 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa33>
    0x28e3b7c: ret
    0x28e3b7d: lea    rax,[rip+0x641994]        # 2f25518 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa28>
    0x28e3b84: ret
    0x28e3b85: lea    rax,[rip+0x6419ae]        # 2f2553a <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xa4a>
    0x28e3b8c: ret
    0x28e3b8d: lea    rax,[rip+0x51a3dd]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x28e3b94: ret
    */
    throw "TODO: reconstruct 0x28e3b60";
}
#endif // XP2 scaffold
