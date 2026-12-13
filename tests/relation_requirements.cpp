#include "c6/relation_requirements.hpp"

#include "c6/congress.hpp"
#include "c6/relations.hpp"
#include "c6/treaty_terms.hpp"
#include "c6/war_declaration.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;
using Int = std::int32_t;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture {
    diplomacy::DiplomaticRelations game{4};
    diplomacy::PlayerDiplomacy diplomacy[4];
    initialization::Player players[4];
    PlayerView a{players[0]}, b{players[1]}, c{players[2]}, minor{players[3]};
    const PlayerView* views[4]{&a, &b, &c, &minor};
    Int turn = 19;
    Int majors[3]{0, 1, 2};
    bool living[4]{true, true, true, true};
    PlayerSignals signals;
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlayerQueries q{signals,
        [](const Object& o) -> std::optional<Int> {
            if (o) return o->instance_id;
            return std::nullopt;
        },
        [this](Int id) { return id >= 0 && id < 4 ? views[id] : nullptr; }};
    RelationQueries r{game, turn, majors, [this](Int id) { return living[id]; }};
    Fixture() {
        for (Int i = 0; i < 4; ++i) {
            players[i].id = diplomacy[i].player = i;
            game.players[i] = &diplomacy[i];
        }
        game.level_two = 10;
        game.level_three = 20;
    }
    void war(Int a, Int b, Int type) {
        game.war_types[game.index(a,b)] = type;
        game.pairs[game.index(a,b)].war_turn = turn;
    }
    void alliance(Int a, Int b, Int type) { game.alliance_types[game.index(a,b)] = type; }
};

struct WarFixture : Fixture {
    Int all[4]{1, 3, 0, 2};
    deals::Treaties terms{game, {}, {}, all};
    deals::Context deals;
    diplomacy::WarContext wars{deals};
    congress::EmergencyStore emergencies;
    WarQueries data{r, wars, emergencies};
    WarFixture() { deals.treaties = &terms; }
    void declare(Int actor, Int other, Int type) {
        war(actor, other, type);
        game.pairs[game.index(actor, other)].aggressor = type == -1 ? -1 : actor;
    }
};

void culture_bombed() {
    Fixture f;
    auto& signal = f.r.culture_bombed;
    auto& attacker = f.diplomacy[1];
    f.diplomacy[0].ChangeNumTilesCultureBombed(1, 1);
    {
        CultureBombed rule(f.q, f.r);
        check(rule.Initialize(f.params) && !rule.IsMet() && !signal.Empty(),
              "subject must have taken tiles from context");
        check(rule.OnInitialize(f.params), "replace the acquisition subscription");
        attacker.ChangeNumTilesCultureBombed(0, 1);
        signal.Emit(0, {1,2}, {3,4}, 1, 0, 1);
        signal.Emit(1, {1,2}, {3,4}, 0, 0, 2);
        check(rule.Test() == AlwaysMet && !rule.IsMet(), "ignore reversed pair and unrelated victim");
        signal.Emit(1, {1,2}, {3,4}, 3, 2, 0);
        check(rule.GetState() == AlwaysMet, "signal forwards first and last arguments");
        attacker.ChangeNumTilesCultureBombed(0, -2);
        rule.OnCultureBombed(1, 0);
        check(rule.GetState() == NotMet && rule.Test() == NotMet, "signed counter must be positive");
        attacker.ChangeNumTilesCultureBombed(0, 2);
        f.views[0] = nullptr;
        rule.OnCultureBombed(1, 0);
        check(!rule.IsMet() && rule.Test() == AlwaysMet, "test needs context ID, event needs live context");
        f.views[0] = &f.a;
        f.views[1] = nullptr;
        check(rule.Test() == NotMet, "missing subject");
        f.views[1] = &f.b;
        f.params.context.reset();
        check(rule.Initialize(f.params) && rule.Test() == NotMet, "missing context interface");
        f.params.context = f.params.subject;
        f.params.subject.reset();
        check(rule.Initialize(f.params) && rule.Test() == NotMet, "missing subject interface");
    }
    check(signal.Empty(), "release subscriptions at destruction");
}

