#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/CivicCompletedMomentDispatcher.hpp"
#include "GameCore/Game/History/DiplomaticVPChanged.hpp"
#include "GameCore/Game/History/EmergencyEndedMomentDispatcher.hpp"
#include "GameCore/Game/History/GameEraChangedMomentDispatcher.hpp"
#include "GameCore/Game/History/TechCompletedMomentDispatcher.hpp"
#include "GameCore/Game/History/WorldCongressResolutionBidSuccessful.hpp"
#include "GameCore/Game/History/OnFindNewContinent/Functions.hpp"
#include "GameCore/Game/History/OnFindWonder/Functions.hpp"
#include "GameCore/Game/History/OnImprovementDestroyedByUnit/Functions.hpp"
#include "GameCore/Game/History/OnPantheonFounded/Functions.hpp"
#include "GameCore/Game/History/OnPlayerGaveInfluenceToken/Functions.hpp"
#include "GameCore/Game/History/OnPlayerLevyMilitary/Functions.hpp"
#include "GameCore/Game/History/OnPlayersMet/Functions.hpp"
#include "GameCore/Game/History/OnPlotTriggerGoodyHut/Functions.hpp"
#include "GameCore/Game/History/OnUnitTriggerGoodyHut/Functions.hpp"
#include "GameCore/Game/History/OnWarDeclared/Functions.hpp"
#include "GameCore/Game/History/OnWorldCircumnavigated/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/CityID.hpp"

#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::History;
namespace init = Simulation::Initialization;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras ages{game, people, techs, culture, scores};
    GameCore::Game::Capabilities::Manager caps;
    VariantKeys keys;
    TrainingDistricts districts{map, {}};
    TeleportOperations::World lookup{world, districts};
    GameCore::Game::DiplomaticRelations relations{5};
    GameCore::Player::Diplomacy players[5];
    Requirements::RelationQueries queries{relations, processor.turn, {},
        [this](Id id) { return processor.players.at(id).alive; }};
    GameCore::Game::History::Manager history{ages, lookup, queries};
    const std::vector<GameCore::Game::History::Moment>& list = history.GetMomentList();
    GameCore::Game::Signals& signals = game.GetSignals();
    PlotYield::DistrictState center{0, true};
    Fixture() {
        config.eras = {{1001, 1}, {1002, 0}, {1003, 2}, {1004, 1}};
        config.start_era = 1002;
        game.allocation = {2, 1, 0, 3, 4};
        for (Id id : game.allocation) {
            game.players[id].id = id;
            config.slots[id].level = id == 4 ? Contact::minor : init::major;
            processor.players[id].valid = processor.players[id].alive = true;
            players[id].player = id;
            relations.players[id] = &players[id];
        }
        game.InitializeLists();
        processor.turn = 12;
        ages.Reset();
        people.current_era = 0;
        caps.Initialize(Capabilities::Rules{{capability, subscription_capability}});
        game.capability_manager = &caps;
        gameplay.Initialize(1717);
        map_rng.Initialize(9191);
        city.name = "North";
    }
    void verify_rng() const {
        check(gameplay.calls == 0 && gameplay.seed == 1717 && map_rng.calls == 0 &&
              map_rng.seed == 9191, "history consumed randomness");
    }
    void define(std::initializer_list<Hash> types) {
        for (auto type : types) history.definitions[type].era_score = 1;
    }
    const GameCore::Map::IInstance::Plot* set_city(PlotCoord where, Id owner, Hash id) {
        const auto* point = map.GetPlot(where);
        auto& tile = yields.plots.at(point->index);
        tile.owner = owner;
        tile.city_id = id;
        tile.district = &center;
        return point;
    }
};

namespace listener_signatures {
using namespace GameCore;

template<class Signature, class Slot = Signature>
void function_slot(GameCore::Game::History::Manager& manager) {
    Message::Signal<Signature> signal;
    GameCore::Game::History::ArtifactExtracted dispatcher{manager};
    std::function<Slot> slot = [](const auto&...) {};
    dispatcher.Listen(signal, slot);
    check(signal.GetSubscriptionCount() == 1, "function subscription");
    dispatcher.Shutdown();
    check(signal.GetSubscriptionCount() == 0, "function shutdown");
}

template<class Signature>
void closure(GameCore::Game::History::Manager& manager) {
    Message::Signal<Signature> signal;
    std::weak_ptr<int> captured;
    {
        GameCore::Game::History::ArtifactExtracted dispatcher{manager};
        auto state = std::make_shared<int>(0);
        captured = state;
        dispatcher.Listen(signal, [state = std::move(state)](const auto&...) { ++*state; });
        check(signal.GetSubscriptionCount() == 1 && !captured.expired(), "closure subscription");
    }
    check(signal.GetSubscriptionCount() == 0 && captured.expired(), "closure destruction");
}

void all(GameCore::Game::History::Manager& manager) {
    function_slot<void(GameCore::Unit::Instance*, HeroClassTypes)>(manager);
    function_slot<void(PlayerTypes, ResourceTypes)>(manager);
    function_slot<void(PlayerTypes, ReligionTypes, BeliefTypes)>(manager);
    function_slot<void(const GameCore::City::Instance*, int)>(manager);
    function_slot<void(const GameCore::City::Instance*, ResourceTypes)>(manager);
    function_slot<void(const GameCore::City::Instance*, PlayerTypes, CityTransferTypes)>(manager);
    function_slot<void(GameCore::Player::Instance*, CivicTypes)>(manager);
    function_slot<void(GameCore::Player::CityID, CoastalLowlandTypes)>(manager);
    function_slot<void(PlayerTypes, int, bool)>(manager);
    function_slot<void(PlayerTypes, const GameCore::City::Instance*)>(manager);
    function_slot<void(PlayerTypes, EmergencyTypes, int)>(manager);
    function_slot<void(EraTypes, EraTypes)>(manager);
    function_slot<void(const GameCore::Governor::Instance*, GovernorPromotionTypes)>(manager);
    function_slot<void(const GameCore::Governor::Instance*)>(manager);
    function_slot<void(PlayerTypes, ReligionTypes)>(manager);
    function_slot<void(PlayerTypes, GameCore::PlotCoord)>(manager);
    function_slot<void(RandomEventTypes)>(manager);
    function_slot<void(PlayerTypes, NamedRiverTypes, RandomEventTypes)>(manager);
    function_slot<void(GameCore::Player::Instance*, TechTypes)>(manager);
    function_slot<void(const GameCore::City::Instance&, PlayerTypes, bool)>(manager);
    function_slot<void(const GameCore::Unit::Instance*)>(manager);
    function_slot<void(GameCore::Congress::Manager&, const GameCore::Congress::Resolution&, PlayerTypes)>(manager);
    function_slot<void(GameCore::Congress::Manager&, const GameCore::Congress::Resolution&)>(manager);
    function_slot<void(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GreatWorkTypes),
                  void(const GameCore::Unit::Instance*, const GameCore::Map::Plot::Instance*, GreatWorkTypes)>(manager);
    function_slot<void(GameCore::City::Instance*, bool),
                  void(const GameCore::City::Instance*, bool)>(manager);
    function_slot<void(GameCore::City::Instance*, ReligionTypes, ReligionTypes),
                  void(const GameCore::City::Instance*, ReligionTypes, ReligionTypes)>(manager);
    function_slot<void(GameCore::Unit::Instance*, const GameCore::City::Instance*),
                  void(const GameCore::Unit::Instance*, const GameCore::City::Instance*)>(manager);
    function_slot<void(GameCore::Unit::Instance*, const GameCore::PlotCoord&, int, RockBandResultTypes),
                  void(const GameCore::Unit::Instance*, const GameCore::PlotCoord&, int, RockBandResultTypes)>(manager);
    closure<void(GameCore::City::Instance*, BuildingTypes, int, bool)>(manager);
    closure<void(const GameCore::Combat::Results&)>(manager);
    closure<void(GameCore::District::Instance*, bool)>(manager);
    closure<void(GameCore::Player::Instance*, GovernmentTypes)>(manager);
    closure<void(GameCore::Map::Plot::Instance*, const ImprovementInitializationParameters&)>(manager);
    closure<void(GameCore::City::Instance*, ProjectTypes)>(manager);
    closure<void(const GameCore::PlotCoord&, RouteTypes, PlayerTypes)>(manager);
    closure<void(const GameCore::Unit::Instance*, int)>(manager);
}
} // namespace listener_signatures

