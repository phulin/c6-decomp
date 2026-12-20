#include "RequirementFixture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameEffects/Requirements/Treaty.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture {
    GameCore::Game::DiplomaticRelations game{3};
    GameCore::Player::Diplomacy states[3];
    GameCore::Player::Instance players[3];
    PlayerView a{players[0]}, b{players[1]}, c{players[2]};
    const PlayerView* views[3]{&a, &b, &c};
    int turn = 20, grace = 0;
    int majors[3]{0, 1, 2};
    bool alive[3]{true, true, true};
    PlayerSignals signals;
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlayerQueries q{signals,
        [](const Object& o) -> std::optional<int> { if (o) return o->GetInstanceId(); return {}; },
        [this](int id) { return id >= 0 && id < 3 ? views[id] : nullptr; }};
    RelationQueries r{game, turn, majors, [this](int id) { return alive[id]; }};
    Deals::Treaties treaties{game, {}, {}, majors};
    Deals::Context context;
    GameCore::Diplomacy::Deal::Manager manager{context};
    Diplomacy::WarContext war{context};
    Diplomacy::ProposalEffects promises{war};
    TreatySignals events{q, r, manager, promises};

    Fixture() {
        events.grace_period_q8 = [&](const Parameters&) { return grace; };
        context.treaties = &treaties;
        context.turn = turn;
        for (int i : majors) {
            players[i].id = states[i].player = i;
            states[i].borders_closed_turn.fill(-1);
            game.players[i] = &states[i];
        }
    }

    template<class T> void registration(std::string_view name) {
        GameEffects::RequirementSystem system;
        check(name == T::GetTypeName() && events.Register(system, 9, name), "leaf name");
        auto leaf = system.leaf_types.at(9).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "registered leaf type");
    }
};

void registration() {
    Fixture f;
    f.registration<GameEffects::Requirements::Ally>("REQUIREMENT_ALLY");
    f.registration<GameEffects::Requirements::DeclaredFriend>("REQUIREMENT_DECLARED_FRIEND");
    f.registration<GameEffects::Requirements::DefensivePact>("REQUIREMENT_DEFENSIVE_PACT");
    f.registration<GameEffects::Requirements::Delegation>("REQUIREMENT_DELEGATION");
    f.registration<GameEffects::Requirements::DemandReceived>("REQUIREMENT_DEMAND_RECEIVED");
    f.registration<GameEffects::Requirements::Denounced>("REQUIREMENT_DENOUNCED");
    f.registration<GameEffects::Requirements::DenouncedFriend>("REQUIREMENT_DENOUNCED_FRIEND");
    f.registration<GameEffects::Requirements::EspionageIntrusionDetected>("REQUIREMENT_ESPIONAGE_DETECTED");
    f.registration<GameEffects::Requirements::HadFriendlyMeeting>("REQUIREMENT_HAD_FRIENDLY_MEETING");
    f.registration<GameEffects::Requirements::OpenBorders>("REQUIREMENT_OPEN_BORDERS");
    f.registration<GameEffects::Requirements::ResidentEmbassy>("REQUIREMENT_RESIDENT_EMBASSY");
    check(f.events.friendship.Empty() && f.events.delegation.Empty() && f.events.borders_ended.Empty() &&
          f.r.started.Empty() && f.r.met.Empty(), "registration releases subscriptions");
}

