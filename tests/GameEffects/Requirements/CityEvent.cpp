#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "RequirementFixture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "ConstructionFixture.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Requirements/CityEvent.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"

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
    int turn = 20;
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
    Diplomacy::WarContext war{context};
    Diplomacy::ProposalEffects promises{war};
    Congress::EmergencyStore emergencies;
    GameCore::AI::Diplomatic history;
    GameCore::Player::Religion faith{0};
    GameCore::City::Instance home{{0, 41}, faith}, abroad{{1, 43}, faith};
    CityEventSignals events{q, r, promises, emergencies,
        [this](const Object& o) -> std::optional<const GameCore::City::Instance*> {
            if (!o) return {};
            if (o->GetInstanceId() == 0) return &home;
            if (o->GetInstanceId() == 1) return &abroad;
            return nullptr;
        }};

    Fixture() {
        events.alliance = [](const Object&) { return std::pair{1, 2}; };
        game.sources[1].occupation = &history;
        states[0].alive_majors = {0, 1, 2};
        context.treaties = &treaties;
        context.turn = turn;
        for (int i : majors) {
            players[i].id = states[i].player = i;
            states[i].borders_closed_turn.fill(-1);
            game.players[i] = &states[i];
        }
    }

    template<class T> void registration(std::string_view name) {
        GameEffects::ObjectPool pool;
        GameEffects::Instance effects{pool};
        auto& system = effects.GetRequirementSystem();
        const auto type = GameCore::Utilities::MakeHash(std::string(name).c_str());
        check(name == T::GetTypeName() && events.Register(system, type, name), "leaf name");
        if constexpr (std::is_default_constructible_v<T>) {
            Test::CheckFreshRequirement(T{});
            auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>(std::string(name), type);
            system.AddRequirementDefinition(def);
            auto context = std::make_shared<GameEffects::Objects::ModifierObject>(0);
            auto subject = std::make_shared<GameEffects::Objects::ModifierObject>(1);
            auto leaf = system.GetRequirement(context, subject, def->id);
            check(std::dynamic_pointer_cast<T>(leaf) && leaf->GetState() == GameEffects::NeverMet &&
                  leaf == system.GetRequirement(context, subject, def->id), "cached city history");
        } else {
            auto leaf = system.leaf_types.at(type).create();
            check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "registered event type");
        }
    }
};

void registration() {
    Fixture f;
    f.registration<GameEffects::Requirements::CityOriginalOwner>("REQUIREMENT_CITY_IS_ORIGINAL_OWNER");
    f.registration<GameEffects::Requirements::CityTransferTypeMatches>("REQUIREMENT_CITY_TRANSFER_TYPE_MATCHES");
    f.registration<GameEffects::Requirements::FriendlyCityOccupied>("REQUIREMENT_CITY_OCCUPIED_FRIEND");
    f.registration<GameEffects::Requirements::CityConverted>("REQUIREMENT_CITY_CONVERTED");
    f.registration<GameEffects::Requirements::CityLiberated>("REQUIREMENT_CITY_LIBERATED");
    f.registration<GameEffects::Requirements::CityOccupied>("REQUIREMENT_CITY_OCCUPIED");
    f.registration<GameEffects::Requirements::CityOwnerAllyIsAtWar>("REQUIREMENT_CITY_OWNER_ALLY_AT_WAR");
    f.registration<GameEffects::Requirements::CityRazed>("REQUIREMENT_CITY_RAZED");
    check(f.signals.occupied.Empty() && f.signals.last_occupied.Empty() && f.signals.built.Empty() &&
          f.signals.destroyed.Empty() && f.events.loyalty.Empty() && f.events.razed.Empty() &&
          f.events.liberated.Empty() && f.events.converted.Empty() && f.r.started.Empty() &&
          f.r.war.Empty() && f.r.peace.Empty(), "all handles released");
    GameEffects::RequirementSystem system;
    check(!f.events.Register(system, 1, "UNKNOWN"), "unknown requirement");
}

