#include "c6/emergency_requirements.hpp"

#include "c6/envoy_orders.hpp"
#include "c6/found_city.hpp"
#include "c6/healing.hpp"

#include <stdexcept>

namespace c6::requirements {
namespace {
using Int = std::int32_t;

const congress::Emergency* lookup(const EmergencyQueries& q, const Object& object) {
    const auto key = q.key(object);
    return key ? q.manager.congress.emergencies.EditEmergency(*key) : nullptr;
}
} // namespace

bool EmergencyCondition::CombatMember(const Parameters& p, bool attacker, bool score) {
    const auto* e = lookup(queries_, p.context);
    const auto* combat = queries_.proposal(p.subject);
    if (!e || !combat) return false;
    const auto* unit = attacker ? combat->attacker : combat->defender;
    const auto district = attacker ? combat->attacking_district_owner : combat->defending_district_owner;
    if (!unit && !district) return false;
    const auto id = unit ? unit->owner : *district;
    return e->ContainsPlayerID(id) && e->GetTarget() != id && (!score || e->GetPlayerScore(id) != 0);
}

bool EmergencyCondition::Ranking(const Parameters& p, bool (congress::Emergency::*predicate)(Int) const) {
    const auto* e = lookup(queries_, p.context);
    const auto player = queries_.player(p.subject);
    return e && player && (e->*predicate)(*player);
}

// Linux XP2 RVA 0x23b4570
std::string_view CombatAttackerIsEmergencyMember::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER";
}