void neighbors() {
    WarFixture f;
    PlayerIsNeighbor near(f.q, f.data);
    PlayerAtWarWithNeighbor neighbor_war(f.q, f.data);
    check(near.Initialize(f.params) && !near.IsMet() && neighbor_war.Initialize(f.params) &&
          !neighbor_war.IsMet(), "no cities or wars");
    WorkerCityID a{0, 0}, b{1, 1}, c{2, 2};
    f.wars.adjacent_cities = 0;
    f.signals.built.Emit(&c, true);
    check(!near.IsMet() && near.Test() == Met, "unrelated founder");
    f.signals.built.Emit(&a, false);
    check(near.IsMet(), "context founder");
    f.wars.adjacent_cities = 1;
    f.signals.destroyed.Emit(&b);
    check(!near.IsMet(), "subject loses city");
    f.wars.adjacent_cities = 0;
    near.OnCityChanged(a);
    check(near.IsMet(), "owner match");
    f.war(1, 3, 0);
    check(neighbor_war.Test() == NotMet, "minor war excluded");
    f.war(1, 2, 0);
    f.r.war.Emit(f.a, f.c, 0, true);
    check(!neighbor_war.IsMet() && neighbor_war.Test() == Met, "war ignores nonsubject event");
    f.r.war.Emit(f.c, f.b, 0, false);
    check(neighbor_war.IsMet(), "subject on either side");
    f.wars.adjacent_cities = 1;
    check(neighbor_war.Test() == NotMet, "distant major");
    f.wars.adjacent_cities = 0;
    f.game.SetJointWarTarget(1, 0, 2, f.turn);
    check(f.data.IsFightingJointWarAgainst(1, 2) == 0 && neighbor_war.Test() == NotMet,
          "context is joint participant");
    f.game.SetJointWarTarget(1, 3, 2, f.turn);
    check(f.data.IsFightingJointWarAgainst(1, 2) == 3 && neighbor_war.Test() == Met,
          "first living partner in roster order");
    f.living[3] = false;
    check(f.data.IsFightingJointWarAgainst(1, 2) == 0, "dead partner");
    f.game.SetJointWarTarget(1, 0, -1, f.turn);
    auto& e = f.emergencies.entries.emplace_back();
    e.target = 2;
    e.members = {0};
    neighbor_war.OnWarStateChanged(f.b, f.c);
    check(!neighbor_war.IsMet(), "context emergency member");
    e.members = {1};
    f.r.peace.Emit(f.a, f.b);
    check(neighbor_war.IsMet(), "subject membership alone does not exclude");
    f.war(1, 2, -1);
    f.r.peace.Emit(f.b, f.c);
    check(!neighbor_war.IsMet(), "peace recounts all majors");
}

