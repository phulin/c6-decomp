#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Requirements/Player.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Simulation/Requirements/Factory.hpp"
#include "GameEffects/Requirements/Emergency.hpp"

#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"

#include <stdexcept>

namespace Simulation::Requirements {

EmergencyRequirement::EmergencyRequirement(EmergencyQueries queries) : queries_(std::move(queries)) {}

namespace {
using Int = std::int32_t;

const GameCore::Emergency::Instance* lookup(const EmergencyQueries& q, const Object& object) {
    const auto key = q.key(object);
    return key ? q.manager.Session().emergencies.EditEmergency(*key) : nullptr;
}

using namespace GameEffects::Requirements;
using EmergencyRequirements = NativeRequirements<
    PlayerGotFirstPlaceInEmergency, PlayerGotHighTierScoreInEmergency,
    PlayerGotLowTierScoreInEmergency, PlayerIsEmergencyMemberWithScore>;
}

void RegisterEmergencyRequirements(GameEffects::RequirementLibrary& library) {
    EmergencyRequirements::Register(library);
}

} // namespace Simulation::Requirements

namespace GameEffects::Requirements {

namespace {
const GameCore::Emergency::Instance* ResolveEmergency(const ModifierObjectReference& context) {
    const auto* view = context ? context->QueryInterface<IEmergencyInterface>() : nullptr;
    const auto* event = dynamic_cast<const Objects::Emergency*>(view);
    if (!event) return nullptr;
    const auto [target, type, start] = view->GetEmergency();
    return event->emergencies().GetEmergency(int(target), int(type), start);
}

bool CombatMember(const RequirementParameters& p, bool attacker, bool score) {
    const auto* e = ResolveEmergency(p.Context);
    const auto* view = p.Subject ? p.Subject->QueryInterface<IProposedCombatInterface>() : nullptr;
    const auto* combat = view ? view->GetCombat() : nullptr;
    if (!e || !combat) return false;
    const auto* unit = attacker ? combat->attacker : combat->defender;
    const auto district = attacker ? combat->attacking_district_owner : combat->defending_district_owner;
    if (!unit && !district) return false;
    const auto id = unit ? unit->owner : *district;
    return e->ContainsPlayerID(id) && e->GetTarget() != id && (!score || e->GetPlayerScore(id) != 0);
}

bool Ranking(const RequirementParameters& p, bool (GameCore::Emergency::Instance::*predicate)(int) const) {
    const auto* e = ResolveEmergency(p.Context);
    const auto* player = p.Subject ? p.Subject->QueryInterface<IPlayerInterface>() : nullptr;
    return e && player && (e->*predicate)(int(player->GetPlayerId()));
}
} // namespace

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
const char* CombatAttackerIsEmergencyMember::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER";
}