void dispatcher_listeners() {
    Fixture f;
    listener_signatures::all(f.history);
    using GameCore::Message::Signal;
    using GameCore::City::Instance;
    Signal<void(Instance*, bool)> built;
    Signal<void(GameCore::RandomEventTypes)> event;
    std::vector<int> calls;
    auto unrelated = built.Subscribe([&](Instance*, bool) { calls.push_back(-1); });
    {
        GameCore::Game::History::ArtifactExtracted dispatcher{f.history};
        std::function<void(const Instance*, bool)> slot = [&](const Instance* city, bool transfer) {
            check(city == &f.city && transfer, "const adaptation preserves arguments");
            calls.push_back(1);
        };
        dispatcher.Listen(built, slot);
        slot = {};
        dispatcher.Listen(event, [&](GameCore::RandomEventTypes) { calls.push_back(2); });
        dispatcher.Listen(built, [&](Instance*, bool) { calls.push_back(3); });
        GameCore::Game::History::ArtifactExtracted snapshot = dispatcher;
        snapshot.Shutdown();
        built.Dispatch(&f.city, true);
        event.Dispatch(GameCore::RandomEventTypes{});
        check(calls == std::vector<int>{-1, 1, 3, 2}, "independent slots survive capture and vector growth");
        dispatcher.Shutdown();
        dispatcher.Shutdown();
        check(built.GetSubscriptionCount() == 1 && !event.GetSubscriptionCount(),
              "repeated shutdown leaves unrelated listeners intact");
        dispatcher.Listen(built, [&](Instance*, bool) { calls.push_back(4); });
        built.Dispatch(&f.city, true);
    }
    built.Dispatch(&f.city, true);
    check(calls == std::vector<int>{-1, 1, 3, 2, -1, 4, -1}, "dispatcher destruction after reuse");
    std::vector<int> released;
    GameCore::Game::History::ArtifactExtracted ordered{f.history};
    for (int i = 0; i < 5; ++i) {
        auto release = std::shared_ptr<void>(nullptr, [&, i](void*) { released.push_back(i); });
        ordered.Listen(event, [release](GameCore::RandomEventTypes) {});
    }
    check(released.empty(), "subscriptions retained across vector growth");
    ordered.Shutdown();
    check(released == std::vector<int>{0, 1, 2, 3, 4}, "shutdown releases callbacks in registration order");
    released.clear();
    {
        std::unique_ptr<GameCore::Game::History::IHistoricMomentDispatcher> owner =
            std::make_unique<GameCore::Game::History::ArtifactExtracted>(f.history);
        for (int i = 0; i < 5; ++i) {
            auto release = std::shared_ptr<void>(nullptr, [&, i](void*) { released.push_back(i); });
            owner->Listen(event, [release](GameCore::RandomEventTypes) {});
        }
    }
    check(released == std::vector<int>{4, 3, 2, 1, 0}, "deleting destructor releases callbacks in reverse order");

    // Reset can release the old signal table before dispatcher shutdown.
    released.clear();
    {
        Simulation::Requirements::Signal<> temporary;
        for (int i = 0; i < 2; ++i) {
            auto release = std::shared_ptr<void>(nullptr, [&, i](void*) { released.push_back(i); });
            ordered.Listen(temporary, [release] {});
        }
    }
    check(released.empty(), "dispatcher retains endpoints after the signal disappears");
    ordered.Shutdown();
    ordered.Shutdown();
    check(released == std::vector<int>{0, 1}, "detached endpoints are released once in registration order");
    f.verify_rng();
}

void moments() {
    Fixture f;
    GameCore::Game::History::Moment empty;
    check(empty.GetType() == UINT32_MAX && empty.GetActingPlayerID() == -1 &&
          empty.GetActionPlot() == init::invalid && empty.GetTurn() == -1 && empty.GetGameEra() == -1 &&
          empty.GetID() == -1 && !empty.era_score && !empty.commemorated && empty.extra.empty() &&
          empty.GetCityName().empty(), "default fields");
    GameCore::Game::History::Moment m(55, 1, {3, 4});
    check(m.GetType() == 55 && m.GetActingPlayerID() == 1 && m.GetActionPlot() == PlotCoord{3, 4} &&
          m.GetID() == -1 && m.GetGameEra() == -1 && m.GetTurn() == -1, "event fields");
    m.SetID(13);
    m.SetEraScore(-6);
    m.SetHasEverBeenCommemorated(true);
    m.SetCityName("Town");
    auto name = m.GetCityName();
    m.SetCityName("East");
    m.SetGameData(&f.ages);
    m.SetGameData(nullptr);
    check(m.GetID() == 13 && m.era_score == -6 && m.commemorated && name == "Town" &&
          m.GetCityName() == "East" && m.GetGameEra() == 0 && m.GetTurn() == 12, "moment setters");
    m.SetExtraData(UINT32_MAX, 2);
    m.SetExtraData(6, 5);
    m.SetExtraData(6, 8);
    m.SetExtraData(11, -1);
    m.SetExtraData(11, 7);
    check(m.extra == decltype(m.extra){{6, 5}, {11, -1}, {11, 7}} && m.GetExtraData(11) == -1,
          "first matching extra, sentinel permits appending");
    f.verify_rng();
}

void recording() {
    Fixture f;
    auto& h = f.history;
    auto& rule = h.definitions[42];
    check(h.GetEraScore(42, 0) == 0 && h.GetEraScore(43, 0) == 0, "missing score or row");
    rule.era_score = 3;
    f.scores.ChangeExtraScorePerPrideMoment(0, 2);
    f.scores.SetMinScoreForExtraEraScore(0, 4);
    check(h.GetEraScore(42, 0) == 3, "bonus below threshold");
    f.scores.SetMinScoreForExtraEraScore(0, 3);
    check(h.GetEraScore(42, 0) == 5 && h.GetEraScore(42, 1) == 3, "inclusive bonus and owner");
    rule.era_score = INT32_MAX;
    check(h.GetEraScore(42, 0) == INT32_MIN + 1, "score wraps");
    rule.era_score = 3;
    f.set_city(f.city.GetLocation(), 0, 42);
    GameCore::Game::History::Moment m(42, 0, f.city.GetLocation());
    m.SetExtraData(46, 1);
    h.Initialize(f.keys);
    check(f.keys == VariantKeys{{0xa63970dd, {}}, {0x68081e66, {}}} &&
          !f.signals.improvement_destroyed_by_unit.Empty() && !f.signals.player_levy_military.Empty(),
          "variant keys then live subscriptions");
    std::string log;
    auto remove = f.signals.moment_recorded.Subscribe([&](Id id, Hash type, Id actor) {
        check(id == 0 && actor == 0 && type == 42 && h.GetMomentByID(id)->era_score == 5 &&
              !f.scores.GetPlayerCurrentScore(0), "append before signal and score");
        log += 'M';
    });
    h.report = [&](Hash event, Id id, Hash type) {
        check(event == 0x4710f1a4 && id == 0 && type == 42, "report fields");
        log += 'R';
    };
    f.scores.report = [&](Id actor, Id score) {
        check(actor == 0 && score == 5, "score report");
        log += 'S';
    };
    h.HandleMoment(m);
    check(log == "MRS" && f.scores.current[0].vEraScores.at(0) == 5 && m.GetID() == 0 &&
          m.GetCityName() == "North" && m.GetTurn() == 12 && m.GetGameEra() == 0, "recording order");
    m.SetCityName("Elsewhere");
    check(h.GetMomentList().size() == 1 && h.GetMomentByID(0)->GetCityName() == "North",
          "stored independent copy");
    remove();
    h.report = {};
    GameCore::Game::History::ArtifactExtracted dispatcher{h};
    check(dispatcher.HasMoment(42, -1) && dispatcher.HasMoment(42, 0) &&
          !dispatcher.HasMoment(42, 1) && !dispatcher.HasMoment(41, 0) &&
          dispatcher.HasMomentWithData(42, 46, 1, -1) && dispatcher.HasMomentWithData(42, 55, -1, 0) &&
          !dispatcher.HasMomentWithData(42, 46, 1, 1) && !dispatcher.HasMomentWithData(42, 46, 9, 0) &&
          dispatcher.HasMomentWithActionPlot(42, f.city.GetLocation(), -1) &&
          !dispatcher.HasMomentWithActionPlot(42, f.city.GetLocation(), 1) &&
          !dispatcher.HasMomentWithActionPlot(42, {5, 5}, 0), "dispatcher queries");
    f.ages.choices[1].vComplimentOptions = {0};
    f.ages.effects.complimented = [&](Id id, Id type, Id player, Id actor) {
        check(!id && type == 42 && player == 1 && !actor, "live compliment");
        log += 'C';
    };
    f.ages.ComplimentPrideMoment(1, 0);
    check(log == "MRSC", "compliment used manager");
    rule.era_score = -3;
    dispatcher.HandleMoment(m);
    check(m.id == 1 && m.city_name == "Elsewhere" && f.list[1].era_score == -3 &&
          f.scores.GetPlayerCurrentScore(0) == 5 && log == "MRSC", "negative score only stored");
    GameCore::Game::History::Moment blank(42, 0, init::invalid);
    rule.era_score.reset();
    dispatcher.HandleMoment(blank);
    check(blank.id == 2 && blank.era_score == 0 && !dispatcher.HasMomentWithActionPlot(42, init::invalid, 0),
          "missing score still recorded, invalid plot never matches");
    h.EditMomentByID(1)->SetID(18);
    check(!h.GetMomentByID(1) && h.GetMomentByID(18) == &f.list[1] && h.EditMomentByID(18) == &f.list[1] &&
          !h.GetMomentByID(-1) && !h.EditMomentByID(9), "ID fallback search and misses");
    h.Reset();
    check(f.list.empty() && f.signals.players_met.Empty() && !f.signals.building_constructed.Empty(),
          "reset clears history and direct handles only");
    h.HandleMoment(blank);
    check(!blank.id && f.scores.GetPlayerCurrentScore(0) == 5, "reset restarts IDs only");
    h.Uninitialize();
    check(f.list.empty() && f.signals.building_constructed.Empty(), "shutdown includes registry dispatchers");
    f.verify_rng();
}

