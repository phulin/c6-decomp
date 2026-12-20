#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameEffects/Requirements/Collection.hpp"
#include "GameEffects/Collections/Roster.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/Collections/Trade.hpp"
#include "GameEffects/Effects/Production.hpp"
#include "GameCore/City/Gold.hpp"
#include "EffectOwnerFixture.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "YieldEffectFixture.hpp"

namespace {
namespace col = Simulation::Modifiers::Collections;

struct VictoryRoster : OwnerFixture {
    col::Roster roster;
    Modifiers::Object home = ev::MakeObject(objects, 5), away = ev::MakeObject(objects, 2);
    col::Player first{std::make_shared<GameEffects::Objects::ModifierObject>(10), 0};
    col::Player second{std::make_shared<GameEffects::Objects::ModifierObject>(11), 1};
    col::Player rival{std::make_shared<GameEffects::Objects::ModifierObject>(12), 2};
    col::Player minor{std::make_shared<GameEffects::Objects::ModifierObject>(13), 3, false, true};
    col::Player dead{std::make_shared<GameEffects::Objects::ModifierObject>(14), 4, true, false, false};

    Modifiers::Object player_owner = objects.MakeObject(&game.players[0]);

    VictoryRoster() {
        config.slots[0].team = 5;
        first.team = second.team = minor.team = 5;
        rival.team = 2;
        dead.team = 8;
        roster.alive = {&second, &dead, &minor, &rival, &first};
        roster.majors = {&second, &dead, &rival, &first};
    }
};

struct DelegatingOwner final : GameEffects::Objects::ModifierObject {
    Modifiers::Object target;
    std::vector<Modifiers::ObjectTypeId> queries;