void declarations() {
    WarFixture f;
    namespace war = diplomacy::war;
    PlayerDeclaredWar any(f.q, f.data, {false, false, "FORMAL_WAR"});
    PlayerDeclaredWar surprise(f.q, f.data, {true, true, "SURPRISE_WAR"});
    PlayerDeclaredWar joint(f.q, f.data, {false, false, "JOINT_WAR"});
    check(any.Initialize(f.params) && surprise.Initialize(f.params) && joint.Initialize(f.params) &&
          !any.IsMet() && !surprise.IsMet() && !joint.IsMet(), "no declarations");
    f.declare(2, 1, war::surprise);
    f.r.war.Emit(f.c, f.b, war::surprise, false);
    check(!any.IsMet() && any.Test() == NotMet, "defender did not declare");
    f.declare(1, 2, war::surprise);
    f.r.war.Emit(f.b, f.c, war::surprise, false);
    check(any.IsMet() && !surprise.IsMet() && !joint.IsMet(), "unknown type is any and contact required");
    f.game.SetHasMet(0, 1, f.turn);
    auto& e = f.emergencies.entries.emplace_back();
    e.target = 2;
    e.members = {0, 1};
    surprise.OnWarDeclared(f.b, f.c, war::surprise);
    check(!surprise.IsMet() && surprise.Test() == Met, "common emergency suppresses event only");
    e.members = {1};
    surprise.OnWarDeclared(f.b, f.c, war::formal);
    check(!surprise.IsMet(), "ignore mismatched event type");
    f.r.war.Emit(f.b, f.c, war::surprise, false);
    check(surprise.IsMet(), "only one member");
    f.declare(1, 3, war::formal);
    f.declare(1, 2, -1);
    f.r.peace.Emit(f.c, f.a);
    check(surprise.IsMet(), "peace between others");
    f.r.peace.Emit(f.c, f.b);
    check(!surprise.IsMet() && !any.IsMet() && any.Test() == Met, "one test restricted to peace opponent");
    any.OnPeaceDeclared(f.b, f.minor);
    check(any.IsMet(), "peace with subject first");
    f.declare(1, 3, -1);
    f.declare(2, 1, war::joint);
    check(!f.data.IsFightingAnyJointWarWith(0, 1) && joint.Test() == NotMet, "joint partner missing");
    f.game.SetJointWarTarget(0, 1, 3, f.turn);
    check(f.data.IsFightingAnyJointWarWith(0, 1) && joint.Test() == Met,
          "joint target need not match, subject need not start");
    f.declare(2, 1, -1);
    f.declare(1, 0, war::joint);
    check(joint.Test() == NotMet, "observer cannot be the joint target under test");
    f.params.context = f.params.subject;
    check(any.Initialize(f.params) && any.Test() == NeverMet, "self is permanently excluded");
}

void deal_events() {
    Fixture f;
    auto definition = std::make_shared<Definition>();
    definition->triggered = true;
    f.params.definition = definition;
    PlayerDealEnacted enacted(f.q, f.r);
    PlayerTurnStarted start(f.q, f.r);
    PlayerWithShieldOrOnIt shield(f.q, f.r, 10 * 256 - 1), high(f.q, f.r, 10 * 256);
    check(enacted.GetTypeName() == "REQUIREMENT_PLAYER_DEAL_ENACTED" &&
          start.GetTypeName() == "REQUIREMENT_PLAYER_TURN_STARTED" &&
          shield.GetTypeName() == "REQUIREMENT_PLAYER_WITH_SHIELD_OR_ON_IT", "trigger names");
    check(enacted.Initialize(f.params) && start.Initialize(f.params) &&
          shield.Initialize(f.params) && high.Initialize(f.params) &&
          enacted.GetState() == NotMet && start.GetState() == NotMet && shield.GetState() == NotMet &&
          enacted.Test() == Met && start.Test() == Met && shield.Test() == Met, "trigger initialization");
    int deals_seen = 0, starts = 0, shield_starts = 0;
    auto watch = [](SimpleRequirement& leaf, int& count) {
        leaf.GetOnStateChanged().Subscribe([&count](auto*, State, State next) {
            check(next == MetOnce, "trigger pulse");
            ++count;
        });
    };
    watch(enacted, deals_seen);
    watch(start, starts);
    watch(shield, shield_starts);
    f.r.started.Emit(&f.b);
    check(!starts && !shield_starts, "subject turn ignored");
    f.r.started.Emit(&f.a);
    start.OnPlayerTurnStart(&f.a);
    shield.OnPlayerTurnStart(&f.a);
    check(starts == 2 && shield_starts == 2, "context turn repeats");

    deals::Context game;
    deals::Instance terms{game, 0, 1};
    game.enacted = [&](Int a, Int b, const deals::Instance& d) { f.r.deal_enacted.Emit(a, b, d); };
    game.enacted(0, 2, terms);
    game.enacted(1, 2, terms);
    check(!deals_seen, "both parties must match");
    game.enacted(1, 0, terms);
    enacted.OnDealEnacted(0, 1, terms);
    check(deals_seen == 2, "either party order");
    f.params.context = f.params.subject;
    check(enacted.Initialize(f.params), "rebind");
    game.enacted(1, 0, terms);
    check(deals_seen == 2, "same player suppressed");
    std::vector<Int> incursions;
    f.r.add_incursion = [&](Int observer, Int player, std::uint32_t promise, Int turn) {
        check(observer == 0 && player == 1 && promise == 0xc704ab6bu, "incursion key");
        incursions.push_back(turn);
    };
    terms.Append<deals::Agreements>(1, 0, 5, deals::Agreements::peace);
    terms.Append<deals::Gold>(0, 1, 0, 50);
    game.enacted(1, 0, terms);
    check(incursions.empty(), "peace itself does not contribute value");
    terms.Append<deals::Gold>(1, 0, 0, 0);
    terms.Append<deals::Gold>(1, 0, 1, 900);
    game.enacted(0, 2, terms);
    check(incursions.empty(), "subject not a participant");
    game.enacted(2, 1, terms);
    check(incursions == std::vector<Int>{19} && shield_starts == 2,
          "observer need not participate, fixed ten once, strict threshold");
    ++f.turn;
    shield.OnDealEnacted(1, 0, terms);
    check(incursions == std::vector<Int>{19, 20}, "live turn");
    terms.ClearItemsByType(1, 0, deals::Agreements::type, deals::Agreements::peace);
    game.enacted(1, 0, terms);
    check(incursions.size() == 2, "no peace");
    terms.ClearItems();
    terms.Append<deals::Agreements>(0, 1, 5, deals::Agreements::peace);
    PlayerWithShieldOrOnIt negative(f.q, f.r, -1);
    f.params.context = std::make_shared<ModifierObject>(0);
    check(negative.Initialize(f.params), "negative limit");
    game.enacted(0, 1, terms);
    check(incursions.size() == 3, "peace and zero value pass a negative whole threshold");
}