void test_history() {
    Test::ConstructionFixture f;
    Modifiers::Events::Objects objects{f.cities, f.yields, {}};
    GameEffects::Instance effects{objects.pool};
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->arguments.emplace_back("TransferType", "TRANSFER_TEST");
    f.game.player_to_index[0] = f.game.players[0].id = 0;
    f.game.turn_state(0).valid = true;
    auto& abroad = f.cities.players[0].cities.try_emplace(43, WorkerCityID{0, 43}, f.grants.State(0).religion).first->second;
    abroad.identity.original_owner = 1;
    f.city.identity.original_owner = 0;
    f.city.transfer = GameCore::Utilities::MakeHash("TRANSFER_TEST");
    GameEffects::RequirementParameters params{effects, def, objects.MakeObject(&f.city), objects.MakeObject(&abroad)};
    GameEffects::Requirements::CityOriginalOwner original;
    GameEffects::Requirements::CityTransferTypeMatches matches;
    check(original.Initialize(params) && matches.Initialize(params) &&
          original.Test() == GameEffects::RequirementState::NeverMet && matches.Test() == GameEffects::RequirementState::NeverMet, "subject takes precedence");
    f.cities.players[0].cities.erase(43);
    check(original.Initialize(params) && matches.Initialize(params) &&
          !original.IsMet() && !matches.IsMet(), "stale city blocks fallback");
    params.Subject = std::make_shared<GameEffects::Objects::ModifierObject>(3);
    check(original.Initialize(params) && matches.Initialize(params) &&
          original.Test() == GameEffects::RequirementState::AlwaysMet && matches.Test() == GameEffects::RequirementState::AlwaysMet, "context fallback");
    f.city.key.owner = -1;
    check(original.IsMet() && matches.IsMet(), "frozen state");
    check(original.Initialize(params) && matches.Initialize(params) &&
          !original.IsMet() && !matches.IsMet(), "invalid owner");
    params.Context.reset();
    check(original.Initialize(params) && !original.IsMet(), "missing interfaces");
}

void occupation() {
    Fixture f;
    using enum Simulation::CityTransfer::Step;
    GameEffects::Requirements::CityOccupied owner(f.events), any(f.events);
    GameEffects::Requirements::FriendlyCityOccupied friendly(f.events);
    check(owner.Initialize(f.params) && friendly.Initialize(f.params), "occupation init");
    f.events.only_owners_city = [](const Parameters&) { return false; };
    check(any.Initialize(f.params), "unrestricted init");
    f.history.SetOccupyingOriginalCity(1, true);
    check(any.Test() == GameEffects::RequirementState::NotMet, "ignore self");
    f.history.SetOccupyingOriginalCity(2, true);
    f.game.SetHasDeclaredFriendship(0, 2, true, f.turn);
    f.events.Forward(occupied, f.home, 2);
    f.r.started.Emit(&f.a);
    check(!any.IsMet() && !friendly.IsMet(), "ignore third party and context turn");
    f.events.Forward(occupied, f.abroad, 2);
    f.r.started.Emit(&f.b);
    check(any.IsMet() && !owner.IsMet() && friendly.IsMet(), "friend and unrestricted occupation");
    f.treaties.alive = std::span{f.majors}.first(2);
    check(any.Test() == GameEffects::RequirementState::NotMet, "nonliving original owner");
    f.history.SetOccupyingOriginalCity(0, true);
    f.events.Forward(last_occupied, f.abroad, 2);
    check(!owner.IsMet(), "owner event filter");
    f.events.Forward(last_occupied, f.abroad, 0);
    check(owner.IsMet(), "last city uses same callback");
    f.history.SetOccupyingOriginalCity(0, false);
    f.signals.built.Emit(&f.abroad.key, false);
    check(owner.IsMet(), "subject built ignored");
    f.signals.built.Emit(&f.home.key, true);
    check(!owner.IsMet(), "context built");
    f.history.SetOccupyingOriginalCity(0, true);
    f.events.loyalty.Emit(2, &f.home.key);
    check(!owner.IsMet(), "unrelated loyalty");
    f.events.loyalty.Emit(1, &f.home.key);
    check(owner.IsMet(), "previous subject");
    f.history.SetOccupyingOriginalCity(0, false);
    f.events.Forward(destroying, f.home, 0);
    check(owner.IsMet(), "context destruction ignored");
    f.events.Forward(destroying, f.abroad, 0);
    check(!owner.IsMet(), "subject destruction");
    f.history.SetOccupyingOriginalCity(2, false);
    friendly.OnPlayerTurnStart(&f.b);
    check(!friendly.IsMet(), "friend no longer occupied");
}