void rejection() {
    Fixture f;
    auto& h = f.history;
    auto& rule = h.definitions[42];
    rule.era_score = 1;
    GameCore::Game::History::Moment m(42, 0, {3, 3});
    f.game.capability_manager = nullptr;
    h.HandleMoment(m);
    f.game.capability_manager = &f.caps;
    f.caps.Initialize(Capabilities::Rules{{subscription_capability}});
    h.SubscribeToSignals();
    check(!f.signals.players_met.Empty(), "subscription gate independent");
    h.HandleMoment(m);
    f.caps.Initialize(Capabilities::Rules{{capability}});
    h.UnsubscribeFromSignals();
    check(!f.signals.players_met.Empty(), "unsubscribe capability gate");
    f.caps.Initialize(Capabilities::Rules{{subscription_capability}});
    h.UnsubscribeFromSignals();
    f.caps.Initialize(Capabilities::Rules{{capability}});
    h.SubscribeToSignals();
    check(f.signals.players_met.Empty(), "record permission alone does not subscribe");
    m.actor = -1;
    h.HandleMoment(m);
    m.actor = 4;
    h.HandleMoment(m);
    m.actor = 0;
    f.game.game_attached = false;
    GameCore::Game::History::ArtifactExtracted{h}.HandleMoment(m);
    h.HandleMoment(m);
    f.game.game_attached = true;
    m.type = 12;
    h.HandleMoment(m);
    m.type = 42;
    f.ages.configuration_present = false;
    h.HandleMoment(m);
    f.ages.configuration_present = true;
    rule.minimum = 2;
    h.HandleMoment(m);
    rule.minimum = 3;
    h.HandleMoment(m);
    rule.minimum = 0;
    rule.maximum = 1;
    h.HandleMoment(m);
    rule.maximum = 0;
    rule.obsolete = 1002;
    h.HandleMoment(m);
    f.config.start_era = 1003;
    h.HandleMoment(m);
    check(m.id == -1 && m.turn == -1 && !m.era_score && f.list.empty() &&
          f.scores.GetPlayerCurrentScore(0) == 0, "rejected events do not mutate");
    rule.obsolete = 1001;
    f.config.start_era = 1002;
    rule.repeat_turn_cooldown = 2;
    f.people.economic = Economic(150);
    h.HandleMoment(m);
    check(!m.id, "inclusive bounds and start before obsolete");
    GameCore::Game::History::Moment other(42, 1, init::invalid);
    h.HandleMoment(other);
    f.game.SetCurrentGameTurn(15);
    GameCore::Game::History::Moment retry(42, 0, {1, 1});
    h.HandleMoment(retry);
    check(other.id == 1 && retry.id == -1 && f.list.size() == 2, "cooldown includes scaled boundary");
    f.game.SetCurrentGameTurn(16);
    h.HandleMoment(retry);
    check(retry.id == 2 && f.scores.GetPlayerCurrentScore(0) == 2, "first turn past cooldown");
    rule.repeat_turn_cooldown = 0;
    h.HandleMoment(retry);
    check(retry.id == 3, "zero cooldown allows same turn");
    f.verify_rng();
}

void person_moment() {
    Fixture f;
    f.define({0x3434e197});
    GreatPeople::GreatGrants grants{f.grants, f.ages, f.defs};
    f.people.classes.resize(1);
    f.people.eras = {{0, 1}};
    f.people.individuals = {{0, 0}};
    f.people.grants = &grants;
    auto& unit = f.grants.State(0).units.try_emplace(7, 0, 3, 7u).first->second;
    unit.operations.location = {3, 5};
    unit.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), unit.GetGreatPerson().GetClass(), 0);
    f.history.Initialize(f.keys);
    f.signals.great_person_created.Emit(&unit, 9, f.defs.types.faith, 50);
    check(f.list.size() == 1 && f.list[0].type == 0x3434e197 && f.list[0].actor == 0 &&
          f.list[0].location == unit.GetLocation() && f.list[0].GetExtraData(0xe6d72764) == 0,
          "patronage signal records the live Great Person");
    f.history.UnsubscribeFromSignals();
    f.signals.great_person_created.Emit(&unit, 9, f.defs.types.faith, 50);
    check(f.list.size() == 1 && f.signals.war_declared.Empty() && f.signals.find_wonder.Empty() &&
          f.religions.pantheon_founded.Empty() && f.signals.gave_influence_token.Empty(),
          "history release disconnects the gameplay subscribers");
    f.verify_rng();
}

struct ActiveGame {
    GameCore::Game::Instance game;
    GameCore::Game::Instance* previous = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &game);
    ~ActiveGame() { GameCore::Context::Globals::ms_pkCurrentGame = previous; }
};

void signal_lifetime() {
    using GameCore::Game::History::OnWarDeclared::UnsubscribeFromSignal;
    Fixture f;
    constexpr Hash war = 0xfbadad05;
    f.define({war});
    auto& event = f.signals.war_declared;
    unsigned observed = 0;
    auto unrelated = event.SubscribeHandle([&](Id, Id, Hash, bool) { ++observed; });
    const auto declare = [&] { event.Emit(0, 1, 55, false); };
    auto& h = f.history;
    h.Initialize(f.keys);
    declare();
    check(f.list.size() == 1 && f.list.back().type == war && observed == 1, "initial history delivery");
    h.UnsubscribeFromSignals();
    h.UnsubscribeFromSignals();
    declare();
    check(f.list.size() == 1 && observed == 2, "shutdown preserves unrelated listener");
    h.SubscribeToSignals();
    declare();
    check(f.list.size() == 2 && f.list.back().GetID() == 1 && observed == 3, "single delivery on rebind");
    h.Uninitialize();
    declare();
    check(f.list.empty() && observed == 4 && f.scores.GetPlayerCurrentScore(0) == 2,
          "uninitialize clears moments and stops scoring");

    {
        GameCore::Game::History::Manager other{f.ages, f.lookup, f.queries};
        other.definitions = h.definitions;
        other.SubscribeToSignals();
        declare();
        check(other.GetMomentList().size() == 1 && observed == 5, "second owner receives the event");
    }
    declare();
    check(observed == 6 && f.scores.GetPlayerCurrentScore(0) == 3, "destruction releases owned listeners");
    {
        ActiveGame active;
        auto direct = h.SubscribeWarDeclared();
        declare();
        UnsubscribeFromSignal(std::move(direct));
        UnsubscribeFromSignal({});
        declare();
        check(!direct.get() && f.list.size() == 1 && observed == 8, "by-value removal is selective");
    }
    unrelated.Unsubscribe();
    check(event.Empty(), "all owners disconnected");

    // With no current game the endpoint may already be gone. Keep the signal
    // alive here to distinguish clearing the token from unsubscribing the slot.
    check(!GameCore::Context::Globals::GetGame(), "no current game");
    auto detached = event.SubscribeHandle([&](Id, Id, Hash, bool) { ++observed; });
    UnsubscribeFromSignal(std::move(detached));
    declare();
    check(!detached.get() && observed == 9 && f.list.size() == 1, "no game skips signal access");
    f.verify_rng();
}