void friendships() {
    Fixture f;
    GameEffects::Requirements::Ally ally(f.events);
    GameEffects::Requirements::DeclaredFriend declared(f.events);
    GameEffects::Requirements::DenouncedFriend denounced(f.events);
    GameEffects::Requirements::HadFriendlyMeeting meeting(f.events);
    check(ally.Initialize(f.params) && declared.Initialize(f.params) && denounced.Initialize(f.params) &&
          meeting.Initialize(f.params), "friendship leaves");
    f.game.alliance_types[f.game.index(0,1)] = 2;
    f.game.SetHasDeclaredFriendship(0, 1, true, f.turn);
    f.game.SetHasDeclaredFriendship(0, 2, true, f.turn);
    f.states[1].denounced_turn[2] = 7;
    f.states[0].SetHadFriendlyMeeting(1, true);
    f.r.started.Emit(&f.a);
    f.events.friendship.Emit(f.a, f.c);
    f.r.met.Emit(f.c, f.b);
    check(!ally.IsMet() && !declared.IsMet() && !denounced.IsMet() && !meeting.IsMet(), "unrelated events");
    f.events.friendship.Emit(f.b, f.a);
    f.r.met.Emit(f.c, f.a);
    check(declared.IsMet() && meeting.IsMet() && !ally.IsMet(), "either friendship order, any context meeting");
    f.r.started.Emit(&f.b);
    check(ally.IsMet() && denounced.IsMet(), "subject turn and denounced context friend");
    f.alive[2] = false;
    f.game.SetHasDeclaredFriendship(0, 1, false, f.turn);
    f.r.started.Emit(&f.b);
    check(!declared.IsMet() && !denounced.IsMet(), "dead majors skipped and friendship ended");
    f.views[1] = nullptr;
    check(ally.Test() == GameEffects::RequirementState::NotMet && meeting.Test() == GameEffects::RequirementState::NotMet, "unresolved player");
}

void directed() {
    Fixture f;
    GameEffects::Requirements::Delegation delegation(f.events);
    GameEffects::Requirements::ResidentEmbassy embassy(f.events);
    GameEffects::Requirements::DefensivePact pact(f.events);
    GameEffects::Requirements::Denounced denounced(f.events);
    check(delegation.Initialize(f.params) && embassy.Initialize(f.params) && pact.Initialize(f.params) &&
          denounced.Initialize(f.params), "directed leaves");
    f.states[1].delegation[0] = f.states[1].embassy[0] = true;
    f.states[1].denounced_turn[0] = 8;
    f.game.SetIsInDefensivePact(0, 1, true, f.turn);
    f.events.delegation.Emit(f.a, f.b);
    f.events.embassy.Emit(f.a, f.b);
    f.events.pact.Emit(f.b, f.a);
    f.events.denounced.Emit(f.a, f.b);
    check(!delegation.IsMet() && !embassy.IsMet() && !pact.IsMet() && !denounced.IsMet(), "swapped events");
    f.events.delegation.Emit(f.b, f.a);
    f.events.embassy.Emit(f.b, f.a);
    f.events.pact.Emit(f.a, f.b);
    f.events.denounced.Emit(f.c, f.a);
    check(delegation.IsMet() && embassy.IsMet() && pact.IsMet() && denounced.IsMet(), "denouncement filters recipient only");
    f.states[1].delegation[0] = f.states[1].embassy[0] = false;
    f.states[1].denounced_turn[0] = -1;
    f.game.SetIsInDefensivePact(0, 1, false, f.turn);
    f.events.delegation_ended.Emit(f.b, f.a);
    f.events.embassy_ended.Emit(f.b, f.a);
    f.events.pact_ended.Emit(f.a, f.b);
    f.events.denounce_ended.Emit(f.b, f.a);
    check(!delegation.IsMet() && !embassy.IsMet() && !pact.IsMet() && !denounced.IsMet(), "end events");
}