    GameEffects::IModifierObjectInterface* QueryInterface(const GameEffects::ModifierObjectInterfaceTypeId& id,
                                                         bool report) override {
        check(report, "collection queries request diagnostics");
        queries.push_back(id);
        return target ? target->QueryInterface(id, report) : nullptr;
    }
};

void inferred_owners() {
    VictoryRoster f;
    f.roster.team_objects = &f.objects;
    auto players = f.roster.Factory(1, "COLLECTION_OWNER_PLAYER").value();
    auto units = f.roster.Factory(2, "COLLECTION_OWNER_UNIT").value();
    check(!players.create(f.first.object) && !units.create(f.player_owner), "missing owner interface");
    f.game.player_to_index[0] = 0;
    f.objects.rules[{ev::Source::promotion, 9}] = {17, {}};
    auto subtype = f.objects.MakePromotion(&f.unit, 9);
    auto proxy = std::make_shared<DelegatingOwner>();
    proxy->target = subtype;
    auto player = players.create(proxy);
    auto unit = units.create(proxy);
    check(proxy->queries == std::vector{GameEffects::IPlayerInterface::GetInterfaceTypeId(),
                                        GameEffects::IUnitInterface::GetInterfaceTypeId()},
          "query the delegated owner once per initialization");
    auto primary = f.objects.MakeObject(&f.unit);
    Modifiers::Objects out{f.home};
    check(player && unit && player->GetOwner() == proxy && unit->GetOwner() == proxy && player->GetItems(out) &&
          out == Modifiers::Objects{f.home, f.player_owner}, "infer primary player from promotion");
    check(unit->GetItems(out) && out == Modifiers::Objects{f.home, f.player_owner, primary},
          "infer primary unit and append");
    proxy->target.reset();
    proxy->queries.clear();
    check(!player->OnInitialize() && !unit->OnInitialize() && player->Items(out) &&
          out == Modifiers::Objects{f.player_owner} && unit->Items(out) && out == Modifiers::Objects{primary} &&
          proxy->queries == std::vector{GameEffects::IPlayerInterface::GetInterfaceTypeId(),
                                        GameEffects::IUnitInterface::GetInterfaceTypeId()},
          "missing interfaces preserve both cached primary objects without querying during enumeration");
    std::weak_ptr<DelegatingOwner> lifetime = proxy;
    proxy.reset();
    check(!unit->Initialize(f.player_owner) && !lifetime.expired() && player->Initialize(subtype) &&
          lifetime.expired(), "replacing the last collection owner releases its delegate");
    f.grants.State(0).units.erase(42);
    check(unit->Items(out) && out == Modifiers::Objects{primary} && !unit->Initialize(subtype) &&
          !unit->GetItems(out) && out == Modifiers::Objects{primary}, "stale unit clears cache on lookup");
    f.processor.players[0].valid = false;
    check(!player->Initialize(subtype) && !player->GetItems(out), "stale player lookup");
}

void reset_collections(OwnerFixture& f) {
    using GameCore::Utilities::MakeHash;
    auto prior = f.game.signals;
    {
        col::Roster supplied_roster;
        Modifiers::EffectBindings custom;
        custom.objects = &f.objects;
        const auto type = MakeHash("COLLECTION_MAJOR_PLAYERS");
        auto supplied = std::make_shared<Modifiers::CollectionFactory>(
            supplied_roster.Factory(type, "COLLECTION_MAJOR_PLAYERS").value());
        custom.modifiers.collections.push_back(supplied);
        GameEffects::Instance first{f.objects.pool, std::move(custom)};
        auto& factories = first.collectionFactories();
        check(factories.front() == supplied &&
              std::ranges::count_if(factories, [type](auto& row) { return row->type == type; }) == 1,
              "explicit collection takes precedence");
        auto it = std::ranges::find_if(factories, [](const auto& row) {
            return row->type == MakeHash("COLLECTION_ALL_PLAYERS");
        });
        check(it != factories.end(), "default factory alongside explicit collection");
        auto all = (*it)->create({});
        check(all && !prior->player_revived.Empty(), "first effects instance subscribed");
    }
    check(prior->player_revived.Empty(), "release old game subscriptions");
    f.game.signals = init::make_signals();
}

void default_collections() {
    using GameCore::Utilities::MakeHash;
    OwnerFixture f;
    CityTransfer::World world{f.cities};
    CityTransfer::Player player{world, 0};
    CityTransfer::Roster roster{player};
    f.game.lists.alive = {2, 1, 0};
    f.game.lists.majors = {1, 0};
    for (int id : f.game.lists.alive) {
        f.game.players[id].id = id;
        f.game.player_to_index[id] = id;
        f.processor.players[id].valid = true;
        f.processor.players[id].alive = id != 1;
        f.config.slots[id].level = id == 2 ? init::free_cities : init::major;
    }
    PlayerPromotions promotions{f.gameplay, 5, {}, {}};
    bool ready = false, notify = false;
    GameCore::Unit::Experience xp{f.unit, f.unit.health, promotions, ready, notify};
    f.unit.roster = &f.grants;
    f.grants.experience = [&](auto& subject) -> GameCore::Unit::Experience& {
        check(&subject == &f.unit, "experience belongs to trained unit");
        return xp;
    };
    f.game.players[0].game = &f.game;
    GameCore::Player::CulturalIdentity identity{};
    identity.Initialize(&f.game.players[0]);
    Identity::Context context{.map = &f.map};
    Governors::Rules rules;
    Governors::Site site{f.key.id, f.city.identity};
    site.city = &f.city;
    GameCore::Player::Governors governors{identity, context, rules, {&site, 1}};
    auto* governor = governors.Add();
    governor->owner = 0;
    reset_collections(f);
    Modifiers::EffectBindings bindings;
    bindings.objects = &f.objects;
    const auto training = MakeHash("MODIFIER_CITY_TRAINED_UNITS_ADJUST_XP_BONUS");
    bindings.modifiers.rows.push_back({MakeHash("COLLECTION_CITY_TRAINED_UNITS"),
                                        MakeHash("EFFECT_ADJUST_UNIT_EXPERIENCE_MODIFIER"), training});
    GameEffects::Instance effects{f.objects.pool, std::move(bindings)};
    auto make = [&](const char* name, const Modifiers::Object& owner) {
        const auto& factories = effects.collectionFactories();
        const auto match = [&](const auto& item) { return item && item->type == MakeHash(name); };
        check(std::ranges::count_if(factories, match) == 1, "one default roster factory");
        return (*std::ranges::find_if(factories, match))->create(owner);
    };
    auto& signals = f.game.GetSignals();
    const auto calls = f.gameplay.GetCallCount();
    {
        const auto primary = f.objects.MakeObject(&f.game.players[0]);
        check(effects.pool().FindObject(primary->GetInstanceId()) == primary, "current pool owns primary identity");
        const auto minor = f.objects.MakeObject(&f.game.players[2]);
        const auto unit = f.objects.MakeObject(&f.unit);
        const auto city = f.objects.MakeObject(&f.city);
        f.objects.rules[{ev::Source::building, 1}] = {MakeHash("BUILDING_BARRACKS"), {}};
        const auto district = f.objects.MakeBuilding(f.district.native, 1);
        const auto improvement = ev::MakeObject(f.objects, GameEffects::ImprovementReference(f.cities, &f.p, 3, 0));
        const auto official = ev::MakeObject(f.objects, governors, governor, 1, 0);
        check(!make("COLLECTION_CITY_TRAINED_UNITS", official), "unassigned governor has no city");
        governor->assigned = site.key();
        auto appointed = make("COLLECTION_CITY_TRAINED_UNITS", official);
        check(bool(appointed), "resolve governor's assigned city");
        auto all = make("COLLECTION_ALL_PLAYERS", primary);
        auto major = make("COLLECTION_MAJOR_PLAYERS", primary);
        auto cities = make("COLLECTION_PLAYER_CITIES", district);
        auto units = make("COLLECTION_PLAYER_UNITS", unit);
        auto owner = make("COLLECTION_OWNER_CITY", improvement);
        auto trained = make("COLLECTION_CITY_TRAINED_UNITS", district);
        check(all && major && cities && units && owner && trained &&
              !make("COLLECTION_PLAYER_CITIES", {}) &&
              !make("COLLECTION_CITY_TRAINED_UNITS", primary), "resolve live owner interfaces");
        Modifiers::Objects out;
        check(all->Items(out) && out == Modifiers::Objects{minor, primary} &&
              major->Items(out) && out == Modifiers::Objects{primary}, "manager order and alive filter");
        check(cities->Items(out) && out == Modifiers::Objects{city} &&
              owner->Items(out) && out == Modifiers::Objects{city} &&
              units->Items(out) && out == Modifiers::Objects{unit}, "primary subjects from indirect owners");
        f.city.queue.effects.delayed_death = true;
        f.unit.operations.delayed_death = true;
        check(cities->Items(out) && out.empty() && units->Items(out) && out.empty() &&
              trained->IsStreamingCollection() && !trained->GetItems(out), "live death filters and stream");
        std::string log;
        auto watch = [&](auto& collection, char tag, Modifiers::Object expected) {
            collection->GetOnItemsAddedOrRemoved().Subscribe([&, tag, expected](const auto& item, bool add) {
                check(item == expected, "event uses the primary object");
                log += tag;
                log += add ? '+' : '-';
            });
        };
        check(cities->OnInitialize() && units->OnInitialize() && trained->OnInitialize() &&
              all->OnInitialize() && major->OnInitialize(), "refresh existing subscriptions");
        Modifiers::Objects player_events;
        all->GetOnItemsAddedOrRemoved().Subscribe([&](const auto& item, bool) { player_events.push_back(item); });
        watch(cities, 'c', city);
        watch(units, 'u', unit);
        watch(trained, 't', unit);
        watch(major, 'm', primary);
        watch(appointed, 'g', unit);
        // Exercise the archived training effect without the separate unit-class requirements.
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->type = training;
        definition->id = "TRAINING_TEST";
        definition->arguments.emplace_back("Amount", "25");
        auto& system = effects.GetModifierSystem();
        auto effect = system.AttachModifier(district, definition, true);
        check(!effect.code && effect.modifier && effect.modifier->GetSubjects().empty(),
              "building attaches a stream without applying to existing units");
        signals.city_built.Emit(&f.city, false);
        signals.city_destroyed.Emit(&f.city);
        f.city.queue.effects.delayed_death = false;
        f.unit.operations.delayed_death = false;
        signals.city_built.Emit(&f.city, true);
        signals.unit_created.Emit(&f.unit, &f.city);
        signals.unit_initialized.Emit(&f.unit, nullptr);
        auto& other = f.cities.players[2].cities.try_emplace(f.key.id, WorkerCityID{2, f.key.id}, f.religion).first->second;
        signals.city_built.Emit(&other, false);
        signals.unit_initialized.Emit(&f.unit, &other);
        governor->assigned = {-1, 0};
        auto district_lookup = std::move(f.objects.district);
        f.objects.district = {};
        signals.unit_initialized.Emit(&f.unit, &f.city);
        check(effect.modifier->GetSubjects().empty() && xp.general_q8 == 256,
              "unrelated origin or missing district cannot grant experience");
        f.objects.district = std::move(district_lookup);
        signals.unit_initialized.Emit(&f.unit, &f.city);
        check(effect.modifier->GetSubjects() == Modifiers::Objects{unit} && xp.general_q8 == 320,
              "native experience effect applied through the building owner");
        system.ClearModifier(effect.modifier);
        effect.modifier.reset();
        check(xp.general_q8 == 256, "removing the reversible training modifier restores experience");
        governor->assigned = site.key();
        signals.unit_initialized.Emit(&f.unit, &f.city);
        signals.unit_destroyed.Emit(&f.unit);
        signals.player_initialized.Emit(&f.game.players[2]);
        signals.player_destroyed.Emit(0);
        signals.player_revived.Emit(&f.game.players[0]);
        check(player_events == Modifiers::Objects{minor, primary, primary}, "all players includes non-major events");
        check(log == "c-c+u+t+g+t+u-m-m+", "transfer, training origin and major filters");
    }
    check(signals.city_built.Empty() && signals.city_destroyed.Empty() &&
          signals.unit_created.Empty() && signals.unit_initialized.Empty() && signals.unit_destroyed.Empty() &&
          signals.player_initialized.Empty() && signals.player_revived.Empty() && signals.player_destroyed.Empty() &&
          calls == f.gameplay.GetCallCount(), "roster disconnect without gameplay RNG");
}

void live_subjects() {
    VictoryRoster f;
    auto& roster = f.roster;
    check(!roster.Factory(1, "COLLECTION_TEAM_UNITS"), "need game and object pool");
    roster.team_objects = &f.objects;
    f.game.lists.alive = {2, 1, 3, 0};
    for (int id : f.game.lists.alive) {
        f.game.players[id].id = id;
        f.processor.players[id].valid = true;
        f.processor.players[id].alive = id != 3;
        f.config.slots[id].team = id == 2 ? 2 : 5;
    }
    CityTransfer::World transfers{f.cities};
    f.cities.transfers = &transfers;
    f.city.identity.capital = true;
    auto add = [&](int id, std::uint32_t serial, bool capital) -> auto& {
        auto& city = f.cities.players[id].cities.try_emplace(serial, WorkerCityID{id, serial}, f.religion).first->second;
        city.identity.capital = capital;
        return city;
    };
    auto& foreign = add(2, 0x10002, true);
    auto& minor = add(1, 0x10003, true);
    auto& town = add(1, 0x20001, false);
    auto& dead = add(3, 0x10000, true);
    add(0, 0x10001, true).queue.effects.delayed_death = true;
    auto& army = f.grants.State(1).units;
    auto& first = army.try_emplace(0x20001, 1, 3, 0x20001).first->second;
    army.try_emplace(0x10002, 1, 3, 0x10002).first->second.operations.delayed_death = true;
    auto& last = army.try_emplace(0x10003, 1, 3, 0x10003).first->second;
    GameCore::Player::Districts manager;
    f.game.players[0].districts = &manager;
    manager.districts.emplace(f.district.id, &f.district);
    auto& signals = f.game.GetSignals();
    const auto calls = f.gameplay.GetCallCount();
    auto object = [&](const auto& value) { return f.objects.MakeObject(&value); };
    {
        auto make = [&](const char* name) {
            auto factory = roster.Factory(10, name).value();
            auto proxy = std::make_shared<DelegatingOwner>();
            auto view = factory.create(proxy);
            Modifiers::Objects out{f.home};
            check(view && factory.type == 10 && !view->IsStreamingCollection(), "bound snapshot");
            if (name != std::string_view("COLLECTION_ALL_CAPITAL_CITIES")) {
                const auto guid = GameEffects::ITeamInterface::GetInterfaceTypeId();
                check(proxy->queries.empty() && view->GetItems(out) && out == Modifiers::Objects{f.home} &&
                      proxy->queries == std::vector{guid}, "query on enumeration, missing team leaves output intact");
                proxy->target = f.player_owner;
                check(view->GetItems(out) && proxy->queries == std::vector{guid, guid},
                      "retry the delegated team on the next snapshot");
            }
            return view;
        };
        auto all = make("COLLECTION_ALL_CAPITAL_CITIES");
        auto capitals = make("COLLECTION_TEAM_CAPITAL_CITIES");
        auto cities = make("COLLECTION_TEAM_CITIES");
        auto districts = make("COLLECTION_TEAM_DISTRICTS");
        auto units = make("COLLECTION_TEAM_UNITS");
        Modifiers::Objects out{f.home};
        check(all->GetItems(out) && out == Modifiers::Objects{f.home, object(foreign), object(minor),
              object(dead), object(f.city)}, "all capitals trusts GetAlive, skips delayed death");
        check(capitals->Items(out) && out == Modifiers::Objects{object(minor), object(f.city)},
              "team capitals recheck life");
        check(cities->Items(out) && out == Modifiers::Objects{object(town), object(minor), object(f.city)},
              "player order then slot order");
        check(units->Items(out) && out == Modifiers::Objects{object(first), object(last), object(f.unit)},
              "unit order and delayed death");
        check(districts->Items(out) && out.empty(), "incomplete district");
        f.state.complete = true;
        check(districts->Items(out) && out == Modifiers::Objects{f.objects.MakeObject(f.district.native)}, "completed district");
        f.district.marked_for_delete = true;
        check(districts->Items(out) && out.empty(), "district marked for deletion");
        f.config.slots[0].team = 2;
        check(cities->Items(out) && out == Modifiers::Objects{object(foreign), object(f.city)} &&
              units->Items(out) && out == Modifiers::Objects{object(f.unit)}, "read current owner team");
        std::string events;
        all->GetOnChanged().Subscribe([&] {
            events += 'a';
            if (events == "a") check(all->OnInitialize(), "rebind during dispatch");
        });
        capitals->GetOnChanged().Subscribe([&] { events += 'c'; });
        cities->GetOnChanged().Subscribe([&] { events += 't'; });
        districts->GetOnChanged().Subscribe([&] { events += 'd'; });
        units->GetOnChanged().Subscribe([&] { events += 'u'; });
        signals.capital_city_changed.Emit(&minor);
        signals.player_destroyed.Emit(1);
        check(events == "acca", "rebind takes effect on next emission");
        transfers.state(minor).transferring = true;
        signals.city_built.Emit(&minor, true);
        signals.city_destroyed.Emit(&minor);
        check(events == "acca", "transfer suppresses both callbacks");
        transfers.state(minor).transferring = false;
        signals.city_built.Emit(&minor, false);
        signals.city_destroyed.Emit(&minor);
        signals.district_constructed.Emit(&f.district, false);
        signals.district_destroyed.Emit(&f.district);
        signals.unit_created.Emit(&first, nullptr);
        units->GetOnChanged().Subscribe([&] { units.reset(); });
        signals.unit_destroyed.Emit(&first);
        signals.unit_destroyed.Emit(&first);
        check(events == "accattdduu" && !units, "unfiltered invalidation and self-release");
    }
    check(signals.capital_city_changed.Empty() && signals.player_destroyed.Empty() &&
          signals.city_built.Empty() && signals.city_destroyed.Empty() &&
          signals.district_constructed.Empty() && signals.district_destroyed.Empty() &&
          signals.unit_created.Empty() && signals.unit_destroyed.Empty() &&
          f.gameplay.GetCallCount() == calls, "release all listeners without RNG");
}

void live_teams() {
    VictoryRoster f;
    auto& roster = f.roster;
    auto& signals = f.game.GetSignals();
    const auto calls = f.gameplay.GetCallCount();
    check(!roster.Factory(1, "COLLECTION_ALL_TEAMS"), "require a live object pool");
    roster.team_objects = &f.objects;
    f.game.lists.alive = {0, 1, 2, 3, 4};
    f.game.lists.majors = {0, 1, 2, 4};
    for (int id : f.game.lists.alive) {
        f.game.players[id].id = id;
        f.processor.players[id].valid = true;
        f.processor.players[id].alive = id != 4;
        f.config.slots[id].level = id == 3 ? init::free_cities : init::major;
        f.config.slots[id].team = id == 2 ? 2 : 5;
    }
    f.config.slots[4].team = 7;
    {
        auto all = roster.Factory(1, "COLLECTION_ALL_TEAMS")->create(f.home);
        auto factory = roster.Factory(2, "COLLECTION_MAJOR_OPPOSING_TEAMS").value();
        check(!factory.create({}) && !factory.create(f.first.object), "reject missing team interface");
        auto proxy = std::make_shared<DelegatingOwner>();
        proxy->target = f.player_owner;
        auto opponents = factory.create(proxy);
        check(all && opponents && all->OnInitialize() && opponents->OnInitialize() && proxy->queries.size() == 2,
              "rebind team signals after delegated lookup");
        proxy->target.reset();
        Modifiers::Objects out{f.away, f.away};
        check(all->GetItems(out) && out == Modifiers::Objects{f.away, f.home, f.away, f.home},
              "append and remove adjacent duplicates only, including earlier output");
        f.config.slots[0].team = 2;
        check(opponents->Items(out) && out == Modifiers::Objects{f.away}, "cached owner and live major teams");
        out = {f.away, f.home, f.away};
        Modifiers::Objects expected{f.home, f.away};
        std::sort(expected.begin(), expected.end());
        check(opponents->GetItems(out) && out == expected, "sort and deduplicate entire output");
        int changes = 0, opposing = 0;
        all->GetOnChanged().Subscribe([&] { ++changes; });
        opponents->GetOnChanged().Subscribe([&] { ++opposing; });
        signals.player_destroyed.Emit(4);
        signals.player_initialized.Emit(&f.game.players[1]);
        signals.player_revived.Emit(&f.game.players[3]);
        signals.player_initialized.Emit(&f.game.players[0]);
        signals.player_revived.Emit(&f.game.players[2]);
        check(changes == 5 && opposing == 3, "major opposing events include defeated players");
    }
    check(signals.player_initialized.Empty() && signals.player_destroyed.Empty() &&
          signals.player_revived.Empty() && f.gameplay.GetCallCount() == calls, "team teardown without RNG");
}

void capture_streams() {
    VictoryRoster f;
    auto& signals = f.game.GetSignals();
    const auto calls = f.gameplay.GetCallCount();
    f.roster.team_objects = &f.objects;
    for (int id : {0, 1, 2}) {
        f.game.player_to_index[id] = id;
        f.game.players[id].id = id;
        f.processor.players[id].valid = true;
        f.config.slots[id].level = id == 2 ? init::free_cities : init::major;
    }
    f.config.slots[1].team = 0;
    const auto new_owner = f.objects.MakeObject(&f.game.players[1]);
    const WorkerCityID key{1, 0x10001};
    auto& transferred = f.cities.players[1].cities.try_emplace(key.id, key, f.religion).first->second;
    const auto first = f.objects.MakeObject(&f.city);
    const auto second = f.objects.MakeObject(&transferred);
    {
        auto all = f.roster.Factory(1, "COLLECTION_ALL_CAPTURED_CITIES")->create(f.home);
        auto team = f.roster.Factory(2, "COLLECTION_TEAM_CAPTURED_CITIES")->create(f.home);
        auto player_factory = f.roster.Factory(3, "COLLECTION_PLAYER_CAPTURED_CITIES").value();
        auto player = player_factory.create(new_owner);
        auto fallback = player_factory.create(f.first.object);
        for (const auto& collection : {all, team, player, fallback}) {
            Modifiers::Objects out{f.home};
            check(collection && collection->OnInitialize() && collection->IsStreamingCollection() &&
                  !collection->GetItems(out) && out == Modifiers::Objects{f.home}, "stream has no snapshot");
        }
        Modifiers::Objects captures, team_captures, fallback_captures;
        auto listen = [](auto& stream, auto& log) {
            stream->GetOnItemsAddedOrRemoved().Subscribe([&log](const auto& object, bool added) {
                check(added, "capture stream add");
                log.push_back(object);
            });
        };
        listen(all, captures);
        listen(team, team_captures);
        fallback->GetOnItemsAddedOrRemoved().Subscribe([&](const auto& item, bool add) {
            check(item == first, "fallback subject");
            fallback_captures.push_back(add ? item : nullptr);
        });
        std::vector<bool> applications;
        Modifiers::Effect effect;
        effect.apply = [&](const auto& subject, auto) {
            applications.push_back(true);
            check(subject == second, "current city receives effect");
            return true;
        };
        effect.remove = [&](const auto& subject, auto) {
            applications.push_back(false);
            check(subject == second, "same city loses effect");
            return true;
        };
        GameEffects::Modifiers::DynamicModifier modifier(new_owner, std::make_shared<GameEffects::SimpleModifierDefinition>(),
                                            effect, {}, {}, player);
        modifier.Activate();
        signals.city_conquered.Emit(1, &f.city);
        signals.city_conquered.Emit(2, &transferred);
        check(modifier.GetSubjects().empty() && fallback_captures == Modifiers::Objects{first},
              "missing interface defaults to player zero, Free Cities origin skipped");
        signals.city_conquered.Emit(0, &transferred);
        signals.city_occupied.Emit(2, &transferred);
        signals.last_occupied.Emit(0, &f.city);
        check(modifier.GetSubjects() == Modifiers::Objects{second}, "ignore other owners and Free Cities removals");
        signals.city_occupied.Emit(0, &transferred);
        check(modifier.GetSubjects().empty(), "occupation removes modifier subject");
        f.game.player_to_index[1] = -1;
        signals.city_conquered.Emit(0, &transferred);
        signals.last_occupied.Emit(0, &transferred);
        check(modifier.GetSubjects().empty(), "last occupation also removes subject");
        f.game.player_to_index[1] = 1;
        f.config.slots[1].team = 5;
        signals.city_conquered.Emit(0, &transferred);
        check(fallback_captures == Modifiers::Objects{first, nullptr}, "fallback occupation removal");
        check(applications == std::vector<bool>{true, false, true, false, true}, "ordered modifier changes");
        check(captures == Modifiers::Objects{first, second, second, second, second} &&
              team_captures == Modifiers::Objects{second, second},
              "factory team remains zero for nonzero owner, current team and valid slot required");
    }
    check(signals.city_conquered.Empty() && signals.city_occupied.Empty() && signals.last_occupied.Empty() &&
          f.gameplay.GetCallCount() == calls, "capture signal teardown without RNG");
}

void team_players() {
    VictoryRoster f;
    auto& roster = f.roster;
    check(GameEffects::Collections::TeamPlayers::GetTypeName() == "COLLECTION_TEAM_PLAYERS" &&
          roster.Factory(1, "COLLECTION_TEAM_PLAYERS")->create(f.home), "team player factory");
    GameEffects::Collections::TeamPlayers players(roster);
    Modifiers::Objects out{f.away};
    check(players.Initialize(f.first.object) && players.GetItems(out) && out == Modifiers::Objects{f.away},
          "missing team interface leaves existing output alone");
    check(players.Initialize(f.player_owner) && players.OnInitialize() && players.GetItems(out) &&
          out == Modifiers::Objects{f.away, f.second.object, f.minor.object, f.first.object},
          "living team members include minors in roster order");
    f.config.slots[0].team = 2;
    check(players.Items(out) && out == Modifiers::Objects{f.rival.object}, "read team each time");
    f.config.slots[0].team = 5;
    int changes = 0;
    players.GetOnChanged().Subscribe([&] { ++changes; });
    players.OnPlayerRemovedFromOrAddedToGame();
    roster.player_destroyed.Emit(f.dead);
    roster.player_initialized.Emit(f.minor);
    roster.revived.Emit(f.rival);
    check(changes == 4, "every player change invalidates exactly once");
}

void opposing_players() {
    VictoryRoster f;
    auto& roster = f.roster;
    check(GameEffects::Collections::MajorOpposingPlayers::GetTypeName() == "COLLECTION_MAJOR_OPPOSING_PLAYERS" &&
          roster.Factory(1, "COLLECTION_MAJOR_OPPOSING_PLAYERS")->create(f.home), "opposing factory");
    GameEffects::Collections::MajorOpposingPlayers players(roster);
    check(!players.OnInitialize() && !players.Initialize(f.first.object) &&
          roster.player_initialized.Empty() && roster.player_destroyed.Empty() && roster.revived.Empty(),
          "missing owner or team interface rejects subscriptions");
    check(players.Initialize(f.player_owner) && players.OnInitialize(), "cache team");
    f.config.slots[0].team = 2;
    f.minor.team = 3;
    Modifiers::Objects out{f.away};
    check(players.GetItems(out) && out == Modifiers::Objects{f.away, f.rival.object},
          "append living opponents of the cached team");
    f.config.slots[0].team = 5;
    std::vector<int> events;
    players.GetOnItemsAddedOrRemoved().Subscribe([&](const Modifiers::Object& item, bool added) {
        events.push_back((added ? 1 : -1) * item->GetInstanceId());
    });
    for (auto* row : roster.alive) {
        roster.player_destroyed.Emit(*row);
        roster.player_initialized.Emit(*row);
        roster.revived.Emit(*row);
    }
    check(events == std::vector<int>{-14, 14, 14, -12, 12, 12},
          "item signals check major status and team even during death");
}

void major_teams() {
    VictoryRoster f;
    auto& roster = f.roster;
    check(GameEffects::Collections::MajorTeams::GetTypeName() == "COLLECTION_MAJOR_TEAMS" &&
          !roster.Factory(1, "COLLECTION_MAJOR_TEAMS"), "team factory needs object pool");
    const auto calls = f.gameplay.GetCallCount();
    const auto seed = f.gameplay.GetSeed();
    GameEffects::Collections::MajorTeams teams(roster);
    Modifiers::Objects out{f.home, f.away, f.home};
    check(!teams.GetItems(out) && out.size() == 3, "unbound pool rejects direct query");
    roster.team_objects = &f.objects;
    check(teams.OnInitialize(), "no owner required");
    Modifiers::Objects expected{f.home, f.away};
    std::sort(expected.begin(), expected.end());
    check(teams.GetItems(out) && out == expected, "sort and deduplicate the full output by pointer");
    check(teams.Items(out) && out == expected, "one pooled wrapper per living major team");
    int changes = 0;
    teams.GetOnChanged().Subscribe([&] { ++changes; });
    teams.OnPlayerRemovedFromOrAddedToGame(f.minor);
    teams.OnPlayerRemovedFromOrAddedToGame(f.dead);
    roster.player_initialized.Emit(f.minor);
    roster.revived.Emit(f.minor);
    roster.player_destroyed.Emit(f.minor);
    check(changes == 1, "only major events invalidate teams");

    Modifiers::EffectBindings bindings;
    const auto type = GameCore::Utilities::MakeHash("COLLECTION_MAJOR_TEAMS");
    bindings.modifiers.collections.push_back(std::make_shared<Modifiers::CollectionFactory>(
        roster.Factory(type, "COLLECTION_MAJOR_TEAMS").value()));
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects{pool, std::move(bindings)};
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->arguments = {{"CollectionType", "COLLECTION_MAJOR_TEAMS"}, {"Count", "1"}};
    GameEffects::Requirements::CollectionCountEquals last_team;
    check(last_team.Initialize({effects, def, f.home, f.home}) &&
          !last_team.IsMet(), "two major teams");
    f.first.alive = false;
    roster.player_destroyed.Emit(f.first);
    check(!last_team.IsMet(), "teammate remains");
    f.rival.alive = false;
    roster.player_destroyed.Emit(f.rival);
    check(last_team.IsMet(), "one surviving team");
    f.rival.alive = true;
    roster.revived.Emit(f.rival);
    roster.player_initialized.Emit(f.first);
    check(!last_team.IsMet() && changes == 5, "revival refreshes the collection requirement");
    check(calls == f.gameplay.GetCallCount() && seed == f.gameplay.GetSeed(), "no gameplay RNG draws");
}

void nested_victory_collections() {
    VictoryRoster f;
    f.first.object = f.player_owner;
    f.roster.alive = {&f.first, &f.rival};
    f.roster.majors = f.roster.alive;

    Modifiers::EffectBindings bindings;
    for (const auto* name : {"COLLECTION_TEAM_PLAYERS", "COLLECTION_MAJOR_OPPOSING_PLAYERS"})
        bindings.modifiers.collections.push_back(std::make_shared<Modifiers::CollectionFactory>(
            f.roster.Factory(GameCore::Utilities::MakeHash(name), name).value()));
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects{pool, std::move(bindings)};
    auto& system = effects.GetRequirementSystem();
    auto add_set = [&](const char* name, const char* requirement, GameEffects::ArgumentList args) {
        const auto type = GameCore::Utilities::MakeHash(requirement);
        auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(requirement, type);
        leaf->arguments = std::move(args);
        system.AddRequirementDefinition(leaf);
        system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            GameEffects::SimpleRequirementSetDefinition{{requirement}, name,
                GameCore::Utilities::MakeHash(GameEffects::RequirementSets::TestAll::GetTypeName())}));
    };
    add_set("MEMBER", "REQUIREMENT_COLLECTION_ALL_MET",
            {{"CollectionType", "COLLECTION_MAJOR_OPPOSING_PLAYERS"}, {"RequirementSetId", "OPPONENT"}});
    add_set("OPPONENT", "REQUIREMENT_NEVER_MET", {});
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->arguments = {{"CollectionType", "COLLECTION_TEAM_PLAYERS"}, {"RequirementSetId", "MEMBER"}};
    auto team = std::make_shared<GameEffects::Requirements::CollectionAnyMet>();
    check(team->Initialize({effects, def, f.home, f.home}) &&
          team->GetRequirements().size() == 1 && !team->IsMet(), "unmet opposing player requirement");
    f.rival.alive = false;
    f.roster.player_destroyed.Emit(f.rival);
    check(team->IsMet(), "last opposing major removed from member requirement");
    f.rival.alive = true;
    f.roster.revived.Emit(f.rival);
    check(!team->IsMet(), "revived opponent restores unmet requirement");
    team.reset();
    check(f.roster.player_destroyed.Empty() && f.roster.player_initialized.Empty() && f.roster.revived.Empty(),
          "releasing the graph disconnects both collections");
}