void signal_owner_lifetime() {
    Fixture f;
    auto& h = f.history;
    f.define({0xfbadad05});
    h.SubscribeToSignals();
    std::weak_ptr<GameCore::Game::Signals> original = f.game.signals;
    f.game.signals = init::make_signals();
    check(!original.expired(), "direct handles keep the old table alive during teardown");
    h.UnsubscribeFromSignals();
    check(original.expired(), "shutdown releases the old table");
    h.SubscribeToSignals();
    f.game.GetSignals().war_declared.Emit(0, 1, 55, false);
    check(f.list.size() == 1 && f.scores.GetPlayerCurrentScore(0) == 1, "delivery on the replacement table");
    h.Reset();
    f.game.GetSignals().war_declared.Emit(0, 1, 55, false);
    check(f.list.empty() && f.scores.GetPlayerCurrentScore(0) == 1, "reset destroys the replacement handles");
    f.verify_rng();
}

void exploration() {
    ActiveGame active;
    Fixture f;
    auto& h = f.history;
    f.define({0xc05e7b33, 0xbc50184b, 0xb0ded3d6, 0x17cd04dd, 0x2ada545a});
    auto& actor = f.game.players[0];
    actor.found_continents = {true, false, false};
    auto& other = f.game.players[1];
    other.found_continents = {false, false, true};
    other.revealed_features = {false, true};
    f.game.lists.ever_majors = {0, 1};
    f.processor.players[1].alive = false;
    const PlotCoord where{4, 5};
    auto continents = h.SubscribeFindNewContinent();
    auto wonders = h.SubscribeFindWonder();
    auto voyages = h.SubscribeWorldCircumnavigated();
    h.OnFindNewContinent(0, 0);
    actor.SetHasFoundContinent(1, true);
    h.OnFindNewContinent(0, 2);
    check(f.list.empty(), "home and previously found continents excluded");
    f.signals.find_new_continent.Emit(0, 1);
    check(f.list.size() == 1 && f.list[0].type == 0xc05e7b33 &&
          f.list[0].GetExtraData(0xc345363f) == 1, "new continent discovery");
    h.OnFindWonder(0, 0, where);
    f.signals.find_wonder.Emit(0, 1, where);
    check(f.list.size() == 3 && f.list[1].type == 0xbc50184b && f.list[2].type == 0xb0ded3d6 &&
          f.list[2].GetExtraData(0x536178f1) == 1 && f.list[2].location == PlotCoord::Default(),
          "an eliminated major still counts for a natural wonder");
    actor.SetHasCircumnavigatedWorld(true);
    h.OnWorldCircumnavigated(0, where);
    other.SetHasCircumnavigatedWorld(true);
    f.signals.world_circumnavigated.Emit(0, where);
    check(f.list.size() == 5 && f.list[3].type == 0x17cd04dd && f.list[4].type == 0x2ada545a &&
          f.list[4].location == where, "circumnavigation keeps the location and excludes the actor");
    GameCore::Game::History::OnFindNewContinent::UnsubscribeFromSignal(std::move(continents));
    GameCore::Game::History::OnFindWonder::UnsubscribeFromSignal(std::move(wonders));
    GameCore::Game::History::OnWorldCircumnavigated::UnsubscribeFromSignal(std::move(voyages));
    check(f.signals.find_new_continent.Empty() && f.signals.find_wonder.Empty() &&
          f.signals.world_circumnavigated.Empty(), "exploration signals released");
    f.verify_rng();
}

void founding_and_diplomacy() {
    ActiveGame active;
    Fixture f;
    auto& h = f.history;
    f.define({0x870dcb50, 0xc8ed86d6, 0xfbadad05, 0x37de0b86, 0x1cf1771b, 0xa3f70005});
    auto pantheons = h.SubscribePantheonFounded();
    auto wars = h.SubscribeWarDeclared();
    auto envoys = h.SubscribePlayerGaveInfluenceToken();
    f.game.lists.alive = {0, 1, 4};
    f.faith.players[0].pantheon = 8;
    h.OnPantheonFounded(-1, 3);
    h.OnPantheonFounded(0, 8);
    f.faith.players[4].pantheon = 2;
    f.religions.pantheon_founded.Emit(1, 5);
    check(f.list.size() == 2 && f.list[0].type == 0x870dcb50 && f.list[1].type == 0xc8ed86d6 &&
          f.list[1].actor == 1 && f.list[1].GetExtraData(0xfff6ad73) == 5, "first and later pantheons");
    for (Hash type : {0x1d3fe969u, 0x4396d725u, 0xfb189687u, UINT32_MAX,
                      0x01f4de45u, 0x5064ce64u, 0x73b8c966u})
        h.OnWarDeclared(0, 1, type, false);
    h.OnWarDeclared(4, 1, 55, false);
    h.OnWarDeclared(1, 4, 55, true);
    f.signals.war_declared.Emit(0, 1, 0x80000000, true);
    check(f.list.size() == 3 && f.list[2].type == 0xfbadad05 &&
          f.list[2].GetExtraData(other_player) == 1 && f.list[2].GetExtraData(0xe902fdb8) == INT32_MIN,
          "war filters and signed type payload");
    Influence::EnvoyOrders orders{f.relations};
    orders.BindGame(f.game);
    GameCore::Player::Influence pools[5];
    DismissalCommands::Player levies[5];
    orders.alive = {0, 1, 4};
    for (Id id : orders.alive)
        orders.players.try_emplace(id, pools[id], levies[id], id == 4 ? Influence::Kind::minor : Influence::Kind::major);
    levies[4].suzerain = 0;
    orders.players.at(4).suzerain_changes = 1;
    f.signals.gave_influence_token.Emit(0, 4, 3, -1, false);
    check(f.list.size() == 4 && f.list[3].type == 0x37de0b86 && f.list[3].GetExtraData(city_state) == 4,
          "first suzerain reaches live history");
    f.relations.war_types[f.relations.index(0, 1)] = 1;
    orders.players.at(4).suzerain_changes = 2;
    f.signals.gave_influence_token.Emit(0, 4, 1, 1, true);
    check(f.list.size() == 6 && f.list[4].type == 0x1cf1771b && f.list[5].type == 0xa3f70005 &&
          f.list[5].GetExtraData(other_player) == 1, "lost levy precedes wartime award");
    GameCore::Game::History::OnPantheonFounded::UnsubscribeFromSignal(std::move(pantheons));
    GameCore::Game::History::OnWarDeclared::UnsubscribeFromSignal(std::move(wars));
    GameCore::Game::History::OnPlayerGaveInfluenceToken::UnsubscribeFromSignal(std::move(envoys));
    f.religions.pantheon_founded.Emit(1, 5);
    f.signals.war_declared.Emit(0, 1, 55, false);
    f.signals.gave_influence_token.Emit(0, 4, 1, 1, true);
    check(f.list.size() == 6, "pantheon, war and envoy listeners released");
    f.verify_rng();
}