// Linux XP2 RVA 0x23b4590
bool CombatAttackerIsEmergencyMember::OnInitialize(const RequirementParameters& p) {
    SetState(CombatMember(p, true, false)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23b4730
const char* CombatDefenderIsEmergencyMember::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER";
}

// Linux XP2 RVA 0x23b4750
bool CombatDefenderIsEmergencyMember::OnInitialize(const RequirementParameters& p) {
    SetState(CombatMember(p, false, false)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2320
const char* CombatAttackerIsEmergencyMemberWithScore::GetTypeName() {
    return "REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER_WITH_SCORE";
}

// Linux XP2 RVA 0x23f2340
bool CombatAttackerIsEmergencyMemberWithScore::OnInitialize(const RequirementParameters& p) {
    SetState(CombatMember(p, true, true)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2420
const char* CombatDefenderIsEmergencyMemberWithScore::GetTypeName() {
    return "REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER_WITH_SCORE";
}

// Linux XP2 RVA 0x23f2440
bool CombatDefenderIsEmergencyMemberWithScore::OnInitialize(const RequirementParameters& p) {
    SetState(CombatMember(p, false, true)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2e70
bool PlayerGotFirstPlaceInEmergency::OnInitialize(const RequirementParameters& p) {
    SetState(Ranking(p, &GameCore::Emergency::Instance::IsPlayerInFirstPlace)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2f30
bool PlayerGotHighTierScoreInEmergency::OnInitialize(const RequirementParameters& p) {
    SetState(Ranking(p, &GameCore::Emergency::Instance::IsPlayerInTopScoreBracket)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f2ff0
bool PlayerGotLowTierScoreInEmergency::OnInitialize(const RequirementParameters& p) {
    SetState(Ranking(p, &GameCore::Emergency::Instance::IsPlayerInBottomScoreBracket)
             ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23bf650
bool PlayerIsEmergencyTarget::OnInitialize(const RequirementParameters& p) {
    const auto* event = ResolveEmergency(p.Context);
    const auto* player = event && p.Subject ? p.Subject->QueryInterface<IPlayerInterface>() : nullptr;
    SetState(player && int(player->GetPlayerId()) == event->GetTarget()
        ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23f3b60
bool PlayerIsEmergencyMemberWithScore::OnInitialize(const RequirementParameters& p) {
    const auto* e = ResolveEmergency(p.Context);
    const auto* player = e && p.Subject ? p.Subject->QueryInterface<IPlayerInterface>() : nullptr;
    const auto id = player ? int(player->GetPlayerId()) : -1;
    SetState(player && e->ContainsPlayerID(id) && e->GetPlayerScore(id) != 0 ? RequirementState::AlwaysMet : RequirementState::NeverMet);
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

// Linux XP2 RVA 0x25aee10
CombatAttackerIsEmergencyMember::CombatAttackerIsEmergencyMember() = default;

// Linux XP2 RVA 0x23f2330
void CombatAttackerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x262d4d0
CombatAttackerIsEmergencyMemberWithScore::CombatAttackerIsEmergencyMemberWithScore() = default;

// Linux XP2 RVA 0x23b4740
void CombatDefenderIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25afdd0
CombatDefenderIsEmergencyMember::CombatDefenderIsEmergencyMember() = default;

// Linux XP2 RVA 0x23f2430
void CombatDefenderIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x262dcb0
CombatDefenderIsEmergencyMemberWithScore::CombatDefenderIsEmergencyMemberWithScore() = default;

// Linux XP2 RVA 0x23b7940
const char* PlayerAtWarWithEmergencyPlayer::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_WITH_EMERGENCY_MEMBER"; }

// Linux XP2 RVA 0x23b7950
void PlayerAtWarWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23f2e50
const char* PlayerGotFirstPlaceInEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_GOT_FIRST_PLACE_IN_EMERGENCY"; }

// Linux XP2 RVA 0x23f2e60
void PlayerGotFirstPlaceInEmergency::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x262fcc0
PlayerGotFirstPlaceInEmergency::PlayerGotFirstPlaceInEmergency() = default;

// Linux XP2 RVA 0x23f2f10
const char* PlayerGotHighTierScoreInEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_GOT_HIGH_TIER_SCORE_IN_EMERGENCY"; }

// Linux XP2 RVA 0x23f2f20
void PlayerGotHighTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x26304a0
PlayerGotHighTierScoreInEmergency::PlayerGotHighTierScoreInEmergency() = default;

// Linux XP2 RVA 0x23f2fd0
const char* PlayerGotLowTierScoreInEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_GOT_LOW_TIER_SCORE_IN_EMERGENCY"; }

// Linux XP2 RVA 0x23f2fe0
void PlayerGotLowTierScoreInEmergency::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2630c80
PlayerGotLowTierScoreInEmergency::PlayerGotLowTierScoreInEmergency() = default;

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

// Linux XP2 RVA 0x2632cc0
PlayerIsEmergencyMemberWithScore::PlayerIsEmergencyMemberWithScore() = default;

} // namespace GameEffects::Requirements
