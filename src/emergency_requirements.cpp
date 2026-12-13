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
    throw "TODO: reconstruct 0x2436fb0";
}
// XP2 pending 0x25aee10
c6::requirements::CombatAttackerIsEmergencyMember::CombatAttackerIsEmergencyMember() {
    throw "TODO: reconstruct 0x25aee10";
}
// XP2 pending 0x23b4580
void c6::requirements::CombatAttackerIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b4580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore
// XP2 pending 0x2438d20
c6::requirements::CombatAttackerIsEmergencyMemberWithScore::~CombatAttackerIsEmergencyMemberWithScore() {
    throw "TODO: reconstruct 0x2438d20";
}
// XP2 pending 0x262d4d0
c6::requirements::CombatAttackerIsEmergencyMemberWithScore::CombatAttackerIsEmergencyMemberWithScore() {
    throw "TODO: reconstruct 0x262d4d0";
}
// XP2 pending 0x23f2330
void c6::requirements::CombatAttackerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f2330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatDefenderIsEmergencyMember
// XP2 pending 0x2436ff0
c6::requirements::CombatDefenderIsEmergencyMember::~CombatDefenderIsEmergencyMember() {
    throw "TODO: reconstruct 0x2436ff0";
}
// XP2 pending 0x25afdd0
c6::requirements::CombatDefenderIsEmergencyMember::CombatDefenderIsEmergencyMember() {
    throw "TODO: reconstruct 0x25afdd0";
}
// XP2 pending 0x23b4740
void c6::requirements::CombatDefenderIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b4740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore
// XP2 pending 0x2438d40
c6::requirements::CombatDefenderIsEmergencyMemberWithScore::~CombatDefenderIsEmergencyMemberWithScore() {
    throw "TODO: reconstruct 0x2438d40";
}
// XP2 pending 0x262dcb0
c6::requirements::CombatDefenderIsEmergencyMemberWithScore::CombatDefenderIsEmergencyMemberWithScore() {
    throw "TODO: reconstruct 0x262dcb0";
}
// XP2 pending 0x23f2430
void c6::requirements::CombatDefenderIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f2430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer
// XP2 pending 0x25ba350
c6::requirements::PlayerAtWarWithEmergencyPlayer::PlayerAtWarWithEmergencyPlayer() {
    throw "TODO: reconstruct 0x25ba350";
}
// XP2 pending 0x23b78c0
c6::requirements::PlayerAtWarWithEmergencyPlayer::~PlayerAtWarWithEmergencyPlayer() {
    throw "TODO: reconstruct 0x23b78c0";
}
// XP2 pending 0x23b7920
c6::requirements::PlayerAtWarWithEmergencyPlayer::~PlayerAtWarWithEmergencyPlayer() {
    throw "TODO: reconstruct 0x23b7920";
}
// XP2 pending 0x23b7940
const char * c6::requirements::PlayerAtWarWithEmergencyPlayer::GetTypeName() {
    throw "TODO: reconstruct 0x23b7940";
}
// XP2 pending 0x23b7950
void c6::requirements::PlayerAtWarWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b7950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotFirstPlaceInEmergency
// XP2 pending 0x2438d60
c6::requirements::PlayerGotFirstPlaceInEmergency::~PlayerGotFirstPlaceInEmergency() {
    throw "TODO: reconstruct 0x2438d60";
}
// XP2 pending 0x262fcc0
c6::requirements::PlayerGotFirstPlaceInEmergency::PlayerGotFirstPlaceInEmergency() {
    throw "TODO: reconstruct 0x262fcc0";
}
// XP2 pending 0x23f2e50
const char * c6::requirements::PlayerGotFirstPlaceInEmergency::GetTypeName() {
    throw "TODO: reconstruct 0x23f2e50";
}
// XP2 pending 0x23f2e60
void c6::requirements::PlayerGotFirstPlaceInEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f2e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotHighTierScoreInEmergency
// XP2 pending 0x2438d80
c6::requirements::PlayerGotHighTierScoreInEmergency::~PlayerGotHighTierScoreInEmergency() {
    throw "TODO: reconstruct 0x2438d80";
}
// XP2 pending 0x26304a0
c6::requirements::PlayerGotHighTierScoreInEmergency::PlayerGotHighTierScoreInEmergency() {
    throw "TODO: reconstruct 0x26304a0";
}
// XP2 pending 0x23f2f10
const char * c6::requirements::PlayerGotHighTierScoreInEmergency::GetTypeName() {
    throw "TODO: reconstruct 0x23f2f10";
}
// XP2 pending 0x23f2f20
void c6::requirements::PlayerGotHighTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f2f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotLowTierScoreInEmergency
// XP2 pending 0x2438da0
c6::requirements::PlayerGotLowTierScoreInEmergency::~PlayerGotLowTierScoreInEmergency() {
    throw "TODO: reconstruct 0x2438da0";
}
// XP2 pending 0x2630c80
c6::requirements::PlayerGotLowTierScoreInEmergency::PlayerGotLowTierScoreInEmergency() {
    throw "TODO: reconstruct 0x2630c80";
}
// XP2 pending 0x23f2fd0
const char * c6::requirements::PlayerGotLowTierScoreInEmergency::GetTypeName() {
    throw "TODO: reconstruct 0x23f2fd0";
}
// XP2 pending 0x23f2fe0
void c6::requirements::PlayerGotLowTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f2fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer
// XP2 pending 0x25c41d0
c6::requirements::PlayerHasEnvoyWithEmergencyPlayer::PlayerHasEnvoyWithEmergencyPlayer() {
    throw "TODO: reconstruct 0x25c41d0";
}
// XP2 pending 0x23bcfc0
c6::requirements::PlayerHasEnvoyWithEmergencyPlayer::~PlayerHasEnvoyWithEmergencyPlayer() {
    throw "TODO: reconstruct 0x23bcfc0";
}
// XP2 pending 0x23bd020
c6::requirements::PlayerHasEnvoyWithEmergencyPlayer::~PlayerHasEnvoyWithEmergencyPlayer() {
    throw "TODO: reconstruct 0x23bd020";
}
// XP2 pending 0x23bd040
const char * c6::requirements::PlayerHasEnvoyWithEmergencyPlayer::GetTypeName() {
    throw "TODO: reconstruct 0x23bd040";
}
// XP2 pending 0x23bd050
void c6::requirements::PlayerHasEnvoyWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23bd050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerInJointEmergency
// XP2 pending 0x26324a0
c6::requirements::PlayerInJointEmergency::PlayerInJointEmergency() {
    throw "TODO: reconstruct 0x26324a0";
}
// XP2 pending 0x23f38a0
c6::requirements::PlayerInJointEmergency::~PlayerInJointEmergency() {
    throw "TODO: reconstruct 0x23f38a0";
}
// XP2 pending 0x23f3920
c6::requirements::PlayerInJointEmergency::~PlayerInJointEmergency() {
    throw "TODO: reconstruct 0x23f3920";
}
// XP2 pending 0x23f3710
const char * c6::requirements::PlayerInJointEmergency::GetTypeName() {
    throw "TODO: reconstruct 0x23f3710";
}
// XP2 pending 0x23f3720
void c6::requirements::PlayerInJointEmergency::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f3720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsEmergencyMemberWithScore
// XP2 pending 0x2438dc0
c6::requirements::PlayerIsEmergencyMemberWithScore::~PlayerIsEmergencyMemberWithScore() {
    throw "TODO: reconstruct 0x2438dc0";
}
// XP2 pending 0x2632cc0
c6::requirements::PlayerIsEmergencyMemberWithScore::PlayerIsEmergencyMemberWithScore() {
    throw "TODO: reconstruct 0x2632cc0";
}
// XP2 pending 0x23f3b40
const char * c6::requirements::PlayerIsEmergencyMemberWithScore::GetTypeName() {
    throw "TODO: reconstruct 0x23f3b40";
}
// XP2 pending 0x23f3b50
void c6::requirements::PlayerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f3b50";
}
#endif // XP2 scaffold