void villages() {
    ActiveGame active;
    Fixture f;
    auto& h = f.history;
    f.define({0x9c51164c});
    auto& unit = f.grants.State(1).units.try_emplace(7, 1, 3, 7u).first->second;
    unit.operations.location = {5, 5};
    f.game.players[1].era = 3;
    const Village::Plot plot{{8, 9}, 2};
    h.hidden_hut_subtypes.insert(4);
    auto units = h.SubscribeUnitTriggerGoodyHut();
    auto plots = h.SubscribePlotTriggerGoodyHut();
    h.OnUnitTriggerGoodyHut(nullptr, 5);
    h.OnPlotTriggerGoodyHut(nullptr, 5);
    h.OnUnitTriggerGoodyHut(&unit, 4);
    h.OnPlotTriggerGoodyHut(&plot, 4);
    check(f.list.empty(), "missing targets and explicitly suppressed village awards");
    f.signals.unit_trigger_goody_hut.Emit(&unit, 5);
    f.signals.plot_trigger_goody_hut.Emit(&plot, -1);
    check(f.list.size() == 2 && f.list[0].actor == 1 && f.list[0].location == unit.GetLocation() &&
          f.list[0].GetExtraData(player_era) == 1 && f.list[1].actor == 2 &&
          f.list[1].location == plot.location && f.list[1].GetExtraData(player_era) == 2,
          "village payloads store player IDs even with missing subtype definitions");
    GameCore::Game::History::OnUnitTriggerGoodyHut::UnsubscribeFromSignal(std::move(units));
    GameCore::Game::History::OnPlotTriggerGoodyHut::UnsubscribeFromSignal(std::move(plots));
    f.signals.unit_trigger_goody_hut.Emit(&unit, 5);
    f.signals.plot_trigger_goody_hut.Emit(&plot, -1);
    check(f.list.size() == 2, "both village listeners released");
    f.verify_rng();
}

void dispatcher_lifetimes() {
    using GameCore::Game::History::DiplomaticVPChanged;
    using GameCore::Game::History::IHistoricMomentDispatcher;
    static_assert(std::is_abstract_v<IHistoricMomentDispatcher>);
    static_assert(std::has_virtual_destructor_v<IHistoricMomentDispatcher>);
    Fixture f;
    f.define({0x9e189648});
    auto& event = f.signals.diplomatic_vp_changed;
    auto emit = [&] { event.Emit(1, 1, true); };
    auto first = std::make_unique<DiplomaticVPChanged>(f.history);
    IHistoricMomentDispatcher& base = *first;
    check(base.Initialize() && !event.Empty(), "virtual registration");
    auto copy = std::make_unique<DiplomaticVPChanged>(*first);
    std::unique_ptr<IHistoricMomentDispatcher> second = std::move(copy);
    check(&second->manager == &f.history, "copy retains manager");
    second->Shutdown();
    emit();
    check(f.list.size() == 1 && f.list.front().actor == 1, "copy does not own original subscription");
    check(second->Initialize(), "independent registration");
    emit();
    check(f.list.size() == 3, "both dispatchers receive the notification");
    second.reset();
    emit();
    check(f.list.size() == 4, "deleting through the base removes only the copied listener");
    base.Shutdown();
    check(event.Empty() && base.Initialize(), "virtual shutdown and reuse");
    std::unique_ptr<IHistoricMomentDispatcher> owner = std::move(first);
    owner.reset();
    emit();
    check(event.Empty() && f.list.size() == 4, "deleting after reuse releases the new handle");

    f.history.SubscribeToSignals();
    {
        GameCore::Game::History::Manager other{f.ages, f.lookup, f.queries};
        other.definitions = f.history.definitions;
        other.SubscribeToSignals();
        emit();
        check(f.list.size() == 5 && other.GetMomentList().size() == 1,
              "simultaneous registries retain their own manager bindings");
        f.history.UnsubscribeFromSignals();
        emit();
        check(f.list.size() == 5 && other.GetMomentList().size() == 2,
              "one manager shutting down leaves the other subscribed");
    }
    check(event.Empty(), "manager destruction releases live dispatchers");
    f.verify_rng();
}

void registry() {
    struct Health : Combat::HealthEffects {
        void Kill(Combat::MeleeUnit&, bool, Id) override { throw std::logic_error("unexpected death"); }
        void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
        bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
        void ClearOperations(Combat::MeleeUnit&) override {}
        void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
    } health;
    Fixture f;
    auto& s = f.signals;
    auto& r = f.religions;
    GreatPeople::GreatGrants grants{f.grants, f.ages, f.defs};
    f.people.grants = &grants;
    ProjectDefinition projects[1]{};
    projects[0].type = "PROJECT_LAUNCH_MARS_BASE";
    f.people.projects = projects;
    ResourceClimate fuel;
    UnitPillage::World roads{f.builder, health};
    GameCore::Map::Route::Builder routes{roads, fuel};
    GameCore::Definition::Route railroad_row;
    railroad_row.SetRouteType("ROUTE_RAILROAD");
    railroad_row.SetPlacementValue(2);
    routes.definitions = {&railroad_row};
    s.routes = &routes;
    GameCore::Congress::Manager congress;
    GameCore::Diplomacy::Manager diplomacy;
    Emergency::Events events;
    GameCore::Emergency::Manager emergencies{congress, diplomacy};
    emergencies.Initialize(&events);
    f.history.emergencies = &emergencies;

    const auto connected = [](bool state, const auto&... signals) {
        return ((!signals.Empty() == state) && ...);
    };
    const auto direct = [&](bool state) {
        return connected(state, s.great_person_created, s.find_new_continent, s.find_wonder,
            s.improvement_destroyed_by_unit, r.pantheon_founded, s.gave_influence_token,
            s.player_levy_military, s.players_met, s.plot_trigger_goody_hut, s.unit_trigger_goody_hut,
            s.war_declared, s.world_circumnavigated);
    };
    const auto registered = [&](bool state) {
        return connected(state, s.hero_created, s.hero_expired, s.resource_monopoly_gained,
            s.artifact_extracted, r.belief_added, s.building_constructed, s.city_built,
            r.city_changed_religion, s.city_population_changed, s.city_power_generated_from_resource,
            s.city_transferred, s.civic_culturevated, s.coastal_flood_mitigated, s.combat_occurred,
            s.diplomatic_vp_changed, s.disloyal_city_kept, s.district_constructed, events.ended,
            s.game_era_changed, s.government_enacted, s.governor_promoted, s.governor_appointed,
            s.improvement_constructed, r.inquisition_launched, s.park_constructed, s.project_completed,
            s.random_event_sea_level, r.religion_founded, s.river_flood_mitigated, s.route_changed,
            s.tech_researched, s.trading_post_changed, s.unit_promoted, s.unit_army_formed,
            s.unit_corps_formed, s.unit_created, s.unit_tourism_bomb, s.resolution_bid_successful,
            s.resolution_vote_successful);
    };
    check(direct(false) && registered(false), "clean event sources");
    f.history.SubscribeToSignals();
    check(direct(true) && registered(true), "twelve direct and 39 registered history listeners");
    f.history.Reset();
    check(direct(false) && registered(true), "reset retains registered dispatchers");
    f.history.UnsubscribeFromSignals();
    check(direct(false) && registered(false), "release all history listeners");
    f.history.SubscribeToSignals();
    check(direct(true) && registered(true), "all listeners reconnect after shutdown");
    f.history.UnsubscribeFromSignals();
    check(direct(false) && registered(false), "second shutdown releases all listeners");
    f.verify_rng();
}

void artifacts() {
    Fixture f;
    f.define({0x2e88a3fe, 0x5fcb8a95, 0xe7e0eed9});
    auto& a = f.grants.State(0).units.try_emplace(3, 0, 5, 3u).first->second;
    auto& b = f.grants.State(1).units.try_emplace(4, 1, 5, 4u).first->second;
    GameCore::Game::History::ArtifactExtracted d{f.history};
    check(d.Initialize(), "subscribe artifact extraction");
    d.OnSignal(nullptr, f.p, 3);
    d.OnSignal(&a, nullptr, 3);
    d.OnSignal(&a, f.p, -1);
    check(f.list.empty(), "missing archaeologist, plot or work type");
    d.OnSignal(&a, f.p, 3);
    check(f.list.size() == 1 && f.list[0].type == 0x2e88a3fe &&
          f.list[0].location == f.p->GetLocation() && f.list[0].GetExtraData(0x2403a7a2) == 3,
          "land artifact and work type at the excavation plot");
    f.plot.terrain = 1;
    f.signals.artifact_extracted.Emit(&a, f.p, 4);
    d.OnSignal(&a, f.p, 5);
    d.OnSignal(&b, f.p, 6);
    d.OnSignal(&b, f.p, 7);
    check(f.list.size() == 5 && f.list[1].type == 0x5fcb8a95 && f.list[1].actor == 0 &&
          f.list[2].type == 0x2e88a3fe && f.list[3].type == 0xe7e0eed9 && f.list[3].actor == 1 &&
          f.list[4].type == 0x2e88a3fe, "first sea artifact globally and per player, then normal awards");
    f.verify_rng();
}

