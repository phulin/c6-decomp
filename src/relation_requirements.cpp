#include "c6/relation_requirements.hpp"

#include "c6/congress.hpp"
#include "c6/relations.hpp"
#include "c6/treaty_terms.hpp"
#include "c6/war_declaration.hpp"

namespace c6::requirements {
namespace {
bool Member(const PlayerView* p, const PlayerView& first, const PlayerView& second) {
    return p && (&p->player == &first.player || &p->player == &second.player);
}
}

// Linux XP2 RVA 0x2b31740
bool RelationQueries::IsAtWarWith(Int player, Int other) const {
    return relations.valid(other) && alive(other) && relations.IsAtWar(player, other);
}

// Linux XP2 RVA 0x2aa4cb0
bool RelationQueries::IsAtWarWithAnyMajorCiv(Int player) const {
    for (Int other : majors)
        if (other != player && IsAtWarWith(player, other)) return true;
    return false;
}

// Linux XP2 RVA 0x2aab1c0
std::int32_t RelationQueries::GetNumAlliances(Int player) const {
    Int count = 0;
    for (Int other : majors)
        if (other != player && relations.GetAllianceType(player, other) != -1) ++count;
    return count;
}

bool RelationRequirement::BothInPair(View a, View b) const {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return Member(context, a, b) && Member(subject, a, b);
}

bool RelationRequirement::ContextInPair(View a, View b) const {
    return Member(ResolvePlayer(GetContext()), a, b);
}

bool RelationRequirement::SubjectInPair(View a, View b) const {
    return Member(ResolvePlayer(GetSubject()), a, b);
}

// Linux XP2 RVA 0x2378190
bool CultureBombed::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.culture_bombed.Subscribe(
        // Linux XP2 RVA 0x23fedf0
        [this](Int owner, const PlotCoord&, const PlotCoord&, Int, Int, Int previous) {
            OnCultureBombed(owner, previous);
        });
    return true;
}

// Linux XP2 RVA 0x23782c0
State CultureBombed::Test() {
    const auto context = queries_.interface_id(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return context && subject && world_.relations.player(subject->player.id).GetNumTilesCultureBombed(*context) > 0
        ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x2378330
void CultureBombed::OnCultureBombed(Int owner, Int previous) {
    const auto* context = ResolvePlayer(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    if (context && subject && *subject == owner && context->player.id == previous) Invalidate();
}

// Linux XP2 RVA 0x23835a0
bool PlayerHasMet::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.met.Subscribe(
        // Linux XP2 RVA 0x2403330
        [this](View a, View b) { OnPlayersMet(a, b); });
    return true;
}

// Linux XP2 RVA 0x23836d0
State PlayerHasMet::Test() {
    auto* context = ResolvePlayer(GetContext());
    auto other = queries_.interface_id(GetSubject());
    const auto& game = world_.relations;
    return context && other && game.player(context->player.id).HasMet(*other, game)
        ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x2383750
void PlayerHasMet::OnPlayersMet(View a, View b) {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (context && subject && ((&context->player == &a.player && &subject->player == &b.player) ||
                              (&context->player == &b.player && &subject->player == &a.player)))
        Invalidate();
}

// Linux XP2 RVA 0x2387a90
bool PlayerMetXTurnsAgo::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.met.Subscribe(
        // Linux XP2 RVA 0x2404a60
        [this](View a, View b) { OnPlayersMet(a, b); });
    handles_[1] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2404b40
        [this](const PlayerView* player) { OnPlayerTurnStarted(player); });
    return true;
}

// Linux XP2 RVA 0x2387d00
State PlayerMetXTurnsAgo::Test() {
    auto* context = ResolvePlayer(GetContext());
    auto other = queries_.interface_id(GetSubject());
    if (!context || !other) return NotMet;
    const auto& game = world_.relations;
    const auto& owner = game.player(context->player.id);
    if (!owner.HasMet(*other, game)) return NotMet;
    const auto met = static_cast<std::uint32_t>(owner.GetMetTurn(*other, game));
    return static_cast<Int>(met + turns_) <= world_.turn ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x2387dc0
void PlayerMetXTurnsAgo::OnPlayersMet(View a, View b) {
    if (BothInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x2387e40
void PlayerMetXTurnsAgo::OnPlayerTurnStarted(const PlayerView* p) {
    auto* a = ResolvePlayer(GetContext());
    auto* b = ResolvePlayer(GetSubject());
    const auto& game = world_.relations;
    if (p && a && b && &p->player == &a->player &&
        game.player(a->player.id).HasMet(b->player.id, game)) Invalidate();
}

// Linux XP2 RVA 0x23b73b0
bool PlayerAtWarAndHaveMet::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x24118b0
        [this](View a, View b, Int type, bool) { OnWarDeclared(a, b, type); });
    handles_[1] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x2411990
        [this](View a, View b) { OnPeaceDeclared(a, b); });
    handles_[2] = world_.met.Subscribe(
        // Linux XP2 RVA 0x2411a70
        [this](View a, View b) { OnPlayerMet(a, b); });
    return true;
}

// Linux XP2 RVA 0x23b7660
State PlayerAtWarAndHaveMet::Test() {
    const auto* subject = ResolvePlayer(GetSubject());
    const auto* context = ResolvePlayer(GetContext());
    if (!subject || !context) return NotMet;
    const auto pair = std::pair{context->player.id, subject->player.id};
    if (world_.met_at_war.contains(pair)) return AlwaysMet;
    if (!world_.relations.HasMet(pair.first, pair.second)) return NotMet;
    for (Int id : world_.majors) {
        if (world_.relations.IsAtWar(pair.second, id)) {
            world_.met_at_war.insert(pair);
            return AlwaysMet;
        }
    }
    return NotMet;
}

// Linux XP2 RVA 0x23b77a0
void PlayerAtWarAndHaveMet::OnPlayerMet(View a, View b) {
    if (BothInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23b7820
void PlayerAtWarAndHaveMet::OnWarDeclared(View a, View b, Int) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23b7870
void PlayerAtWarAndHaveMet::OnPeaceDeclared(View a, View b) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23be670
bool PlayerIsAtPeace::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x2414940
        [this](View a, View b, Int type, bool) { OnWarDeclared(a, b, type); });
    // Linux XP2 RVA 0x2414a20
    auto peace = [this](View a, View b) { OnPeaceDeclared(a, b); };
    handles_[1] = world_.peace.Subscribe(peace);
    handles_[2] = world_.met.Subscribe(peace);
    if (minimum_ > 0) {
        handles_[3] = world_.started.Subscribe(
            // Linux XP2 RVA 0x2414b00
            [this](const PlayerView* player) { OnTurnStarted(player); });
    }
    return true;
}

// Linux XP2 RVA 0x23bea30
State PlayerIsAtPeace::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b || world_.IsAtWarWith(a->player.id, b->player.id)) return NotMet;
    const auto& game = world_.relations;
    const auto& owner = game.player(a->player.id);
    if (!owner.HasMet(b->player.id, game)) return NotMet;
    if (minimum_ < 0) return Met;
    const auto turn = static_cast<std::uint32_t>(world_.turn);
    return static_cast<Int>(turn - owner.GetAtWarChangeTurn(b->player.id, game)) >= minimum_ ? Met : NotMet;
}

