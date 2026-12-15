#include "GameEffects/Requirements/Emergency.hpp"

#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"

#include <stdexcept>

namespace Simulation::Requirements {

EmergencyCondition::EmergencyCondition(EmergencyQueries queries) : queries_(std::move(queries)) {}

EmergencyRequirement::EmergencyRequirement(EmergencyQueries queries) : queries_(std::move(queries)) {}

namespace {
using Int = std::int32_t;

const GameCore::Emergency::Instance* lookup(const EmergencyQueries& q, const Object& object) {
    const auto key = q.key(object);
    return key ? q.manager.Session().emergencies.EditEmergency(*key) : nullptr;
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

bool EmergencyCondition::Ranking(const Parameters& p, bool (GameCore::Emergency::Instance::*predicate)(Int) const) {
    const auto* e = lookup(queries_, p.context);
    const auto player = queries_.player(p.subject);
    return e && player && (e->*predicate)(*player);
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x26324a0
PlayerInJointEmergency::PlayerInJointEmergency(Simulation::Requirements::EmergencyQueries queries, bool hostile_only)
    : Simulation::Requirements::EmergencyRequirement(std::move(queries)), hostile_only_(hostile_only) {}

// Linux XP2 RVA 0x25ba350
PlayerAtWarWithEmergencyPlayer::PlayerAtWarWithEmergencyPlayer(Simulation::Requirements::EmergencyQueries queries)
    : Simulation::Requirements::EmergencyRequirement(std::move(queries)) {}

// Linux XP2 RVA 0x25c41d0
PlayerHasEnvoyWithEmergencyPlayer::PlayerHasEnvoyWithEmergencyPlayer(
    Simulation::Requirements::EmergencyQueries queries)
    : Simulation::Requirements::EmergencyRequirement(std::move(queries)) {}

// Linux XP2 RVA 0x23b4570
std::string_view CombatAttackerIsEmergencyMember::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER";
}

// Linux XP2 RVA 0x23b4590
bool CombatAttackerIsEmergencyMember::OnInitialize(const Simulation::Requirements::Parameters& p) {
    SetState(CombatMember(p, true, false)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23b4730
std::string_view CombatDefenderIsEmergencyMember::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER";
}

// Linux XP2 RVA 0x23b4750
bool CombatDefenderIsEmergencyMember::OnInitialize(const Simulation::Requirements::Parameters& p) {
    SetState(CombatMember(p, false, false)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2320
std::string_view CombatAttackerIsEmergencyMemberWithScore::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER_WITH_SCORE";
}

// Linux XP2 RVA 0x23f2340
bool CombatAttackerIsEmergencyMemberWithScore::OnInitialize(const Simulation::Requirements::Parameters& p) {
    SetState(CombatMember(p, true, true)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2420
std::string_view CombatDefenderIsEmergencyMemberWithScore::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER_WITH_SCORE";
}

// Linux XP2 RVA 0x23f2440
bool CombatDefenderIsEmergencyMemberWithScore::OnInitialize(const Simulation::Requirements::Parameters& p) {
    SetState(CombatMember(p, false, true)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2e70
bool PlayerGotFirstPlaceInEmergency::OnInitialize(const Simulation::Requirements::Parameters& p) {
    SetState(Ranking(p, &GameCore::Emergency::Instance::IsPlayerInFirstPlace)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2f30
bool PlayerGotHighTierScoreInEmergency::OnInitialize(const Simulation::Requirements::Parameters& p) {
    SetState(Ranking(p, &GameCore::Emergency::Instance::IsPlayerInTopScoreBracket)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2ff0
bool PlayerGotLowTierScoreInEmergency::OnInitialize(const Simulation::Requirements::Parameters& p) {
    SetState(Ranking(p, &GameCore::Emergency::Instance::IsPlayerInBottomScoreBracket)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f3b60
bool PlayerIsEmergencyMemberWithScore::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto* e = Simulation::Requirements::lookup(queries_, p.context);
    const auto player = e ? queries_.player(p.subject) : std::nullopt;
    SetState(e && player && e->ContainsPlayerID(*player) && e->GetPlayerScore(*player) != 0
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

EmergencyRequirement::~EmergencyRequirement() {
    if (first_) first_();
    if (second_) second_();
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3730
bool PlayerInJointEmergency::OnInitialize(const Simulation::Requirements::Parameters&) {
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
    current_ = queries_.manager.Session().emergencies.GetEmergency(target, type);
    Invalidate();
}

// Linux XP2 RVA 0x23f3940
GameEffects::RequirementState PlayerInJointEmergency::Test() {
    const auto a = queries_.player(GetContext());
    const auto b = queries_.player(GetSubject());
    const auto* e = std::exchange(current_, nullptr);
    if (!e || !a || !b || e->GetTarget() == *a || e->GetTarget() == *b ||
        !e->ContainsPlayerID(*a) || !e->ContainsPlayerID(*b)) return GameEffects::RequirementState::NotMet;
    if (!hostile_only_) return GameEffects::RequirementState::Met;
    const auto& definitions = queries_.manager.definitions;
    const auto it = definitions.find(e->GetType());
    if (it == definitions.end()) return GameEffects::RequirementState::NotMet;
    // A missing XP2 extension leaves the result at Met.
    return it->second.hostile.value_or(true) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b7960
bool PlayerAtWarWithEmergencyPlayer::OnInitialize(const Simulation::Requirements::Parameters&) {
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
GameEffects::RequirementState PlayerAtWarWithEmergencyPlayer::Test() {
    const auto* e = Simulation::Requirements::lookup(queries_, GetContext());
    const auto id = queries_.player(GetSubject());
    if (!e || !id) return GameEffects::RequirementState::NotMet;
    const auto relation = queries_.manager.relations.find(*id);
    if (relation == queries_.manager.relations.end() || !relation->second) return GameEffects::RequirementState::NotMet;
    for (auto it = e->GetMemberPlayers(); it != e->GetMemberPlayersEnd(); ++it)
        if (relation->second->at_war.at(*it)) return GameEffects::RequirementState::Met;
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bd060
bool PlayerHasEnvoyWithEmergencyPlayer::OnInitialize(const Simulation::Requirements::Parameters&) {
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
GameEffects::RequirementState PlayerHasEnvoyWithEmergencyPlayer::Test() {
    const auto* e = Simulation::Requirements::lookup(queries_, GetContext());
    const auto id = queries_.player(GetSubject());
    if (!e || !id) return GameEffects::RequirementState::NotMet;
    if (!queries_.envoys) throw std::logic_error("missing envoy orders");
    for (auto plot : e->GetData(0)) {
        const auto* city = queries_.manager.city_at(plot);
        if (!city) continue;
        const auto owner = city->identity.original_owner;
        if (queries_.manager.minors.contains(owner) && queries_.envoys->GetMaxTokensReceived(owner, *id))
            return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b4580
void CombatAttackerIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25aee10
void CombatAttackerIsEmergencyMember::Construct() {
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
    ::xp2::unimplemented(0x25aee10);
}

// Linux XP2 RVA 0x23f2330
void CombatAttackerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x262d4d0
void CombatAttackerIsEmergencyMemberWithScore::Construct() {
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
    ::xp2::unimplemented(0x262d4d0);
}

// Linux XP2 RVA 0x23b4740
void CombatDefenderIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25afdd0
void CombatDefenderIsEmergencyMember::Construct() {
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
    ::xp2::unimplemented(0x25afdd0);
}

// Linux XP2 RVA 0x23f2430
void CombatDefenderIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x262dcb0
void CombatDefenderIsEmergencyMemberWithScore::Construct() {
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
    ::xp2::unimplemented(0x262dcb0);
}

// Linux XP2 RVA 0x23b7940
const char* PlayerAtWarWithEmergencyPlayer::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_WITH_EMERGENCY_MEMBER"; }

// Linux XP2 RVA 0x23b7950
void PlayerAtWarWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23f2e50
const char* PlayerGotFirstPlaceInEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_GOT_FIRST_PLACE_IN_EMERGENCY"; }

// Linux XP2 RVA 0x23f2e60
void PlayerGotFirstPlaceInEmergency::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x262fcc0
void PlayerGotFirstPlaceInEmergency::Construct() {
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
    ::xp2::unimplemented(0x262fcc0);
}

// Linux XP2 RVA 0x23f2f10
const char* PlayerGotHighTierScoreInEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_GOT_HIGH_TIER_SCORE_IN_EMERGENCY"; }

// Linux XP2 RVA 0x23f2f20
void PlayerGotHighTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26304a0
void PlayerGotHighTierScoreInEmergency::Construct() {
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
    ::xp2::unimplemented(0x26304a0);
}

// Linux XP2 RVA 0x23f2fd0
const char* PlayerGotLowTierScoreInEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_GOT_LOW_TIER_SCORE_IN_EMERGENCY"; }

// Linux XP2 RVA 0x23f2fe0
void PlayerGotLowTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2630c80
void PlayerGotLowTierScoreInEmergency::Construct() {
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
    ::xp2::unimplemented(0x2630c80);
}

// Linux XP2 RVA 0x23bd040
const char* PlayerHasEnvoyWithEmergencyPlayer::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_ENVOY_WITH_EMERGENCY_DATA_PLAYER"; }

// Linux XP2 RVA 0x23bd050
void PlayerHasEnvoyWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23f3710
const char* PlayerInJointEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_IN_JOINT_EMERGENCY"; }

// Linux XP2 RVA 0x23f3720
void PlayerInJointEmergency::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23f3b40
const char* PlayerIsEmergencyMemberWithScore::GetTypeName() { return "REQUIREMENT_PLAYER_IS_EMERGENCY_MEMBER_WITH_SCORE"; }

// Linux XP2 RVA 0x23f3b50
void PlayerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2632cc0
void PlayerIsEmergencyMemberWithScore::Construct() {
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
    ::xp2::unimplemented(0x2632cc0);
}

} // namespace GameEffects::Requirements