void diplomacy_moments() {
    GameCore::Congress::Manager session;
    GameCore::Diplomacy::Manager diplomacy;
    Emergency::Events events;
    GameCore::Emergency::Manager emergencies{session, diplomacy};
    emergencies.Initialize(&events);
    Fixture f;
    f.history.emergencies = &emergencies;
    f.define({0x9e189648, 0xf9ee0474, 0xcf65d1f0, 0xb39b130d, 0xbfe65695});
    GameCore::Game::History::DiplomaticVPChanged points{f.history};
    GameCore::Game::History::EmergencyEndedMomentDispatcher ended{f.history};
    GameCore::Game::History::WorldCongressResolutionBidSuccessful bids{f.history};
    GameCore::Game::History::WorldCongressResolutionVoteSuccessful votes{f.history};
    check(points.Initialize() && ended.Initialize() && bids.Initialize() &&
          votes.Initialize(), "Congress and emergency registrations");
    auto& player = session.players[1];
    player.id = 1;
    GameCore::Player::Stats stats{f.grants.State(1).treasury, player};
    stats.game_signals = &f.signals;
    points.OnSignal(-1, 1, true);
    points.OnSignal(1, 0, true);
    points.OnSignal(1, -2, true);
    stats.SendDiploVPSignal(1, false);
    check(f.list.empty(), "only positive resolution victory points qualify");
    stats.SendDiploVPSignal(1, true);
    check(f.list.size() == 1 && f.list[0].type == 0x9e189648 && f.list[0].actor == 1,
          "points from the live statistics signal");
    auto& entry = session.emergencies.entries.emplace_back();
    entry.target = 0;
    entry.type = 7;
    entry.start = 10;
    entry.members = {2, 1};
    entry.goals = {true, true};
    ended.OnSignal(0, 7, 10);
    auto& def = emergencies.definitions[7];
    ended.OnSignal(0, 7, 10);
    def.hostile = false;
    ended.OnSignal(0, 7, 10);
    def.hostile = true;
    ended.OnSignal(0, 7, 9);
    check(f.list.size() == 1, "require the exact emergency and a hostile expansion row");
    emergencies.RemoveEmergency(&entry, true, 15);
    check(f.list.size() == 3 && f.list[1].type == 0xf9ee0474 && f.list[1].actor == 2 &&
          f.list[2].actor == 1 && f.list[2].GetExtraData(other_player) == 0 &&
          f.list[2].GetExtraData(0x895f2b5e) == 7, "successful emergency in member order");
    entry.goals[1] = false;
    ended.OnSignal(0, 7, 10);
    check(f.list.size() == 4 && f.list[3].type == 0xcf65d1f0 && f.list[3].actor == 0 &&
          f.list[3].GetExtraData(0x895f2b5e) == 7 && f.list[3].GetExtraData(other_player) == -1,
          "incomplete goals reward the target");
    GameCore::Congress::Resolution proposal(13), another(14);
    bids.OnSignal(session, proposal, -1);
    f.signals.resolution_bid_successful.Emit(session, proposal, 1);
    bids.OnSignal(session, another, 1);
    bids.OnSignal(session, another, 0);
    check(f.list.size() == 6 && f.list[4].type == 0xb39b130d && f.list[4].actor == 1 &&
          f.list[4].GetExtraData(0xfbc552df) == 13 && f.list[5].actor == 0,
          "first bid per player, independent of resolution type");
    f.game.lists.ever_alive = {2, 0, 1};
    votes.OnSignal(session, proposal);
    proposal.votes[0] = 3;
    proposal.votes[2] = 1;
    votes.OnSignal(session, proposal);
    check(f.list.size() == 6, "zero or multiple voters");
    proposal.votes[2] = -1;
    proposal.votes[3] = 1;
    f.signals.resolution_vote_successful.Emit(session, proposal);
    votes.OnSignal(session, proposal);
    check(f.list.size() == 7 && f.list[6].type == 0xbfe65695 && f.list[6].actor == 0 &&
          f.list[6].GetExtraData(0xfbc552df) == 13, "only one positive voter among players ever alive");
    points.Shutdown();
    ended.Shutdown();
    bids.Shutdown();
    votes.Shutdown();
    check(f.signals.diplomatic_vp_changed.Empty() && f.signals.resolution_bid_successful.Empty() &&
          f.signals.resolution_vote_successful.Empty() && events.ended.Empty(), "release Congress listeners");
    f.verify_rng();
}

void advances() {
    Fixture f;
    f.define({0xfb62d79e, 0x3abaa94e, 0x7447ad7c, 0xd715f5a7});
    f.game.lists.ever_alive = {0, 1};
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player a{transfers, 0}, b{transfers, 1};
    CityTransfer::Roster ra{a}, rb{b};
    GameCore::Player::Congress ca, cb;
    GameCore::Player::Stats sa{ra.grants.treasury, ca, {}, {}, {}}, sb{rb.grants.treasury, cb, {}, {}, {}};
    sa.Initialize(ra.grants, false);
    sb.Initialize(rb.grants, false);
    ra.grants.statistics = &sa;
    rb.grants.statistics = &sb;
    f.techs.definitions = {{10, 2}, {10, 2}, {10, 1}};
    Simulation::Test::SetResearchNodes(f.techs, {{0}, {1}, {2}});
    f.techs.eras = {{1, {}}, {0, {2}}, {2, {0, 1}}};
    f.culture.definitions = {{10, 2}, {10, 2}, {10, 1}};
    Simulation::Test::SetResearchNodes(f.culture, {{0}, {1}, {2}});
    f.culture.eras = {{1, {}}, {0, {2}}, {2, {0, 1}}};
    ra.grants.techs.acquired = {true, false, true};
    rb.grants.culture.acquired = {false, true, true};
    GameCore::Game::History::CivicCompletedMomentDispatcher civics{f.history};
    GameCore::Game::History::TechCompletedMomentDispatcher techs{f.history};
    check(civics.Initialize() && techs.Initialize(), "register advances");
    techs.OnSignal(-1, 0);
    techs.OnSignal(0, -1);
    techs.OnSignal(0, 2);
    civics.OnSignal(1, 2);
    civics.OnSignal(1, 3);
    civics.OnSignal(0, 1);
    check(f.list.empty(), "missing owner, unknown advance, starting era or no acquisition");
    f.signals.tech_researched.Emit(0, 0);
    f.signals.civic_culturevated.Emit(1, 1);
    check(f.list.size() == 2 && f.list[0].type == 0xfb62d79e && f.list[0].actor == 0 &&
          f.list[0].GetExtraData(player_era) == 1003 && f.list[0].GetExtraData(0xf2750f18) == 0 &&
          f.list[1].type == 0x7447ad7c && f.list[1].GetExtraData(0x76a31604) == 1 &&
          f.list[1].actor == 1, "first technology and civic worldwide, using era hash");
    rb.grants.techs.acquired = {false, true, false};
    ra.grants.culture.acquired = {true, false, false};
    techs.OnSignal(1, 1);
    civics.OnSignal(0, 0);
    ra.grants.techs.acquired[1] = true;
    rb.grants.culture.acquired[0] = true;
    techs.OnSignal(0, 1);
    civics.OnSignal(1, 0);
    check(f.list.size() == 4 && f.list[2].type == 0x3abaa94e && f.list[3].type == 0xd715f5a7,
          "personal firsts only, checked against every player ever alive");
    f.verify_rng();
}