// Linux XP2 RVA 0x23beb00
void PlayerIsAtPeace::OnWarDeclared(View a, View b, Int) {
    if (BothInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23beb80
void PlayerIsAtPeace::OnPeaceDeclared(View a, View b) {
    if (BothInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23bec00
void PlayerIsAtPeace::OnTurnStarted(const PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (player && context && &player->player == &context->player) Invalidate();
}

// Linux XP2 RVA 0x23bec60
bool PlayerIsAtPeaceWithAllMajors::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x2414be0
        [this](View a, View b, Int type, bool) { OnWarDeclared(a, b, type); });
    // Linux XP2 RVA 0x2414cc0
    auto peace = [this](View a, View b) { OnPeaceDeclared(a, b); };
    handles_[1] = world_.peace.Subscribe(peace);
    handles_[2] = world_.met.Subscribe(peace);
    return true;
}

// Linux XP2 RVA 0x23beed0
State PlayerIsAtPeaceWithAllMajors::Test() {
    const auto* context = ResolvePlayer(GetContext());
    if (!context) return NotMet;
    for (Int id : world_.majors)
        if (id != context->player.id && world_.IsAtWarWith(context->player.id, id)) return NotMet;
    return Met;
}

// Linux XP2 RVA 0x23bef60
void PlayerIsAtPeaceWithAllMajors::OnWarDeclared(View a, View b, Int) {
    if (ContextInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23befb0
void PlayerIsAtPeaceWithAllMajors::OnPeaceDeclared(View a, View b) {
    if (ContextInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23bf020
bool PlayerIsAtWar::OnInitialize(const Parameters&) {
    Disconnect();
    owner_ = queries_.interface_id(GetSubject()).value_or(-1);
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x2414da0
        [this](View a, View b, Int, bool) { OnWar(a, b); });
    handles_[1] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x2414e80
        [this](View a, View b) { OnWar(a, b); });
    return true;
}

// Linux XP2 RVA 0x23bf240
State PlayerIsAtWar::Test() {
    return world_.relations.valid(owner_) && world_.IsAtWarWithAnyMajorCiv(owner_) ? Met : NotMet;
}

// Linux XP2 RVA 0x23bf270
void PlayerIsAtWar::OnWar(View a, View b) {
    if (a.player.id == owner_ || b.player.id == owner_) Invalidate();
}

// Linux XP2 RVA 0x23bbca0
bool PlayerHasActiveAllianceOfAtLeastLevel::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.ended.Subscribe(
        // Linux XP2 RVA 0x2413750
        [this](View a, View b, Int) { OnAllianceUpdated(a.player.id, b.player.id); });
    handles_[1] = world_.allied.Subscribe(
        // Linux XP2 RVA 0x2413850
        [this](View a, View b, Int) { OnAllianceUpdated(a.player.id, b.player.id); });
    handles_[2] = world_.leveled.Subscribe(
        // Linux XP2 RVA 0x2413950
        [this](View a, View b, Int) { OnAllianceUpdated(a.player.id, b.player.id); });
    return true;
}

// Linux XP2 RVA 0x23bbef0
State PlayerHasActiveAllianceOfAtLeastLevel::Test() {
    const auto* subject = ResolvePlayer(GetSubject());
    if (!subject) return NotMet;
    const auto& game = world_.relations;
    const auto& owner = game.player(subject->player.id);
    for (Int id : world_.majors) {
        if (owner.GetAllianceLevelWithPlayer(id, game) >= level_ && owner.HasAllied(id, game)) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23bbfb0
void PlayerHasActiveAllianceOfAtLeastLevel::OnAllianceUpdated(Int a, Int b) {
    const auto* p = ResolvePlayer(GetSubject());
    if (p && (p->player.id == a || p->player.id == b)) Invalidate();
}

// Linux XP2 RVA 0x23b6f00
bool PlayerAllianceLevelWithPlayer::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.leveled.Subscribe(
        // Linux XP2 RVA 0x24116d0
        [this](View a, View b, Int level) { OnAllianceLevelIncreased(a.player.id, b.player.id, level); });
    return true;
}

// Linux XP2 RVA 0x23b7030
State PlayerAllianceLevelWithPlayer::Test() {
    const auto* emergency = world_.emergency ? world_.emergency(GetContext()) : nullptr;
    const auto* subject = ResolvePlayer(GetSubject());
    if (!emergency || !subject) return NotMet;
    const auto& game = world_.relations;
    const auto& owner = game.player(subject->player.id);
    for (auto id : emergency->GetData(1))
        if (owner.GetAllianceLevelWithPlayer(static_cast<Int>(id), game) >= level_) return Met;
    return NotMet;
}

// Linux XP2 RVA 0x23b7100
void PlayerAllianceLevelWithPlayer::OnAllianceLevelIncreased(Int a, Int b, Int) {
    const auto owner = queries_.interface_id(GetContext());
    if (queries_.interface_id(GetSubject()) == b && owner == a) Invalidate();
}

// Linux XP2 RVA 0x23be120
bool PlayerHasManyAlliances::OnInitialize(const Parameters&) {
    Disconnect();
    if (minimum_ < 0) minimum_ = -minimum_;
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2414780
        [this](const PlayerView* player) { if (player) OnTurnStarted(*player); });
    return true;
}

// Linux XP2 RVA 0x23be310
State PlayerHasManyAlliances::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b) return NotMet;
    const Int owner = world_.GetNumAlliances(a->player.id);
    if (owner < minimum_) return NotMet;
    return (world_.GetNumAlliances(b->player.id) < owner) == fewer_ ? Met : NotMet;
}

// Linux XP2 RVA 0x23be3b0
void PlayerHasManyAlliances::OnTurnStarted(View player) {
    const auto* a = ResolvePlayer(GetContext());
    if (a && a->player.id == player.player.id) Invalidate();
}

// Linux XP2 RVA 0x2aaba30
std::int32_t WarQueries::IsFightingJointWarAgainst(Int actor, Int target) const {
    for (Int id : wars.treaties().alive) {
        if (id == actor || id == target || !world.alive(id)) continue;
        if (world.relations.GetJointWarTarget(actor, id) == target) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x2aabb80
bool WarQueries::IsFightingAnyJointWarWith(Int actor, Int other) const {
    return world.relations.GetJointWarTarget(actor, other) != -1;
}

// Linux XP2 RVA 0x23865e0
bool PlayerIsNeighbor::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.built.Subscribe(
        // Linux XP2 RVA 0x2404420
        [this](const WorkerCityID* city, bool) { if (city) OnCityChanged(*city); });
    handles_[1] = queries_.signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2404510
        [this](const WorkerCityID* city) { if (city) OnCityChanged(*city); });
    return true;
}

// Linux XP2 RVA 0x2386720
State PlayerIsNeighbor::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return context && subject && data_.wars.AreAdjacentEmpires(context->player.id, subject->player.id)
        ? Met : NotMet;
}

// Linux XP2 RVA 0x2386790
void PlayerIsNeighbor::OnCityChanged(const WorkerCityID& city) {
    if (Involves(city.owner)) Invalidate();
}

// Linux XP2 RVA 0x23b7ba0
bool PlayerAtWarWithNeighbor::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x2411c30
        [this](View a, View b, Int, bool) { OnWarStateChanged(a, b); });
    handles_[1] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x2411d10
        [this](View a, View b) { OnWarStateChanged(a, b); });
    return true;
}

