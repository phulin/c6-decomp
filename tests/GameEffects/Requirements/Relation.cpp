#include "RequirementFixture.hpp"
#include "GameCore/Diplomacy/Deal/Item/TermSetup.hpp"
#include "EnvoyRequirementFixture.hpp"
#include "GameEffects/Requirements/Relation.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;
using Int = std::int32_t;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture {
    GameCore::Game::DiplomaticRelations game{4};
    GameCore::Player::Diplomacy diplomacy[4];
    GameCore::Player::Instance players[4];
    PlayerView a{players[0]}, b{players[1]}, c{players[2]}, minor{players[3]};
    const PlayerView* views[4]{&a, &b, &c, &minor};
    Int turn = 19;
    Int majors[3]{0, 1, 2};
    bool living[4]{true, true, true, true};
    PlayerSignals signals;
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlayerQueries q{signals,
        [](const Object& o) -> std::optional<Int> {
            if (o) return o->GetInstanceId();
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
    Deals::Treaties terms{game, {}, {}, all};
    Deals::Context deals;
    Diplomacy::WarContext wars{deals};
    Congress::EmergencyStore emergencies;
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
        GameEffects::Requirements::CultureBombed rule(f.q, f.r);
        check(rule.Initialize(f.params) && !rule.IsMet() && !signal.Empty(),
              "subject must have taken tiles from context");
        check(rule.OnInitialize(f.params), "replace the acquisition subscription");
        attacker.ChangeNumTilesCultureBombed(0, 1);
        signal.Emit(0, {1,2}, {3,4}, 1, 0, 1);
        signal.Emit(1, {1,2}, {3,4}, 0, 0, 2);
        check(rule.Test() == GameEffects::RequirementState::AlwaysMet && !rule.IsMet(), "ignore reversed pair and unrelated victim");
        signal.Emit(1, {1,2}, {3,4}, 3, 2, 0);
        check(rule.GetState() == GameEffects::RequirementState::AlwaysMet, "signal forwards first and last arguments");
        attacker.ChangeNumTilesCultureBombed(0, -2);
        rule.OnCultureBombed(1, 0);
        check(rule.GetState() == GameEffects::RequirementState::NotMet && rule.Test() == GameEffects::RequirementState::NotMet, "signed counter must be positive");
        attacker.ChangeNumTilesCultureBombed(0, 2);
        f.views[0] = nullptr;
        rule.OnCultureBombed(1, 0);
        check(!rule.IsMet() && rule.Test() == GameEffects::RequirementState::AlwaysMet, "test needs context ID, event needs live context");
        f.views[0] = &f.a;
        f.views[1] = nullptr;
        check(rule.Test() == GameEffects::RequirementState::NotMet, "missing subject");
        f.views[1] = &f.b;
        f.params.context.reset();
        check(rule.Initialize(f.params) && rule.Test() == GameEffects::RequirementState::NotMet, "missing context interface");
        f.params.context = f.params.subject;
        f.params.subject.reset();
        check(rule.Initialize(f.params) && rule.Test() == GameEffects::RequirementState::NotMet, "missing subject interface");
    }
    check(signal.Empty(), "release subscriptions at destruction");
}

void neighbors() {
    WarFixture f;
    GameEffects::Requirements::PlayerIsNeighbor near(f.q, f.data);
    GameEffects::Requirements::PlayerAtWarWithNeighbor neighbor_war(f.q, f.data);
    check(near.Initialize(f.params) && !near.IsMet() && neighbor_war.Initialize(f.params) &&
          !neighbor_war.IsMet(), "no cities or wars");
    WorkerCityID a{0, 0}, b{1, 1}, c{2, 2};
    f.wars.adjacent_cities = 0;
    f.signals.built.Emit(&c, true);
    check(!near.IsMet() && near.Test() == GameEffects::RequirementState::Met, "unrelated founder");
    f.signals.built.Emit(&a, false);
    check(near.IsMet(), "context founder");
    f.wars.adjacent_cities = 1;
    f.signals.destroyed.Emit(&b);
    check(!near.IsMet(), "subject loses city");
    f.wars.adjacent_cities = 0;
    near.OnCityChanged(a);
    check(near.IsMet(), "owner match");
    f.war(1, 3, 0);
    check(neighbor_war.Test() == GameEffects::RequirementState::NotMet, "minor war excluded");
    f.war(1, 2, 0);
    f.r.war.Emit(f.a, f.c, 0, true);
    check(!neighbor_war.IsMet() && neighbor_war.Test() == GameEffects::RequirementState::Met, "war ignores nonsubject event");
    f.r.war.Emit(f.c, f.b, 0, false);
    check(neighbor_war.IsMet(), "subject on either side");
    f.wars.adjacent_cities = 1;
    check(neighbor_war.Test() == GameEffects::RequirementState::NotMet, "distant major");
    f.wars.adjacent_cities = 0;
    f.game.SetJointWarTarget(1, 0, 2, f.turn);
    check(f.data.IsFightingJointWarAgainst(1, 2) == 0 && neighbor_war.Test() == GameEffects::RequirementState::NotMet,
          "context is joint participant");
    f.game.SetJointWarTarget(1, 3, 2, f.turn);
    check(f.data.IsFightingJointWarAgainst(1, 2) == 3 && neighbor_war.Test() == GameEffects::RequirementState::Met,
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
    namespace war = Diplomacy::War;
    GameEffects::Requirements::PlayerDeclaredWar any(f.q, f.data, {false, false, "FORMAL_WAR"});
    GameEffects::Requirements::PlayerDeclaredWar surprise(f.q, f.data, {true, true, "SURPRISE_WAR"});
    GameEffects::Requirements::PlayerDeclaredWar joint(f.q, f.data, {false, false, "JOINT_WAR"});
    check(any.Initialize(f.params) && surprise.Initialize(f.params) && joint.Initialize(f.params) &&
          !any.IsMet() && !surprise.IsMet() && !joint.IsMet(), "no declarations");
    f.declare(2, 1, war::surprise);
    f.r.war.Emit(f.c, f.b, war::surprise, false);
    check(!any.IsMet() && any.Test() == GameEffects::RequirementState::NotMet, "defender did not declare");
    f.declare(1, 2, war::surprise);
    f.r.war.Emit(f.b, f.c, war::surprise, false);
    check(any.IsMet() && !surprise.IsMet() && !joint.IsMet(), "unknown type is any and contact required");
    f.game.SetHasMet(0, 1, f.turn);
    auto& e = f.emergencies.entries.emplace_back();
    e.target = 2;
    e.members = {0, 1};
    surprise.OnWarDeclared(f.b, f.c, war::surprise);
    check(!surprise.IsMet() && surprise.Test() == GameEffects::RequirementState::Met, "common emergency suppresses event only");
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
    check(!surprise.IsMet() && !any.IsMet() && any.Test() == GameEffects::RequirementState::Met, "one test restricted to peace opponent");
    any.OnPeaceDeclared(f.b, f.minor);
    check(any.IsMet(), "peace with subject first");
    f.declare(1, 3, -1);
    f.declare(2, 1, war::joint);
    check(!f.data.IsFightingAnyJointWarWith(0, 1) && joint.Test() == GameEffects::RequirementState::NotMet, "joint partner missing");
    f.game.SetJointWarTarget(0, 1, 3, f.turn);
    check(f.data.IsFightingAnyJointWarWith(0, 1) && joint.Test() == GameEffects::RequirementState::Met,
          "joint target need not match, subject need not start");
    f.declare(2, 1, -1);
    f.declare(1, 0, war::joint);
    check(joint.Test() == GameEffects::RequirementState::NotMet, "observer cannot be the joint target under test");
    f.params.context = f.params.subject;
    check(any.Initialize(f.params) && any.Test() == GameEffects::RequirementState::NeverMet, "self is permanently excluded");
}

void deal_events() {
    Fixture f;
    auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    definition->triggered = true;
    f.params.definition = definition;
    GameEffects::Requirements::PlayerDealEnacted enacted(f.q, f.r);
    GameEffects::Requirements::PlayerTurnStarted start(f.q, f.r);
    GameEffects::Requirements::PlayerWithShieldOrOnIt shield(f.q, f.r, 10 * 256 - 1), high(f.q, f.r, 10 * 256);
    check(enacted.GetTypeName() == "REQUIREMENT_PLAYER_DEAL_ENACTED" &&
          start.GetTypeName() == "REQUIREMENT_PLAYER_TURN_STARTED" &&
          shield.GetTypeName() == "REQUIREMENT_PLAYER_WITH_SHIELD_OR_ON_IT", "trigger names");
    check(enacted.Initialize(f.params) && start.Initialize(f.params) &&
          shield.Initialize(f.params) && high.Initialize(f.params) &&
          enacted.GetState() == GameEffects::RequirementState::NotMet && start.GetState() == GameEffects::RequirementState::NotMet && shield.GetState() == GameEffects::RequirementState::NotMet &&
          enacted.Test() == GameEffects::RequirementState::Met && start.Test() == GameEffects::RequirementState::Met && shield.Test() == GameEffects::RequirementState::Met, "trigger initialization");
    int deals_seen = 0, starts = 0, shield_starts = 0;
    auto watch = [](GameEffects::Requirements::SimpleRequirement& leaf, int& count) {
        leaf.GetOnStateChanged().Subscribe([&count](auto*, GameEffects::RequirementState, GameEffects::RequirementState next) {
            check(next == GameEffects::RequirementState::MetOnce, "trigger pulse");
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

    Deals::Context game;
    GameCore::Diplomacy::Deal::Instance terms{game, 0, 1};
    game.enacted = [&](Int a, Int b, const GameCore::Diplomacy::Deal::Instance& d) { f.r.deal_enacted.Emit(a, b, d); };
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
    DealTermSetup::AppendAgreement(terms, 1, 0, 5, GameCore::Diplomacy::Deal::Item::Agreements::peace);
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(terms, 0, 1, 0, 50);
    game.enacted(1, 0, terms);
    check(incursions.empty(), "peace itself does not contribute value");
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(terms, 1, 0, 0, 0);
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(terms, 1, 0, 1, 900);
    game.enacted(0, 2, terms);
    check(incursions.empty(), "subject not a participant");
    game.enacted(2, 1, terms);
    check(incursions == std::vector<Int>{19} && shield_starts == 2,
          "observer need not participate, fixed ten once, strict threshold");
    ++f.turn;
    shield.OnDealEnacted(1, 0, terms);
    check(incursions == std::vector<Int>{19, 20}, "live turn");
    terms.ClearItemsByType(1, 0, GameCore::Diplomacy::Deal::Item::Agreements::type, GameCore::Diplomacy::Deal::Item::Agreements::peace);
    game.enacted(1, 0, terms);
    check(incursions.size() == 2, "no peace");
    terms.ClearItems();
    DealTermSetup::AppendAgreement(terms, 0, 1, 5, GameCore::Diplomacy::Deal::Item::Agreements::peace);
    GameEffects::Requirements::PlayerWithShieldOrOnIt negative(f.q, f.r, -1);
    f.params.context = std::make_shared<ModifierObject>(0);
    check(negative.Initialize(f.params), "negative limit");
    game.enacted(0, 1, terms);
    check(incursions.size() == 3, "peace and zero value pass a negative whole threshold");
}

void contact_checks() {
    Fixture f;
    GameEffects::Requirements::PlayerHasMet met(f.q, f.r);
    GameEffects::Requirements::PlayerMetXTurnsAgo old(f.q, f.r), immediate(f.q, f.r, 255);
    check(met.Initialize(f.params) && old.Initialize(f.params) && immediate.Initialize(f.params) &&
          met.Test() == GameEffects::RequirementState::NotMet && old.Test() == GameEffects::RequirementState::NotMet, "unmet");
    f.r.started.Emit(&f.a);
    f.game.SetHasMet(0, 1, 10);
    f.r.met.Emit(f.a, f.c);
    check(!met.IsMet() && !immediate.IsMet(), "both players required");
    GameCore::Player::Instance twin;
    twin.id = 1;
    PlayerView copy{twin};
    f.r.met.Emit(f.a, copy);
    check(!met.IsMet(), "meeting checks identity");
    f.r.met.Emit(f.b, f.a);
    check(met.GetState() == GameEffects::RequirementState::AlwaysMet && immediate.GetState() == GameEffects::RequirementState::AlwaysMet &&
          old.GetState() == GameEffects::RequirementState::NotMet, "reverse order and whole turns");
    ++f.turn;
    f.r.started.Emit(&f.b);
    check(!old.IsMet(), "subject turn ignored");
    f.r.started.Emit(&f.a);
    check(old.GetState() == GameEffects::RequirementState::AlwaysMet, "default ten turns inclusive");
    f.params.subject.reset();
    check(met.Initialize(f.params) && old.Initialize(f.params) && !met.IsMet() && !old.IsMet(),
          "missing subject interface");
}

void test_history() {
    Fixture f;
    GameEffects::Requirements::PlayerAtWarAndHaveMet seen(f.q, f.r);
    f.war(1, 2, 5);
    check(seen.Initialize(f.params) && seen.Test() == GameEffects::RequirementState::NotMet && f.r.met_at_war.empty(),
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
    check(seen.GetState() == GameEffects::RequirementState::AlwaysMet && f.r.met_at_war.contains({0,1}),
          "meeting followed by war with third major");
    f.war(1, 2, -1);
    f.r.peace.Emit(f.b, f.c);
    GameEffects::Requirements::PlayerAtWarAndHaveMet again(f.q, f.r);
    check(seen.Test() == GameEffects::RequirementState::AlwaysMet && again.Initialize(f.params) && again.IsMet(), "shared memory");
    std::swap(f.params.subject, f.params.context);
    check(again.Initialize(f.params) && !again.IsMet(), "directional memory");
    f.war(0, 2, 4);
    f.r.met.Emit(f.b, f.a);
    check(again.IsMet(), "war before meeting");
}

void peace() {
    Fixture f;
    Influence::EnvoyOrders orders(f.game);
    orders.alive = {0, 1, 2, 3};
    auto live = std::make_unique<Test::EnvoyRequirementFixture>(orders);
    auto params = live->parameters(0, 1);
    live->processor.turn = f.turn;
    GameEffects::Requirements::PlayerIsAtPeace peace, delayed;
    check(peace.Initialize(params), "default peace requirement");
    params.Definition->EditArguments().emplace_back("Min Turns", "3.99609375");
    GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors all(f.q, f.r);
    GameEffects::Requirements::PlayerIsAtWar war(f.q, f.r);
    check(delayed.Initialize(params) && all.Initialize(f.params) &&
          war.Initialize(f.params) && !peace.IsMet() && all.IsMet() && !war.IsMet(), "initial peace");
    f.game.SetHasMet(0, 1, 19);
    f.r.met.Emit(f.a, f.b);
    live->signals.players_met.Emit(0, 1);
    check(peace.IsMet() && delayed.IsMet(), "initial date uses last war change");
    f.war(0, 1, 0);
    check(f.r.IsAtWarWith(0, 1) && !f.r.IsAtWarWith(0, -1) &&
          f.r.IsAtWarWithAnyMajorCiv(1), "war index zero");
    f.living[1] = false;
    check(!f.r.IsAtWarWith(0, 1) && all.Test() == GameEffects::RequirementState::Met, "defeated target");
    f.living[1] = true;
    f.r.war.Emit(f.c, f.minor, 2, false);
    live->signals.war_declared.Emit(2, 3, 2, false);
    check(all.IsMet() && peace.IsMet() && !war.IsMet(), "unrelated war");
    f.r.war.Emit(f.b, f.a, 0, true);
    live->signals.war_declared.Emit(1, 0, 0, true);
    check(!all.IsMet() && !peace.IsMet() && war.IsMet() && !delayed.IsMet(), "war signal");
    f.war(0, 1, -1);
    f.r.peace.Emit(f.a, f.b);
    live->signals.peace_declared.Emit(0, 1);
    check(all.IsMet() && peace.IsMet() && !delayed.IsMet() && !war.IsMet(), "peace signal");
    f.turn += 2;
    live->processor.turn = f.turn;
    live->signals.player_turn_start.Emit(0);
    check(!delayed.IsMet(), "before threshold");
    ++f.turn;
    live->processor.turn = f.turn;
    live->signals.player_turn_start.Emit(1);
    check(!delayed.IsMet(), "wait for context turn");
    live->signals.player_turn_start.Emit(0);
    check(delayed.IsMet(), "minimum turns inclusive");
    f.war(0, 2, 1);
    f.r.war.Emit(f.c, f.a, 1, false);
    live->signals.war_declared.Emit(2, 0, 1, false);
    check(!all.IsMet() && peace.IsMet() && !war.IsMet(), "distinct context and subject wars");
    f.war(1, 3, 0);
    check(war.Test() == GameEffects::RequirementState::NotMet, "minor opponent");
    f.war(0, 2, -1);
    f.r.met.Emit(f.c, f.a);
    check(all.IsMet(), "contact can refresh all-major peace");
    f.war(0, 1, 1);
    live->signals.player_turn_start.Emit(0);
    check(peace.IsMet() && !delayed.IsMet(), "only positive minimum subscribes to turns");
}

void alliances() {
    Fixture f;
    GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel active(f.q, f.r, 2 * 256 + 10);
    GameEffects::Requirements::PlayerHasManyAlliances many(f.q, f.r), fewer(f.q, f.r, -256, true);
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
    check(active.Test() == GameEffects::RequirementState::NotMet, "level alone insufficient");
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
    GameCore::Emergency::Instance event;
    f.r.emergency = [&](const Object& o) { return o == f.params.context ? &event : nullptr; };
    GameEffects::Requirements::PlayerAllianceLevelWithPlayer level(f.q, f.r, 3 * 256);
    event.data = {0, 2};
    f.diplomacy[1].alliance_points[2] = 20;
    check(level.Initialize(f.params) && !level.IsMet(), "wrong data kind");
    event.data_type = 1;
    f.r.leveled.Emit(f.b, f.a, 3);
    f.r.leveled.Emit(f.a, f.c, 3);
    check(!level.IsMet() && level.Test() == GameEffects::RequirementState::Met, "ordered pair required");
    f.r.leveled.Emit(f.a, f.b, 1);
    check(level.IsMet(), "second emergency member qualifies without active alliance");
    event.data.pop_back();
    level.OnAllianceLevelIncreased(0, 1, 2);
    check(!level.IsMet(), "roster updated");
}

void test_constructors() {
    WarFixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::CultureBombed(f.q, f.r));
    CheckFreshRequirement(GameEffects::Requirements::PlayerDealEnacted(f.q, f.r));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasMet(f.q, f.r));
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsNeighbor(f.q, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerMetXTurnsAgo(f.q, f.r));
    CheckFreshRequirement(GameEffects::Requirements::PlayerTurnStarted(f.q, f.r));
    CheckFreshRequirement(GameEffects::Requirements::PlayerWithShieldOrOnIt(f.q, f.r));
    CheckFreshRequirement(GameEffects::Requirements::PlayerAllianceLevelWithPlayer(f.q, f.r));
    CheckFreshRequirement(GameEffects::Requirements::PlayerAtWarAndHaveMet(f.q, f.r));
    CheckFreshRequirement(GameEffects::Requirements::PlayerAtWarWithNeighbor(f.q, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerDeclaredWar(f.q, f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel(f.q, f.r));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasManyAlliances(f.q, f.r));
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsAtPeace());
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors(f.q, f.r));
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsAtWar(f.q, f.r));
}

} // namespace

int main() try {
    test_constructors();
    culture_bombed();
    neighbors();
    declarations();
    deal_events();
    contact_checks();
    test_history();
    peace();
    alliances();
    emergency_level();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