void contact_checks() {
    Fixture f;
    PlayerHasMet met(f.q, f.r);
    PlayerMetXTurnsAgo old(f.q, f.r), immediate(f.q, f.r, 255);
    check(met.Initialize(f.params) && old.Initialize(f.params) && immediate.Initialize(f.params) &&
          met.Test() == NotMet && old.Test() == NotMet, "unmet");
    f.r.started.Emit(&f.a);
    f.game.SetHasMet(0, 1, 10);
    f.r.met.Emit(f.a, f.c);
    check(!met.IsMet() && !immediate.IsMet(), "both players required");
    initialization::Player twin;
    twin.id = 1;
    PlayerView copy{twin};
    f.r.met.Emit(f.a, copy);
    check(!met.IsMet(), "meeting checks identity");
    f.r.met.Emit(f.b, f.a);
    check(met.GetState() == AlwaysMet && immediate.GetState() == AlwaysMet &&
          old.GetState() == NotMet, "reverse order and whole turns");
    ++f.turn;
    f.r.started.Emit(&f.b);
    check(!old.IsMet(), "subject turn ignored");
    f.r.started.Emit(&f.a);
    check(old.GetState() == AlwaysMet, "default ten turns inclusive");
    f.params.subject.reset();
    check(met.Initialize(f.params) && old.Initialize(f.params) && !met.IsMet() && !old.IsMet(),
          "missing subject interface");
}

void history() {
    Fixture f;
    PlayerAtWarAndHaveMet seen(f.q, f.r);
    f.war(1, 2, 5);
    check(seen.Initialize(f.params) && seen.Test() == NotMet && f.r.met_at_war.empty(),
          "contact required");
    f.war(1, 2, -1);
    f.war(1, 3, 0);
    f.game.SetHasMet(0, 1, f.turn);
    f.r.met.Emit(f.a, f.b);
    check(!seen.IsMet(), "minor excluded");
    f.war(1, 2, 0);
    f.r.war.Emit(f.a, f.c, 0, true);
    check(!seen.IsMet(), "only subject wars");
    f.r.war.Emit(f.c, f.b, 0, false);
    check(seen.GetState() == AlwaysMet && f.r.met_at_war.contains({0,1}),
          "meeting followed by war with third major");
    f.war(1, 2, -1);
    f.r.peace.Emit(f.b, f.c);
    PlayerAtWarAndHaveMet again(f.q, f.r);
    check(seen.Test() == AlwaysMet && again.Initialize(f.params) && again.IsMet(), "shared memory");
    std::swap(f.params.subject, f.params.context);
    check(again.Initialize(f.params) && !again.IsMet(), "directional memory");
    f.war(0, 2, 4);
    f.r.met.Emit(f.b, f.a);
    check(again.IsMet(), "war before meeting");
}