void resolution_prices() {
    using namespace Simulation::Modifiers;
    using GameCore::Utilities::MakeHash;
    Test::PlayerAmountFixture f;
    Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    PlayerUnitProduction units;
    units.entries.resize(1);
    units.entries[0].cost = 100;
    TrainingDefinition defs[1]{};
    UnitTraining training{defs, units, &f.city.city};
    PlayerPromotions promotions{f.gameplay, 5, {}, {}};
    Initialization::UnitManager unit_manager{f.roster.grants, training, promotions};
    f.roster.grants.unit_manager = &unit_manager;
    auto& queue = f.city.queue;
    queue.effects.units = &training;
    GameCore::Player::Treasury treasury{0};
    Simulation::Religion::FaithInputs inputs{.world = f.faith, .cities = {}};
    CityPurchase purchase{queue, 0, treasury, f.roster.grants.religion, inputs, f};
    f.game.lists.majors = {0};
    f.processor.players[0].alive = true;
    const auto collection = MakeHash("COLLECTION_MAJOR_PLAYERS");
    const auto type = MakeHash("MODIFIER_PLAYERS_ADJUST_UNIT_BUFF_PRODUCTION_YIELD");
    EffectBindings bindings;
    bindings.objects = &f.objects;
    bindings.modifiers.rows.push_back({collection, MakeHash("EFFECT_ADJUST_PLAYER_BUFF_UNIT_PRODUCTION_YIELD"), type});
    GameEffects::Instance effects{f.objects.pool, std::move(bindings)};
    auto& system = effects.GetModifierSystem();
    EventRules rules{f.objects, system};
    GameCore::Congress::Manager manager;
    ev::BindCongressObjects(rules, manager);
    const auto owner = ev::MakeCongressObject(f.objects);
    for (const auto& [name, amount] : {std::pair{"discount", "50"}, {"premium", "-100"}}) {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = name;
        def->type = type;
        def->arguments.emplace_back("Amount", amount);
        system.AddModifierDefinition(def);
    }
    const auto kind = Congress::TargetKind::yield;
    manager.target_definitions[kind] = {{71, "YIELD_PRODUCTION"}, {72, "YIELD_GOLD"}};
    manager.definitions = {{8, 108}};
    manager.definitions.front().effects = {{1, "discount"}, {2, "premium"}};
    GameCore::Congress::Resolution r(8, kind);
    r.winner = 0;
    r.options[0] = 1;
    r.target->SetFinalTarget(71);
    manager.ApplyResolution(r);
    {
        const auto modifiers = system.GetModifiersOwnedBy(owner);
        check(modifiers.size() == 1 && modifiers.front()->GetSubjects() == Modifiers::Objects{f.objects.MakeObject(f.game.GetPlayer(0))},
              "Congress applies the resolution to the live major player");
        const auto& args = modifiers.front()->GetDefinition()->GetArguments();
        check(args.size() == 2 && args[0].name == "Amount" && args[1].name == "YieldType",
              "Congress supplies the selected yield alongside the base amount");
    }
    check(queue.GetUnitProductionCost(0, 0) == 50 &&
          purchase.GetUnitPurchaseCost(PurchaseYield::gold, 0, 0) == 400, "production discount only");
    manager.RemoveEffects();
    check(system.GetModifiersOwnedBy(owner).empty() && queue.GetUnitProductionCost(0, 0) == 100,
          "session expiry removes the production discount");
    r.options[0] = 2;
    r.target->SetFinalTarget(72);
    manager.ApplyResolution(r);
    check(queue.GetUnitProductionCost(0, 0) == 100 &&
          purchase.GetUnitPurchaseCost(PurchaseYield::gold, 0, 0) == 800, "gold premium only");
    manager.RemoveEffects();
    check(purchase.GetUnitPurchaseCost(PurchaseYield::gold, 0, 0) == 400 &&
          units.GetFavoredProductionYield() == PurchaseYield::none, "gold premium expires");
}
} // namespace