// Linux XP2 RVA 0x23b4590
bool CombatAttackerIsEmergencyMember::OnInitialize(const Parameters& p) {
    SetState(CombatMember(p, true, false)
             ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23b4730
std::string_view CombatDefenderIsEmergencyMember::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER";
}

// Linux XP2 RVA 0x23b4750
bool CombatDefenderIsEmergencyMember::OnInitialize(const Parameters& p) {
    SetState(CombatMember(p, false, false)
             ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2320
std::string_view CombatAttackerIsEmergencyMemberWithScore::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER_WITH_SCORE";
}

// Linux XP2 RVA 0x23f2340
bool CombatAttackerIsEmergencyMemberWithScore::OnInitialize(const Parameters& p) {
    SetState(CombatMember(p, true, true)
             ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2420
std::string_view CombatDefenderIsEmergencyMemberWithScore::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER_WITH_SCORE";
}

// Linux XP2 RVA 0x23f2440
bool CombatDefenderIsEmergencyMemberWithScore::OnInitialize(const Parameters& p) {
    SetState(CombatMember(p, false, true)
             ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2e70
bool PlayerGotFirstPlaceInEmergency::OnInitialize(const Parameters& p) {
    SetState(Ranking(p, &congress::Emergency::IsPlayerInFirstPlace)
             ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2f30
bool PlayerGotHighTierScoreInEmergency::OnInitialize(const Parameters& p) {
    SetState(Ranking(p, &congress::Emergency::IsPlayerInTopScoreBracket)
             ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2ff0
bool PlayerGotLowTierScoreInEmergency::OnInitialize(const Parameters& p) {
    SetState(Ranking(p, &congress::Emergency::IsPlayerInBottomScoreBracket)
             ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f3b60
bool PlayerIsEmergencyMemberWithScore::OnInitialize(const Parameters& p) {
    const auto* e = lookup(queries_, p.context);
    const auto player = e ? queries_.player(p.subject) : std::nullopt;
    SetState(e && player && e->ContainsPlayerID(*player) && e->GetPlayerScore(*player) != 0
             ? AlwaysMet : NeverMet);
    return true;
}

EmergencyRequirement::~EmergencyRequirement() {
    if (first_) first_();
    if (second_) second_();
}

// Linux XP2 RVA 0x23f3730
bool PlayerInJointEmergency::OnInitialize(const Parameters&) {
    if (first_) first_();
    if (second_) second_();
    current_ = nullptr;
    auto callback = [this](Int target, Int type, Int start) { OnEmergencySignal(target, type, start); };
    first_ = queries_.events.started.Subscribe(callback);
    second_ = queries_.events.ended.Subscribe(callback);
    return true;
}

// Linux XP2 RVA 0x241a8a0
void PlayerInJointEmergency::OnEmergencySignal(Int target, Int type, Int start) {
    OnEmergencyStartOrEnd(target, type, start);
}

// Linux XP2 RVA 0x23f3a90
void PlayerInJointEmergency::OnEmergencyStartOrEnd(Int target, Int type, Int) {
    const auto a = queries_.player(GetContext());
    const auto b = queries_.player(GetSubject());
    if (!a || !b || a == target || b == target || a == b) return;
    current_ = queries_.manager.congress.emergencies.GetEmergency(target, type);
    Invalidate();
}

// Linux XP2 RVA 0x23f3940
State PlayerInJointEmergency::Test() {
    const auto a = queries_.player(GetContext());
    const auto b = queries_.player(GetSubject());
    const auto* e = std::exchange(current_, nullptr);
    if (!e || !a || !b || e->GetTarget() == *a || e->GetTarget() == *b ||
        !e->ContainsPlayerID(*a) || !e->ContainsPlayerID(*b)) return NotMet;
    if (!hostile_only_) return Met;
    const auto& definitions = queries_.manager.definitions;
    const auto it = definitions.find(e->GetType());
    if (it == definitions.end()) return NotMet;
    // A missing XP2 extension leaves the result at Met.
    return it->second.hostile.value_or(true) ? Met : NotMet;
}

// Linux XP2 RVA 0x23b7960
bool PlayerAtWarWithEmergencyPlayer::OnInitialize(const Parameters&) {
    if (first_) first_();
    first_ = queries_.events.player_turn.Subscribe([this](Int id) { OnTurnSignal(id); });
    return true;
}

// Linux XP2 RVA 0x2411b50
void PlayerAtWarWithEmergencyPlayer::OnTurnSignal(Int player) {
    OnPlayerTurnStart(player);
}

// Linux XP2 RVA 0x23b7b30
void PlayerAtWarWithEmergencyPlayer::OnPlayerTurnStart(Int player) {
    if (queries_.player(GetSubject()) == player) Invalidate();
}

// Linux XP2 RVA 0x23b7a30
State PlayerAtWarWithEmergencyPlayer::Test() {
    const auto* e = lookup(queries_, GetContext());
    const auto id = queries_.player(GetSubject());
    if (!e || !id) return NotMet;
    const auto relation = queries_.manager.relations.find(*id);
    if (relation == queries_.manager.relations.end() || !relation->second) return NotMet;
    for (auto it = e->GetMemberPlayers(); it != e->GetMemberPlayersEnd(); ++it)
        if (relation->second->at_war.at(*it)) return Met;
    return NotMet;
}

// Linux XP2 RVA 0x23bd060
bool PlayerHasEnvoyWithEmergencyPlayer::OnInitialize(const Parameters&) {
    if (first_) first_();
    first_ = queries_.events.player_turn.Subscribe([this](Int id) { OnTurnSignal(id); });
    return true;
}

// Linux XP2 RVA 0x2414080
void PlayerHasEnvoyWithEmergencyPlayer::OnTurnSignal(Int player) {
    OnPlayerTurnStart(player);
}

// Linux XP2 RVA 0x23bd220
void PlayerHasEnvoyWithEmergencyPlayer::OnPlayerTurnStart(Int player) {
    if (queries_.player(GetSubject()) == player) Invalidate();
}

// Linux XP2 RVA 0x23bd110
State PlayerHasEnvoyWithEmergencyPlayer::Test() {
    const auto* e = lookup(queries_, GetContext());
    const auto id = queries_.player(GetSubject());
    if (!e || !id) return NotMet;
    if (!queries_.envoys) throw std::logic_error("missing envoy orders");
    for (auto plot : e->GetData(0)) {
        const auto* city = queries_.manager.city_at(plot);
        if (!city) continue;
        const auto owner = city->identity.original_owner;
        if (queries_.manager.minors.contains(owner) && queries_.envoys->GetMaxTokensReceived(owner, *id))
            return Met;
    }
    return NotMet;
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatAttackerIsEmergencyMember
// XP2 pending 0x2436fb0
c6::requirements::CombatAttackerIsEmergencyMember::~CombatAttackerIsEmergencyMember() {
    /* XP2 assembly
    0x2436fb0: push   rbx
    0x2436fb1: mov    rbx,rdi
    0x2436fb4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2436fb9: mov    rdi,rbx
    0x2436fbc: pop    rbx
    0x2436fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436fb0";
}
// XP2 pending 0x25aee10
c6::requirements::CombatAttackerIsEmergencyMember::CombatAttackerIsEmergencyMember() {
    /* XP2 assembly
    0x25aee10: push   rbx
    0x25aee11: mov    rbx,rdi
    0x25aee14: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25aee19: mov    rax,QWORD PTR [rip+0x155b9c8]        # 3b0a7e8 <vtable for GameEffects::Requirements::CombatAttackerIsEmergencyMember+0xb4aa0>
    0x25aee20: add    rax,0x10
    0x25aee24: mov    QWORD PTR [rbx],rax
    0x25aee27: pop    rbx
    0x25aee28: ret
    */
    throw "TODO: reconstruct 0x25aee10";
}
// XP2 pending 0x23b4580
void c6::requirements::CombatAttackerIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4580: ret
    */
    throw "TODO: reconstruct 0x23b4580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore
// XP2 pending 0x2438d20
c6::requirements::CombatAttackerIsEmergencyMemberWithScore::~CombatAttackerIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x2438d20: push   rbx
    0x2438d21: mov    rbx,rdi
    0x2438d24: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438d29: mov    rdi,rbx
    0x2438d2c: pop    rbx
    0x2438d2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438d20";
}
// XP2 pending 0x262d4d0
c6::requirements::CombatAttackerIsEmergencyMemberWithScore::CombatAttackerIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x262d4d0: push   rbx
    0x262d4d1: mov    rbx,rdi
    0x262d4d4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x262d4d9: mov    rax,QWORD PTR [rip+0x14e32c0]        # 3b107a0 <vtable for GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore+0xb0ed8>
    0x262d4e0: add    rax,0x10
    0x262d4e4: mov    QWORD PTR [rbx],rax
    0x262d4e7: pop    rbx
    0x262d4e8: ret
    */
    throw "TODO: reconstruct 0x262d4d0";
}
// XP2 pending 0x23f2330
void c6::requirements::CombatAttackerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2330: ret
    */
    throw "TODO: reconstruct 0x23f2330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatDefenderIsEmergencyMember
// XP2 pending 0x2436ff0
c6::requirements::CombatDefenderIsEmergencyMember::~CombatDefenderIsEmergencyMember() {
    /* XP2 assembly
    0x2436ff0: push   rbx
    0x2436ff1: mov    rbx,rdi
    0x2436ff4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2436ff9: mov    rdi,rbx
    0x2436ffc: pop    rbx
    0x2436ffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436ff0";
}
// XP2 pending 0x25afdd0
c6::requirements::CombatDefenderIsEmergencyMember::CombatDefenderIsEmergencyMember() {
    /* XP2 assembly
    0x25afdd0: push   rbx
    0x25afdd1: mov    rbx,rdi
    0x25afdd4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25afdd9: mov    rax,QWORD PTR [rip+0x155bb80]        # 3b0b960 <vtable for GameEffects::Requirements::CombatDefenderIsEmergencyMember+0xb5a58>
    0x25afde0: add    rax,0x10
    0x25afde4: mov    QWORD PTR [rbx],rax
    0x25afde7: pop    rbx
    0x25afde8: ret
    */
    throw "TODO: reconstruct 0x25afdd0";
}
// XP2 pending 0x23b4740
void c6::requirements::CombatDefenderIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4740: ret
    */
    throw "TODO: reconstruct 0x23b4740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore
// XP2 pending 0x2438d40
c6::requirements::CombatDefenderIsEmergencyMemberWithScore::~CombatDefenderIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x2438d40: push   rbx
    0x2438d41: mov    rbx,rdi
    0x2438d44: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438d49: mov    rdi,rbx
    0x2438d4c: pop    rbx
    0x2438d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438d40";
}
// XP2 pending 0x262dcb0
c6::requirements::CombatDefenderIsEmergencyMemberWithScore::CombatDefenderIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x262dcb0: push   rbx
    0x262dcb1: mov    rbx,rdi
    0x262dcb4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x262dcb9: mov    rax,QWORD PTR [rip+0x14e66a8]        # 3b14368 <vtable for GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore+0xb49c0>
    0x262dcc0: add    rax,0x10
    0x262dcc4: mov    QWORD PTR [rbx],rax
    0x262dcc7: pop    rbx
    0x262dcc8: ret
    */
    throw "TODO: reconstruct 0x262dcb0";
}
// XP2 pending 0x23f2430
void c6::requirements::CombatDefenderIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2430: ret
    */
    throw "TODO: reconstruct 0x23f2430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer
// XP2 pending 0x23b78c0
c6::requirements::PlayerAtWarWithEmergencyPlayer::~PlayerAtWarWithEmergencyPlayer() {
    /* XP2 assembly
    0x23b78c0: push   r15
    0x23b78c2: push   r14
    0x23b78c4: push   rbx
    0x23b78c5: mov    rbx,rdi
    0x23b78c8: mov    rax,QWORD PTR [rip+0x1767579]        # 3b1ee48 <vtable for GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer+0xec1e8>
    0x23b78cf: add    rax,0x10
    0x23b78d3: mov    QWORD PTR [rbx],rax
    0x23b78d6: lea    r14,[rbx+0x88]
    0x23b78dd: mov    rdi,r14
    0x23b78e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b78e5: mov    rdi,r14
    0x23b78e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b78ed: mov    rdi,rbx
    0x23b78f0: pop    rbx
    0x23b78f1: pop    r14
    0x23b78f3: pop    r15
    0x23b78f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b78fa: mov    r15,rax
    0x23b78fd: mov    rdi,r14
    0x23b7900: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7905: mov    rdi,rbx
    0x23b7908: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b790d: mov    rdi,r15
    0x23b7910: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b78c0";
}
// XP2 pending 0x23b7920
c6::requirements::PlayerAtWarWithEmergencyPlayer::~PlayerAtWarWithEmergencyPlayer() {
    /* XP2 assembly
    0x23b7920: push   rbx
    0x23b7921: mov    rbx,rdi
    0x23b7924: call   1fa7be0 <GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer::~PlayerAtWarWithEmergencyPlayer()@plt>
    0x23b7929: mov    rdi,rbx
    0x23b792c: pop    rbx
    0x23b792d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b7920";
}
// XP2 pending 0x23b7940
const char * c6::requirements::PlayerAtWarWithEmergencyPlayer::GetTypeName() {
    /* XP2 assembly
    0x23b7940: lea    rax,[rip+0xae856a]        # 2e9feb1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa781>
    0x23b7947: ret
    */
    throw "TODO: reconstruct 0x23b7940";
}
// XP2 pending 0x23b7950
void c6::requirements::PlayerAtWarWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b7950: ret
    */
    throw "TODO: reconstruct 0x23b7950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotFirstPlaceInEmergency
// XP2 pending 0x2438d60
c6::requirements::PlayerGotFirstPlaceInEmergency::~PlayerGotFirstPlaceInEmergency() {
    /* XP2 assembly
    0x2438d60: push   rbx
    0x2438d61: mov    rbx,rdi
    0x2438d64: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438d69: mov    rdi,rbx
    0x2438d6c: pop    rbx
    0x2438d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438d60";
}
// XP2 pending 0x262fcc0
c6::requirements::PlayerGotFirstPlaceInEmergency::PlayerGotFirstPlaceInEmergency() {
    /* XP2 assembly
    0x262fcc0: push   rbx
    0x262fcc1: mov    rbx,rdi
    0x262fcc4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x262fcc9: mov    rax,QWORD PTR [rip+0x14ee5e0]        # 3b1e2b0 <vtable for GameEffects::Requirements::PlayerGotFirstPlaceInEmergency+0xbe7c8>
    0x262fcd0: add    rax,0x10
    0x262fcd4: mov    QWORD PTR [rbx],rax
    0x262fcd7: pop    rbx
    0x262fcd8: ret
    */
    throw "TODO: reconstruct 0x262fcc0";
}
// XP2 pending 0x23f2e50
const char * c6::requirements::PlayerGotFirstPlaceInEmergency::GetTypeName() {
    /* XP2 assembly
    0x23f2e50: lea    rax,[rip+0xab2606]        # 2ea545d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfd2d>
    0x23f2e57: ret
    */
    throw "TODO: reconstruct 0x23f2e50";
}
// XP2 pending 0x23f2e60
void c6::requirements::PlayerGotFirstPlaceInEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2e60: ret
    */
    throw "TODO: reconstruct 0x23f2e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotHighTierScoreInEmergency
// XP2 pending 0x2438d80
c6::requirements::PlayerGotHighTierScoreInEmergency::~PlayerGotHighTierScoreInEmergency() {
    /* XP2 assembly
    0x2438d80: push   rbx
    0x2438d81: mov    rbx,rdi
    0x2438d84: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438d89: mov    rdi,rbx
    0x2438d8c: pop    rbx
    0x2438d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438d80";
}
// XP2 pending 0x26304a0
c6::requirements::PlayerGotHighTierScoreInEmergency::PlayerGotHighTierScoreInEmergency() {
    /* XP2 assembly
    0x26304a0: push   rbx
    0x26304a1: mov    rbx,rdi
    0x26304a4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x26304a9: mov    rax,QWORD PTR [rip+0x14d76d0]        # 3b07b80 <vtable for GameEffects::Requirements::PlayerGotHighTierScoreInEmergency+0xa7fb8>
    0x26304b0: add    rax,0x10
    0x26304b4: mov    QWORD PTR [rbx],rax
    0x26304b7: pop    rbx
    0x26304b8: ret
    */
    throw "TODO: reconstruct 0x26304a0";
}
// XP2 pending 0x23f2f10
const char * c6::requirements::PlayerGotHighTierScoreInEmergency::GetTypeName() {
    /* XP2 assembly
    0x23f2f10: lea    rax,[rip+0xab2576]        # 2ea548d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfd5d>
    0x23f2f17: ret
    */
    throw "TODO: reconstruct 0x23f2f10";
}
// XP2 pending 0x23f2f20
void c6::requirements::PlayerGotHighTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2f20: ret
    */
    throw "TODO: reconstruct 0x23f2f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotLowTierScoreInEmergency
// XP2 pending 0x2438da0
c6::requirements::PlayerGotLowTierScoreInEmergency::~PlayerGotLowTierScoreInEmergency() {
    /* XP2 assembly
    0x2438da0: push   rbx
    0x2438da1: mov    rbx,rdi
    0x2438da4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438da9: mov    rdi,rbx
    0x2438dac: pop    rbx
    0x2438dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438da0";
}
// XP2 pending 0x2630c80
c6::requirements::PlayerGotLowTierScoreInEmergency::PlayerGotLowTierScoreInEmergency() {
    /* XP2 assembly
    0x2630c80: push   rbx
    0x2630c81: mov    rbx,rdi
    0x2630c84: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2630c89: mov    rax,QWORD PTR [rip+0x14e5678]        # 3b16308 <vtable for GameEffects::Requirements::PlayerGotLowTierScoreInEmergency+0xb6660>
    0x2630c90: add    rax,0x10
    0x2630c94: mov    QWORD PTR [rbx],rax
    0x2630c97: pop    rbx
    0x2630c98: ret
    */
    throw "TODO: reconstruct 0x2630c80";
}
// XP2 pending 0x23f2fd0
const char * c6::requirements::PlayerGotLowTierScoreInEmergency::GetTypeName() {
    /* XP2 assembly
    0x23f2fd0: lea    rax,[rip+0xab24ea]        # 2ea54c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfd91>
    0x23f2fd7: ret
    */
    throw "TODO: reconstruct 0x23f2fd0";
}
// XP2 pending 0x23f2fe0
void c6::requirements::PlayerGotLowTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2fe0: ret
    */
    throw "TODO: reconstruct 0x23f2fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer
// XP2 pending 0x23bcfc0
c6::requirements::PlayerHasEnvoyWithEmergencyPlayer::~PlayerHasEnvoyWithEmergencyPlayer() {
    /* XP2 assembly
    0x23bcfc0: push   r15
    0x23bcfc2: push   r14
    0x23bcfc4: push   rbx
    0x23bcfc5: mov    rbx,rdi
    0x23bcfc8: mov    rax,QWORD PTR [rip+0x175d111]        # 3b1a0e0 <vtable for GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer+0xe6510>
    0x23bcfcf: add    rax,0x10
    0x23bcfd3: mov    QWORD PTR [rbx],rax
    0x23bcfd6: lea    r14,[rbx+0x88]
    0x23bcfdd: mov    rdi,r14
    0x23bcfe0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bcfe5: mov    rdi,r14
    0x23bcfe8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bcfed: mov    rdi,rbx
    0x23bcff0: pop    rbx
    0x23bcff1: pop    r14
    0x23bcff3: pop    r15
    0x23bcff5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bcffa: mov    r15,rax
    0x23bcffd: mov    rdi,r14
    0x23bd000: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd005: mov    rdi,rbx
    0x23bd008: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bd00d: mov    rdi,r15
    0x23bd010: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bcfc0";
}
// XP2 pending 0x23bd020
c6::requirements::PlayerHasEnvoyWithEmergencyPlayer::~PlayerHasEnvoyWithEmergencyPlayer() {
    /* XP2 assembly
    0x23bd020: push   rbx
    0x23bd021: mov    rbx,rdi
    0x23bd024: call   1f765d0 <GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer::~PlayerHasEnvoyWithEmergencyPlayer()@plt>
    0x23bd029: mov    rdi,rbx
    0x23bd02c: pop    rbx
    0x23bd02d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bd020";
}
// XP2 pending 0x23bd040
const char * c6::requirements::PlayerHasEnvoyWithEmergencyPlayer::GetTypeName() {
    /* XP2 assembly
    0x23bd040: lea    rax,[rip+0xae3215]        # 2ea025c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xab2c>
    0x23bd047: ret
    */
    throw "TODO: reconstruct 0x23bd040";
}
// XP2 pending 0x23bd050
void c6::requirements::PlayerHasEnvoyWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bd050: ret
    */
    throw "TODO: reconstruct 0x23bd050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerInJointEmergency
// XP2 pending 0x23f38a0
c6::requirements::PlayerInJointEmergency::~PlayerInJointEmergency() {
    /* XP2 assembly
    0x23f38a0: push   r15
    0x23f38a2: push   r14
    0x23f38a4: push   rbx
    0x23f38a5: mov    r15,rdi
    0x23f38a8: mov    rax,QWORD PTR [rip+0x1728249]        # 3b1baf8 <vtable for GameEffects::Requirements::PlayerInJointEmergency+0xe3958>
    0x23f38af: add    rax,0x10
    0x23f38b3: mov    QWORD PTR [r15],rax
    0x23f38b6: lea    r14,[r15+0x98]
    0x23f38bd: mov    rdi,r14
    0x23f38c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f38c5: lea    rbx,[r15+0xa8]
    0x23f38cc: mov    rdi,rbx
    0x23f38cf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f38d4: mov    rdi,rbx
    0x23f38d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f38dc: mov    rdi,r14
    0x23f38df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f38e4: mov    rdi,r15
    0x23f38e7: pop    rbx
    0x23f38e8: pop    r14
    0x23f38ea: pop    r15
    0x23f38ec: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f38f1: mov    rbx,rax
    0x23f38f4: lea    rdi,[r15+0xa8]
    0x23f38fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3900: mov    rdi,r14
    0x23f3903: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3908: mov    rdi,r15
    0x23f390b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f3910: mov    rdi,rbx
    0x23f3913: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f38a0";
}
// XP2 pending 0x23f3920
c6::requirements::PlayerInJointEmergency::~PlayerInJointEmergency() {
    /* XP2 assembly
    0x23f3920: push   rbx
    0x23f3921: mov    rbx,rdi
    0x23f3924: call   1e901a0 <GameEffects::Requirements::PlayerInJointEmergency::~PlayerInJointEmergency()@plt>
    0x23f3929: mov    rdi,rbx
    0x23f392c: pop    rbx
    0x23f392d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23f3920";
}
// XP2 pending 0x23f3710
const char * c6::requirements::PlayerInJointEmergency::GetTypeName() {
    /* XP2 assembly
    0x23f3710: lea    rax,[rip+0xab1e58]        # 2ea556f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfe3f>
    0x23f3717: ret
    */
    throw "TODO: reconstruct 0x23f3710";
}
// XP2 pending 0x23f3720
void c6::requirements::PlayerInJointEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f3720: ret
    */
    throw "TODO: reconstruct 0x23f3720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsEmergencyMemberWithScore
// XP2 pending 0x2438dc0
c6::requirements::PlayerIsEmergencyMemberWithScore::~PlayerIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x2438dc0: push   rbx
    0x2438dc1: mov    rbx,rdi
    0x2438dc4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438dc9: mov    rdi,rbx
    0x2438dcc: pop    rbx
    0x2438dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438dc0";
}
// XP2 pending 0x2632cc0
c6::requirements::PlayerIsEmergencyMemberWithScore::PlayerIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x2632cc0: push   rbx
    0x2632cc1: mov    rbx,rdi
    0x2632cc4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2632cc9: mov    rax,QWORD PTR [rip+0x14e7ff0]        # 3b1acc0 <vtable for GameEffects::Requirements::PlayerIsEmergencyMemberWithScore+0xbaed8>
    0x2632cd0: add    rax,0x10
    0x2632cd4: mov    QWORD PTR [rbx],rax
    0x2632cd7: pop    rbx
    0x2632cd8: ret
    */
    throw "TODO: reconstruct 0x2632cc0";
}
// XP2 pending 0x23f3b40
const char * c6::requirements::PlayerIsEmergencyMemberWithScore::GetTypeName() {
    /* XP2 assembly
    0x23f3b40: lea    rax,[rip+0xab1a5a]        # 2ea55a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfe71>
    0x23f3b47: ret
    */
    throw "TODO: reconstruct 0x23f3b40";
}
// XP2 pending 0x23f3b50
void c6::requirements::PlayerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f3b50: ret
    */
    throw "TODO: reconstruct 0x23f3b50";
}
#endif // XP2 scaffold