void peace() {
    Fixture f;
    PlayerIsAtPeace peace(f.q, f.r), delayed(f.q, f.r, 3 * 256 + 255);
    PlayerIsAtPeaceWithAllMajors all(f.q, f.r);
    PlayerIsAtWar war(f.q, f.r);
    check(peace.Initialize(f.params) && delayed.Initialize(f.params) && all.Initialize(f.params) &&
          war.Initialize(f.params) && !peace.IsMet() && all.IsMet() && !war.IsMet(), "initial peace");
    f.game.SetHasMet(0, 1, 19);
    f.r.met.Emit(f.a, f.b);
    check(peace.IsMet() && delayed.IsMet(), "initial date uses last war change");
    f.war(0, 1, 0);
    check(f.r.IsAtWarWith(0, 1) && !f.r.IsAtWarWith(0, -1) &&
          f.r.IsAtWarWithAnyMajorCiv(1), "war index zero");
    f.living[1] = false;
    check(!f.r.IsAtWarWith(0, 1) && all.Test() == Met, "defeated target");
    f.living[1] = true;
    f.r.war.Emit(f.c, f.minor, 2, false);
    check(all.IsMet() && peace.IsMet() && !war.IsMet(), "unrelated war");
    f.r.war.Emit(f.b, f.a, 0, true);
    check(!all.IsMet() && !peace.IsMet() && war.IsMet() && !delayed.IsMet(), "war signal");
    f.war(0, 1, -1);
    f.r.peace.Emit(f.a, f.b);
    check(all.IsMet() && peace.IsMet() && !delayed.IsMet() && !war.IsMet(), "peace signal");
    f.turn += 2;
    f.r.started.Emit(&f.a);
    check(!delayed.IsMet(), "before threshold");
    ++f.turn;
    f.r.started.Emit(&f.b);
    check(!delayed.IsMet(), "wait for context turn");
    f.r.started.Emit(&f.a);
    check(delayed.IsMet(), "minimum turns inclusive");
    f.war(0, 2, 1);
    f.r.war.Emit(f.c, f.a, 1, false);
    check(!all.IsMet() && peace.IsMet() && !war.IsMet(), "distinct context and subject wars");
    f.war(1, 3, 0);
    check(war.Test() == NotMet, "minor opponent");
    f.war(0, 2, -1);
    f.r.met.Emit(f.c, f.a);
    check(all.IsMet(), "contact can refresh all-major peace");
    f.war(0, 1, 1);
    f.r.started.Emit(&f.a);
    check(peace.IsMet() && !delayed.IsMet(), "only positive minimum subscribes to turns");
}

void alliances() {
    Fixture f;
    PlayerHasActiveAllianceOfAtLeastLevel active(f.q, f.r, 2 * 256 + 10);
    PlayerHasManyAlliances many(f.q, f.r), fewer(f.q, f.r, -256, true);
    check(active.Initialize(f.params) && many.Initialize(f.params) && fewer.Initialize(f.params) &&
          !active.IsMet() && !many.IsMet() && !fewer.IsMet(), "owner minimum");
    f.alliance(0, 3, 2);
    f.alliance(0, 2, 0);
    check(f.r.GetNumAlliances(0) == 1, "exclude minors, include type zero");
    f.r.started.Emit(nullptr);
    f.r.started.Emit(&f.b);
    check(!fewer.IsMet(), "no update on subject turn");
    f.r.started.Emit(&f.a);
    check(fewer.IsMet() && !many.IsMet(), "fewer alliances");
    f.diplomacy[1].alliance_points[2] = 10;
    check(active.Test() == NotMet, "level alone insufficient");
    f.alliance(1, 2, 1);
    f.r.allied.Emit(f.a, f.c, 1);
    check(!active.IsMet(), "unrelated alliance");
    f.r.allied.Emit(f.c, f.b, 1);
    f.r.started.Emit(&f.a);
    check(active.IsMet() && many.IsMet() && !fewer.IsMet(), "active alliance and tie");
    f.diplomacy[1].alliance_points[2] = 9;
    f.r.leveled.Emit(f.b, f.c, 3);
    check(!active.IsMet(), "use live points");
    f.diplomacy[1].alliance_points[2] = 20;
    f.r.leveled.Emit(f.c, f.b, 1);
    check(active.IsMet(), "level refresh");
    f.alliance(1, 2, -1);
    f.r.ended.Emit(f.b, f.c, 1);
    check(!active.IsMet(), "ended alliance");
}