void decisions() {
    Fixture f;
    using enum Simulation::CityTransfer::Step;
    GameEffects::Requirements::CityLiberated freed(f.events), any(f.events);
    GameEffects::Requirements::CityRazed burned(f.events), unrestricted(f.events);
    check(freed.Initialize(f.params) && burned.Initialize(f.params), "default decision leaves");
    f.events.only_owners_city = [](const Parameters&) { return false; };
    check(any.Initialize(f.params) && unrestricted.Initialize(f.params), "wide decision leaves");
    f.history.ChangeNumCitiesLiberated(2, 1);
    check(freed.Test() == GameEffects::RequirementState::NotMet && any.Test() == GameEffects::RequirementState::NotMet, "unknown third party");
    f.game.SetHasMet(0, 2, f.turn);
    check(freed.Test() == GameEffects::RequirementState::AlwaysMet && any.Test() == GameEffects::RequirementState::AlwaysMet, "zero owner count scans met players");
    f.events.Forward(liberated, f.home, 2);
    check(!freed.IsMet() && !any.IsMet(), "wrong liberator");
    f.events.Forward(liberated, f.abroad, 1);
    check(!freed.IsMet() && any.IsMet(), "liberated city owner filter");
    f.history.ChangeNumCitiesLiberated(2, -1);
    f.history.ChangeNumCitiesLiberated(0, 1);
    f.events.Forward(liberated, f.home, 1);
    check(freed.GetState() == GameEffects::RequirementState::AlwaysMet && any.Test() == GameEffects::RequirementState::NotMet, "owner shortcut and self not met");
    f.history.ChangeNumCitiesRazed(2, 1);
    check(unrestricted.Test() == GameEffects::RequirementState::NotMet, "raze test always reads owner count");
    f.history.ChangeNumCitiesRazed(0, 1);
    f.events.Forward(razed, f.home, 0);
    check(!burned.IsMet() && !unrestricted.IsMet(), "wrong razer");
    f.events.Forward(razed, f.abroad, 2);
    check(!burned.IsMet() && unrestricted.IsMet(), "previous owner filter");
    f.events.Forward(razed, f.abroad, 0);
    check(burned.GetState() == GameEffects::RequirementState::AlwaysMet, "positive raze count");
}

void alliances() {
    Fixture f;
    GameEffects::Requirements::CityOwnerAllyIsAtWar ally(f.events);
    check(ally.Initialize(f.params) && !ally.IsMet(), "ally starts at peace");
    f.game.war_types[f.game.index(2,0)] = 1;
    f.r.war.Emit(f.a, f.b, 1, false);
    check(!ally.IsMet() && ally.Test() == GameEffects::RequirementState::Met, "ignore unrelated declaration");
    f.r.war.Emit(f.a, f.c, 1, false);
    check(ally.IsMet(), "ally defending");
    f.game.war_types[f.game.index(2,0)] = -1;
    f.r.peace.Emit(f.c, f.a);
    check(!ally.IsMet(), "ally makes peace");
    f.events.alliance = [](const Object&) { return std::pair{2, 1}; };
    f.game.war_types[f.game.index(2,0)] = 1;
    check(ally.Initialize(f.params) && ally.IsMet(), "reverse pair");
    f.params.subject = f.params.context;
    GameEffects::Requirements::CityOwnerAllyIsAtWar outsider(f.events);
    check(!outsider.Initialize(f.params), "unrelated city");
    f.events.alliance = {};
    check(!outsider.Initialize(f.params), "missing alliance");
}