void borders() {
    Fixture f;
    GameEffects::Requirements::OpenBorders leaf(f.events);
    check(leaf.Initialize(f.params) && !leaf.IsMet() && f.r.started.Empty(), "zero grace skips turns");
    f.grace = 3 * 256 + 1;
    check(leaf.Initialize(f.params) && leaf.GetTurnsSinceOpenBordersEnded(0, 1) == -1, "never opened");
    f.states[0].open_borders_from[1] = 1;
    f.events.borders.Emit(f.b, f.a);
    check(!leaf.IsMet() && leaf.GetTurnsSinceOpenBordersEnded(0, 1) == 0, "open counter, wrong direction");
    f.events.borders.Emit(f.a, f.b);
    check(leaf.IsMet(), "opened to context");
    f.states[0].SetHasOpenBordersFrom(1, false, f.game, f.turn);
    f.turn += 2;
    f.events.borders_ended.Emit(f.a, f.b);
    check(leaf.IsMet() && leaf.GetTurnsSinceOpenBordersEnded(0, 1) == 2, "grace active");
    ++f.turn;
    f.r.started.Emit(&f.b);
    check(leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::NotMet, "context turn required to expire");
    f.r.started.Emit(&f.a);
    check(!leaf.IsMet(), "exclusive upper bound");
    f.game.alliance_types[f.game.index(0,1)] = 2;
    check(leaf.Test() == GameEffects::RequirementState::Met, "alliance fallback");
    f.game.alliance_types[f.game.index(0,1)] = -1;
    f.game.SetPermanentAlliance(0, 1, f.turn);
    check(leaf.Test() == GameEffects::RequirementState::Met, "permanent alliance fallback");
}

void demand() {
    Fixture f;
    GameEffects::Requirements::DemandReceived leaf(f.events);
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "no deals");
    auto other = f.manager.CreateDeal(2, 0);
    other->SetIsDemand(true);
    f.manager.AddDeal(std::move(other));
    auto deal = f.manager.CreateDeal(0, 1);
    auto* active = deal.get();
    f.manager.AddDeal(std::move(deal));
    check(leaf.Test() == GameEffects::RequirementState::NotMet, "unrelated demand and regular deal");
    active->SetIsDemand(true);
    f.events.demand.Emit(f.a, f.b);
    check(!leaf.IsMet(), "wrong direction");
    f.views[1] = nullptr;
    check(leaf.Test() == GameEffects::RequirementState::Met, "test uses interface ids");
    f.views[1] = &f.b;
    f.events.demand.Emit(f.b, f.a);
    check(leaf.IsMet(), "subject demand");
}

void intrusion() {
    Fixture f;
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->triggered = true;
    f.params.definition = def;
    GameEffects::Requirements::EspionageIntrusionDetected leaf(f.events);
    auto& promise = f.states[0].promises[1][0xc298a89c];
    promise.turn = f.turn - 1;
    check(leaf.Initialize(f.params) && leaf.Test() == GameEffects::RequirementState::Met && leaf.GetState() == GameEffects::RequirementState::NotMet, "trigger initialized");
    int pulses = 0;
    leaf.GetOnStateChanged().Subscribe([&](auto*, GameEffects::RequirementState, GameEffects::RequirementState state) {
        check(state == GameEffects::RequirementState::MetOnce && promise.broken && promise.broken_turn == f.turn, "promise before notification");
        ++pulses;
    });
    f.events.spy_detected.Emit(f.b, f.a);
    f.events.spy_detected.Emit(f.a, f.c);
    check(!promise.broken && !pulses, "unrelated spy detection");
    f.events.spy_detected.Emit(f.a, f.b);
    leaf.OnEspionageDetected(f.a, f.b);
    check(pulses == 2, "repeated detection");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::Ally(f.events));
    CheckFreshRequirement(GameEffects::Requirements::DeclaredFriend(f.events));
    CheckFreshRequirement(GameEffects::Requirements::DefensivePact(f.events));
    CheckFreshRequirement(GameEffects::Requirements::Delegation(f.events));
    CheckFreshRequirement(GameEffects::Requirements::DemandReceived(f.events));
    CheckFreshRequirement(GameEffects::Requirements::Denounced(f.events));
    CheckFreshRequirement(GameEffects::Requirements::DenouncedFriend(f.events));
    CheckFreshRequirement(GameEffects::Requirements::EspionageIntrusionDetected(f.events));
    CheckFreshRequirement(GameEffects::Requirements::HadFriendlyMeeting(f.events));
    CheckFreshRequirement(GameEffects::Requirements::OpenBorders(f.events));
    CheckFreshRequirement(GameEffects::Requirements::ResidentEmbassy(f.events));
}

} // namespace

int main() try {
    test_constructors();
    registration();
    friendships();
    directed();
    borders();
    demand();
    intrusion();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