// Linux XP2 RVA 0x23b7d80
State PlayerAtWarWithNeighbor::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Int player = subject->player.id;
    for (Int other : world_.majors) {
        if (!world_.IsAtWarWith(player, other) || !data_.wars.AreAdjacentEmpires(player, other)) continue;
        if (data_.IsFightingJointWarAgainst(player, other) == context->player.id) continue;
        const auto* e = data_.emergencies.GetEmergency(other, -1);
        if (!e || !e->ContainsPlayerID(context->player.id)) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23b7ec0
void PlayerAtWarWithNeighbor::OnWarStateChanged(View a, View b) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23b9440
bool PlayerDeclaredWar::OnInitialize(const Parameters&) {
    Disconnect();
    type_ = -1;
    if (options_.war_type == "SURPRISE_WAR") type_ = diplomacy::war::surprise;
    else if (options_.war_type == "JOINT_WAR") type_ = diplomacy::war::joint;
    opponent_ = -1;
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x24125d0
        [this](View a, View b, Int type, bool) { OnWarDeclared(a, b, type); });
    handles_[1] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x24126b0
        [this](View a, View b) { OnPeaceDeclared(a, b); });
    return true;
}

// Linux XP2 RVA 0x23b97d0
State PlayerDeclaredWar::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Int observer = context->player.id, player = subject->player.id;
    if (observer == player) return NeverMet;
    const Int filter = std::exchange(opponent_, -1);
    const auto& game = world_.relations;
    if (options_.while_met && !game.player(observer).HasMet(player, game)) return NotMet;
    for (Int other : data_.wars.treaties().alive) {
        if (other == player || (filter != -1 && filter != other)) continue;
        if (type_ != -1 && game.GetWarType(player, other) != type_) continue;
        if (type_ == diplomacy::war::joint) {
            if (other != observer && data_.IsFightingAnyJointWarWith(observer, player)) return Met;
        } else if (game.StartedWarWith(player, other)) {
            return Met;
        }
    }
    return NotMet;
}

// Linux XP2 RVA 0x23b9990
void PlayerDeclaredWar::OnWarDeclared(View actor, View target, Int type) {
    const auto* subject = ResolvePlayer(GetSubject());
    if ((type_ != -1 && type != type_) || !subject || &subject->player != &actor.player) return;
    opponent_ = target.player.id;
    if (options_.exclude_emergencies) {
        const auto* e = data_.emergencies.GetEmergency(opponent_, -1);
        const auto* context = ResolvePlayer(GetContext());
        if (e && e->ContainsPlayerID(actor.player.id) && context && e->ContainsPlayerID(context->player.id))
            return;
    }
    Invalidate();
}

// Linux XP2 RVA 0x23b9a80
void PlayerDeclaredWar::OnPeaceDeclared(View a, View b) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (!subject) return;
    if (&subject->player == &a.player) opponent_ = b.player.id;
    else if (&subject->player == &b.player) opponent_ = a.player.id;
    else return;
    Invalidate();
}

// Linux XP2 RVA 0x237d0d0
std::string_view PlayerDealEnacted::GetTypeName() { return "REQUIREMENT_PLAYER_DEAL_ENACTED"; }

// Linux XP2 RVA 0x237d0f0
bool PlayerDealEnacted::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.deal_enacted.Subscribe(
        // Linux XP2 RVA 0x2400430
        [this](Int a, Int b, const deals::Instance& terms) { OnDealEnacted(a, b, terms); });
    return true;
}

// Linux XP2 RVA 0x237d220
State PlayerDealEnacted::Test() { return Met; }

// Linux XP2 RVA 0x237d230
void PlayerDealEnacted::OnDealEnacted(Int first, Int second, const deals::Instance&) {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    const Int a = context ? context->player.id : -1;
    const Int b = subject ? subject->player.id : -1;
    if (a != b && (a == first || a == second) && (b == first || b == second)) Invalidate();
}

// Linux XP2 RVA 0x23892a0
std::string_view PlayerTurnStarted::GetTypeName() { return "REQUIREMENT_PLAYER_TURN_STARTED"; }