void ages_and_governments() {
    Fixture f;
    f.define({0x2dd14aa9, 0xad90e893, 0xd63056d1, 0x4c7db4e5});
    f.game.lists.majors = {1, 0, 3, 2};
    f.ages.golden[1] = f.ages.golden[0] = f.ages.dark[3] = true;
    f.ages.choices[1].iNumAllowedCommemorations = 2;
    GameCore::Game::History::GameEraChangedMomentDispatcher eraChanges{f.history};
    GameCore::Game::History::GovernmentEnactedMomentDispatcher e{f.history};
    check(eraChanges.Initialize(), "register era changes");
    eraChanges.OnSignal(-1, 1);
    check(f.list.empty(), "starting era skipped");
    f.signals.game_era_changed.Emit(1, 2);
    check(f.list.size() == 4 && f.list[0].type == 0x2dd14aa9 && f.list[0].actor == 1 &&
          f.list[1].type == 0xad90e893 && f.list[2].type == 0xd63056d1 &&
          f.list[3].type == 0x4c7db4e5 && f.list[3].GetExtraData(player_era) == 2,
          "heroic, golden, dark and normal in living major order");
    const std::array tiers{GameCore::Utilities::MakeHash("Tier2"), GameCore::Utilities::MakeHash("Tier3"), GameCore::Utilities::MakeHash("Tier4"),
                           GameCore::Utilities::MakeHash("Tier1"), GameCore::Utilities::MakeHash("Other")};
    f.history.government_tier_hashes = tiers;
    f.policies.governments.resize(5);
    for (Id i = 0; i < 5; ++i) f.policies.governments[i].tier = i;
    check(e.Initialize(), "register government enactments");
    e.OnGovernmentEnacted(-1, 1);
    e.OnGovernmentEnacted(1, -1);
    e.OnGovernmentEnacted(1, 4);
    check(f.list.size() == 4, "unknown tier, owner or government");
    constexpr Hash first[]{0xa683f43c, 0x08eb65ad, 0xf5129dd8, 0x8f4b40ce};
    constexpr Hash later[]{0x583a7c25, 0xfe4d7791, 0x3bea491f, 0x69d266b8};
    for (Id i = 0; i < 4; ++i) {
        f.define({first[i], later[i]});
        const auto n = f.list.size();
        f.signals.government_enacted.Emit(0, i);
        e.OnGovernmentEnacted(0, i);
        e.OnGovernmentEnacted(1, i);
        f.signals.government_enacted.Emit(1, i);
        check(f.list.size() == n + 2 && f.list[n].type == first[i] && f.list[n].actor == 0 &&
              f.list[n + 1].type == later[i] && f.list[n + 1].actor == 1 &&
              f.list[n + 1].GetExtraData(0xad622ff5) == i, "one award per owner and government tier");
    }
    f.verify_rng();
}

void contacts() {
    ActiveGame active;
    Fixture f;
    auto& h = f.history;
    f.define({0x30a05382, 0x3cf13636, 0xca271f14});
    h.OnPlayersMet(-1, 0);
    h.OnPlayersMet(1, 4);
    f.config.world_builder = true;
    h.OnPlayersMet(1, 0);
    f.config.world_builder = false;
    h.world_builder_generating = true;
    h.OnPlayersMet(1, 0);
    h.world_builder_generating = false;
    f.game.game_attached = false;
    h.OnPlayersMet(1, 0);
    f.game.game_attached = true;
    check(f.list.empty(), "missing player, minor, world builder and detached");
    auto remove = h.SubscribePlayersMet();
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, f.relations, sessions, 4};
    contacts.Meet(0, 2, nullptr, Visibility::no_source);
    contacts.Meet(0, 2, nullptr, Visibility::no_source);
    check(f.list.size() == 2 && f.list[0].actor == 0 && f.list[1].actor == 2 &&
          f.list[0].type == 0x30a05382 && f.list[1].type == 0x30a05382 &&
          f.list[0].GetExtraData(other_player) == 2 && f.list[1].GetExtraData(other_player) == 0 &&
          !f.list[0].location.IsValid(), "mutual ordinary contact in signal order");
    GameCore::Game::History::OnPlayersMet::UnsubscribeFromSignal(std::move(remove));
    contacts.Meet(1, 2, nullptr, Visibility::no_source);
    contacts.Meet(1, 3, nullptr, Visibility::no_source);
    contacts.Meet(0, 3, nullptr, Visibility::no_source);
    check(f.list.size() == 2, "unsubscribed contact");
    h.SubscribeToSignals();
    contacts.Meet(1, 0, nullptr, Visibility::no_source);
    check(f.list.size() == 4 && f.list[2].type == 0xca271f14 && f.list[3].type == 0xca271f14 &&
          f.list[2].actor == 1 && f.list[3].actor == 0, "both first to meet every major");
    h.OnPlayersMet(2, 0);
    check(f.list[4].type == 0x30a05382 && f.list[5].type == 0x3cf13636, "second actor only complete");
    contacts.Meet(2, 3, nullptr, Visibility::no_source);
    check(f.list[6].type == 0x3cf13636 && f.list[7].type == 0x3cf13636 &&
          f.scores.GetPlayerCurrentScore(0) == 3 && f.scores.GetPlayerCurrentScore(3) == 1,
          "third party complete, subsequent pair receives later award");
    f.verify_rng();
}

void camps() {
    ActiveGame active;
    Fixture f;
    auto& h = f.history;
    f.define({0xcc33031a, 0xe1a9060b});
    f.builder.definitions.resize(2);
    f.builder.definitions[0].camp = true;
    auto& unit = f.grants.State(0).units.try_emplace(7, 0, 3, 7u).first->second;
    unit.operations.location = {6, 6};
    f.game.players[0].era = 2;
    h.OnImprovementDestroyedByUnit(0, nullptr);
    h.OnImprovementDestroyedByUnit(1, &unit);
    unit.owner = 6;
    h.OnImprovementDestroyedByUnit(0, &unit);
    unit.owner = 0;
    f.game.game_attached = false;
    h.OnImprovementDestroyedByUnit(0, &unit);
    f.game.game_attached = true;
    check(f.list.empty(), "absent unit, ordinary improvement or detached");
    const auto* owned = f.set_city({5, 6}, 0, 42);
    const auto* foreign = f.set_city({7, 6}, 1, 3);
    const auto* farther = f.set_city({12, 6}, 0, 21);
    GameCore::Player::ComponentID result;
    h.VisitCampNeighbor(nullptr, 0, result);
    h.VisitCampNeighbor(foreign, 0, result);
    h.VisitCampNeighbor(f.p, 0, result);
    check(result.IsInvalid(), "only own city qualifies");
    h.VisitCampNeighbor(owned, 0, result);
    h.VisitCampNeighbor(farther, 0, result);
    check(result == GameCore::Player::ComponentID{GameCore::PlayerTypes(0), 42, GameCore::Player::ComponentID::CITY}, "first qualifying city retained");
    auto remove = h.SubscribeImprovementDestroyedByUnit();
    f.signals.improvement_destroyed_by_unit.Emit(0, &unit);
    check(f.list.size() == 1 && f.list[0].type == 0xcc33031a &&
          f.list[0].GetExtraData(player_era) == 2 && f.list[0].era == 0 &&
          f.list[0].city_name == "North" && f.list[0].location == unit.GetLocation(),
          "nearby camp uses city name, unit location and personal era");
    f.yields.plots[owned->index].district = nullptr;
    h.OnImprovementDestroyedByUnit(0, &unit);
    check(f.list.back().type == 0xcc33031a && f.list.back().city_name.empty(),
          "valid ID six tiles away with missing city");
    f.yields.plots[farther->index].district = nullptr;
    f.set_city({13, 6}, 0, 42);
    h.OnImprovementDestroyedByUnit(0, &unit);
    check(f.list.back().type == 0xe1a9060b && f.list.back().GetExtraData(player_era) == 2,
          "seven tiles too far");
    f.game.map = nullptr;
    h.OnImprovementDestroyedByUnit(0, &unit);
    GameCore::Game::History::OnImprovementDestroyedByUnit::UnsubscribeFromSignal(std::move(remove));
    f.signals.improvement_destroyed_by_unit.Emit(0, &unit);
    check(f.list.size() == 4 && f.list.back().type == 0xe1a9060b, "no map still awards remote camp");
    f.game.map = &f.map;

    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{f.builder, sight};
    Relics::Rules rules;
    Relics::Culture culture{f.gameplay, rules};
    GameCore::Game::Archaeology archaeology{harvest, culture, 7};
    archaeology.live_history = &h;
    const Archaeology::Site sites[]{{f.p->index, 100, 0}};
    archaeology.TrackPlayerUsage(sites, 1);
    check(archaeology.GetPlayerCount(0) == 1, "archaeology sees recorded camp");
    f.verify_rng();
}