void emergency_level() {
    Fixture f;
    congress::Emergency event;
    f.r.emergency = [&](const Object& o) { return o == f.params.context ? &event : nullptr; };
    PlayerAllianceLevelWithPlayer level(f.q, f.r, 3 * 256);
    event.data = {0, 2};
    f.diplomacy[1].alliance_points[2] = 20;
    check(level.Initialize(f.params) && !level.IsMet(), "wrong data kind");
    event.data_type = 1;
    f.r.leveled.Emit(f.b, f.a, 3);
    f.r.leveled.Emit(f.a, f.c, 3);
    check(!level.IsMet() && level.Test() == Met, "ordered pair required");
    f.r.leveled.Emit(f.a, f.b, 1);
    check(level.IsMet(), "second emergency member qualifies without active alliance");
    event.data.pop_back();
    level.OnAllianceLevelIncreased(0, 1, 2);
    check(!level.IsMet(), "roster updated");
}
} // namespace

int main() try {
    culture_bombed();
    neighbors();
    declarations();
    deal_events();
    contact_checks();
    history();
    peace();
    alliances();
    emergency_level();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::CultureBombed
// XP2 test 0x25088a0
void test_0x25088a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25088a0";
}
// XP2 test 0x2378240
void test_0x2378240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2378240";
}
// XP2 test 0x23782a0
void test_0x23782a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23782a0";
}
// XP2 test 0x2378170
void test_0x2378170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2378170";
}
// XP2 test 0x2378180
void test_0x2378180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2378180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAllianceLevelWithPlayer
// XP2 test 0x25b86b0
void test_0x25b86b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b86b0";
}
// XP2 test 0x23b6e60
void test_0x23b6e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b6e60";
}
// XP2 test 0x23b6ec0
void test_0x23b6ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b6ec0";
}
// XP2 test 0x23b6ee0
void test_0x23b6ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b6ee0";
}
// XP2 test 0x23b6ef0
void test_0x23b6ef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b6ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarAndHaveMet
// XP2 test 0x25b9b00
void test_0x25b9b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b9b00";
}
// XP2 test 0x23b7590
void test_0x23b7590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7590";
}
// XP2 test 0x23b7640
void test_0x23b7640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7640";
}
// XP2 test 0x23b7390
void test_0x23b7390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7390";
}
// XP2 test 0x23b73a0
void test_0x23b73a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b73a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarWithNeighbor
// XP2 test 0x25bab70
void test_0x25bab70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25bab70";
}
// XP2 test 0x23b7ce0
void test_0x23b7ce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7ce0";
}
// XP2 test 0x23b7d60
void test_0x23b7d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7d60";
}
// XP2 test 0x23b7b80
void test_0x23b7b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7b80";
}
// XP2 test 0x23b7b90
void test_0x23b7b90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7b90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDealEnacted
// XP2 test 0x2519570
void test_0x2519570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2519570";
}
// XP2 test 0x237d1a0
void test_0x237d1a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237d1a0";
}
// XP2 test 0x237d200
void test_0x237d200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237d200";
}
// XP2 test 0x237d0e0
void test_0x237d0e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237d0e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDeclaredWar
// XP2 test 0x25bdcc0
void test_0x25bdcc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25bdcc0";
}
// XP2 test 0x23b9730
void test_0x23b9730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b9730";
}
// XP2 test 0x23b97b0
void test_0x23b97b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b97b0";
}
// XP2 test 0x23b9420
void test_0x23b9420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b9420";
}
// XP2 test 0x23b9430
void test_0x23b9430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b9430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel
// XP2 test 0x25c0ec0
void test_0x25c0ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c0ec0";
}
// XP2 test 0x23bbbb0
void test_0x23bbbb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bbbb0";
}
// XP2 test 0x23bbc60
void test_0x23bbc60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bbc60";
}
// XP2 test 0x23bbc80
void test_0x23bbc80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bbc80";
}
// XP2 test 0x23bbc90
void test_0x23bbc90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bbc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasManyAlliances
// XP2 test 0x25c6cc0
void test_0x25c6cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c6cc0";
}
// XP2 test 0x23be290
void test_0x23be290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23be290";
}
// XP2 test 0x23be2f0
void test_0x23be2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23be2f0";
}
// XP2 test 0x23be100
void test_0x23be100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23be100";
}
// XP2 test 0x23be110
void test_0x23be110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23be110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasMet
// XP2 test 0x25265a0
void test_0x25265a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25265a0";
}
// XP2 test 0x2383650
void test_0x2383650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2383650";
}
// XP2 test 0x23836b0
void test_0x23836b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23836b0";
}
// XP2 test 0x2383580
void test_0x2383580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2383580";
}
// XP2 test 0x2383590
void test_0x2383590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2383590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtPeace
// XP2 test 0x25c7cf0
void test_0x25c7cf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c7cf0";
}
// XP2 test 0x23be940
void test_0x23be940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23be940";
}
// XP2 test 0x23bea10
void test_0x23bea10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bea10";
}
// XP2 test 0x23be650
void test_0x23be650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23be650";
}
// XP2 test 0x23be660
void test_0x23be660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23be660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors
// XP2 test 0x25c8560
void test_0x25c8560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c8560";
}
// XP2 test 0x23bee00
void test_0x23bee00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bee00";
}
// XP2 test 0x23beeb0
void test_0x23beeb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23beeb0";
}
// XP2 test 0x23bec40
void test_0x23bec40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bec40";
}
// XP2 test 0x23bec50
void test_0x23bec50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bec50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAtWar
// XP2 test 0x25c8db0
void test_0x25c8db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c8db0";
}
// XP2 test 0x23bf1a0
void test_0x23bf1a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bf1a0";
}
// XP2 test 0x23bf220
void test_0x23bf220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bf220";
}
// XP2 test 0x23bf000
void test_0x23bf000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bf000";
}
// XP2 test 0x23bf010
void test_0x23bf010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bf010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsNeighbor
// XP2 test 0x252f510
void test_0x252f510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x252f510";
}
// XP2 test 0x2386530
void test_0x2386530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386530";
}
// XP2 test 0x23865b0
void test_0x23865b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23865b0";
}
// XP2 test 0x2386520
void test_0x2386520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386520";
}
// XP2 test 0x23865d0
void test_0x23865d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23865d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMetXTurnsAgo
// XP2 test 0x2533f40
void test_0x2533f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2533f40";
}
// XP2 test 0x2387c60
void test_0x2387c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2387c60";
}
// XP2 test 0x2387ce0
void test_0x2387ce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2387ce0";
}
// XP2 test 0x2387a70
void test_0x2387a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2387a70";
}
// XP2 test 0x2387a80
void test_0x2387a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2387a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerTurnStarted
// XP2 test 0x2537a10
void test_0x2537a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2537a10";
}
// XP2 test 0x2389370
void test_0x2389370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2389370";
}
// XP2 test 0x23893d0
void test_0x23893d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23893d0";
}
// XP2 test 0x23892b0
void test_0x23892b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23892b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerWithShieldOrOnIt
// XP2 test 0x2538a20
void test_0x2538a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2538a20";
}
// XP2 test 0x23897a0
void test_0x23897a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23897a0";
}
// XP2 test 0x2389820
void test_0x2389820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2389820";
}
// XP2 test 0x23895d0
void test_0x23895d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23895d0";
}
#endif // XP2 scaffold