// Linux XP2 RVA 0x23892c0
bool PlayerTurnStarted::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2405240
        [this](const PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23893f0
State PlayerTurnStarted::Test() { return Met; }

// Linux XP2 RVA 0x2389400
void PlayerTurnStarted::OnPlayerTurnStart(const PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    (void)ResolvePlayer(GetSubject());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23895c0
std::string_view PlayerWithShieldOrOnIt::GetTypeName() { return "REQUIREMENT_PLAYER_WITH_SHIELD_OR_ON_IT"; }

// Linux XP2 RVA 0x23895e0
bool PlayerWithShieldOrOnIt::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.deal_enacted.Subscribe(
        // Linux XP2 RVA 0x2405320
        [this](Int a, Int b, const deals::Instance& terms) { OnDealEnacted(a, b, terms); });
    handles_[1] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2405400
        [this](const PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x2389840
State PlayerWithShieldOrOnIt::Test() { return Met; }

// Linux XP2 RVA 0x2389850
void PlayerWithShieldOrOnIt::OnPlayerTurnStart(const PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    (void)ResolvePlayer(GetSubject());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23898c0
void PlayerWithShieldOrOnIt::OnDealEnacted(Int first, Int second, const deals::Instance& terms) {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return;
    const Int player = subject->player.id;
    if (player != first && player != second) return;
    bool peace = false;
    Int value = 0;
    for (const auto& item : terms.GetItems()) {
        if (item->GetSubType() == deals::Agreements::peace) peace = true;
        else if (item->GetFromPlayer() == player) value = 10;
    }
    if (peace && value > minimum_ && world_.add_incursion)
        world_.add_incursion(context->player.id, player, 0xc704ab6bu, world_.turn);
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::CultureBombed
// XP2 pending 0x2378240
c6::requirements::CultureBombed::~CultureBombed() {
    /* XP2 assembly
    0x2378240: push   r15
    0x2378242: push   r14
    0x2378244: push   rbx
    0x2378245: mov    rbx,rdi
    0x2378248: mov    rax,QWORD PTR [rip+0x179d981]        # 3b15bd0 <vtable for GameEffects::Requirements::CultureBombed+0xeaf60>
    0x237824f: add    rax,0x10
    0x2378253: mov    QWORD PTR [rbx],rax
    0x2378256: lea    r14,[rbx+0x88]
    0x237825d: mov    rdi,r14
    0x2378260: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378265: mov    rdi,r14
    0x2378268: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237826d: mov    rdi,rbx
    0x2378270: pop    rbx
    0x2378271: pop    r14
    0x2378273: pop    r15
    0x2378275: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237827a: mov    r15,rax
    0x237827d: mov    rdi,r14
    0x2378280: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378285: mov    rdi,rbx
    0x2378288: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237828d: mov    rdi,r15
    0x2378290: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2378240";
}
// XP2 pending 0x23782a0
c6::requirements::CultureBombed::~CultureBombed() {
    /* XP2 assembly
    0x23782a0: push   rbx
    0x23782a1: mov    rbx,rdi
    0x23782a4: call   1f173c0 <GameEffects::Requirements::CultureBombed::~CultureBombed()@plt>
    0x23782a9: mov    rdi,rbx
    0x23782ac: pop    rbx
    0x23782ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23782a0";
}
// XP2 pending 0x2378170
const char * c6::requirements::CultureBombed::GetTypeName() {
    /* XP2 assembly
    0x2378170: lea    rax,[rip+0xb23c69]        # 2e9bde0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x66b0>
    0x2378177: ret
    */
    throw "TODO: reconstruct 0x2378170";
}
// XP2 pending 0x2378180
void c6::requirements::CultureBombed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2378180: ret
    */
    throw "TODO: reconstruct 0x2378180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAllianceLevelWithPlayer
// XP2 pending 0x23b6e60
c6::requirements::PlayerAllianceLevelWithPlayer::~PlayerAllianceLevelWithPlayer() {
    /* XP2 assembly
    0x23b6e60: push   r15
    0x23b6e62: push   r14
    0x23b6e64: push   rbx
    0x23b6e65: mov    rbx,rdi
    0x23b6e68: mov    rax,QWORD PTR [rip+0x176a551]        # 3b213c0 <vtable for GameEffects::Requirements::PlayerAllianceLevelWithPlayer+0xee9d0>
    0x23b6e6f: add    rax,0x10
    0x23b6e73: mov    QWORD PTR [rbx],rax
    0x23b6e76: lea    r14,[rbx+0x90]
    0x23b6e7d: mov    rdi,r14
    0x23b6e80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b6e85: mov    rdi,r14
    0x23b6e88: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b6e8d: mov    rdi,rbx
    0x23b6e90: pop    rbx
    0x23b6e91: pop    r14
    0x23b6e93: pop    r15
    0x23b6e95: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b6e9a: mov    r15,rax
    0x23b6e9d: mov    rdi,r14
    0x23b6ea0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b6ea5: mov    rdi,rbx
    0x23b6ea8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b6ead: mov    rdi,r15
    0x23b6eb0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b6e60";
}
// XP2 pending 0x23b6ec0
c6::requirements::PlayerAllianceLevelWithPlayer::~PlayerAllianceLevelWithPlayer() {
    /* XP2 assembly
    0x23b6ec0: push   rbx
    0x23b6ec1: mov    rbx,rdi
    0x23b6ec4: call   1e2fab0 <GameEffects::Requirements::PlayerAllianceLevelWithPlayer::~PlayerAllianceLevelWithPlayer()@plt>
    0x23b6ec9: mov    rdi,rbx
    0x23b6ecc: pop    rbx
    0x23b6ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b6ec0";
}
// XP2 pending 0x23b6ee0
const char * c6::requirements::PlayerAllianceLevelWithPlayer::GetTypeName() {
    /* XP2 assembly
    0x23b6ee0: lea    rax,[rip+0xae8f2a]        # 2e9fe11 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa6e1>
    0x23b6ee7: ret
    */
    throw "TODO: reconstruct 0x23b6ee0";
}
// XP2 pending 0x23b6ef0
void c6::requirements::PlayerAllianceLevelWithPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b6ef0: ret
    */
    throw "TODO: reconstruct 0x23b6ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarAndHaveMet
// XP2 pending 0x23b7590
c6::requirements::PlayerAtWarAndHaveMet::~PlayerAtWarAndHaveMet() {
    /* XP2 assembly
    0x23b7590: push   r15
    0x23b7592: push   r14
    0x23b7594: push   r12
    0x23b7596: push   rbx
    0x23b7597: push   rax
    0x23b7598: mov    r12,rdi
    0x23b759b: mov    rax,QWORD PTR [rip+0x1752ca6]        # 3b0a248 <vtable for GameEffects::Requirements::PlayerAtWarAndHaveMet+0xd76b8>
    0x23b75a2: add    rax,0x10
    0x23b75a6: mov    QWORD PTR [r12],rax
    0x23b75aa: lea    r14,[r12+0x90]
    0x23b75b2: mov    rdi,r14
    0x23b75b5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b75ba: lea    r15,[r12+0xa0]
    0x23b75c2: mov    rdi,r15
    0x23b75c5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b75ca: lea    rbx,[r12+0xb0]
    0x23b75d2: mov    rdi,rbx
    0x23b75d5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b75da: mov    rdi,rbx
    0x23b75dd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b75e2: mov    rdi,r15
    0x23b75e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b75ea: mov    rdi,r14
    0x23b75ed: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b75f2: mov    rdi,r12
    0x23b75f5: add    rsp,0x8
    0x23b75f9: pop    rbx
    0x23b75fa: pop    r12
    0x23b75fc: pop    r14
    0x23b75fe: pop    r15
    0x23b7600: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b7605: mov    rbx,rax
    0x23b7608: lea    rdi,[r12+0xb0]
    0x23b7610: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7615: lea    rdi,[r12+0xa0]
    0x23b761d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7622: mov    rdi,r14
    0x23b7625: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b762a: mov    rdi,r12
    0x23b762d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b7632: mov    rdi,rbx
    0x23b7635: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b7590";
}
// XP2 pending 0x23b7640
c6::requirements::PlayerAtWarAndHaveMet::~PlayerAtWarAndHaveMet() {
    /* XP2 assembly
    0x23b7640: push   rbx
    0x23b7641: mov    rbx,rdi
    0x23b7644: call   1ea3370 <GameEffects::Requirements::PlayerAtWarAndHaveMet::~PlayerAtWarAndHaveMet()@plt>
    0x23b7649: mov    rdi,rbx
    0x23b764c: pop    rbx
    0x23b764d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b7640";
}
// XP2 pending 0x23b7390
const char * c6::requirements::PlayerAtWarAndHaveMet::GetTypeName() {
    /* XP2 assembly
    0x23b7390: lea    rax,[rip+0xae8af4]        # 2e9fe8b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa75b>
    0x23b7397: ret
    */
    throw "TODO: reconstruct 0x23b7390";
}
// XP2 pending 0x23b73a0
void c6::requirements::PlayerAtWarAndHaveMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b73a0: ret
    */
    throw "TODO: reconstruct 0x23b73a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarWithNeighbor
// XP2 pending 0x23b7ce0
c6::requirements::PlayerAtWarWithNeighbor::~PlayerAtWarWithNeighbor() {
    /* XP2 assembly
    0x23b7ce0: push   r15
    0x23b7ce2: push   r14
    0x23b7ce4: push   rbx
    0x23b7ce5: mov    r15,rdi
    0x23b7ce8: mov    rax,QWORD PTR [rip+0x1762d01]        # 3b1a9f0 <vtable for GameEffects::Requirements::PlayerAtWarWithNeighbor+0xe7cc0>
    0x23b7cef: add    rax,0x10
    0x23b7cf3: mov    QWORD PTR [r15],rax
    0x23b7cf6: lea    r14,[r15+0x88]
    0x23b7cfd: mov    rdi,r14
    0x23b7d00: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b7d05: lea    rbx,[r15+0x98]
    0x23b7d0c: mov    rdi,rbx
    0x23b7d0f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b7d14: mov    rdi,rbx
    0x23b7d17: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7d1c: mov    rdi,r14
    0x23b7d1f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7d24: mov    rdi,r15
    0x23b7d27: pop    rbx
    0x23b7d28: pop    r14
    0x23b7d2a: pop    r15
    0x23b7d2c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b7d31: mov    rbx,rax
    0x23b7d34: lea    rdi,[r15+0x98]
    0x23b7d3b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7d40: mov    rdi,r14
    0x23b7d43: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7d48: mov    rdi,r15
    0x23b7d4b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b7d50: mov    rdi,rbx
    0x23b7d53: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b7ce0";
}
// XP2 pending 0x23b7d60
c6::requirements::PlayerAtWarWithNeighbor::~PlayerAtWarWithNeighbor() {
    /* XP2 assembly
    0x23b7d60: push   rbx
    0x23b7d61: mov    rbx,rdi
    0x23b7d64: call   1e86c40 <GameEffects::Requirements::PlayerAtWarWithNeighbor::~PlayerAtWarWithNeighbor()@plt>
    0x23b7d69: mov    rdi,rbx
    0x23b7d6c: pop    rbx
    0x23b7d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b7d60";
}
// XP2 pending 0x23b7b80
const char * c6::requirements::PlayerAtWarWithNeighbor::GetTypeName() {
    /* XP2 assembly
    0x23b7b80: lea    rax,[rip+0xae835a]        # 2e9fee1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa7b1>
    0x23b7b87: ret
    */
    throw "TODO: reconstruct 0x23b7b80";
}
// XP2 pending 0x23b7b90
void c6::requirements::PlayerAtWarWithNeighbor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b7b90: ret
    */
    throw "TODO: reconstruct 0x23b7b90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDealEnacted
// XP2 pending 0x237d1a0
c6::requirements::PlayerDealEnacted::~PlayerDealEnacted() {
    /* XP2 assembly
    0x237d1a0: push   r15
    0x237d1a2: push   r14
    0x237d1a4: push   rbx
    0x237d1a5: mov    rbx,rdi
    0x237d1a8: mov    rax,QWORD PTR [rip+0x179fb61]        # 3b1cd10 <vtable for GameEffects::Requirements::PlayerDealEnacted+0xf1060>
    0x237d1af: add    rax,0x10
    0x237d1b3: mov    QWORD PTR [rbx],rax
    0x237d1b6: lea    r14,[rbx+0x88]
    0x237d1bd: mov    rdi,r14
    0x237d1c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237d1c5: mov    rdi,r14
    0x237d1c8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237d1cd: mov    rdi,rbx
    0x237d1d0: pop    rbx
    0x237d1d1: pop    r14
    0x237d1d3: pop    r15
    0x237d1d5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237d1da: mov    r15,rax
    0x237d1dd: mov    rdi,r14
    0x237d1e0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237d1e5: mov    rdi,rbx
    0x237d1e8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237d1ed: mov    rdi,r15
    0x237d1f0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237d1a0";
}
// XP2 pending 0x237d200
c6::requirements::PlayerDealEnacted::~PlayerDealEnacted() {
    /* XP2 assembly
    0x237d200: push   rbx
    0x237d201: mov    rbx,rdi
    0x237d204: call   1fabe50 <GameEffects::Requirements::PlayerDealEnacted::~PlayerDealEnacted()@plt>
    0x237d209: mov    rdi,rbx
    0x237d20c: pop    rbx
    0x237d20d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237d200";
}
// XP2 pending 0x237d0e0
void c6::requirements::PlayerDealEnacted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237d0e0: ret
    */
    throw "TODO: reconstruct 0x237d0e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDeclaredWar
// XP2 pending 0x23b9730
c6::requirements::PlayerDeclaredWar::~PlayerDeclaredWar() {
    /* XP2 assembly
    0x23b9730: push   r15
    0x23b9732: push   r14
    0x23b9734: push   rbx
    0x23b9735: mov    r15,rdi
    0x23b9738: mov    rax,QWORD PTR [rip+0x174c5f9]        # 3b05d38 <vtable for GameEffects::Requirements::PlayerDeclaredWar+0xd2b28>
    0x23b973f: add    rax,0x10
    0x23b9743: mov    QWORD PTR [r15],rax
    0x23b9746: lea    r14,[r15+0x88]
    0x23b974d: mov    rdi,r14
    0x23b9750: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b9755: lea    rbx,[r15+0x98]
    0x23b975c: mov    rdi,rbx
    0x23b975f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b9764: mov    rdi,rbx
    0x23b9767: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b976c: mov    rdi,r14
    0x23b976f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b9774: mov    rdi,r15
    0x23b9777: pop    rbx
    0x23b9778: pop    r14
    0x23b977a: pop    r15
    0x23b977c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b9781: mov    rbx,rax
    0x23b9784: lea    rdi,[r15+0x98]
    0x23b978b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b9790: mov    rdi,r14
    0x23b9793: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b9798: mov    rdi,r15
    0x23b979b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b97a0: mov    rdi,rbx
    0x23b97a3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b9730";
}
// XP2 pending 0x23b97b0
c6::requirements::PlayerDeclaredWar::~PlayerDeclaredWar() {
    /* XP2 assembly
    0x23b97b0: push   rbx
    0x23b97b1: mov    rbx,rdi
    0x23b97b4: call   1e45960 <GameEffects::Requirements::PlayerDeclaredWar::~PlayerDeclaredWar()@plt>
    0x23b97b9: mov    rdi,rbx
    0x23b97bc: pop    rbx
    0x23b97bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b97b0";
}
// XP2 pending 0x23b9420
const char * c6::requirements::PlayerDeclaredWar::GetTypeName() {
    /* XP2 assembly
    0x23b9420: lea    rax,[rip+0xae6bde]        # 2ea0005 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8d5>
    0x23b9427: ret
    */
    throw "TODO: reconstruct 0x23b9420";
}
// XP2 pending 0x23b9430
void c6::requirements::PlayerDeclaredWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b9430: ret
    */
    throw "TODO: reconstruct 0x23b9430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel
// XP2 pending 0x23bbbb0
c6::requirements::PlayerHasActiveAllianceOfAtLeastLevel::~PlayerHasActiveAllianceOfAtLeastLevel() {
    /* XP2 assembly
    0x23bbbb0: push   r15
    0x23bbbb2: push   r14
    0x23bbbb4: push   r12
    0x23bbbb6: push   rbx
    0x23bbbb7: push   rax
    0x23bbbb8: mov    r12,rdi
    0x23bbbbb: mov    rax,QWORD PTR [rip+0x174c596]        # 3b08158 <vtable for GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel+0xd4a68>
    0x23bbbc2: add    rax,0x10
    0x23bbbc6: mov    QWORD PTR [r12],rax
    0x23bbbca: lea    r14,[r12+0x90]
    0x23bbbd2: mov    rdi,r14
    0x23bbbd5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bbbda: lea    r15,[r12+0xa0]
    0x23bbbe2: mov    rdi,r15
    0x23bbbe5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bbbea: lea    rbx,[r12+0xb0]
    0x23bbbf2: mov    rdi,rbx
    0x23bbbf5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bbbfa: mov    rdi,rbx
    0x23bbbfd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc02: mov    rdi,r15
    0x23bbc05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc0a: mov    rdi,r14
    0x23bbc0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc12: mov    rdi,r12
    0x23bbc15: add    rsp,0x8
    0x23bbc19: pop    rbx
    0x23bbc1a: pop    r12
    0x23bbc1c: pop    r14
    0x23bbc1e: pop    r15
    0x23bbc20: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bbc25: mov    rbx,rax
    0x23bbc28: lea    rdi,[r12+0xb0]
    0x23bbc30: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc35: lea    rdi,[r12+0xa0]
    0x23bbc3d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc42: mov    rdi,r14
    0x23bbc45: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bbc4a: mov    rdi,r12
    0x23bbc4d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bbc52: mov    rdi,rbx
    0x23bbc55: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bbbb0";
}
// XP2 pending 0x23bbc60
c6::requirements::PlayerHasActiveAllianceOfAtLeastLevel::~PlayerHasActiveAllianceOfAtLeastLevel() {
    /* XP2 assembly
    0x23bbc60: push   rbx
    0x23bbc61: mov    rbx,rdi
    0x23bbc64: call   1f67530 <GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel::~PlayerHasActiveAllianceOfAtLeastLevel()@plt>
    0x23bbc69: mov    rdi,rbx
    0x23bbc6c: pop    rbx
    0x23bbc6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bbc60";
}
// XP2 pending 0x23bbc80
const char * c6::requirements::PlayerHasActiveAllianceOfAtLeastLevel::GetTypeName() {
    /* XP2 assembly
    0x23bbc80: lea    rax,[rip+0xae44d6]        # 2ea015d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaa2d>
    0x23bbc87: ret
    */
    throw "TODO: reconstruct 0x23bbc80";
}
// XP2 pending 0x23bbc90
void c6::requirements::PlayerHasActiveAllianceOfAtLeastLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bbc90: ret
    */
    throw "TODO: reconstruct 0x23bbc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasManyAlliances
// XP2 pending 0x23be290
c6::requirements::PlayerHasManyAlliances::~PlayerHasManyAlliances() {
    /* XP2 assembly
    0x23be290: push   r15
    0x23be292: push   r14
    0x23be294: push   rbx
    0x23be295: mov    rbx,rdi
    0x23be298: mov    rax,QWORD PTR [rip+0x174e191]        # 3b0c430 <vtable for GameEffects::Requirements::PlayerHasManyAlliances+0xd8450>
    0x23be29f: add    rax,0x10
    0x23be2a3: mov    QWORD PTR [rbx],rax
    0x23be2a6: lea    r14,[rbx+0x90]
    0x23be2ad: mov    rdi,r14
    0x23be2b0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be2b5: mov    rdi,r14
    0x23be2b8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be2bd: mov    rdi,rbx
    0x23be2c0: pop    rbx
    0x23be2c1: pop    r14
    0x23be2c3: pop    r15
    0x23be2c5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be2ca: mov    r15,rax
    0x23be2cd: mov    rdi,r14
    0x23be2d0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be2d5: mov    rdi,rbx
    0x23be2d8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be2dd: mov    rdi,r15
    0x23be2e0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23be290";
}
// XP2 pending 0x23be2f0
c6::requirements::PlayerHasManyAlliances::~PlayerHasManyAlliances() {
    /* XP2 assembly
    0x23be2f0: push   rbx
    0x23be2f1: mov    rbx,rdi
    0x23be2f4: call   1e86530 <GameEffects::Requirements::PlayerHasManyAlliances::~PlayerHasManyAlliances()@plt>
    0x23be2f9: mov    rdi,rbx
    0x23be2fc: pop    rbx
    0x23be2fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23be2f0";
}
// XP2 pending 0x23be100
const char * c6::requirements::PlayerHasManyAlliances::GetTypeName() {
    /* XP2 assembly
    0x23be100: lea    rax,[rip+0xae21f1]        # 2ea02f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xabc8>
    0x23be107: ret
    */
    throw "TODO: reconstruct 0x23be100";
}
// XP2 pending 0x23be110
void c6::requirements::PlayerHasManyAlliances::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23be110: ret
    */
    throw "TODO: reconstruct 0x23be110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasMet
// XP2 pending 0x2383650
c6::requirements::PlayerHasMet::~PlayerHasMet() {
    /* XP2 assembly
    0x2383650: push   r15
    0x2383652: push   r14
    0x2383654: push   rbx
    0x2383655: mov    rbx,rdi
    0x2383658: mov    rax,QWORD PTR [rip+0x1789d29]        # 3b0d388 <vtable for GameEffects::Requirements::PlayerHasMet+0xe0768>
    0x238365f: add    rax,0x10
    0x2383663: mov    QWORD PTR [rbx],rax
    0x2383666: lea    r14,[rbx+0x88]
    0x238366d: mov    rdi,r14
    0x2383670: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2383675: mov    rdi,r14
    0x2383678: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238367d: mov    rdi,rbx
    0x2383680: pop    rbx
    0x2383681: pop    r14
    0x2383683: pop    r15
    0x2383685: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238368a: mov    r15,rax
    0x238368d: mov    rdi,r14
    0x2383690: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383695: mov    rdi,rbx
    0x2383698: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238369d: mov    rdi,r15
    0x23836a0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2383650";
}
// XP2 pending 0x23836b0
c6::requirements::PlayerHasMet::~PlayerHasMet() {
    /* XP2 assembly
    0x23836b0: push   rbx
    0x23836b1: mov    rbx,rdi
    0x23836b4: call   1eccb50 <GameEffects::Requirements::PlayerHasMet::~PlayerHasMet()@plt>
    0x23836b9: mov    rdi,rbx
    0x23836bc: pop    rbx
    0x23836bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23836b0";
}
// XP2 pending 0x2383580
const char * c6::requirements::PlayerHasMet::GetTypeName() {
    /* XP2 assembly
    0x2383580: lea    rax,[rip+0xb1927e]        # 2e9c805 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x70d5>
    0x2383587: ret
    */
    throw "TODO: reconstruct 0x2383580";
}
// XP2 pending 0x2383590
void c6::requirements::PlayerHasMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2383590: ret
    */
    throw "TODO: reconstruct 0x2383590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtPeace
// XP2 pending 0x23be940
c6::requirements::PlayerIsAtPeace::~PlayerIsAtPeace() {
    /* XP2 assembly
    0x23be940: push   r15
    0x23be942: push   r14
    0x23be944: push   r13
    0x23be946: push   r12
    0x23be948: push   rbx
    0x23be949: mov    r13,rdi
    0x23be94c: mov    rax,QWORD PTR [rip+0x175d555]        # 3b1bea8 <vtable for GameEffects::Requirements::PlayerIsAtPeace+0xe7d28>
    0x23be953: add    rax,0x10
    0x23be957: mov    QWORD PTR [r13+0x0],rax
    0x23be95b: lea    r14,[r13+0x90]
    0x23be962: mov    rdi,r14
    0x23be965: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be96a: lea    r15,[r13+0xa0]
    0x23be971: mov    rdi,r15
    0x23be974: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be979: lea    r12,[r13+0xb0]
    0x23be980: mov    rdi,r12
    0x23be983: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be988: lea    rbx,[r13+0xc0]
    0x23be98f: mov    rdi,rbx
    0x23be992: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be997: mov    rdi,rbx
    0x23be99a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be99f: mov    rdi,r12
    0x23be9a2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9a7: mov    rdi,r15
    0x23be9aa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9af: mov    rdi,r14
    0x23be9b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9b7: mov    rdi,r13
    0x23be9ba: pop    rbx
    0x23be9bb: pop    r12
    0x23be9bd: pop    r13
    0x23be9bf: pop    r14
    0x23be9c1: pop    r15
    0x23be9c3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be9c8: mov    rbx,rax
    0x23be9cb: lea    rdi,[r13+0xc0]
    0x23be9d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9d7: lea    rdi,[r13+0xb0]
    0x23be9de: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9e3: lea    rdi,[r13+0xa0]
    0x23be9ea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9ef: mov    rdi,r14
    0x23be9f2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be9f7: mov    rdi,r13
    0x23be9fa: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be9ff: mov    rdi,rbx
    0x23bea02: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23be940";
}
// XP2 pending 0x23bea10
c6::requirements::PlayerIsAtPeace::~PlayerIsAtPeace() {
    /* XP2 assembly
    0x23bea10: push   rbx
    0x23bea11: mov    rbx,rdi
    0x23bea14: call   1f793a0 <GameEffects::Requirements::PlayerIsAtPeace::~PlayerIsAtPeace()@plt>
    0x23bea19: mov    rdi,rbx
    0x23bea1c: pop    rbx
    0x23bea1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bea10";
}
// XP2 pending 0x23be650
const char * c6::requirements::PlayerIsAtPeace::GetTypeName() {
    /* XP2 assembly
    0x23be650: lea    rax,[rip+0xa55b96]        # 2e141ed <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x273d>
    0x23be657: ret
    */
    throw "TODO: reconstruct 0x23be650";
}
// XP2 pending 0x23be660
void c6::requirements::PlayerIsAtPeace::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23be660: ret
    */
    throw "TODO: reconstruct 0x23be660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors
// XP2 pending 0x23bee00
c6::requirements::PlayerIsAtPeaceWithAllMajors::~PlayerIsAtPeaceWithAllMajors() {
    /* XP2 assembly
    0x23bee00: push   r15
    0x23bee02: push   r14
    0x23bee04: push   r12
    0x23bee06: push   rbx
    0x23bee07: push   rax
    0x23bee08: mov    r12,rdi
    0x23bee0b: mov    rax,QWORD PTR [rip+0x17470de]        # 3b05ef0 <vtable for GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors+0xd1ca0>
    0x23bee12: add    rax,0x10
    0x23bee16: mov    QWORD PTR [r12],rax
    0x23bee1a: lea    r14,[r12+0x88]
    0x23bee22: mov    rdi,r14
    0x23bee25: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bee2a: lea    r15,[r12+0x98]
    0x23bee32: mov    rdi,r15
    0x23bee35: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bee3a: lea    rbx,[r12+0xa8]
    0x23bee42: mov    rdi,rbx
    0x23bee45: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bee4a: mov    rdi,rbx
    0x23bee4d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee52: mov    rdi,r15
    0x23bee55: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee5a: mov    rdi,r14
    0x23bee5d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee62: mov    rdi,r12
    0x23bee65: add    rsp,0x8
    0x23bee69: pop    rbx
    0x23bee6a: pop    r12
    0x23bee6c: pop    r14
    0x23bee6e: pop    r15
    0x23bee70: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bee75: mov    rbx,rax
    0x23bee78: lea    rdi,[r12+0xa8]
    0x23bee80: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee85: lea    rdi,[r12+0x98]
    0x23bee8d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee92: mov    rdi,r14
    0x23bee95: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bee9a: mov    rdi,r12
    0x23bee9d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23beea2: mov    rdi,rbx
    0x23beea5: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bee00";
}
// XP2 pending 0x23beeb0
c6::requirements::PlayerIsAtPeaceWithAllMajors::~PlayerIsAtPeaceWithAllMajors() {
    /* XP2 assembly
    0x23beeb0: push   rbx
    0x23beeb1: mov    rbx,rdi
    0x23beeb4: call   1ea78a0 <GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors::~PlayerIsAtPeaceWithAllMajors()@plt>
    0x23beeb9: mov    rdi,rbx
    0x23beebc: pop    rbx
    0x23beebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23beeb0";
}
// XP2 pending 0x23bec40
const char * c6::requirements::PlayerIsAtPeaceWithAllMajors::GetTypeName() {
    /* XP2 assembly
    0x23bec40: lea    rax,[rip+0xae1727]        # 2ea036e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xac3e>
    0x23bec47: ret
    */
    throw "TODO: reconstruct 0x23bec40";
}
// XP2 pending 0x23bec50
void c6::requirements::PlayerIsAtPeaceWithAllMajors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bec50: ret
    */
    throw "TODO: reconstruct 0x23bec50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtWar
// XP2 pending 0x23bf1a0
c6::requirements::PlayerIsAtWar::~PlayerIsAtWar() {
    /* XP2 assembly
    0x23bf1a0: push   r15
    0x23bf1a2: push   r14
    0x23bf1a4: push   rbx
    0x23bf1a5: mov    r15,rdi
    0x23bf1a8: mov    rax,QWORD PTR [rip+0x1754589]        # 3b13738 <vtable for GameEffects::Requirements::PlayerIsAtWar+0xdf418>
    0x23bf1af: add    rax,0x10
    0x23bf1b3: mov    QWORD PTR [r15],rax
    0x23bf1b6: lea    r14,[r15+0x88]
    0x23bf1bd: mov    rdi,r14
    0x23bf1c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bf1c5: lea    rbx,[r15+0x98]
    0x23bf1cc: mov    rdi,rbx
    0x23bf1cf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bf1d4: mov    rdi,rbx
    0x23bf1d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf1dc: mov    rdi,r14
    0x23bf1df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf1e4: mov    rdi,r15
    0x23bf1e7: pop    rbx
    0x23bf1e8: pop    r14
    0x23bf1ea: pop    r15
    0x23bf1ec: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bf1f1: mov    rbx,rax
    0x23bf1f4: lea    rdi,[r15+0x98]
    0x23bf1fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf200: mov    rdi,r14
    0x23bf203: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bf208: mov    rdi,r15
    0x23bf20b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bf210: mov    rdi,rbx
    0x23bf213: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bf1a0";
}
// XP2 pending 0x23bf220
c6::requirements::PlayerIsAtWar::~PlayerIsAtWar() {
    /* XP2 assembly
    0x23bf220: push   rbx
    0x23bf221: mov    rbx,rdi
    0x23bf224: call   1fafa20 <GameEffects::Requirements::PlayerIsAtWar::~PlayerIsAtWar()@plt>
    0x23bf229: mov    rdi,rbx
    0x23bf22c: pop    rbx
    0x23bf22d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bf220";
}
// XP2 pending 0x23bf000
const char * c6::requirements::PlayerIsAtWar::GetTypeName() {
    /* XP2 assembly
    0x23bf000: lea    rax,[rip+0xae1396]        # 2ea039d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xac6d>
    0x23bf007: ret
    */
    throw "TODO: reconstruct 0x23bf000";
}
// XP2 pending 0x23bf010
void c6::requirements::PlayerIsAtWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bf010: ret
    */
    throw "TODO: reconstruct 0x23bf010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsNeighbor
// XP2 pending 0x2386530
c6::requirements::PlayerIsNeighbor::~PlayerIsNeighbor() {
    /* XP2 assembly
    0x2386530: push   r15
    0x2386532: push   r14
    0x2386534: push   rbx
    0x2386535: mov    r15,rdi
    0x2386538: mov    rax,QWORD PTR [rip+0x178c6c1]        # 3b12c00 <vtable for GameEffects::Requirements::PlayerIsNeighbor+0xe56f0>
    0x238653f: add    rax,0x10
    0x2386543: mov    QWORD PTR [r15],rax
    0x2386546: lea    r14,[r15+0x88]
    0x238654d: mov    rdi,r14
    0x2386550: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2386555: lea    rbx,[r15+0x98]
    0x238655c: mov    rdi,rbx
    0x238655f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2386564: mov    rdi,rbx
    0x2386567: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238656c: mov    rdi,r14
    0x238656f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386574: mov    rdi,r15
    0x2386577: pop    rbx
    0x2386578: pop    r14
    0x238657a: pop    r15
    0x238657c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2386581: mov    rbx,rax
    0x2386584: lea    rdi,[r15+0x98]
    0x238658b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386590: mov    rdi,r14
    0x2386593: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2386598: mov    rdi,r15
    0x238659b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23865a0: mov    rdi,rbx
    0x23865a3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2386530";
}
// XP2 pending 0x23865b0
c6::requirements::PlayerIsNeighbor::~PlayerIsNeighbor() {
    /* XP2 assembly
    0x23865b0: push   rbx
    0x23865b1: mov    rbx,rdi
    0x23865b4: call   1f40470 <GameEffects::Requirements::PlayerIsNeighbor::~PlayerIsNeighbor()@plt>
    0x23865b9: mov    rdi,rbx
    0x23865bc: pop    rbx
    0x23865bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23865b0";
}
// XP2 pending 0x2386520
const char * c6::requirements::PlayerIsNeighbor::GetTypeName() {
    /* XP2 assembly
    0x2386520: lea    rax,[rip+0xb16543]        # 2e9ca6a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x733a>
    0x2386527: ret
    */
    throw "TODO: reconstruct 0x2386520";
}
// XP2 pending 0x23865d0
void c6::requirements::PlayerIsNeighbor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23865d0: ret
    */
    throw "TODO: reconstruct 0x23865d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMetXTurnsAgo
// XP2 pending 0x2387c60
c6::requirements::PlayerMetXTurnsAgo::~PlayerMetXTurnsAgo() {
    /* XP2 assembly
    0x2387c60: push   r15
    0x2387c62: push   r14
    0x2387c64: push   rbx
    0x2387c65: mov    r15,rdi
    0x2387c68: mov    rax,QWORD PTR [rip+0x1799299]        # 3b20f08 <vtable for GameEffects::Requirements::PlayerMetXTurnsAgo+0xf35e8>
    0x2387c6f: add    rax,0x10
    0x2387c73: mov    QWORD PTR [r15],rax
    0x2387c76: lea    r14,[r15+0x88]
    0x2387c7d: mov    rdi,r14
    0x2387c80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2387c85: lea    rbx,[r15+0x98]
    0x2387c8c: mov    rdi,rbx
    0x2387c8f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2387c94: mov    rdi,rbx
    0x2387c97: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2387c9c: mov    rdi,r14
    0x2387c9f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2387ca4: mov    rdi,r15
    0x2387ca7: pop    rbx
    0x2387ca8: pop    r14
    0x2387caa: pop    r15
    0x2387cac: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2387cb1: mov    rbx,rax
    0x2387cb4: lea    rdi,[r15+0x98]
    0x2387cbb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2387cc0: mov    rdi,r14
    0x2387cc3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2387cc8: mov    rdi,r15
    0x2387ccb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2387cd0: mov    rdi,rbx
    0x2387cd3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2387c60";
}
// XP2 pending 0x2387ce0
c6::requirements::PlayerMetXTurnsAgo::~PlayerMetXTurnsAgo() {
    /* XP2 assembly
    0x2387ce0: push   rbx
    0x2387ce1: mov    rbx,rdi
    0x2387ce4: call   1f6bf50 <GameEffects::Requirements::PlayerMetXTurnsAgo::~PlayerMetXTurnsAgo()@plt>
    0x2387ce9: mov    rdi,rbx
    0x2387cec: pop    rbx
    0x2387ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2387ce0";
}
// XP2 pending 0x2387a70
const char * c6::requirements::PlayerMetXTurnsAgo::GetTypeName() {
    /* XP2 assembly
    0x2387a70: lea    rax,[rip+0xb15184]        # 2e9cbfb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x74cb>
    0x2387a77: ret
    */
    throw "TODO: reconstruct 0x2387a70";
}
// XP2 pending 0x2387a80
void c6::requirements::PlayerMetXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2387a80: ret
    */
    throw "TODO: reconstruct 0x2387a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerTurnStarted
// XP2 pending 0x2389370
c6::requirements::PlayerTurnStarted::~PlayerTurnStarted() {
    /* XP2 assembly
    0x2389370: push   r15
    0x2389372: push   r14
    0x2389374: push   rbx
    0x2389375: mov    rbx,rdi
    0x2389378: mov    rax,QWORD PTR [rip+0x17878d1]        # 3b10c50 <vtable for GameEffects::Requirements::PlayerTurnStarted+0xe2e50>
    0x238937f: add    rax,0x10
    0x2389383: mov    QWORD PTR [rbx],rax
    0x2389386: lea    r14,[rbx+0x88]
    0x238938d: mov    rdi,r14
    0x2389390: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2389395: mov    rdi,r14
    0x2389398: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238939d: mov    rdi,rbx
    0x23893a0: pop    rbx
    0x23893a1: pop    r14
    0x23893a3: pop    r15
    0x23893a5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23893aa: mov    r15,rax
    0x23893ad: mov    rdi,r14
    0x23893b0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23893b5: mov    rdi,rbx
    0x23893b8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23893bd: mov    rdi,r15
    0x23893c0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2389370";
}
// XP2 pending 0x23893d0
c6::requirements::PlayerTurnStarted::~PlayerTurnStarted() {
    /* XP2 assembly
    0x23893d0: push   rbx
    0x23893d1: mov    rbx,rdi
    0x23893d4: call   1ef4960 <GameEffects::Requirements::PlayerTurnStarted::~PlayerTurnStarted()@plt>
    0x23893d9: mov    rdi,rbx
    0x23893dc: pop    rbx
    0x23893dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23893d0";
}
// XP2 pending 0x23892b0
void c6::requirements::PlayerTurnStarted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23892b0: ret
    */
    throw "TODO: reconstruct 0x23892b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerWithShieldOrOnIt
// XP2 pending 0x23897a0
c6::requirements::PlayerWithShieldOrOnIt::~PlayerWithShieldOrOnIt() {
    /* XP2 assembly
    0x23897a0: push   r15
    0x23897a2: push   r14
    0x23897a4: push   rbx
    0x23897a5: mov    r15,rdi
    0x23897a8: mov    rax,QWORD PTR [rip+0x1789109]        # 3b128b8 <vtable for GameEffects::Requirements::PlayerWithShieldOrOnIt+0xe49e8>
    0x23897af: add    rax,0x10
    0x23897b3: mov    QWORD PTR [r15],rax
    0x23897b6: lea    r14,[r15+0x90]
    0x23897bd: mov    rdi,r14
    0x23897c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23897c5: lea    rbx,[r15+0xa0]
    0x23897cc: mov    rdi,rbx
    0x23897cf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23897d4: mov    rdi,rbx
    0x23897d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23897dc: mov    rdi,r14
    0x23897df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23897e4: mov    rdi,r15
    0x23897e7: pop    rbx
    0x23897e8: pop    r14
    0x23897ea: pop    r15
    0x23897ec: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23897f1: mov    rbx,rax
    0x23897f4: lea    rdi,[r15+0xa0]
    0x23897fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389800: mov    rdi,r14
    0x2389803: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389808: mov    rdi,r15
    0x238980b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2389810: mov    rdi,rbx
    0x2389813: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23897a0";
}
// XP2 pending 0x2389820
c6::requirements::PlayerWithShieldOrOnIt::~PlayerWithShieldOrOnIt() {
    /* XP2 assembly
    0x2389820: push   rbx
    0x2389821: mov    rbx,rdi
    0x2389824: call   1f14de0 <GameEffects::Requirements::PlayerWithShieldOrOnIt::~PlayerWithShieldOrOnIt()@plt>
    0x2389829: mov    rdi,rbx
    0x238982c: pop    rbx
    0x238982d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2389820";
}
// XP2 pending 0x23895d0
void c6::requirements::PlayerWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23895d0: ret
    */
    throw "TODO: reconstruct 0x23895d0";
}
#endif // XP2 scaffold