int main() {
    inferred_owners();
    default_collections();
    live_subjects();
    live_teams();
    capture_streams();
    team_players();
    opposing_players();
    major_teams();
    nested_victory_collections();
    resolution_prices();
    OwnerFixture f;
    auto& objects = f.objects;
    GameEffects::ModifierSystem system;
    Modifiers::EventRules rules{objects, system};
    auto game = ev::MakeGameObject(objects, 0, 0);
    auto congress_owner = ev::MakeCongressObject(objects);
    check(game == ev::MakeGameObject(rules.objects, 0, 0) && game != ev::MakeGameObject(rules.objects, 0, 1) &&
          congress_owner == ev::MakeCongressObject(objects) && congress_owner != game,
          "game and congress share only identical owners");
    auto team = ev::MakeObject(objects, 1);
    check(team == ev::MakeObject(objects, 1) && team != ev::MakeObject(objects, 2), "team by ID");
    GameEffects::ImprovementReference key(f.cities, &f.p, 3);
    auto improvement = ev::MakeObject(objects, key);
    check(improvement == ev::MakeObject(objects, key), "shared improvement");
    ++key.owner;
    check(improvement != ev::MakeObject(objects, key), "snapshot distinguishes previous owner");

    GameCore::Player::CulturalIdentity player{0};
    Identity::Context context{.map = &f.map};
    Governors::Rules governor_rules;
    GameCore::Player::Governors governors{player, context, governor_rules};
    auto* governor = governors.Add();
    governor->owner = 0;
    auto owner = ev::MakeObject(objects, governors, governor, 1, -5);
    check(owner == ev::MakeObject(objects, governors, governor, 1, -5) &&
          owner != ev::MakeObject(objects, governors, governor, 1, 5) &&
          dynamic_cast<GameEffects::Objects::Governor&>(*owner).GetGovernor() == governor,
          "live governor with signed subtype value");

    namespace col = Modifiers::Collections;
    GameCore::Game::DiplomaticRelations diplomacy{4};
    Congress::EmergencyStore store;
    col::Roster roster;
    col::DiplomaticRoster groups{roster, store, diplomacy};
    GameCore::Trade::Manager manager(f.map);
    col::TradeRoster routes{groups, manager};
    Modifiers::AllianceEffects effects{system, diplomacy, objects};
    ev::BindRouteObjects(objects, routes, manager);
    const col::AllianceReference pair{1, 2, 6};
    auto alliance = ev::MakeObject(objects, pair);
    check(ev::MakeObject(objects, {2, 1, 6}) == alliance && groups.alliance_object(pair) == alliance &&
          groups.AllianceFor(alliance) == pair && !groups.AllianceFor(game), "canonical alliance owner");
    auto& world = f.mapInstance;
    auto reference = ev::MakeEmergencyReference(1, 7, -1);
    auto event = ev::MakeObject(objects, store, {world}, reference);
    check(reference == Congress::EmergencyStore::Key{1, 7, -1} && groups.EmergencyFor(event) == reference &&
          !groups.EmergencyFor(alliance) && event == ev::MakeObject(objects, store, {world}, reference),
          "emergency preserves wildcard start");
    const Trade::CityID a{1, 1}, b{2, 3};
    GameCore::Trade::Route route;
    route.Initialize(4, 1, {}, a, b, 6);
    auto active = routes.MakeObject(route);
    auto preview = routes.MakePotentialTradeRouteObject(a, b);
    check(active == routes.MakeTradeRouteObject(a, b) && active != routes.MakeTradeRouteObject(b, a) &&
          preview != active && preview == routes.MakePotentialTradeRouteObject(a, b) &&
          active->GetInstanceId() > 0 && preview->GetInstanceId() < 0, "separate preview pool");
    check(!dynamic_cast<GameEffects::ITradeRouteInterface&>(*preview).GetRoute(), "preview missing");
    auto& current = manager.CreateTempRoute(a, b, -1);
    check(dynamic_cast<GameEffects::ITradeRouteInterface&>(*preview).EditRoute() == &current,
          "existing owner resolves newly created preview");
}
