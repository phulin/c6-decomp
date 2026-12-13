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
// XP2 pending 0x25088a0
c6::requirements::CultureBombed::CultureBombed() {
    throw "TODO: reconstruct 0x25088a0";
}
// XP2 pending 0x2378240
c6::requirements::CultureBombed::~CultureBombed() {
    throw "TODO: reconstruct 0x2378240";
}
// XP2 pending 0x23782a0
c6::requirements::CultureBombed::~CultureBombed() {
    throw "TODO: reconstruct 0x23782a0";
}
// XP2 pending 0x2378170
const char * c6::requirements::CultureBombed::GetTypeName() {
    throw "TODO: reconstruct 0x2378170";
}
// XP2 pending 0x2378180
void c6::requirements::CultureBombed::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2378180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAllianceLevelWithPlayer
// XP2 pending 0x25b86b0
c6::requirements::PlayerAllianceLevelWithPlayer::PlayerAllianceLevelWithPlayer() {
    throw "TODO: reconstruct 0x25b86b0";
}
// XP2 pending 0x23b6e60
c6::requirements::PlayerAllianceLevelWithPlayer::~PlayerAllianceLevelWithPlayer() {
    throw "TODO: reconstruct 0x23b6e60";
}
// XP2 pending 0x23b6ec0
c6::requirements::PlayerAllianceLevelWithPlayer::~PlayerAllianceLevelWithPlayer() {
    throw "TODO: reconstruct 0x23b6ec0";
}
// XP2 pending 0x23b6ee0
const char * c6::requirements::PlayerAllianceLevelWithPlayer::GetTypeName() {
    throw "TODO: reconstruct 0x23b6ee0";
}
// XP2 pending 0x23b6ef0
void c6::requirements::PlayerAllianceLevelWithPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b6ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarAndHaveMet
// XP2 pending 0x25b9b00
c6::requirements::PlayerAtWarAndHaveMet::PlayerAtWarAndHaveMet() {
    throw "TODO: reconstruct 0x25b9b00";
}
// XP2 pending 0x23b7590
c6::requirements::PlayerAtWarAndHaveMet::~PlayerAtWarAndHaveMet() {
    throw "TODO: reconstruct 0x23b7590";
}
// XP2 pending 0x23b7640
c6::requirements::PlayerAtWarAndHaveMet::~PlayerAtWarAndHaveMet() {
    throw "TODO: reconstruct 0x23b7640";
}
// XP2 pending 0x23b7390
const char * c6::requirements::PlayerAtWarAndHaveMet::GetTypeName() {
    throw "TODO: reconstruct 0x23b7390";
}
// XP2 pending 0x23b73a0
void c6::requirements::PlayerAtWarAndHaveMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b73a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarWithNeighbor
// XP2 pending 0x25bab70
c6::requirements::PlayerAtWarWithNeighbor::PlayerAtWarWithNeighbor() {
    throw "TODO: reconstruct 0x25bab70";
}
// XP2 pending 0x23b7ce0
c6::requirements::PlayerAtWarWithNeighbor::~PlayerAtWarWithNeighbor() {
    throw "TODO: reconstruct 0x23b7ce0";
}
// XP2 pending 0x23b7d60
c6::requirements::PlayerAtWarWithNeighbor::~PlayerAtWarWithNeighbor() {
    throw "TODO: reconstruct 0x23b7d60";
}
// XP2 pending 0x23b7b80
const char * c6::requirements::PlayerAtWarWithNeighbor::GetTypeName() {
    throw "TODO: reconstruct 0x23b7b80";
}
// XP2 pending 0x23b7b90
void c6::requirements::PlayerAtWarWithNeighbor::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b7b90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDealEnacted
// XP2 pending 0x2519570
c6::requirements::PlayerDealEnacted::PlayerDealEnacted() {
    throw "TODO: reconstruct 0x2519570";
}
// XP2 pending 0x237d1a0
c6::requirements::PlayerDealEnacted::~PlayerDealEnacted() {
    throw "TODO: reconstruct 0x237d1a0";
}
// XP2 pending 0x237d200
c6::requirements::PlayerDealEnacted::~PlayerDealEnacted() {
    throw "TODO: reconstruct 0x237d200";
}
// XP2 pending 0x237d0e0
void c6::requirements::PlayerDealEnacted::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237d0e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDeclaredWar
// XP2 pending 0x25bdcc0
c6::requirements::PlayerDeclaredWar::PlayerDeclaredWar() {
    throw "TODO: reconstruct 0x25bdcc0";
}
// XP2 pending 0x23b9730
c6::requirements::PlayerDeclaredWar::~PlayerDeclaredWar() {
    throw "TODO: reconstruct 0x23b9730";
}
// XP2 pending 0x23b97b0
c6::requirements::PlayerDeclaredWar::~PlayerDeclaredWar() {
    throw "TODO: reconstruct 0x23b97b0";
}
// XP2 pending 0x23b9420
const char * c6::requirements::PlayerDeclaredWar::GetTypeName() {
    throw "TODO: reconstruct 0x23b9420";
}
// XP2 pending 0x23b9430
void c6::requirements::PlayerDeclaredWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b9430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel
// XP2 pending 0x25c0ec0
c6::requirements::PlayerHasActiveAllianceOfAtLeastLevel::PlayerHasActiveAllianceOfAtLeastLevel() {
    throw "TODO: reconstruct 0x25c0ec0";
}
// XP2 pending 0x23bbbb0
c6::requirements::PlayerHasActiveAllianceOfAtLeastLevel::~PlayerHasActiveAllianceOfAtLeastLevel() {
    throw "TODO: reconstruct 0x23bbbb0";
}
// XP2 pending 0x23bbc60
c6::requirements::PlayerHasActiveAllianceOfAtLeastLevel::~PlayerHasActiveAllianceOfAtLeastLevel() {
    throw "TODO: reconstruct 0x23bbc60";
}
// XP2 pending 0x23bbc80
const char * c6::requirements::PlayerHasActiveAllianceOfAtLeastLevel::GetTypeName() {
    throw "TODO: reconstruct 0x23bbc80";
}
// XP2 pending 0x23bbc90
void c6::requirements::PlayerHasActiveAllianceOfAtLeastLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23bbc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasManyAlliances
// XP2 pending 0x25c6cc0
c6::requirements::PlayerHasManyAlliances::PlayerHasManyAlliances() {
    throw "TODO: reconstruct 0x25c6cc0";
}
// XP2 pending 0x23be290
c6::requirements::PlayerHasManyAlliances::~PlayerHasManyAlliances() {
    throw "TODO: reconstruct 0x23be290";
}
// XP2 pending 0x23be2f0
c6::requirements::PlayerHasManyAlliances::~PlayerHasManyAlliances() {
    throw "TODO: reconstruct 0x23be2f0";
}
// XP2 pending 0x23be100
const char * c6::requirements::PlayerHasManyAlliances::GetTypeName() {
    throw "TODO: reconstruct 0x23be100";
}
// XP2 pending 0x23be110
void c6::requirements::PlayerHasManyAlliances::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23be110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasMet
// XP2 pending 0x25265a0
c6::requirements::PlayerHasMet::PlayerHasMet() {
    throw "TODO: reconstruct 0x25265a0";
}
// XP2 pending 0x2383650
c6::requirements::PlayerHasMet::~PlayerHasMet() {
    throw "TODO: reconstruct 0x2383650";
}
// XP2 pending 0x23836b0
c6::requirements::PlayerHasMet::~PlayerHasMet() {
    throw "TODO: reconstruct 0x23836b0";
}
// XP2 pending 0x2383580
const char * c6::requirements::PlayerHasMet::GetTypeName() {
    throw "TODO: reconstruct 0x2383580";
}
// XP2 pending 0x2383590
void c6::requirements::PlayerHasMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2383590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtPeace
// XP2 pending 0x25c7cf0
c6::requirements::PlayerIsAtPeace::PlayerIsAtPeace() {
    throw "TODO: reconstruct 0x25c7cf0";
}
// XP2 pending 0x23be940
c6::requirements::PlayerIsAtPeace::~PlayerIsAtPeace() {
    throw "TODO: reconstruct 0x23be940";
}
// XP2 pending 0x23bea10
c6::requirements::PlayerIsAtPeace::~PlayerIsAtPeace() {
    throw "TODO: reconstruct 0x23bea10";
}
// XP2 pending 0x23be650
const char * c6::requirements::PlayerIsAtPeace::GetTypeName() {
    throw "TODO: reconstruct 0x23be650";
}
// XP2 pending 0x23be660
void c6::requirements::PlayerIsAtPeace::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23be660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors
// XP2 pending 0x25c8560
c6::requirements::PlayerIsAtPeaceWithAllMajors::PlayerIsAtPeaceWithAllMajors() {
    throw "TODO: reconstruct 0x25c8560";
}
// XP2 pending 0x23bee00
c6::requirements::PlayerIsAtPeaceWithAllMajors::~PlayerIsAtPeaceWithAllMajors() {
    throw "TODO: reconstruct 0x23bee00";
}
// XP2 pending 0x23beeb0
c6::requirements::PlayerIsAtPeaceWithAllMajors::~PlayerIsAtPeaceWithAllMajors() {
    throw "TODO: reconstruct 0x23beeb0";
}
// XP2 pending 0x23bec40
const char * c6::requirements::PlayerIsAtPeaceWithAllMajors::GetTypeName() {
    throw "TODO: reconstruct 0x23bec40";
}
// XP2 pending 0x23bec50
void c6::requirements::PlayerIsAtPeaceWithAllMajors::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23bec50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtWar
// XP2 pending 0x25c8db0
c6::requirements::PlayerIsAtWar::PlayerIsAtWar() {
    throw "TODO: reconstruct 0x25c8db0";
}
// XP2 pending 0x23bf1a0
c6::requirements::PlayerIsAtWar::~PlayerIsAtWar() {
    throw "TODO: reconstruct 0x23bf1a0";
}
// XP2 pending 0x23bf220
c6::requirements::PlayerIsAtWar::~PlayerIsAtWar() {
    throw "TODO: reconstruct 0x23bf220";
}
// XP2 pending 0x23bf000
const char * c6::requirements::PlayerIsAtWar::GetTypeName() {
    throw "TODO: reconstruct 0x23bf000";
}
// XP2 pending 0x23bf010
void c6::requirements::PlayerIsAtWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23bf010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsNeighbor
// XP2 pending 0x252f510
c6::requirements::PlayerIsNeighbor::PlayerIsNeighbor() {
    throw "TODO: reconstruct 0x252f510";
}
// XP2 pending 0x2386530
c6::requirements::PlayerIsNeighbor::~PlayerIsNeighbor() {
    throw "TODO: reconstruct 0x2386530";
}
// XP2 pending 0x23865b0
c6::requirements::PlayerIsNeighbor::~PlayerIsNeighbor() {
    throw "TODO: reconstruct 0x23865b0";
}
// XP2 pending 0x2386520
const char * c6::requirements::PlayerIsNeighbor::GetTypeName() {
    throw "TODO: reconstruct 0x2386520";
}
// XP2 pending 0x23865d0
void c6::requirements::PlayerIsNeighbor::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23865d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMetXTurnsAgo
// XP2 pending 0x2533f40
c6::requirements::PlayerMetXTurnsAgo::PlayerMetXTurnsAgo() {
    throw "TODO: reconstruct 0x2533f40";
}
// XP2 pending 0x2387c60
c6::requirements::PlayerMetXTurnsAgo::~PlayerMetXTurnsAgo() {
    throw "TODO: reconstruct 0x2387c60";
}
// XP2 pending 0x2387ce0
c6::requirements::PlayerMetXTurnsAgo::~PlayerMetXTurnsAgo() {
    throw "TODO: reconstruct 0x2387ce0";
}
// XP2 pending 0x2387a70
const char * c6::requirements::PlayerMetXTurnsAgo::GetTypeName() {
    throw "TODO: reconstruct 0x2387a70";
}
// XP2 pending 0x2387a80
void c6::requirements::PlayerMetXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2387a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerTurnStarted
// XP2 pending 0x2537a10
c6::requirements::PlayerTurnStarted::PlayerTurnStarted() {
    throw "TODO: reconstruct 0x2537a10";
}
// XP2 pending 0x2389370
c6::requirements::PlayerTurnStarted::~PlayerTurnStarted() {
    throw "TODO: reconstruct 0x2389370";
}
// XP2 pending 0x23893d0
c6::requirements::PlayerTurnStarted::~PlayerTurnStarted() {
    throw "TODO: reconstruct 0x23893d0";
}
// XP2 pending 0x23892b0
void c6::requirements::PlayerTurnStarted::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23892b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerWithShieldOrOnIt
// XP2 pending 0x2538a20
c6::requirements::PlayerWithShieldOrOnIt::PlayerWithShieldOrOnIt() {
    throw "TODO: reconstruct 0x2538a20";
}
// XP2 pending 0x23897a0
c6::requirements::PlayerWithShieldOrOnIt::~PlayerWithShieldOrOnIt() {
    throw "TODO: reconstruct 0x23897a0";
}
// XP2 pending 0x2389820
c6::requirements::PlayerWithShieldOrOnIt::~PlayerWithShieldOrOnIt() {
    throw "TODO: reconstruct 0x2389820";
}
// XP2 pending 0x23895d0
void c6::requirements::PlayerWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23895d0";
}
#endif // XP2 scaffold