void levies() {
    ActiveGame active;
    Fixture f;
    auto& h = f.history;
    f.define({0x607c613f, 0x34484989});
    auto& capital = f.cities.players[4].cities.try_emplace(
        8, WorkerCityID{4, 8}, f.grants.State(4).religion).first->second;
    capital.identity.location = {5, 6};
    capital.name = "South";
    f.yields.players.slots[4] = {4, &f.viewer};
    f.set_city(capital.GetLocation(), 4, 8);
    capital.identity.capital = true;
    h.OnPlayerLevyMilitary(-1, 4);
    h.OnPlayerLevyMilitary(0, -1);
    h.OnPlayerLevyMilitary(0, 1);
    f.game.map = nullptr;
    h.OnPlayerLevyMilitary(0, 4);
    f.game.map = &f.map;
    f.game.game_attached = false;
    h.OnPlayerLevyMilitary(0, 4);
    f.game.game_attached = true;
    check(f.list.empty(), "levy needs game, IDs, capital and map");
    auto remove = h.SubscribePlayerLevyMilitary();
    f.signals.player_levy_military.Emit(0, 4);
    check(f.list.size() == 1 && f.list[0].type == 0x607c613f && f.list[0].actor == 0 &&
          f.list[0].location == capital.GetLocation() && f.list[0].city_name == "South" &&
          f.list[0].extra == decltype(GameCore::Game::History::Moment::extra){{city_state, 4}}, "ordinary levy with capital name");
    const auto* near = f.set_city({6, 6}, 1, 31);
    const auto* far = f.set_city({11, 6}, 2, 32);
    const auto* minor = f.set_city({7, 6}, 4, 33);
    f.set_city({12, 6}, 3, 34);
    Id enemy = -1;
    h.VisitLevyNeighbor(near, 0, enemy);
    for (Id id : {1, 2, 3, 4}) f.relations.war_types.at(f.relations.index(0, id)) = 0;
    h.VisitLevyNeighbor(minor, 0, enemy);
    h.VisitLevyNeighbor(nullptr, 0, enemy);
    check(enemy == -1, "neutral and minor excluded");
    h.VisitLevyNeighbor(near, 0, enemy);
    check(enemy == 1, "first enemy");
    h.VisitLevyNeighbor(far, 0, enemy);
    check(enemy == 2, "later enemy overwrites first");
    h.OnPlayerLevyMilitary(0, 4);
    check(f.list.back().type == 0x34484989 && f.list.back().extra ==
          decltype(GameCore::Game::History::Moment::extra){{city_state, 4}, {other_player, 2}}, "last major through radius six");
    f.processor.players[2].alive = false;
    h.OnPlayerLevyMilitary(0, 4);
    GameCore::Game::History::OnPlayerLevyMilitary::UnsubscribeFromSignal(std::move(remove));
    f.signals.player_levy_military.Emit(0, 4);
    check(f.list.size() == 3 && f.list.back().GetExtraData(other_player) == 1,
          "dead opponent ignored and levy signal removed");
    f.verify_rng();
}

void buildings() {
    Fixture f;
    auto& h = f.history;
    f.define({0xd26a4edd, 0xd455d571, 0x79fff832, 0x9376f9e6, 0x64f5cebf, 0xe749e024, 0xb7bfa65c});
    std::array<BuildingDefinition, 6> rows{};
    rows[0].rules.type_hash = GameCore::Utilities::MakeHash("BUILDING_AIRPORT");
    rows[1].rules.type_hash = GameCore::Utilities::MakeHash("BUILDING_MILITARY_ACADEMY");
    rows[2].rules.type_hash = GameCore::Utilities::MakeHash("BUILDING_STADIUM");
    rows[3].rules.type_hash = GameCore::Utilities::MakeHash("BUILDING_AQUATICS_CENTER");
    f.signals.buildings = rows;
    f.defs.districts = {{PlotYield::city_center}, {GameCore::Utilities::MakeHash("DISTRICT_ENCAMPMENT")},
        {GameCore::Utilities::MakeHash("DISTRICT_AERODROME")}, {GameCore::Utilities::MakeHash("DISTRICT_WATER_ENTERTAINMENT_COMPLEX")},
        {GameCore::Utilities::MakeHash("DISTRICT_ENTERTAINMENT_COMPLEX")}, {34567}};
    f.defs.districts[2].replaced_by = {5};
    PlotYield::DistrictState airport{5}, academy{1, true}, stadium{4, true}, aquatics{3, true};
    f.city.plot_state.districts = {&airport, &academy, &stadium, &aquatics};
    f.set_city(f.city.GetLocation(), 0, 42);
    const auto same = h.same_or_replacement;
    const Id replacements[]{0, 1, 2, 3};
    rows[4].replaces = replacements;
    std::vector<Id> seen;
    h.same_or_replacement = [&](auto defs, Id built, Id requested) {
        check(defs.data() == rows.data(), "live building definitions");
        seen.push_back(requested);
        return same(defs, built, requested);
    };
    GameCore::Game::History::BuildingConstructedMomentDispatcher d{h};
    f.game.game_attached = false;
    check(d.Initialize() && f.signals.building_constructed.Empty(), "no subscription when detached");
    f.game.game_attached = true;
    check(d.Initialize() && d.pairs[0].district == 2 && d.pairs[1].building == 1 &&
          d.pairs[2].district == 4 && d.pairs[3].building == 3, "cached stock pairs");
    auto build = [&](Id type) { d.OnBuildingConstructed(&f.city, type, f.p->index, true); };
    d.OnBuildingConstructed(nullptr, 0, 1, true);
    d.OnBuildingConstructed(&f.city, 0, 1, false);
    f.game.map = nullptr;
    build(1);
    f.game.map = &f.map;
    build(6);
    check(f.list.empty() && seen.empty(), "invalid event stops before checking districts");
    build(0);
    check(f.list.empty() && seen == std::vector<Id>{1, 2, 3}, "incomplete replacement ignored");
    seen.clear();
    airport.complete = true;
    const Id trait[]{8};
    h.traits[0].civilization = trait;
    h.traits[0].leader = std::span<const Id>{};
    rows[4].trait = 8;
    rows[4].rules.wonder = true;
    rows[4].tech_era = 1;
    rows[4].civic_era = 2;
    f.signals.building_constructed.Emit(&f.city, 4, f.p->index, true);
    check(f.list.size() == 3 && f.list[0].type == 0xd26a4edd &&
          f.list[0].location == f.city.GetLocation() && f.list[0].city_name == "North" &&
          f.list[1].type == 0x79fff832 && f.list[1].location == f.p->location &&
          f.list[1].city_name.empty() && f.list[2].type == 0x9376f9e6 &&
          f.list[2].city_name == "North" && f.list[2].location == f.p->location &&
          seen == std::vector<Id>{0}, "wonder, trait, first matching district in order");
    for (const auto& m : f.list)
        check(m.GetExtraData(building_type) == 4 && m.actor == 0, "building ID and actor");
    rows[4].civic_era = -1;
    build(4);
    check(f.list.size() == 4 && f.list.back().type == 0xd455d571 && seen == std::vector<Id>{0, 0},
          "old wonder repeats, duplicate trait and first district suppress further checks");
    rows[4].tech_era = -1;
    build(4);
    check(f.list.back().type == 0xd455d571, "missing prerequisite era");
    rows[4].civic_era = 0;
    build(4);
    check(f.list.back().type == 0xd26a4edd, "same era");
    rows[4].civic_era = 3;
    build(4);
    check(f.list.back().type == 0xd455d571, "tie favors current world era index");
    rows[5].trait = 8;
    h.traits[0].civilization.reset();
    h.traits[0].leader = trait;
    build(5);
    check(f.list.size() == 7, "both definitions required");
    h.traits[0].civilization = std::span<const Id>{};
    d.OnBuildingConstructed(&f.city, 5, -1, true);
    check(f.list.size() == 8 && f.list.back().type == 0x79fff832 && !f.list.back().location.IsValid(),
          "leader trait, new building, missing plot");
    build(1);
    build(2);
    build(3);
    check(f.list.size() == 11 && f.list[8].type == 0x64f5cebf && f.list[9].type == 0xe749e024 &&
          f.list[10].type == 0xb7bfa65c && f.scores.GetPlayerCurrentScore(0) == 11,
          "all four district awards reach score slot zero");
    f.verify_rng();
}

} // namespace

int main() {
    try {
        dispatcher_listeners();
        moments();
        recording();
        rejection();
        person_moment();
        signal_lifetime();
        signal_owner_lifetime();
        exploration();
        villages();
        founding_and_diplomacy();
        dispatcher_lifetimes();
        registry();
        artifacts();
        diplomacy_moments();
        advances();
        ages_and_governments();
        contacts();
        camps();
        levies();
        buildings();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}


// XP2 test 0x29dfba0 Moment::toString
// XP2 test 0x29dfe70 Moment::GenerateInstanceDescription