void conversion() {
    Fixture f;
    GameEffects::Requirements::CityConverted leaf(f.events);
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "initial conversion");
    constexpr auto type = 0xef5ea8c1u;
    auto& record = f.states[0].promises[1][type];
    record.turn = f.turn - 1;
    bool called = false;
    auto disconnect = f.events.converted.Subscribe(
        [&](const PlayerView& actor, const PlayerView& recipient, const WorkerCityID& key) {
            check(&actor == &f.b && &recipient == &f.a && key == f.home.key &&
                  f.war.players[0].HasCityConvertedBy(1) && !record.broken &&
                  f.states[0].incursions.empty(), "signal after flag, before incursion and promise");
            called = true;
        });
    auto& emergency = f.emergencies.entries.emplace_back();
    emergency.members = {0};
    emergency.data_type = 0;
    emergency.data = {f.home.key.id};
    f.events.SetHasCityConvertedBy(0, 1, true, f.home.key);
    disconnect();
    check(called && !leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::Met && record.broken &&
          record.broken_turn == f.turn && f.states[0].GetIncursionsSince(1, type, f.turn - 1) == 1,
          "same-city emergency suppresses invalidation only");
    emergency.data = {f.home.key.id + 1, f.home.key.id};
    f.events.converted.Emit(f.c, f.a, f.home.key);
    f.events.converted.Emit(f.b, f.a, f.abroad.key);
    check(!leaf.IsMet(), "wrong actor or city");
    f.game.war_types[f.game.index(1, 0)] = 1;
    f.events.converted.Emit(f.b, f.a, f.home.key);
    check(!leaf.IsMet(), "war suppresses refresh");
    f.game.war_types[f.game.index(1, 0)] = -1;
    f.events.converted.Emit(f.b, f.a, f.home.key);
    check(leaf.IsMet(), "only first emergency datum compared");
    f.events.SetHasCityConvertedBy(0, 1, false, f.home.key);
    check(!leaf.IsMet() && !f.war.players[0].HasCityConvertedBy(1) &&
          f.states[0].GetIncursionsSince(1, type, -1) == 1, "clearing still signals without incursion");
    emergency.data_type = 1;
    emergency.data = {f.home.key.id};
    f.events.SetHasCityConvertedBy(0, 1, true, f.home.key);
    check(leaf.IsMet(), "other emergency data kind");
    f.views[1] = nullptr;
    check(leaf.Test() == GameEffects::RequirementState::NotMet, "unresolved subject");
}

void release_listeners() {
    Fixture f;
    std::unique_ptr<GameEffects::Requirements::SimpleRequirement> leaf = std::make_unique<GameEffects::Requirements::CityOccupied>(f.events);
    check(leaf->Initialize(f.params) && !f.signals.occupied.Empty() &&
          !f.signals.last_occupied.Empty() && !f.signals.built.Empty() &&
          !f.signals.destroyed.Empty() && !f.events.loyalty.Empty(), "occupation listeners bound");
    leaf.reset();
    check(f.signals.occupied.Empty() && f.signals.last_occupied.Empty() &&
          f.signals.built.Empty() && f.signals.destroyed.Empty() && f.events.loyalty.Empty(),
          "virtual delete drops every occupation listener");

    auto converted = std::make_shared<GameEffects::Requirements::CityConverted>(f.events);
    check(converted->Initialize(f.params) && !f.events.converted.Empty(), "conversion bound");
    converted.reset();
    check(f.events.converted.Empty(), "shared release drops conversion listener");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::FriendlyCityOccupied(f.events));
    CheckFreshRequirement(GameEffects::Requirements::CityConverted(f.events));
    CheckFreshRequirement(GameEffects::Requirements::CityLiberated(f.events));
    CheckFreshRequirement(GameEffects::Requirements::CityOccupied(f.events));
    CheckFreshRequirement(GameEffects::Requirements::CityOwnerAllyIsAtWar(f.events));
    CheckFreshRequirement(GameEffects::Requirements::CityRazed(f.events));
}

} // namespace

int main() {
    try {
        test_constructors();
        release_listeners();
        registration();
        test_history();
        occupation();
        decisions();
        alliances();
        conversion();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
