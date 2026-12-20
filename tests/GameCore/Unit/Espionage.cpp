#include "Simulation/FoundCity/Parameters.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Player/SpyRecords.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "DistrictAmountEffectFixture.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Definition/District.hpp"
#include "DiplomaticSubjects.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "SpyEffectFixture.hpp"
#include "UnitAmountEffectFixture.hpp"

#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "ConstructionFixture.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

void CheckEspionageAI(Simulation::Initialization::Initializer&, GameCore::City::Instance&,
                      GameCore::Rules::Espionage::Shared::Instance&, const std::function<void()>&, bool);

namespace {
using namespace Simulation;
using GameCore::UnitOperationTypes;
using Reductions = eastl::vector<GameCore::Unit::EspionageTimeReduction>;
using namespace Simulation::SpyOperations;
namespace init = Initialization;
constexpr Hash gain = 0xed72b77d, listen = 0xc70c4768, unit_id = 0x10001;
constexpr Hash sabotage = 0x09c1ecc1, siphon = 0x223eea54, steal = 0xd8687469, counter = 0x886ffcd1;
constexpr Hash rocket = 0xc31647e8;
constexpr Hash heist = 0x1cf0d742;
constexpr Hash recruit = 0xd575985b;
constexpr Hash scandal = 0x96b7df5a, unrest = 0xa5d4e1a9, neutralize = 0xc08a9ad9;
constexpr Hash travel = 0xb2cca377, breach = 0xf4921fdc;
constexpr PlotCoord away{5, 6};
constexpr PlotCoord here{6, 6}, invalid{-9999, -9999};
const ComponentID target{PlayerTypes(1), unit_id, ComponentID::UNIT};

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Test::ConstructionFixture, ops::Effects {
    init::GrantPlayer& player = grants.State(1);
    GameCore::Unit::Instance& record = player.units.try_emplace(unit_id, 1, 0, unit_id).first->second;
    ops::Operations& operations = record.operations;
    Simulation::Movement::Unit& mover = player.movement.units[unit_id];
    GameCore::Formation::Instance& formation = player.movement.formations[3];
    ops::Context ctx{1, unit_id, 1, -1, 10, -1, -1, true, true, true, false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    ops::FormationState group{formation, here, [this](auto) { return &actor; }};
    ops::MoveServices moves{player.movement, *this};
    GameCore::Unit::Operations::Manager actor{mover, operations, &cache, ctx, *this, &group, &moves};
    TurnUnit turn{mover, record.health, operations};
    UnitStart start;
    UnitStartActor& live = start.actors.try_emplace(unit_id, turn, actor).first->second;
    PlayerPromotions promotions{gameplay, 5, {}, {}};
    GameCore::Unit::Experience xp{record, record.health, promotions, live.can_promote, live.notify_needed};
    SpyUnit spy{xp};
    GameCore::Player::Espionage spies{1};
    UnitOperations::Definitions definitions{{{ops::skip_hash}, {gain}, {listen},
                                             {sabotage}, {siphon}, {steal}, {counter}, {travel},
                                             {rocket}, {heist}, {recruit}, {scandal}, {unrest}, {neutralize},
                                             {breach}}};
    Simulation::SpyOperations::Types types{definitions, {0, 9, 3, 3, 3, 3, 5, 7, 3, 3, 3, 3, 3, 3, 3}};
    Registry registry{definitions};
    TrainingDistricts training{map, {}};
    TeleportOperations::World placement{world, training};
    GameCore::Rules::Players::Shared::Instance rules{map, formation, player.movement.units, 1, 0};
    Simulation::Movement::Plot land;
    GameCore::Diplomacy::Manager sessions;
    GameCore::Game::DiplomaticRelations relations{2};
    GameCore::Player::Diplomacy diplomacy[2];
    Contact::Manager contacts{game, relations, sessions, 0};
    GameCore::Rules::Espionage::Shared::Instance missions{placement, contacts, types, registry, 10, 3};
    GameCore::Unit::Espionage& state = missions.units[1].try_emplace(unit_id, spy, types).first->second;
    PlotYield::DistrictState center{0, true};
    DistrictWork district{center, p->index};
    ZoningDefinition zoning[3]{};
    GameCore::Player::Districts district_owner{zoning, {0, 1, 2}};
    GameCore::City::Districts districts{district_owner, yields, {&district}};
    Id fallout = 0, jumps = 0;
    std::vector<Hash> log, kills;
    std::vector<ops::Event> events;
    std::vector<GameCore::Reporting::Notification::Instance> notices;
    std::vector<Id> reports;
    std::function<void(const GameCore::Reporting::Notification::Instance&)> at_notification{};

    Fixture() {
        gameplay.Initialize(917);
        grants.types.resize(2);
        grants.types[0].spy = true;
        record.citizen_name = 38;
        record.layer = 0;
        xp.level = 2;
        mover.type = 0;
        mover.owner = 1;
        mover.activity = ops::awake;
        mover.formation = 3;
        mover.base_moves = 2;
        mover.domain = 2;
        mover.remaining_q8 = formation.remaining_q8 = 512;
        formation.members.push_back(unit_id);
        turn.location = operations.location = here;
        ctx.map = &map;
        ctx.spy = true;
        ctx.visible_to_any_human = [](auto) { return false; };
        grants.occupants.AddUnit({PlayerTypes(1), unit_id, ComponentID::UNIT}, here, 0, map);
        grants.layer_zero_counts[p->index] = 1;
        plot.district = &center;
        city.identity.location = here;
        city.queue.effects.districts = &districts;
        districts.fallout_turns = [&](Id index) {
            check(index == p->index, "fallout plot");
            return fallout;
        };
        for (int i = 0; i < 2; ++i) {
            config.slots[i].level = init::major;
            diplomacy[i].player = i;
            relations.players[i] = &diplomacy[i];
            yields.players.slots[i] = {i, &viewer};
        }
        contacts.sources = {{.index = 4, .spy = true}, {.index = 5, .spy = true, .level_required = 2}};
        relations.effects.report = [&](Hash type, Id, Id, Id) { log.push_back(type); };
        missions.players.emplace(1, spies);
        missions.BindVisibility();
        BindTurnStart(start);
        spies.notify = [&](Id owner, const GameCore::Reporting::Notification::Instance& note) {
            check(owner == 1, "notification owner");
            log.push_back(note.type);
            notices.push_back(note);
            if (at_notification) at_notification(note);
        };
        spies.report_mission = [&](Hash type, Hash sub, Id owner, Id index) {
            check(type == 0x19087a58 && sub == 0x81c5bd7e && owner == 1 &&
                  Hash(index) < spies.history.size(), "history published before report");
            log.push_back(type);
            reports.push_back(index);
        };
        missions.kill = [&](Hash operation, GameCore::Unit::Operations::Manager& manager) {
            check(&manager == &actor, "kill actor");
            kills.push_back(operation);
        };
        placement.placement = [&](auto&) -> const GameCore::Rules::Players::Shared::Instance& { return rules; };
        rules.plot = [&](auto) -> const Simulation::Movement::Plot& { return land; };
        auto& effects = moves.ordinary;
        effects.report_move = [&](auto&, auto) { ++jumps; };
        effects.update_sight = [](auto&, auto) {};
        effects.improvement_moved = [](auto&, auto) {};
        effects.fortification_grants = [](auto) { return std::vector<Id>{}; };
        effects.aftermath = [](auto&, auto, auto) {};
        registry.Initialize();
        registry.RegisterAvailable({.spies = &missions});
        registry.Bind(ctx);
    }

    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id owner, Hash id, ops::Event event) override {
        check((owner == 1 && id == unit_id) || (owner == 0 && id == 2), "event target");
        log.push_back(Hash(event.type));
        events.push_back(event);
    }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
    ops::Request order(Hash hash) {
        ops::Request request;
        check(registry.MakeRequest(hash, {}, request) &&
              bool(request.parameters) == (hash == counter || hash == travel),
              "mission request parameters");
        return request;
    }
};

void escape_wake() {
    Fixture f;
    GameCore::XP2::Unit::Commands::Manager commands;
    commands.Initialize();
    UnitCommands::Actor actor{f.actor, f.record};
    GameCore::Unit::Commands::Request wake;
    check(commands.MakeRequest(UnitCommands::wake, {}, wake), "registered Wake");
    f.state.SetOperation(siphon);
    f.state.SetIsEscaping(true);
    f.mover.activity = ops::sleep;
    const auto draws = f.gameplay.GetCallCount();
    check(!commands.CanStart(actor, wake, true) && !commands.CanStart(actor, wake),
          "mission escape vetoes preview and full Wake");
    commands.Execute(actor, wake);
    check(f.mover.activity == ops::sleep && f.events.empty() && f.operations.queue.empty() &&
          f.state.IsEscapingSpy(), "Wake cannot interrupt an escape after mission removal");
    f.state.SetIsEscaping(false);
    commands.Execute(actor, wake);
    check(f.mover.activity == ops::awake && f.events.back().subtype == UnitCommands::wake &&
          f.gameplay.GetCallCount() == draws, "Wake reads the changed mission flag without a draw");
}

void rule_component() {
    GameCore::Rules::Manager rules;
    rules.Register("ESPIONAGE", {});
    check(!GameCore::Rules::Espionage::Instance::Get(rules), "no spy rule before creation");
    rules.CreateRules();
    auto* state = GameCore::Rules::Espionage::Instance::Get(rules);
    check(state == rules.GetRules(0x34668093), "live espionage rule");
    check(state && state->GetID() == GameCore::Utilities::MakeHash("ESPIONAGE"), "registered spy rule ID");
    state->last_read_version = UINT32_MAX;
    state->InitializePostLoad();
    check(state->last_read_version == UINT32_MAX, "post-load preserves archive version");
    state->Initialize();
    check(!state->last_read_version, "new spy rules clear archive version");
    state->last_read_version = 9;
    rules.InitializeRules();
    check(!state->last_read_version, "rule manager dispatches fresh initialization");
}

void registration() {
    Fixture f;
    auto& w = f.missions;
    Registry empty{f.definitions};
    check(GameCore::Unit::Operations::SpyGainSources::GetOperationType(empty) == -1 &&
          GameCore::Unit::Operations::SpyListeningPost::GetOperationType(empty) == -1, "unregistered operations");
    GameCore::Unit::Operations::SpyGainSources base_gain(w);
    GameCore::Unit::Operations::SpyListeningPost base_post(w);
    GameCore::Unit::Operations::XP1::SpyGainSources active_gain(w);
    GameCore::Unit::Operations::XP1::SpyListeningPost active_post(w);
    const GameCore::Unit::Operations::SpyBaseHandler& common = active_post;
    check(&common.world == &w && common.hash == listen && base_gain.hash == gain &&
          base_post.hash == listen && active_gain.hash == gain, "handler construction");
    check(GameCore::Unit::Operations::SpyGainSources::GetOperationHash() == gain && GameCore::Unit::Operations::XP1::SpyGainSources::GetOperationHash() == gain &&
          GameCore::Unit::Operations::SpyListeningPost::GetOperationHash() == listen && GameCore::Unit::Operations::XP1::SpyListeningPost::GetOperationHash() == listen,
          "shared hash across overrides");
    check(GameCore::Unit::Operations::SpyGainSources::Create(w)->hash == gain && GameCore::Unit::Operations::SpyListeningPost::Create(w)->hash == listen &&
          GameCore::Unit::Operations::XP1::SpyGainSources::Create(w)->hash == gain && GameCore::Unit::Operations::XP1::SpyListeningPost::Create(w)->hash == listen,
          "factories");
    check(GameCore::Unit::Operations::SpyGainSources::Register(empty, w) && GameCore::Unit::Operations::SpyListeningPost::Register(empty, w) &&
          GameCore::Unit::Operations::SpyGainSources::GetOperationType(empty) == 1 && GameCore::Unit::Operations::SpyListeningPost::GetOperationType(empty) == 2 &&
          GameCore::Unit::Operations::XP1::SpyGainSources::Register(empty, w) && GameCore::Unit::Operations::XP1::SpyListeningPost::Register(empty, w) &&
          GameCore::Unit::Operations::XP1::SpyGainSources::GetOperationType(empty) == 1 && GameCore::Unit::Operations::XP1::SpyListeningPost::GetOperationType(empty) == 2 &&
          dynamic_cast<GameCore::Unit::Operations::XP1::SpyGainSources*>(empty.GetHandler(1)) &&
          dynamic_cast<GameCore::Unit::Operations::XP1::SpyListeningPost*>(empty.GetHandler(2)), "runtime overrides");
    check(f.types.GetIndex(gain) == 1 && f.types.GetTypeIndex(2) == 2 &&
          f.types.GetTypeIndex(77) == -1 && f.types.GetIndex(0xdeadbeef) == -1 &&
          f.types.GetTurns(1) == 9, "definition lookup");
    std::vector<GameCore::Unit::Operations::Node> nodes{{f.order(listen)}, {f.order(gain)}};
    PopFront(nodes);
    check(nodes.size() == 1 && nodes.front().runtime_id == 1, "raw pop shifts");
    PopFront(nodes);
    PopFront(nodes);
    check(nodes.empty(), "raw pop clears");
}

void archived_registry() {
    // linux-operation-registry/native-1.json. Unrelated rows have synthetic hashes.
    Fixture f;
    std::vector<GameCore::Definition::UnitOperation> slots;
    for (Hash i = 0; i < 63; ++i) slots.push_back({0x10000000 + i});
    const std::map<Id, Hash> expected{{39, counter}, {40, rocket}, {41, gain}, {42, heist},
                                     {43, listen}, {44, recruit}, {45, sabotage}, {46, siphon},
                                     {47, steal}, {48, travel}, {57, scandal}, {58, unrest}, {59, neutralize},
                                     {62, breach}};
    for (auto [index, hash] : expected) slots[index].hash = hash;
    const UnitOperations::Definitions rows{std::move(slots)};
    Simulation::SpyOperations::Types types{rows, std::vector<Id>(63)};
    Registry registry{rows};
    registry.Initialize();
    GameCore::Rules::Espionage::Shared::Instance world{f.placement, f.contacts, types, registry, 10, 3};
    GameCore::Unit::Operations::XP1::SpyCounterspy::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpyTravelNewCity::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpyGainSources::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpyListeningPost::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpyDisruptRocketry::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpyGreatWorkHeist::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpyRecruitPartisans::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpySabotageProduction::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpySiphonFunds::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpyStealTechBoost::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpyFabricateScandal::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpyFomentUnrest::Register(registry, world);
    GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor::Register(registry, world);
    check(GameCore::Unit::Operations::XP2::SpyBreachDam::GetOperationType(registry) == -1 &&
          GameCore::Unit::Operations::XP2::SpyBreachDam::Register(registry, world) &&
          GameCore::Unit::Operations::XP2::SpyBreachDam::GetOperationType(registry) == 62 &&
          dynamic_cast<GameCore::Unit::Operations::XP2::SpyBreachDam*>(registry.GetHandler(62)), "archive XP2 Breach Dam handler");
    check(dynamic_cast<GameCore::Unit::Operations::XP1::SpyFabricateScandal*>(registry.GetHandler(57)) &&
          dynamic_cast<GameCore::Unit::Operations::XP1::SpyFomentUnrest*>(registry.GetHandler(58)) &&
          dynamic_cast<GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor*>(registry.GetHandler(59)), "archive XP1 city handlers");
    check(registry.SlotCount() == 63 && dynamic_cast<GameCore::Unit::Operations::XP1::SpyGainSources*>(registry.GetHandler(41)) &&
          dynamic_cast<GameCore::Unit::Operations::XP1::SpyListeningPost*>(registry.GetHandler(43)), "archive slot and vtable identities");
    check(dynamic_cast<GameCore::Unit::Operations::XP1::SpyCounterspy*>(registry.GetHandler(39)) &&
          dynamic_cast<GameCore::Unit::Operations::XP1::SpyTravelNewCity*>(registry.GetHandler(48)), "archive assignment identities");
    check(dynamic_cast<GameCore::Unit::Operations::XP1::SpyDisruptRocketry*>(registry.GetHandler(40)) &&
          dynamic_cast<GameCore::Unit::Operations::XP1::SpyGreatWorkHeist*>(registry.GetHandler(42)) &&
          dynamic_cast<GameCore::Unit::Operations::XP1::SpyRecruitPartisans*>(registry.GetHandler(44)), "archive XP1 district handlers");
    for (auto [index, hash] : expected) {
        const auto* handler = registry.GetHandler(index);
        const auto params = handler->MakeParameters();
        check(handler->GetType() == index && handler->GetHash() == hash &&
              bool(params) == (hash == counter || hash == travel) &&
              registry.GetHandlerFromHash(hash) == handler && registry.GetHandlerIDFromHash(hash) == index,
              "archive handler mapping and parameter factory");
    }
}

void unit_state() {
    Fixture f;
    auto& state = f.state;
    state.SetOperation(listen);
    state.SetOperationEndTurn(18);
    state.SetOperationEndDestination(here);
    state.SetIsEscaping(true);
    state.SetEscapeRoute(4);
    state.SetStolenBoost(92);
    state.SetStolenGreatWork(1);
    state.ChangeSiphonedGold(100);
    state.ChangeSiphonedGold(-40);
    state.AddEspionageTimeReduction(listen, 10);
    check(f.operations.espionage_operation == 2 && state.GetOperationEndTurn() == 18 &&
          state.GetOperationEndDestination() == here && state.IsEscapingSpy() && state.GetEscapeRoute() == 4 &&
          state.GetStolenBoost() == 92 && state.GetStolenGreatWork() == 1 && state.GetSiphonedGold() == 60,
          "live operation and loot");
    const auto gold = state.GetLootName();
    check(std::string_view(gold.base.buffer.get(), gold.base.length) == "LOC_ESPIONAGEOVERVIEW_MISSIONOUTCOME_GOLD" &&
          gold.arguments.size() == 1 && gold.arguments[0].integer == 60, "gold precedes other loot");
    {
        Test::DefinitionContext host;
        auto& repo = host.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        auto tech = std::make_unique<GameCore::Definition::Technology>();
        tech->name = "LOC_TECH";
        const_cast<GameCore::Definition::TechnologyCollection&>(repo->GetTechnologyDefinitions()).push_back(std::move(tech));
        auto work = std::make_unique<GameCore::Definition::GreatWork>();
        work->m_Name = "LOC_ART";
        const_cast<GameCore::Definition::GreatWorkCollection&>(repo->GetGreatWorkDefinitions()).push_back(std::move(work));
        state.ChangeSiphonedGold(-60);
        state.SetStolenBoost(0);
        state.SetStolenGreatWork(0);
        const auto boost = state.GetLootName();
        check(std::string_view(boost.base.buffer.get(), boost.base.length) == "LOC_ESPIONAGE_ESCAPE_BOOST_LOOT" &&
              boost.arguments.size() == 1 && boost.arguments.front().kind == 5 &&
              std::string_view(boost.arguments.front().text->base.buffer.get()) == "LOC_TECH",
              "technology precedes Great Work");
        state.SetStolenBoost(-1);
        const auto art = state.GetLootName();
        check(std::string_view(art.base.buffer.get(), art.base.length) == "LOC_ART", "stolen work definition name");
    }
    f.missions.ResetSpyData(f.actor);
    const auto empty = state.GetLootName();
    check(std::string_view(empty.base.buffer.get(), empty.base.length) == "LOC_ESPIONAGE_NO_LOOT" &&
          !state.GetPursuingSpyName(f.missions).base.length, "empty loot and no guard");
    check(f.operations.espionage_operation == -1 && !state.GetOperationEndTurn() &&
          state.GetOperationEndDestination() == invalid && !state.IsEscapingSpy() &&
          state.GetEscapeRoute() == -1 && state.GetStolenBoost() == -1 && state.GetStolenGreatWork() == -1 &&
          !state.GetSiphonedGold() && state.reductions == Reductions{{UnitOperationTypes(2), 10}},
          "reset leaves promotion modifiers");
}

void timing() {
    Fixture f;
    auto& state = f.state;
    GameCore::Unit::Operations::SpyGainSources sources(f.missions);
    GameCore::Unit::Operations::SpyListeningPost post(f.missions);
    check(!f.missions.GetTimeToComplete(66, f.actor) && sources.GetTimeToComplete(f.actor) == 9 &&
          post.GetTimeToComplete(f.actor) == 3, "missing and unmodified durations");
    state.AddEspionageTimeReduction(gain, 5);
    state.AddEspionageTimeReduction(1, 5);
    check(state.GetEspionageTimeReduction(1) == 0 && state.GetEspionageTimeReduction(listen) == 10,
          "equal operation skipped");
    state.AddEspionageTimeReduction(listen, 20);
    state.AddEspionageTimeReduction(0, 99);
    check(state.reductions == Reductions{{UnitOperationTypes(1), 10}, {UnitOperationTypes(2), 20}, {UnitOperationTypes(0), 99}} &&
          state.GetEspionageTimeReduction(gain) == 20, "first different entry wins");
    f.grants.economic = Economic{150};
    f.player.culture.SetDominantOver(0, true);
    check(f.registry.GetTimeToComplete(1, f.actor) == 9 && f.registry.GetTimeToComplete(2, f.actor) == 3,
          "truncate percentage before applying speed");
    state.RemoveEspionageTimeReduction(2, 45);
    check(f.missions.GetTimeToComplete(gain, f.actor) == 13, "nonpositive net reduction ignored");
    state.RemoveEspionageTimeReduction(listen, -25);
    check(state.reductions == Reductions{{UnitOperationTypes(1), 10}, {UnitOperationTypes(0), 99}} &&
          f.missions.GetTimeToComplete(gain, f.actor) == 0, "remove zero, no minimum turn");
    state.AddEspionageTimeReduction(0, 20);
    check(f.missions.GetTimeToComplete(gain, f.actor) == -3, "signed result above 100 percent");
}

void history() {
    Fixture f;
    auto& p = f.spies;
    GameCore::Player::MissionHistoryRecord row;
    check(row.name == -1 && row.operation == -1 && row.city == 0 && row.target == -1 &&
          row.plot == -1 && row.turn == -1 && row.result == -1 && row.escape_result == -1 &&
          row.level == 1 && row.extra == -1, "mission defaults");
    p.UpdateWithEscapeResult(7, 1, f.city.key, 1, 3);
    for (Id result : {2, 4, 5}) p.AddSpyMission(f.types, 31, result == 5 ? 8 : 7, gain,
                                               f.city.key, 6, result, 2, 11);
    const auto& rows = p.GetMissionHistories();
    check(rows.size() == 3 && rows[0].operation == 1 && rows[0].turn == 31 && rows[2].extra == 11 &&
          f.reports == std::vector<Id>{2}, "pending escape results suppress report");
    p.UpdateWithEscapeResult(7, 1, {1, 42}, 3, 8);
    p.UpdateWithEscapeResult(7, 2, f.city.key, 3, 8);
    p.UpdateWithEscapeResult(7, 1, f.city.key, 3, 5);
    p.UpdateWithEscapeResult(7, 1, f.city.key, 4, 1);
    check(rows[0].escape_result == -1 && rows[1].escape_result == 4 && rows[1].level == 5 &&
          rows[2].escape_result == -1 && f.reports == std::vector<Id>{2,1,1},
          "latest exact match and highest observed level");
}

void eligibility() {
    Fixture f;
    auto& w = f.missions;
    GameCore::Unit::Operations::SpyGainSources shared_gain(w);
    GameCore::Unit::Operations::SpyListeningPost shared_post(w);
    GameCore::Unit::Operations::XP1::SpyGainSources sources(w);
    GameCore::Unit::Operations::XP1::SpyListeningPost post(w);
    const auto a = f.order(gain);
    const auto b = f.order(listen);
    const auto allowed = [&](bool first, bool second) {
        for (bool visible : {false, true}) {
            check(sources.CanStart(f.actor, a, here, visible) == first &&
                  post.CanStart(f.actor, b, here, visible) == second, "active eligibility");
        }
    };
    check(sources.CanStart(nullptr, a, {}, false) && post.CanStart(nullptr, b, {}, true) &&
          shared_gain.CanStart(nullptr, a, {}, false) && shared_post.CanStart(nullptr, b, {}, false),
          "null unit queries");
    allowed(true, true);
    f.mover.type = 1;
    allowed(false, false);
    f.mover.type = 99;
    allowed(true, true);
    f.mover.type = 0;
    f.operations.location = invalid;
    allowed(false, false);
    f.operations.location = {4, 4};
    allowed(true, true);
    check(!sources.CanStart(f.actor, a, invalid, false) &&
          !post.CanStart(f.actor, b, PlotCoord{4, 4}, false), "invalid target and noncity");
    f.operations.location = here;
    f.plot.owner = 1;
    allowed(false, false);
    f.plot.owner = 0;
    f.relations.SetIsAllied(1, 0, 0, 10);
    allowed(false, false);
    f.relations.SetIsAllied(1, 0, -1, -1);
    f.config.slots[0].level = Contact::minor;
    allowed(false, false);
    check(shared_gain.CanStart(f.actor, a, here, true) && shared_post.CanStart(f.actor, b, here, false),
          "shared handlers allow minors");
    f.config.slots[0].level = init::major;
    f.state.SetOperation(gain);
    allowed(false, false);
    check(shared_gain.CanStart(f.actor, a, here, false) && shared_post.CanStart(f.actor, b, here, false),
          "shared handlers omit active mission gate");
    f.state.SetOperation(UINT32_MAX);
    f.spies.sources.push_back(SpyRecords::Source(f.city.key, 11));
    allowed(false, true);
    check(!shared_gain.CanStart(f.actor, a, here, false), "source turns positive");
    f.spies.sources.front().m_iExpireTurn = f.ctx.turn;
    allowed(true, true);
    f.fallout = 1;
    check(w.IsCityCenterContaminated(&f.city) && !w.IsCityCenterContaminated(nullptr) &&
          !shared_post.CanStart(f.actor, b, here, true), "live center contamination");
    allowed(false, false);
    const auto rows = f.defs.districts;
    f.defs.districts.clear();
    check(!w.IsCityCenterContaminated(&f.city), "missing center definition");
    f.defs.districts = rows;
    f.fallout = 0;
    auto& other = f.player.units.try_emplace(2u, 1, 0, 2u).first->second;
    other.operations.location = here;
    other.operations.espionage_operation = 1;
    check(w.DoesPlayerHaveMissionUnderwayAt(1, 1, here) &&
          !w.DoesPlayerHaveMissionUnderwayAt(1, 1, {1,1}), "operation and exact location");
    allowed(false, true);
    other.operations.espionage_operation = 2;
    allowed(true, false);
    other.operations.delayed_death = true;
    allowed(true, true);
    other.operations.delayed_death = false;
    other.type = 1;
    allowed(true, true);
    check(f.events.empty() && f.operations.queue.empty() && f.gameplay.GetCallCount() == 0,
          "queries consume no RNG or operations");
}

void spy_visibility() {
    Fixture f;
    auto& w = f.missions;
    f.state.SetOperation(listen);
    check(!w.GetSpyingOnLevel(1, 0) && w.GetSpyNameIndex(1, 0) == -1, "no pending operation");
    f.operations.queue = {{f.order(gain)}, {f.order(listen)}};
    check(!w.GetSpyingOnLevel(1, 0), "only front operation counts");
    f.state.SetOperation(UINT32_MAX);
    PopFront(f.operations.queue);
    check(w.GetSpyingOnLevel(1, 0) == 2 && w.GetSpyNameIndex(1, 0) == 38 &&
          !w.GetSpyingOnLevel(1, 1), "queue alone grants visibility");
    GameCore::Game::Gossip::Manager records{f.contacts};
    records.spies = &w;
    GameCore::Game::Gossip::TurnVisibility row;
    row.SetViewingPlayer(1);
    row.SetViewedPlayer(0);
    row.SetSource(5);
    row.SetVisibility(0);
    records.AddTurnVisibility(row);
    check(records.history.at(0).GetSourceNameIndex() == 38 && !f.gameplay.calls,
          "spy source writes the listening agent even at zero visibility without a draw");
    auto& second = f.player.units.try_emplace(2u, 1, 0, 2u).first->second;
    second.operations = f.operations;
    second.citizen_name = 12;
    bool ready = false, notify = false;
    GameCore::Unit::Experience xp{second, second.health, f.promotions, ready, notify};
    xp.level = 4;
    SpyUnit spy{xp};
    w.units.at(1).try_emplace(second.id, spy, f.types);
    check(w.GetSpyingOnLevel(1, 0) == 2 && w.GetSpyNameIndex(1, 0) == 38,
          "first roster slot wins over higher level");
    f.operations.delayed_death = true;
    check(w.GetSpyingOnLevel(1, 0) == 4 && w.GetSpyNameIndex(1, 0) == 12, "skip delayed death");
    row.SetVisibility(2);
    records.AddTurnVisibility(row);
    check(records.history.at(1).GetSourceNameIndex() == 12 && !f.gameplay.calls,
          "spy name resolved again when the diplomatic level changes");
    second.operations.location = invalid;
    check(!w.GetSpyingOnLevel(1, 0) && w.GetSpyNameIndex(1, 0) == -1, "off map");
}

void gain_handler() {
    Fixture f;
    GameCore::Unit::Operations::SpyGainSources handler(f.missions);
    const GameCore::Unit::Operations::Node node{f.order(gain)};
    f.operations.queue.push_back(node);
    ops::StartData start;
    handler.Start(f.actor, node, start);
    check(start.action && !start.remove && f.events.back() == ops::Event{ops::EventType::started, gain} &&
          f.operations.espionage_operation == 1 && f.state.end_turn == 19, "gain start event");
    ops::ProcessingData data{.done = true, .action = true};
    check(!handler.Update(f.actor, node, data) && !data.done && data.action &&
          !f.mover.remaining_q8 && !f.formation.remaining_q8, "gain finishes moves");
    data.done = true;
    check(handler.CheckComplete(f.actor, node, data) && !data.done, "gain remains queued");
    check(!handler.TurnStartCheck(nullptr) && !handler.TurnStartCheck(&f.actor), "early check");
    f.ctx.turn = 19;
    f.plot.city_id = 999;
    check(!handler.TurnStartCheck(&f.actor) && f.state.end_turn == 19, "missing city waits");
    handler.ResolveOperation(f.actor);
    check(f.spies.sources.empty() && !f.state.end_turn && f.operations.espionage_operation == -1,
          "missing city direct resolution");
    f.plot.city_id = 42;
    f.state.SetOperation(gain);
    f.state.SetOperationEndTurn(19);
    f.state.SetEscapeRoute(3);
    handler.ResolveOperation(f.actor);
    check(f.spies.sources == std::vector{SpyRecords::Source(f.city.key, 46)} &&
          f.notices.back().location == here && f.notices.back().type == 0xb0314391 &&
          f.state.escape_route == 3 && f.operations.queue.size() == 1, "gain resolves before queue cleanup");
    check(!handler.Deactivate(f.actor, node) && f.jumps == 1 && f.state.escape_route == -1 &&
          f.operations.queue.size() == 1 && f.events.back().type == ops::EventType::deactivated,
          "gain delegates queue removal to manager");
}

void post_handler() {
    Fixture f;
    GameCore::Unit::Operations::SpyListeningPost handler(f.missions);
    const GameCore::Unit::Operations::Node node{f.order(listen)};
    f.operations.queue.push_back(node);
    ops::StartData start;
    handler.Start(f.actor, node, start);
    check(start.action && !start.remove && f.events.back() == ops::Event{ops::EventType::started, listen} &&
          f.operations.espionage_operation == 2 && f.state.end_turn == 13 &&
          f.diplomacy[1].GetVisibilityOn(0) == 2, "post starts with visibility");
    ops::ProcessingData data{.done = true, .action = true};
    check(!handler.Update(f.actor, node, data) && !data.done && data.action &&
          !f.mover.remaining_q8 && !f.formation.remaining_q8, "post finishes moves");
    data.done = true;
    check(handler.CheckComplete(f.actor, node, data) && !data.done &&
          !handler.TurnStartCheck(&f.actor), "post remains queued");
    f.plot.city_id = 999;
    handler.ResolveOperation(f.actor);
    check(!f.state.end_turn && f.operations.espionage_operation == -1 && f.operations.queue.size() == 1 &&
          f.diplomacy[1].GetVisibilityOn(0) == 2 && f.notices.empty() && f.spies.history.empty(),
          "missing city leaves queue and visibility alone");
    f.plot.city_id = 42;
    f.state.SetIsEscaping(true);
    check(!handler.Deactivate(f.actor, node) && !f.state.escaping && f.jumps == 1 &&
          f.operations.queue.empty() && !f.diplomacy[1].GetVisibilityOn(0) &&
          f.events.back().type == ops::EventType::deactivated, "post pop before visibility");
    f.operations.queue.push_back(node);
    f.plot.city_id = 999;
    handler.Deactivate(f.actor, node);
    check(f.kills == std::vector<Hash>{UINT32_MAX}, "post uses no operation on lost city");
}

void abort_mission() {
    Fixture f;
    auto& w = f.missions;
    f.operations.location = invalid;
    f.state.SetOperation(gain);
    w.AbortMission(gain, f.actor);
    check(f.events.empty() && f.operations.espionage_operation == 1, "off-map abort ignored");
    f.operations.location = here;
    f.plot.city_id = 999;
    w.JumpToCityCenter(f.actor, gain);
    check(f.kills == std::vector<Hash>{gain}, "lost city calls kill");
    f.plot.city_id = 42;
    f.city.identity.location = {5,6};
    w.JumpToCityCenter(f.actor, gain);
    check(f.operations.location == PlotCoord{5,6} && f.group.location == PlotCoord{5,6} &&
          f.grants.occupants.IsUnitAt({PlayerTypes(1), unit_id, ComponentID::UNIT}, 5, 6, 0), "return uses live map placement");
    auto& next = f.yields.plots.at(f.map.GetPlotIndex({5,6}));
    next.owner = 0;
    next.city_id = 42;
    f.mover.activity = ops::operation;
    f.log.clear();
    w.AbortMission(gain, f.actor);
    check(f.operations.espionage_operation == -1 && f.mover.activity == ops::awake &&
          f.log == std::vector<Hash>{Hash(ops::EventType::activity), 0xfa75d2aa, 0x3b38bbc1, 0xc50ce99b} &&
          f.notices.back().target == target && f.events.back().subtype == 0xeed2453f,
          "abort resets, reports twice and notifies");
}

void queued() {
    Fixture f;
    auto& m = f.actor;
    f.grants.economic = Economic{150};
    f.state.AddEspionageTimeReduction(listen, 20);
    f.player.culture.SetDominantOver(0, true);
    check(m.Execute(f.order(gain)) == ops::Result::continued && f.state.end_turn == 19 &&
          f.operations.queue.size() == 1 && f.mover.activity == ops::operation &&
          !f.mover.CanMove(), "start through message and continue");
    f.ctx.turn = 11;
    f.mover.remaining_q8 = f.formation.remaining_q8 = 512;
    f.actor.UpdateAutomation();
    check(!f.mover.CanMove() && f.state.end_turn == 19 && f.operations.queue.size() == 1,
          "continuation consumes the next turn without restarting");
    f.ctx.turn = 18;
    f.start.TurnStartCheck(unit_id);
    check(f.spies.sources.empty() && f.operations.queue.size() == 1, "not due yet");
    f.ctx.turn = 19;
    f.at_notification = [&](const GameCore::Reporting::Notification::Instance& note) {
        check(note.type == 0xb0314391 && f.mover.activity == ops::awake &&
              f.operations.espionage_operation == 1 && f.spies.IsCityWithSources(f.city.key),
              "sources and awake precede notification, reset follows");
    };
    f.start.TurnStartCheck(unit_id);
    check(f.operations.queue.empty() && f.jumps == 1 && f.state.end_turn == 0 &&
          f.spies.GetSourceTurnsRemaining(&f.city.key, 19) == 40 &&
          !m.CanStart(f.order(gain)) && m.CanStart(f.order(listen)),
          "base turns times multiplier, scaled once");
    f.mover.remaining_q8 = f.formation.remaining_q8 = 512;
    f.ctx.turn = 20;
    check(m.Execute(f.order(listen)) == ops::Result::continued && f.state.end_turn == 23 &&
          f.diplomacy[1].GetVisibilityOn(0) == 2 && f.diplomacy[1].GetVisibilitySource(0) == 5,
          "post reads level from queue at dispatch");
    f.relations.SetIsAllied(1, 0, 0, 21);
    f.ctx.turn = 22;
    f.start.TurnStartCheck(unit_id);
    check(f.state.end_turn == 23, "listening post has no alliance abort check");
    f.at_notification = [&](const GameCore::Reporting::Notification::Instance& note) {
        check(note.target == target && f.operations.queue.size() == 1 && f.state.end_turn == 23 &&
              f.diplomacy[1].GetVisibilityOn(0) == 2, "post notification before clearing");
    };
    f.log.clear();
    f.ctx.turn = 24;
    f.start.TurnStartCheck(unit_id);
    check(f.log == std::vector<Hash>{0xb391ca56, Hash(ops::EventType::activity), 0x3b09d4be, 0x19087a58} &&
          f.operations.queue.empty() && !f.diplomacy[1].GetVisibilityOn(0) && f.jumps == 1 &&
          f.spies.history.size() == 1, "post raw pop, wake, visibility and report");
    const auto& row = f.spies.history.front();
    check(row.name == 38 && row.operation == 2 && row.city == 42 && row.target == 0 &&
          row.plot == f.p->index && row.turn == 24 && row.result == 5 && row.level == 2 &&
          row.escape_result == -1 && row.extra == -1, "listening post history");
    f.spies.TurnStartExpireSources(59);
    check(f.spies.sources.empty() && f.gameplay.GetSeed() == 917 && !f.gameplay.GetCallCount(),
          "expiry and unchanged gameplay stream");
}

void interrupted() {
    Fixture f;
    f.actor.Execute(f.order(gain));
    f.relations.SetIsAllied(1, 0, 0, 11);
    f.ctx.turn = 11;
    f.start.TurnStartCheck(unit_id);
    check(f.spies.sources.empty() && f.operations.queue.empty() && f.jumps == 2 &&
          f.notices.size() == 1 && f.notices.front().type == GameCore::Player::Espionage::mission_aborted,
          "alliance abort, then queue deactivation also jumps");
    Fixture post;
    post.actor.Execute(post.order(listen));
    post.cache.location = here;
    post.actor.Clear();
    check(post.operations.queue.empty() && post.cache.location == invalid && !post.state.end_turn &&
          !post.diplomacy[1].GetVisibilityOn(0) && post.events.back().type == ops::EventType::emptied &&
          post.spies.history.empty(), "cancel deactivates after raw operation queue pop");
    Fixture tail;
    tail.actor.Execute(tail.order(listen));
    tail.actor.Add(tail.order(ops::skip_hash), ops::InsertMode::append);
    tail.ctx.turn = 13;
    tail.start.TurnStartCheck(unit_id);
    check(tail.operations.queue.empty() && tail.events.back().type == ops::EventType::emptied &&
          tail.events[tail.events.size()-2].first == Id(ops::skip_hash),
          "turn-start success also pops the shifted next order");
}

struct DistrictFixture : Fixture, Combat::HealthEffects, CityEndEffects {
    using Id = init::Id;
    Id plot_id = map.GetPlotIndex(away);
    PlotYield::DistrictState zone{1, true};
    DistrictWork work{zone, plot_id};
    PillageEffects pillage{map};
    ResourceClimate resources{};
    GameCore::Game::Climate::Manager climate{resources, &yields};
    GameCore::Unit::Manager lifetime{cities};
    GameCore::Game::RandomEvents damage{climate, builder, lifetime, *this, *this};
    GameCore::Player::Espionage defender{0};
    Elimination::Captivity prisoners;
    GameCore::City::Gold gold{7 * 256 + 255};
    PromotionUnitType promotion_type[1]{{0, 0}};
    std::vector<GameCore::Reporting::Notification::Instance> enemy_notices;
    std::vector<Id> pillaged, boosted;
    std::vector<Hash> signals, casualties;
    Id incursions = 0;
    bool detected = false;

    Relics::Rules art_rules{-1, {}, {{4}, {5}}, {{7, 5}}};
    Relics::Culture art{gameplay, art_rules};
    City home_city{1, 0};
    GameCore::City::Buildings home_buildings;
    GameCore::City::CulturalIdentity home{home_city, 1, {4, 6}};
    Relics::Buildings gallery{city.identity, city.buildings, {{1, {{7, 1}}}, {3, {{7, 3}}},
                                                             {0, {{8, 0}, {7}, {7, 2}}}}};
    Relics::Buildings vault{home, home_buildings, {{0, {{7}}}}};
    Relics::Player source{grants.State(0).religion, map, art, {&gallery, 1}};
    Relics::Player recipient{player.religion, map, art, {&vault, 1}};

    DistrictFixture() {
        art.works = {{0, 0, "", 1}, {1, 0, "", 2}, {1, 0, "", 3}, {1, 0, "", 4}};
        city.identity.great_works = gallery.GetNumGreatWorks(art);
        missions.culture.emplace(0, source);
        missions.culture.emplace(1, recipient);
        player.treasury.SetGoldBalance(3 * 256);
        auto& other = grants.State(0);
        techs.definitions = {{100}, {100}, {100}, {100, -1, true}};
        Simulation::Test::SetResearchNodes(techs, {{0}, {1}, {2}, {3}});
        techs.iteration = {GameCore::TechTypes{2}, GameCore::TechTypes{1}, GameCore::TechTypes{0}, GameCore::TechTypes{3}};
        techs.boosts = {{0, 50}, {1, 50}, {2, 50}};
        player.techs.Reset(techs);
        other.techs.Reset(techs);
        other.techs.acquired = {true, false, true, true};
        other.techs.boost_triggered[1] = true;
        relations.technologies = &techs;
        relations.sources[0].techs = &other.techs;
        relations.sources[1].techs = &player.techs;
        relations.critical_techs = {1, 2};
        player.research_effects.boost = [&](Research::BoostReport event, Id tech, Id, Id source) {
            check(source == 4, "spy Eureka source");
            if (event == Research::BoostReport::triggered) boosted.push_back(tech);
        };
        auto& site = yields.plots.at(plot_id);
        site.owner = 0;
        site.city_id = city.key.id;
        site.district = &zone;
        districts.districts.push_back(&work);
        districts.fallout_turns = [&](Id index) { return index == plot_id ? fallout : 0; };
        queue.effects.pillage = &pillage;
        work.cost = 80;
        queue.districts_q8.resize(3);
        queue.zoning_plots.resize(3, -1);
        queue.buildings_q8.resize(4);
        defs.buildings.resize(4);
        defs.yields.resize(6);
        const auto location = std::int16_t(plot_id);
        city.buildings.entries = {{location}, {location}, {location}, {std::int16_t(p->index)}};
        damage.buildings = {{20}, {100}, {80}, {100}};
        pillage.building_changed = [&](Id index, bool value) {
            check(value && city.buildings.IsPillaged(index), "pillage before report");
            pillaged.push_back(index);
        };
        grants.types[0].hash = 0xabcd;
        promotions.types = promotion_type;
        missions.max_level = 4;
        missions.source_bonus = 2;
        missions.damage = &damage;
        missions.city_gold.emplace(&city, gold);
        missions.players.emplace(0, defender);
        missions.captivity.emplace(0, prisoners);
        missions.incursion_signal = [&](Id target, Id owner) {
            check(target == 0 && owner == 1 && diplomacy[target].incursions.at(owner).at(0xc298a89c).back().turn
                  == ctx.turn, "incursion data before signal");
            ++incursions;
        };
        missions.signal = [&](Hash operation, Id owner, WorkerCityID key, bool discovered) {
            check(owner == 1 && key == city.key && operations.location == away, "mission signal before jump");
            signals.push_back(operation);
            detected = discovered;
        };
        missions.casualty_report = [&](Hash event, Hash type, Id owner, Id target, Id index) {
            check(event == 0x8282be20 && owner == 1 && operations.IsDelayedDeath(), "delayed before report");
            if (type == 0x71fac12e) check(index == 0 && target == 0, "capture index");
            casualties.push_back(type);
        };
        spies.city_at = [](PlotCoord) -> std::optional<WorkerCityID> { return {}; };
        spies.destroy = [&](SpyUnit& victim, bool delayed, Id killer) {
            check(delayed && killer == -1 && prisoners.spies.size() == 1 && spies.off_map.size() == 1,
                  "captor and off-map lists before destruction");
            cities.DelayedDestroy(&victim.experience.unit);
        };
        defender.notify = [&](Id owner, const GameCore::Reporting::Notification::Instance& note) {
            check(owner == 0, "target notification recipient");
            enemy_notices.push_back(note);
        };
        for (auto op : {rocket, heist, recruit, sabotage, siphon, steal, breach}) types.missions[op] = {1, 13, 1, 2, 1};
        check(dynamic_cast<GameCore::Unit::Operations::XP1::SpySabotageProduction*>(registry.GetHandlerFromHash(sabotage)) &&
              dynamic_cast<GameCore::Unit::Operations::XP1::SpySiphonFunds*>(registry.GetHandlerFromHash(siphon)) &&
              dynamic_cast<GameCore::Unit::Operations::XP1::SpyStealTechBoost*>(registry.GetHandlerFromHash(steal)) &&
              dynamic_cast<GameCore::Unit::Operations::XP2::SpyBreachDam*>(registry.GetHandlerFromHash(breach)),
              "shared registry installs district mission handlers");
        registry.Bind(ctx);
    }

    void deploy(Hash operation, Hash seed) {
        gameplay.Initialize(seed);
        const auto result = actor.Execute(order(operation));
        check(result == ops::Result::continued && operations.queue.size() == 1 &&
              operations.location == away && group.location == away && !mover.CanMove() &&
              !formation.remaining_q8 && state.end_turn == 13 && !gameplay.GetCallCount(),
              "district mission queued with live placement");
    }

    void due() {
        ctx.turn = 13;
        start.TurnStartCheck(unit_id);
        check(operations.queue.empty() && !state.end_turn && spies.history.size() == 1 &&
              spies.history.front().plot == plot_id && spies.history.front().turn == 13 &&
              gameplay.GetCallCount() == 1, "mission resolved through unit activation");
    }

    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
    void Kill(Combat::MeleeUnit&, bool, Id) override {}
    void StartDestroy(Hash, Id) override {}
    std::span<const Hash> DistrictOrder(Hash) const override { return {}; }
    TurnDistrict* FindDistrict(Id, Hash) override { return nullptr; }
    void SignalBesieged(Hash) override {}
    void NotifyBesieged(Id, Hash, Hash) override {}
    Id GarrisonHeal() const override { return 0; }
    bool IsMajor(Id) const override { return true; }
    bool CanRaze(Hash, Id) const override { return false; }
    void ReportDamage(Hash, Hash, Id, Id) override {}
};

using GameCore::Unit::Operations::SpyZombify;
constexpr Hash zombify = 0x8c676517;

struct ZombieFixture : DistrictFixture {
    struct Operation : GameCore::Definition::UnitOperation {
        using UnitOperation::UnitOperation;
        void chance(Id value) {
            if (!m_pkProperties) m_pkProperties = std::make_unique<GameCore::Definition::PropertyMap>(nullptr);
            m_pkProperties->SetVariant(GameCore::Utilities::MakeHash("SPY_OPERATION_CHANCE_TO_SPAWN_ZOMBIE"), value);
        }
    };
    GameCore::Definition::District target_district;
    void chance(Id value) {
        Operation row;
        static_cast<GameCore::Definition::UnitOperation&>(row) = *definitions.Find(zombify);
        row.chance(value);
        definitions = UnitOperations::Definitions({{ops::skip_hash}, {counter}, row});
    }
    struct Handler : SpyZombify {
        using SpyZombify::SpyZombify;
        using SpyZombify::SpawnSomeZombies;
        using SpyZombify::ResolveOperation;
    } handler{missions};

    ZombieFixture() {
        check(!registry.GetHandlerFromHash(zombify), "absent without mode definition");
        registry.Uninitialize();
        target_district.SetCollectionIndex(0);
        Operation row{zombify, true};
        row.chance(50);
        row.SetTargetDistrictReference(&target_district);
        row.SetBaseProbability(15);
        row.SetLevelProbChange(1);
        row.SetEnemyProbChange(3);
        row.SetEnemyLevelProbChange(1);
        row.SetTurns(8);
        definitions = UnitOperations::Definitions({{ops::skip_hash}, {counter}, row});
        types.turns.clear();
        registry.Initialize();
        registry.RegisterAvailable({.spies = &missions});
        registry.Bind(ctx);
        city.citizens.Initialize(city, 6);
        grants.types[1] = {.hash = GameCore::Utilities::MakeHash("UNIT_MODE_ZOMBIE"), .base_moves = 2, .combat = 20};
        grants.plot = [](const auto&, const GameCore::Map::IInstance::Plot&) { return init::PlacementPlot{.terrain = 0, .revealed = true}; };
        game.lists.barbarians = {2, 3};
    }
};

void zombify_handler() {
    ZombieFixture f;
    auto& handler = f.handler;
    Registry registry{f.definitions};
    check(SpyZombify::Create(f.missions)->GetHash() == zombify && SpyZombify::Register(registry, f.missions) &&
          SpyZombify::GetOperationType(registry) == 2 && dynamic_cast<SpyZombify*>(f.registry.GetHandler(2)),
          "Zombify registered through spy world");
    const auto request = f.order(zombify);
    const GameCore::Unit::Operations::Node node{request};
    auto can = [&] { return handler.CanStart(f.actor, request, here, true); };
    check(!handler.CanStart(nullptr, request, here, false) && !handler.CanStart(f.actor, request, away, false) &&
          !handler.CanStart(f.actor, request, invalid, false) && can(), "foreign city and valid spy");
    f.mover.type = 1;
    check(!can(), "non-spy");
    f.mover.type = 0;
    f.relations.SetIsAllied(0, 1, 0, 10);
    check(!can(), "allied city");
    f.relations.SetIsAllied(0, 1, -1, -1);
    f.state.SetOperation(zombify);
    f.fallout = 3;
    f.config.slots[0].level = Contact::minor;
    std::vector<Hash> targets;
    f.missions.target_plots = &targets;
    check(can() && targets == std::vector<Hash>{Hash(f.p->index)}, "busy, fallout and minor allowed");
    ops::StartData start;
    check(handler.GetTimeToComplete(f.actor) == 8 && !handler.TurnStartCheck(nullptr), "Zombify duration");
    handler.Start(f.actor, node, start);
    check(start.action && !start.remove && f.events.back() == ops::Event{ops::EventType::started, zombify} &&
          f.state.end_turn == 18 && f.operations.espionage_operation == 2 && !f.mover.CanMove(), "Zombify start");
    ops::ProcessingData data{.done = true, .action = true};
    check(!handler.Update(f.actor, node, data) && !data.done && data.action, "Zombify update");
    data.done = true;
    check(handler.CheckComplete(f.actor, node, data) && !data.done && !handler.TurnStartCheck(&f.actor),
          "Zombify remains pending");
    f.state.SetIsEscaping(true);
    check(!handler.Deactivate(f.actor, node) && f.state.escaping && f.state.end_turn == 18, "escape survives");
    f.state.SetIsEscaping(false);
    f.plot.city_id = -1;
    f.ctx.turn = 20;
    check(!handler.TurnStartCheck(&f.actor) && f.state.end_turn == 18, "missing city waits");
    handler.ResolveOperation(f.actor);
    check(f.operations.espionage_operation == -1 && !f.state.end_turn && f.spies.history.empty() &&
          !f.gameplay.GetCallCount(), "missing city resolution clears without roll");
}

void zombify_outcomes() {
    constexpr Hash seeds[] = {0, 1, 5, 2, 3, 8979};
    for (Id i = 0; i < 7; ++i) {
        ZombieFixture f;
        const bool minor = i == 6;
        const auto result = minor ? 0 : i;
        if (minor) f.config.slots[0].level = Contact::minor;
        f.gameplay.Initialize(seeds[minor ? 1 : i]);
        f.city.citizens.plots[0].ordinary = 1;
        f.city.citizens.plots[3].forced = 2;
        f.city.citizens.plots[7].ordinary = 1;
        std::vector<init::GrantStep> creation;
        f.grants.dispatch = [&](init::GrantStep step, Id owner, GameCore::Unit::Instance* unit, Id) {
            if (step != init::GrantStep::game_unit && step != init::GrantStep::player_unit) return;
            check(owner == 2 && unit && unit->type == 1 && f.notices.empty(), "created before success notice");
            creation.push_back(step);
            // The second creation must use the snapshot even after assignment changes.
            f.city.citizens.plots[3].forced = f.city.citizens.plots[7].ordinary = 0;
        };
        check(f.actor.Execute(f.order(zombify)) == ops::Result::continued, "Zombify queued");
        f.ctx.turn = 17;
        f.start.TurnStartCheck(unit_id);
        check(f.operations.queue.size() == 1 && !f.gameplay.GetCallCount(), "before deadline");
        f.ctx.turn = 18;
        f.start.TurnStartCheck(unit_id);
        check(f.operations.queue.empty() && !f.state.end_turn && f.spies.history.size() == 1 &&
              f.spies.history.front().plot == f.p->index && f.spies.history.front().result == result &&
              f.spies.history.front().extra == -1 && f.signals.empty(), "Zombify mission outcome");
        const bool escapes = result == 2 || result == 4;
        check(f.state.escaping == escapes && (f.operations.espionage_operation == 2) == escapes &&
              f.reports.empty() == escapes && f.gameplay.GetCallCount() == (result < 4 ? 1 : 4),
              "Zombify escape and draw count");
        if (result < 4) {
            check(!f.grants.players.contains(2) && f.operations.IsDelayedDeath() == (result < 2) &&
                  f.prisoners.spies.size() == (result == 1), "failure and minor capture conversion");
            continue;
        }
        check(f.notices.front().type == 0xeeb7c6d5 && f.notices.front().target == target &&
              f.enemy_notices.front().type == 0xff110dd1 && f.enemy_notices.front().location == here &&
              f.live.can_promote, "success notification targets and level");
        check(creation == std::vector{init::GrantStep::game_unit, init::GrantStep::player_unit,
                                      init::GrantStep::game_unit, init::GrantStep::player_unit},
              "unit manager creation signals in order");
        const auto& roster = f.grants.players.at(2);
        check(roster.units.size() == 2 && !f.grants.players.contains(3), "first barbarian and two spawns");
        // After the result draw, rolls are 10/15/62 or 50/37/39. Equality fails.
        auto it = roster.units.begin();
        for (int index : {result == 4 ? 0 : 3, result == 4 ? 3 : 7}) {
            const auto* plot = FoundCity::CityHexspace::GetPlotFromCityIndex(f.map, f.city, index);
            check(it->second.type == 1 && it->second.operations.location == plot->location,
                  "one roll per worked city index, including center");
            ++it;
        }
        check(f.gameplay.GetSeed() == (result == 4 ? 2692258143u : 1681907055u), "spawn RNG seed");
    }
}

void zombify_spawn() {
    ZombieFixture f;
    f.city.citizens.plots[0].ordinary = 1;
    f.handler.SpawnSomeZombies(nullptr);
    f.chance(-1);
    f.handler.SpawnSomeZombies(&f.actor);
    f.chance(100);
    f.game.lists.barbarians.clear();
    f.handler.SpawnSomeZombies(&f.actor);
    check(!f.gameplay.GetCallCount(), "invalid actor, chance and missing barbarian skip draw");
    f.game.lists.barbarians = {2};
    f.grants.plot = [](const auto&, const GameCore::Map::IInstance::Plot& p) {
        return init::PlacementPlot{.terrain = 0, .impassable = p.location == here, .revealed = p.location == away};
    };
    f.handler.SpawnSomeZombies(&f.actor);
    check(f.gameplay.GetCallCount() == 1 && f.grants.players.at(2).units.begin()->second.operations.location == away,
          "invalid worked tile relocates to alternate");
    f.grants.plot = [](const auto&, const GameCore::Map::IInstance::Plot&) {
        return init::PlacementPlot{.terrain = 0, .impassable = true};
    };
    f.handler.SpawnSomeZombies(&f.actor);
    check(f.gameplay.GetCallCount() == 2 && f.grants.players.at(2).units.size() == 2 &&
          !f.grants.players.at(2).units.rbegin()->second.operations.location.IsValid(),
          "no valid placement leaves newly created unit in roster off-map");
    f.relations.SetIsAllied(1, 0, 0, 10);
    f.state.SetOperation(zombify);
    f.state.SetOperationEndTurn(18);
    f.gameplay.Initialize(2);
    check(f.handler.TurnStartCheck(&f.actor) && f.notices.front().type == GameCore::Player::Espionage::mission_aborted &&
          f.spies.history.size() == 1 && f.spies.history.front().result == 3 && f.gameplay.GetCallCount() == 1,
          "alliance abort resets deadline and falls through to resolution");
}

struct CityMissionFixture : DistrictFixture {
    GameCore::Player::CulturalIdentity people[5]{{0}, {1}, {2}, {3}, {4}};
    const GameCore::City::CulturalIdentity* identities[1]{&city.identity};
    Identity::Context context{&map, people, identities};
    Governors::Rules rules;
    Governors::Site site{city.key.id, city.identity};
    GameCore::Player::Governors governor{people[0], context, rules, {&site, 1}};
    GameCore::Player::Governors friendly{people[1], context, rules, {&site, 1}};
    GameCore::Player::Governors foreign{people[2], context, rules, {&site, 1}};
    GameCore::Game::DiplomaticRelations envoy_relations{5};
    GameCore::Player::Diplomacy envoy_diplomacy[5];
    Influence::EnvoyOrders envoys{envoy_relations};
    GameCore::Player::Influence influence[5];
    DismissalCommands::Player levy[5];
    GameCore::Player::Espionage rival{2};
    Influence::EnvoyPlayer& recipient_envoys = envoys.players.emplace(0,
        Influence::EnvoyPlayer{influence[0], levy[0], Influence::Kind::minor}).first->second;
    eastl::vector<int>& received = recipient_envoys.received;
    std::vector<std::pair<Id, Id>> changes;
    std::vector<Hash> order_log;

    explicit CityMissionFixture(Hash operation) {
        cities.identities = &context;
        rules.governors.resize(1);
        for (auto* manager : {&governor, &friendly, &foreign}) {
            const Id owner = manager->player.id;
            missions.governors.emplace(owner, *manager);
            auto& g = manager->instances[0];
            g.owner = owner;
            g.type = 0;
            g.assigned = city.key;
            manager->sync();
        }
        for (Id i = 0; i < 5; ++i) {
            envoy_diplomacy[i].player = i;
            envoy_relations.players[i] = &envoy_diplomacy[i];
            levy[i].level = Influence::CivilizationLevel{i != 0, i == 0};
            if (i) envoys.players.emplace(i, Influence::EnvoyPlayer{influence[i], levy[i], Influence::Kind::major});
        }
        envoys.alive = {0, 1, 2};
        envoys.signals.received = [&](Id target, Id sender, Id delta) {
            check(target == 0, "envoy recipient");
            changes.emplace_back(sender, delta);
        };
        received[1] = 3;
        received[2] = 4;
        missions.envoys = &envoys;
        missions.city_rules = {1, 1, -7, -3, 2, 5, 5};
        missions.players.emplace(2, rival);
        missions.signal = [&](Hash hash, Id player, WorkerCityID key, bool discovered) {
            check(key == city.key && player == 1 && !xp.can_promote && !state.escaping && !jumps,
                  "mission signal before promotion, escape and jump");
            order_log.push_back(hash);
            detected = discovered;
        };
        at_notification = [&](const GameCore::Reporting::Notification::Instance& note) { order_log.push_back(note.type); };
        auto lost = [&](Id, const GameCore::Reporting::Notification::Instance& note) {
            order_log.push_back(note.type);
            enemy_notices.push_back(note);
        };
        rival.notify = lost;
        defender.notify = lost;
        game.lists.majors = {1, 2};
        if (operation == scandal) {
            config.slots[0].level = Contact::minor;
            people[0].major = false;
            people[0].minor = true;
        }
        districts.fallout_turns = [&](Id index) { return index == p->index ? fallout : 0; };
        types.missions[operation] = {-1, 13, 1, 2, 1};
    }
};

void city_mission_rules() {
    CityMissionFixture f(scandal);
    const CityMissionRules rules{1, 2, -3, -4, 5, 6, 7};
    check(rules.ScandalBaseEnvoysRemoved() == 1 && rules.ScandalLevelEnvoysRemoved() == 2 &&
          rules.UnrestBaseLoyaltyChange() == -3 && rules.UnrestLevelLoyaltyChange() == -4 &&
          rules.UnrestBaseIdentityChange() == 5 && rules.UnrestLevelIdentityChange() == 6 &&
          rules.NeutralizeGovernorBaseTurns() == 7, "signed city mission parameters");
    check(f.missions.IsMinor(0) && !f.missions.IsMinor(1), "minor player level");
}

template<class Handler>
void city_handler(Hash operation, Id index) {
    CityMissionFixture f(operation);
    Handler handler(f.missions);
    Registry registry{f.definitions};
    check(handler.GetHash() == operation && Handler::GetOperationHash() == operation &&
          Handler::Create(f.missions)->GetHash() == operation && Handler::GetOperationType(registry) == -1 &&
          Handler::Register(registry, f.missions) && Handler::GetOperationType(registry) == index &&
          dynamic_cast<Handler*>(registry.GetHandler(index)), "city operation registration");
    const auto request = f.order(operation);
    const GameCore::Unit::Operations::Node node{request};
    auto can = [&](bool preview) { return handler.CanStart(f.actor, request, here, preview); };
    check(!handler.CanStart(nullptr, request, here, false) && !handler.CanStart(f.actor, request, invalid, false) &&
          !handler.CanStart(f.actor, request, away, true) && can(false) && can(true), "foreign city query");
    f.mover.type = 1;
    check(!can(false), "non-spy rejected");
    f.mover.type = 0;
    f.state.SetOperation(gain);
    check(!can(true), "busy spy rejected in preview");
    f.state.SetOperation(UINT32_MAX);
    f.config.slots[0].level = operation == scandal ? init::major : Contact::minor;
    check(!can(false), "target level");
    f.config.slots[0].level = operation == scandal ? Contact::minor : init::major;
    f.relations.SetIsAllied(1, 0, 0, 10);
    check(can(true) == (operation == scandal), "alliance rule");
    f.relations.SetIsAllied(1, 0, -1, -1);
    f.fallout = 1;
    check(can(false) == (operation != neutralize), "only Neutralize Governor checks fallout");
    f.fallout = 0;
    auto& other = f.player.units.try_emplace(2u, 1, 0, 2u).first->second;
    other.operations.location = here;
    other.operations.espionage_operation = index;
    check(!can(true), "duplicate operation at target");
    other.operations.location = away;
    check(can(false), "operation elsewhere");
    ops::StartData start;
    check(handler.GetTimeToComplete(f.actor) == 3 && !handler.TurnStartCheck(nullptr), "mission duration");
    handler.Start(f.actor, node, start);
    check(start.action && !start.remove && f.events.back() == ops::Event{ops::EventType::started, operation} &&
          f.state.end_turn == 13 && f.operations.espionage_operation == index && f.mover.CanMove() && !f.jumps,
          "start leaves movement intact");
    ops::ProcessingData data{.done = true, .action = true};
    check(!handler.Update(f.actor, node, data) && !data.done && data.action && !f.mover.CanMove(),
          "update finishes moves");
    data.done = true;
    check(handler.CheckComplete(f.actor, node, data) && !data.done && !handler.TurnStartCheck(&f.actor),
          "early turn leaves mission active");
    f.state.SetIsEscaping(true);
    check(!handler.Deactivate(f.actor, node) && !f.jumps && f.state.escaping && f.state.end_turn == 13,
          "escape survives deactivation");
    f.state.SetIsEscaping(false);
    check(!handler.Deactivate(f.actor, node) && f.jumps == 1 && !f.state.end_turn &&
          f.operations.espionage_operation == -1 && f.events.back().type == ops::EventType::deactivated,
          "ordinary deactivation");
    f.plot.city_id = 999;
    f.state.SetOperation(operation);
    f.state.SetOperationEndTurn(20);
    handler.ResolveOperation(f.actor);
    check(f.operations.espionage_operation == -1 && !f.state.end_turn && f.spies.history.empty() &&
          !f.gameplay.GetCallCount(), "missing city skips the roll");
}

void envoy_distribution() {
    static_assert(std::is_abstract_v<GameCore::Unit::Operations::SpyBaseHandler>);
    static_assert(std::has_virtual_destructor_v<GameCore::Unit::Operations::SpyBaseHandler>);
    CityMissionFixture f(scandal);
    GameCore::Unit::Operations::XP1::SpyFabricateScandal handler(f.missions);
    const GameCore::Unit::Operations::XP1::SpyFabricateScandal::PlayerEnvoyRecord row{4, 3, 2};
    check(row.GetEnvoys() == 1, "effective holding after pending removal");
    f.game.lists.majors = {1, 2, 3, 4};
    f.envoys.alive = {0, 1, 2, 3, 4};
    f.envoys.minimum = 20;
    f.received[1] = 17;
    f.received[2] = 8;
    f.received[3] = 4;
    f.received[4] = 3;
    check(handler.DistributeEnvoyRemoval(0, 1, 0).empty() && f.changes.empty(), "zero removal");
    check(handler.DistributeEnvoyRemoval(0, 1, 2) == std::vector<Id>{2} && f.received[2] == 6,
          "unique leader removal capped at budget");
    f.changes.clear();
    check(handler.DistributeEnvoyRemoval(0, 1, 4) == std::vector<Id>{2, 3} &&
          f.changes == std::vector<std::pair<Id, Id>>{{2,-3}, {3,-1}} && !f.gameplay.GetCallCount() &&
          f.received[1] == 17, "level to runner-up then remove from full tie without a draw");
    f.changes.clear();
    // Tied roster [2,3,4] gives draw pool [3,4,2]. Seed 1 picks indices 0 then 1.
    f.gameplay.Initialize(1);
    check(handler.DistributeEnvoyRemoval(0, 1, 2) == std::vector<Id>{2, 3} &&
          f.changes == std::vector<std::pair<Id, Id>>{{2,-1}, {3,-1}} &&
          f.received[4] == 3 && f.gameplay.GetCallCount() == 2 && f.gameplay.GetSeed() == 2524885223u,
          "partial ties draw without replacement and apply changes in roster order");
}

void scandal_effects() {
    CityMissionFixture f(scandal);
    GameCore::Unit::Operations::XP1::SpyFabricateScandal handler(f.missions);
    auto& p = f.envoys.players.at(0);
    f.received[2] = 0;
    p.virtual_tokens[2] = 3;
    check(!handler.HasEnvoysToRemove(f.actor, nullptr) && !handler.HasEnvoysToRemove(f.actor, &f.city) &&
          !handler.CanStart(f.actor, {}, here, false), "neither own nor virtual tokens make a target");
    f.received[2] = 1;
    check(handler.HasEnvoysToRemove(f.actor, &f.city), "one rival envoy");
    check(handler.RemoveGovernors(f.actor, f.city) == std::vector<Id>{2} &&
          f.friendly.GetAssignedGovernor(f.city.key) && !f.foreign.GetAssignedGovernor(f.city.key) &&
          f.foreign.instances.at(0).neutralized == 0 && handler.RemoveGovernors(f.actor, f.city).empty(),
          "remove rival governors without neutralization");
    check(handler.RemoveEnvoys(f.actor, f.city) == std::vector<Id>{2} && f.received[2] == -2 &&
          p.virtual_tokens[2] == 3 && f.received[1] == 3, "removal uses effective envoy count");
    p.virtual_tokens[2] = 0;
    f.received[2] = 3;
    check(handler.RemoveEnvoys(f.actor, f.city) == std::vector<Id>{2} && !f.received[2] &&
          f.envoys.GetSuzerain(0) == 1 && !f.gameplay.GetCallCount(), "all rival envoys removed on equality");
    f.state.SetOperation(scandal);
    f.state.end_turn = 30;
    check(handler.TurnStartCheck(&f.actor) && !f.state.end_turn &&
          f.notices.back().type == GameCore::Player::Espionage::mission_aborted && f.spies.history.empty(),
          "loss of last envoy aborts early");
}

void unrest_effects() {
    CityMissionFixture f(unrest);
    GameCore::Unit::Operations::XP1::SpyFomentUnrest handler(f.missions);
    handler.ResolveFomentUnrest(f.actor, nullptr);
    handler.ResolveFomentUnrest(f.actor, &f.city);
    auto& identity = f.city.identity;
    check(identity.GetLoyalty() == 87 * 256 && identity.GetLastLoyaltyChnage() == -13 * 256 &&
          identity.accumulated.empty(), "loyalty uses signed base and current level");
    f.people[0].major = false;
    f.people[0].free_cities = true;
    f.context.signal = [&](const auto& c) {
        check(c.GetLoyalty() == 74 * 256 && c.accumulated.empty(), "loyalty signal precedes identity change");
    };
    handler.ResolveFomentUnrest(f.actor, &f.city);
    check(identity.GetAccumulatedIdentity(f.context, 1) == 12 * 256, "Free City accumulates attacker identity");
    f.context.signal = {};
    identity.loyalty_q8 = 12 * 256;
    identity.ChangeAccumulatedIdentity(f.context, 2, 15 * 256);
    handler.ResolveFomentUnrest(f.actor, &f.city);
    check(!identity.GetLoyalty() && identity.transfer_player == 2 &&
          identity.GetPotentialTransferPlayer(f.context) == 1,
          "zero loyalty selects the recipient before adding the new identity");
}

void neutralization_effects() {
    CityMissionFixture f(neutralize);
    GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor handler(f.missions);
    auto& g = f.governor.instances.at(0);
    g.neutralized = 2;
    f.grants.economic = Economic{150};
    check(handler.GetNeutralizationDuration(f.actor) == 10 && !handler.GetEnemyGovernor(nullptr) &&
          handler.GetEnemyGovernor(&f.city) == &g && !handler.NeutralizeGovernor(nullptr, f.actor, 5) &&
          handler.NeutralizeGovernor(&f.city, f.actor, 0) == &g && g.assigned == f.city.key,
          "speed scales the sum, nonpositive duration preserves assignment");
    f.governor.events.signal = [&](auto signal, const auto& instance, auto*, Id) {
        check(signal == Governors::Signal::removed && instance.neutralized == 2, "unassign before duration");
    };
    check(handler.NeutralizeGovernor(&f.city, f.actor, 10) == &g && !handler.GetEnemyGovernor(&f.city) &&
          g.neutralized == 12 && g.assigned == Governors::unassigned &&
          !handler.NeutralizeGovernor(&f.city, f.actor, 4), "add duration to former governor");
    f.state.SetOperation(neutralize);
    f.state.end_turn = 30;
    check(handler.TurnStartCheck(&f.actor) && !f.state.end_turn && !f.gameplay.GetCallCount() &&
          f.notices.back().type == GameCore::Player::Espionage::mission_aborted, "governor disappeared early");
}

void idle_spy_activation() {
    Fixture f;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player player{transfers, 1};
    CityTransfer::Roster roster{player};
    f.config.slots[1].level = Contact::minor;
    auto& owner = f.game.players[1];
    owner.id = 1;
    owner.game = &f.game;
    f.game.grants = f.record.roster = &f.grants;
    int queries = 0, reports = 0;
    f.grants.experience = [&](auto& unit) -> auto& {
        check(&unit == &f.record, "activation reads the live spy");
        ++queries;
        return f.xp;
    };
    roster.processed = [&](Hash id) {
        check(id == unit_id && f.record.HasProcessedTurn(), "processed flag precedes report");
        ++reports;
    };
    GameCore::AI::Espionage ai;
    ai.Initialize(&owner);
    auto activate = [&] { owner.GetSignals().turn_activate.Emit(2, true); };
    f.config.slots[1].status = 3;
    activate();
    f.config.slots[1].status = 2;
    f.record.controller = 7;
    activate();
    f.record.controller = UINT32_MAX;
    f.operations.location = {6, 99};
    activate();
    check(!queries && !reports, "human, controlled and off-map spies skip promotion checks");
    f.operations.location = here;
    activate();
    activate();
    check(queries == 2 && reports == 1 && !f.gameplay.GetCallCount(),
          "idle spy with no analyses is processed once without a gameplay roll");
}

void city_state_detection() {
    for (bool retain_worlds : {false, true}) for (Hash seed : {2, 3}) {
        CityMissionFixture f(scandal);
        f.gameplay.Initialize(seed);
        f.game.operations = &f.registry;
        UnitOperations::Worlds worlds{.spies = &f.missions};
        if (retain_worlds) f.game.operation_worlds = &worlds;
        const auto observe = f.missions.signal;
        f.missions.signal = [&](Hash hash, Id player, WorkerCityID key, bool detected) {
            observe(hash, player, key, detected);
            const auto& minor = f.game.players[0].GetEspionageAI();
            check(f.received[2] == 1 && !f.foreign.GetAssignedGovernor(f.city.key) &&
                  f.spies.history.empty() && minor.GetMostUsedSpyMission() == GameCore::UnitOperationTypes{detected ? 11 : 2},
                  "city-state observes scandal after governor and envoy removal, before promotion and history");
        };
        CheckEspionageAI(f.game, f.city, f.missions, [&] {
            check(f.actor.Execute(f.order(scandal)) == ops::Result::continued, "start Fabricate Scandal");
            f.ctx.turn = 13;
            f.start.TurnStartCheck(unit_id);
            check(f.received[2] == 1 && f.detected == (seed == 2) && f.spies.history.size() == 1 &&
                  f.gameplay.GetCallCount() == 1 && f.gameplay.GetSeed() == (seed == 2 ? 2207042835u : 3310558080u),
                  "city-state mission updates envoys and uses one gameplay roll");
        }, seed == 2);
    }
}

void city_outcomes() {
    for (Hash op : {scandal, unrest, neutralize}) {
        for (Hash seed : {2, 3}) {
            CityMissionFixture f(op);
            f.gameplay.Initialize(seed);
            const bool detected = seed == 2;
            check(f.actor.Execute(f.order(op)) == ops::Result::continued && f.operations.location == here &&
                  f.state.end_turn == 13 && !f.mover.CanMove() && !f.jumps, "city order stays at center");
            f.ctx.turn = 12;
            f.start.TurnStartCheck(unit_id);
            check(f.operations.queue.size() == 1 && !f.gameplay.GetCallCount(), "wait for deadline");
            f.relations.SetIsAllied(1, 0, 0, 12);
            f.fallout = 3;
            f.ctx.turn = 13;
            f.start.TurnStartCheck(unit_id);
            check(f.operations.queue.empty() && f.spies.history.size() == 1 && f.xp.can_promote &&
                  f.gameplay.GetCallCount() == 1 && f.gameplay.GetSeed() == (detected ? 2207042835u : 3310558080u),
                  "deadline resolves despite new alliance and contamination");
            const auto& row = f.spies.history.front();
            check(row.operation == f.types.GetIndex(op) && row.target == 0 && row.plot == f.p->index &&
                  row.extra == -1 && row.level == 3 && row.result == (detected ? 4 : 5) &&
                  f.detected == detected && f.state.escaping == detected && !f.state.end_turn &&
                  f.operations.espionage_operation == (detected ? row.operation : -1) &&
                  f.jumps == (detected ? 0 : 2), "success history, escape and manager deactivation");
            const Hash own = op == scandal ? 0xb8d11e4b : op == unrest ? 0x898b452a : 0x7f306589;
            const Hash loss = op == scandal ? 0x26235ad5 : op == unrest ? 0xf93b5168 : 0xe143d966;
            std::vector<Hash> expected{op, own, loss};
            if (detected) {
                expected.push_back(GameCore::Player::Espionage::escape_route);
                expected.push_back(GameCore::Player::Espionage::dragnet_priority);
            }
            check(f.order_log == expected && f.notices.front().target == target &&
                  f.enemy_notices.front().location == here, "signal and notifications precede escape");
            if (op == scandal) {
                check(f.received[2] == 1 && f.envoys.GetSuzerain(0) == 1 &&
                      !f.foreign.GetAssignedGovernor(f.city.key), "scandal updates governors and suzerainty");
            } else if (op == unrest) {
                check(f.city.identity.GetLoyalty() == 87 * 256, "unrest succeeds before escape decision");
            } else {
                check(f.governor.instances.at(0).neutralized == 7 &&
                      !f.city.identity.assigned_governor_pressure, "governor assignment and loyalty updated");
            }
        }
    }
    const Hash seeds[] = {0, 4, 1, 5}, next[] = {12345, 119106029, 1103527590, 1222621274};
    for (Hash op : {scandal, unrest, neutralize}) {
        for (Id i = 0; i < 4; ++i) {
            CityMissionFixture f(op);
            f.gameplay.Initialize(seeds[i]);
            if (op == scandal) GameCore::Unit::Operations::XP1::SpyFabricateScandal(f.missions).ResolveOperation(f.actor);
            if (op == unrest) GameCore::Unit::Operations::XP1::SpyFomentUnrest(f.missions).ResolveOperation(f.actor);
            if (op == neutralize) GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor(f.missions).ResolveOperation(f.actor);
            const Id result = op == scandal && i == 1 ? 0 : i;
            check(f.spies.history.front().result == result && f.prisoners.spies.size() == (result == 1) &&
                  f.operations.IsDelayedDeath() == (i < 2) && f.state.escaping == (i == 2) &&
                  f.gameplay.GetSeed() == next[i] && f.gameplay.GetCallCount() == 1 &&
                  f.city.identity.GetLoyalty() == 100 * 256 && f.governor.GetAssignedGovernor(f.city.key) &&
                  f.received[2] == 4, "one failure draw, with minor city capture converted to death");
        }
    }
    CityMissionFixture f(scandal);
    f.gameplay.Initialize(3);
    f.envoys.alive.push_back(3);
    f.game.lists.majors.push_back(3);
    GameCore::Player::Governors third{f.people[3], f.context, f.rules, {&f.site, 1}};
    f.missions.governors.emplace(3, third);
    f.received[3] = 4;
    f.missions.city_rules.level_envoys = 0;
    f.envoys.signals.received = [&](Id, Id player, Id delta) {
        check(player == 3 && delta == -1 && !f.foreign.GetAssignedGovernor(f.city.key) &&
              f.gameplay.GetCallCount() == 2, "governor removal and both draws precede envoy updates");
    };
    GameCore::Player::Espionage rival{3};
    f.missions.players.emplace(3, rival);
    rival.notify = [&](Id player, const GameCore::Reporting::Notification::Instance& note) {
        check(player == 3 && note.type == 0x26235ad5, "affected envoy owner notified");
        f.order_log.push_back(note.type);
    };
    GameCore::Unit::Operations::XP1::SpyFabricateScandal(f.missions).ResolveOperation(f.actor);
    check(f.received[3] == 3 && f.received[2] == 4 && f.enemy_notices.empty() &&
          f.order_log == std::vector<Hash>{scandal, 0xb8d11e4b, 0x26235ad5} &&
          f.gameplay.GetSeed() == 465823161 && f.gameplay.GetCallCount() == 2,
          "governor-only victim receives no envoy notice, one tie draw follows mission draw");
}

template<class Base, class Active>
void district_handler(Hash operation, Id index) {
    DistrictFixture f;
    Base base(f.missions);
    Active active(f.missions);
    Registry registry{f.definitions};
    check(Base::GetOperationHash() == operation && Active::GetOperationHash() == operation &&
          Base::Create(f.missions)->GetHash() == operation && Active::Create(f.missions)->GetHash() == operation &&
          Base::GetOperationType(registry) == -1 && Base::Register(registry, f.missions) &&
          Base::GetOperationType(registry) == index && Active::Register(registry, f.missions) &&
          Active::GetOperationType(registry) == index && dynamic_cast<Active*>(registry.GetHandler(index)),
          "district operation registration");
    const auto request = f.order(operation);
    const GameCore::Unit::Operations::Node node{request};
    check(!base.CanStart(nullptr, request, here, true) && !active.CanStart(nullptr, request, here, false) &&
          !active.CanStart(f.actor, request, invalid, false) &&
          base.CanStart(f.actor, request, here, false) && active.CanStart(f.actor, request, here, false),
          "district mission query");
    f.state.SetOperation(gain);
    check(base.CanStart(f.actor, request, here, false) && !active.CanStart(f.actor, request, here, true),
          "only active handler checks idle");
    f.state.SetOperation(UINT32_MAX);
    f.config.slots[0].level = Contact::minor;
    check(base.CanStart(f.actor, request, here, false) && !active.CanStart(f.actor, request, here, false),
          "minor excluded in XP1");
    f.config.slots[0].level = init::major;
    f.fallout = 1;
    check(!active.CanStart(f.actor, request, here, false) &&
          active.CanStart(f.actor, request, here, true) == (operation == steal), "contamination and preview");
    f.fallout = 0;
    f.zone.complete = false;
    check(!base.CanStart(f.actor, request, here, false) &&
          active.CanStart(f.actor, request, here, false) == (operation == steal), "XP1 campus can be unfinished");
    f.zone.complete = true;
    auto& other = f.player.units.try_emplace(2u, 1, 0, 2u).first->second;
    other.operations.location = away;
    other.operations.espionage_operation = index;
    const bool list_only = operation == siphon || operation == rocket || operation == recruit;
    check(active.CanStart(f.actor, request, here, false) == list_only, "null result duplicate rule");
    std::vector<Hash> results{99};
    f.missions.target_plots = &results;
    check(!active.CanStart(f.actor, request, here, false) && results.front() == 99, "duplicate with results");
    other.operations.delayed_death = true;
    check(active.CanStart(f.actor, request, here, false) && results == std::vector<Hash>{Hash(f.plot_id)} &&
          !f.gameplay.GetCallCount(), "district output");
    f.missions.target_plots = nullptr;
    ops::StartData start;
    check(base.GetTimeToComplete(f.actor) == 3, "duration");
    base.Start(f.actor, node, start);
    check(start.action && !start.remove && f.events.back() == ops::Event{ops::EventType::started, operation} &&
          f.operations.espionage_operation == index && f.state.end_turn == 13 &&
          f.operations.location == away && !f.mover.CanMove(), "start jumps and finishes moves");
    f.mover.remaining_q8 = f.formation.remaining_q8 = 256;
    ops::ProcessingData data{.done = true, .action = true};
    check(!base.Update(f.actor, node, data) && !data.done && data.action && !f.mover.CanMove(),
          "update consumes moves");
    data.done = true;
    check(base.CheckComplete(f.actor, node, data) && !data.done && !base.TurnStartCheck(nullptr) &&
          !base.TurnStartCheck(&f.actor), "not due");
    f.state.SetIsEscaping(true);
    check(!base.Deactivate(f.actor, node) && f.state.escaping && f.operations.location == away,
          "leave escape data intact");
    f.state.SetIsEscaping(false);
    check(!base.Deactivate(f.actor, node) && !f.state.end_turn && f.operations.location == here &&
          f.events.back().type == ops::EventType::deactivated, "ordinary cancellation");
    f.types.missions.erase(operation);
    start = {};
    base.Start(f.actor, node, start);
    check(start.remove && !start.action && f.operations.location == here, "missing mission row");
    f.plot.city_id = 999;
    f.state.SetOperation(operation);
    f.state.SetOperationEndTurn(8);
    check(active.TurnStartCheck(&f.actor) == (operation == rocket), "only rocketry aborts on missing city");
    base.ResolveOperation(f.actor);
    if (operation == recruit) {
        check(f.operations.espionage_operation == index && f.state.end_turn == 8, "base recruitment is empty");
        active.ResolveOperation(f.actor);
    }
    check(f.operations.espionage_operation == -1 && !f.state.end_turn && f.spies.history.empty() &&
          !f.gameplay.GetCallCount(), "no city resolution");
}

struct SpySubject : Test::UnitAmountFixture {
    Test::DefinitionContext catalog;

    SpySubject(Fixture& f, GameCore::Unit::Instance& record)
        : UnitAmountFixture(f.cities, record), catalog(f.game) {
        f.processor.players[record.owner].valid = true;
        effects.units()->spies = &f.missions;
        catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    }
};

void unit_modifiers() {
    Fixture f;
    auto& spy = f.state;
    spy.AddEspionageBonus(siphon, true, INT32_MAX);
    spy.AddEspionageBonus(4, true, 1);
    spy.AddEspionageBonus(siphon, false, 8);
    spy.AddEspionageBonus(steal, true, 2);
    check(spy.bonuses.size() == 3 && spy.GetEspionageBonus(siphon, true) == INT32_MIN,
          "operation index and hash share side-specific wrapped bonuses");
    spy.bonuses.push_back({UnitOperationTypes(4), true, 3});
    spy.AddEspionageBonus(4, true, INT32_MIN);
    check(!spy.bonuses.front().m_iAmount && spy.bonuses.back().m_iAmount == 3, "add keeps zero and stops at first");
    spy.RemoveEspionageBonus(siphon, true, 3);
    check(spy.bonuses.size() == 3 && spy.bonuses.front().m_iAmount == -3 &&
          spy.GetEspionageBonus(4, false) == 8 && spy.bonuses.back().m_eOperationType == UnitOperationTypes(5),
          "remove subtracts from all matching rows, discards zeros and preserves order");
    SpySubject live{f, f.record};
    check(&f.record.EditEspionage() == &spy, "unit editor resolves mission state");
    auto& operations = const_cast<GameCore::Definition::UnitOperationCollection&>(
        GameCore::Definitions::GetUnitOperationDefinitions());
    for (unsigned i = 0; i < f.definitions.size(); ++i) {
        auto row = std::make_unique<GameCore::Definition::UnitOperation>(*f.definitions.At(i));
        if (row->hash == siphon) row->operation_type = "UNITOPERATION_SPY_SIPHON_FUNDS";
        if (row->hash == gain) row->operation_type = "UNITOPERATION_SPY_GAIN_SOURCES";
        row->offensive = row->hash == siphon || row->hash == steal;
        operations.push_back(std::move(row));
    }
    using Chance = GameEffects::Effects::AdjustSpyOperationChance;
    auto chance = Test::SpyEffect<Chance>(live);
    check(chance->Apply(live.subject, 1) && spy.bonuses.back().m_eOperationType == UnitOperationTypes(-1) &&
          spy.bonuses.back().m_bOffensive && chance->Remove(live.subject, 1) && spy.bonuses.size() == 3,
          "missing operation and zero amount");
    chance = Test::SpyEffect<Chance>(live, {{"OperationType", "UNITOPERATION_SPY_SIPHON_FUNDS"},
                                            {"Amount", "-1.00390625"}, {"Offensive", "false"}});
    check(chance->Apply(live.subject, 1) && spy.GetEspionageBonus(4, false) == 6 &&
          chance->Remove(live.subject, 1) && spy.GetEspionageBonus(4, false) == 8, "defensive chance");
    auto time = Test::SpyEffect<GameEffects::Effects::AdjustSpyOperationTime>(
        live, {{"OperationType", "UNITOPERATION_SPY_GAIN_SOURCES"}, {"ReductionPercent", "50.00390625"}});
    check(time->Apply(live.subject, 1) && f.missions.GetTimeToComplete(listen, f.actor) == 1 &&
          f.missions.GetTimeToComplete(gain, f.actor) == 9 && time->Remove(live.subject, 1) && spy.reductions.empty(),
          "reduction on the first different operation affects live duration");
    UnitOperations::Definitions defs{{{siphon, false, 0, true}, {listen}, {steal, false, 0, true}}};
    Simulation::SpyOperations::Types rows{defs, {4, 5, 6}};
    const auto active = f.operations.espionage_operation;
    GameCore::Unit::Espionage other{f.spy, rows};
    check(other.bonuses.empty() && other.reductions.empty() && other.destination == PlotCoord::Default() &&
          other.spy == &f.spy && f.operations.espionage_operation == active, "construct without resetting orders");
    spy.AddEspionageTimeReduction(steal, 2);
    auto all = Test::SpyEffect<GameEffects::Effects::AdjustSpyOffensiveOperationTime>(
        live, {{"ReductionPercent", "5.49609375"}});
    check(defs.At(0)->IsOffensive() && !defs.At(1)->IsOffensive() && all->Apply(live.subject, 1) &&
          spy.reductions == Reductions{{UnitOperationTypes(5), 7}, {UnitOperationTypes(4), 5}} &&
          all->Remove(live.subject, 1) && spy.reductions == Reductions{{UnitOperationTypes(5), 2}},
          "iterate definition order, merge and undo offensive rows only");
    spy.RemoveEspionageTimeReduction(steal, 2);
    spy.ChangeBoostAllSpies(INT32_MAX);
    spy.ChangeNerfAllEnemySpies(-4);
    spy.ChangeEscapeBoost(2);
    check(spy.GetBoostAllSpies() == INT32_MAX && spy.GetNerfAllEnemySpies() == -4 &&
          spy.GetEscapeBoost() == 2, "separate counters");
    using Boost = GameEffects::Effects::AdjustBoostAllSpies;
    auto global = Test::SpyEffect<Boost>(live, {{"Amount", "1"}});
    auto enemy = Test::SpyEffect<Boost>(live, {{"Amount", "-0.00390625"}, {"Defense", "true"}});
    check(global->Apply(live.subject, 1) && spy.GetBoostAllSpies() == INT32_MIN &&
          global->Remove(live.subject, 1) && spy.GetBoostAllSpies() == INT32_MAX &&
          enemy->Apply(live.subject, 1) && spy.GetNerfAllEnemySpies() == -5 &&
          enemy->Remove(live.subject, 1) && spy.GetNerfAllEnemySpies() == -4,
          "promotion side, signed Q8, wrapped inverse");
    spy.SetOperation(listen);
    spy.SetOperationEndTurn(9);
    spy.SetOperationEndDestination(here);
    spy.SetStolenBoost(3);
    spy.SetStolenGreatWork(5);
    spy.ChangeSiphonedGold(50);
    spy.SetEscapeRoute(3);
    spy.SetIsEscaping(true);
    spy.SetCounterSpyEntireCity(true);
    spy.ChangeCounterSpyAdjacentLevelBoost(2);
    spy.ChangeEstablishInCityTimeReduction(11);
    spy.AddEspionageTimeReduction(listen, 15);
    spy.visibility_reduction = 6;
    f.operations.queue.push_back({f.order(listen)});
    {
        GameCore::Unit::Instance second{1, 0, 45};
        bool ready = false, notify = false;
        GameCore::Unit::Experience replacement_xp{second, second.health, f.promotions, ready, notify};
        SpyUnit replacement{replacement_xp};
        GameCore::Unit::Espionage assigned{replacement, rows};
        assigned.AddEspionageBonus(steal, false, 9);
        assigned.AddEspionageTimeReduction(steal, 4);
        check(&(assigned = spy) == &assigned && assigned.spy == &f.spy && assigned.types == &f.types &&
              assigned.m_pUnit.get() == &f.record && assigned.bonuses == spy.bonuses &&
              assigned.reductions == spy.reductions && assigned.bonuses.data() != spy.bonuses.data() &&
              assigned.reductions.data() != spy.reductions.data(), "copy unit bindings and own modifier lists");
        check(assigned.m_eOperation == UnitOperationTypes(2) && assigned.end_turn == 9 &&
              assigned.destination == here && assigned.establish_reduction == 11 &&
              assigned.escape_boost == 2 && assigned.boost_all == INT32_MAX && assigned.nerf_all_enemies == -4 &&
              assigned.visibility_reduction == 6 && assigned.adjacent_level_boost == 2 &&
              assigned.escape_route == 3 && assigned.stolen_boost == 3 && assigned.gold == 50 &&
              assigned.great_work == 5 && assigned.counterspy_entire_city && assigned.escaping,
              "copy all mission and escape state");
    }
    check(!spy.bonuses.empty() && !spy.reductions.empty() && spy.GetOperationEndTurn() == 9,
          "destroying the assigned unit leaves the source intact");
    spy.Reset();
    check(spy.bonuses.empty() && spy.reductions.empty() && f.operations.espionage_operation == -1 &&
          spy.destination == invalid && !spy.end_turn && !spy.gold && !spy.escaping &&
          spy.escape_route == -1 && spy.stolen_boost == -1 && spy.great_work == -1 &&
          !spy.counterspy_entire_city && !spy.visibility_reduction && !spy.adjacent_level_boost && !spy.establish_reduction &&
          !spy.GetBoostAllSpies() && !spy.GetNerfAllEnemySpies() && !spy.GetEscapeBoost() &&
          f.operations.queue.size() == 1 && f.operations.location == here, "full reset preserves unit queue");
    spy.SetOperation(gain);
    spy.ChangeEscapeBoost(-3);
    spy.Initialize();
    check(spy.spy == &f.spy && !spy.GetEscapeBoost() && f.operations.espionage_operation == -1 &&
          !f.gameplay.GetCallCount(), "initialize resets bound unit");
}

void escape_rolls() {
    Fixture f, guard;
    auto& w = f.missions;
    auto& rules = w.escape_rules;
    rules = {14, 2, -1, -3};
    guard.xp.level = 3;
    check(rules.BaseChance() == 14 && rules.LevelBoost() == 2 && rules.CounterspyLevelModifier() == -1 &&
          rules.PoliceCorrectModifier() == -3, "escape parameters");
    check(w.ComputeEscapeNeededDieRoll(f.state, nullptr, false) == 12 &&
          w.ComputeEscapeNeededDieRoll(f.state, &guard.state, false) == 14 &&
          w.ComputeEscapeNeededDieRoll(f.state, nullptr, true) == 15 &&
          w.ComputeEscapeNeededDieRoll(f.state, &guard.state, true) == 17, "signed counter and police effects");
    SpySubject live{f, f.record};
    auto escape = Test::SpyEffect<GameEffects::Effects::AdjustEscapeBoost>(live, {{"Amount", "5.99609375"}});
    check(escape->Apply(live.subject, 1) && f.state.GetEscapeBoost() == 5 &&
          w.ComputeEscapeNeededDieRoll(f.state, &guard.state, true) == 12 &&
          w.GetEscapeResultsArray(f.state, &guard.state, true) == std::array<Id,6>{81,54,81,0,0,0} &&
          !f.gameplay.GetCallCount(), "escape preview does not draw");
    const Hash seeds[] = {0, 2, 3}, next[] = {12345, 2207042835, 3310558080};
    for (Id i = 0; i < 3; ++i) {
        f.gameplay.Initialize(seeds[i]);
        check(w.GetEscapeResult(f.state, &guard.state, true) == i && f.gameplay.GetCallCount() == 1 &&
              f.gameplay.GetSeed() == next[i], "escape consumes exactly one gameplay draw");
    }
    check(escape->Remove(live.subject, 1) && !f.state.GetEscapeBoost() &&
          w.GetEscapeResultsArray(f.state, &guard.state, true) == std::array<Id,6>{196,16,4,0,0,0},
          "remove boost and count all three dice outcomes");
    rules.base_chance = 5;
    check(w.GetEscapeResultsArray(f.state, nullptr, false) == std::array<Id,6>{0,0,216,0,0,0} &&
          w.GetEscapeResult(f.state, nullptr, false) == 2 && f.gameplay.GetCallCount() == 2,
          "automatic success still consumes a draw");
}

void player_modifiers() {
    DistrictFixture f;
    auto& player = f.spies;
    auto& w = f.missions;
    player.ChangeSpyCapacity(-2);
    Test::PlayerAmountFixture live;
    live.upkeep.espionage = &player;
    live.roster.grants.movement.civilization_level = init::major;
    auto grant = Test::SpyEffect<GameEffects::Effects::GrantSpy>(live, {{"Amount", "3.48046875"}});
    check(grant->Apply(live.recipient, 1) && player.capacity == 1 &&
          grant->Remove(live.recipient, 1) && player.capacity == -2, "no clamping on major spy capacity");
    player.major = false;
    live.roster.grants.movement.civilization_level = Contact::minor;
    check(grant->Apply(live.recipient, 1) && player.capacity == -2 && grant->Remove(live.recipient, 1) && !player.capacity,
          "minor skips grant but remove resets capacity");
    player.ChangeSpyCapacity(10);
    check(!player.capacity, "minor capacity is always reset by direct changes");
    player.major = true;
    player.ChangeGlobalOffenseBonus(INT32_MAX);
    player.ChangeGlobalOffenseBonus(1);
    player.ChangeGlobalDefenseBonus(-1);
    player.ChangeExtraStealTechBoosts(1);
    check(player.GetGlobalOffenseBonus() == INT32_MIN && player.GetGlobalDefenseBonus() == -1 &&
          player.GetExtraStealTechBoosts() == 1, "independent player bonus counters");
    player.ChangeGlobalOffenseBonus(INT32_MIN);
    live.roster.grants.movement.civilization_level = init::major;
    auto extra = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerStealTechBoosts>(live, "1.99609375");
    check(extra->Apply(live.recipient, 0) && player.GetExtraStealTechBoosts() == 2 &&
          extra->Remove(live.recipient, 0) && player.GetExtraStealTechBoosts() == 1, "bonus technology count");
    using Bonus = GameEffects::Effects::AdjustPlayerSpyBonus;
    auto offense = Test::SpyEffect<Bonus>(live, {{"Amount", "3.00390625"}});
    auto defense = Test::SpyEffect<Bonus>(live, {{"Amount", "-0.00390625"}, {"Offense", "false"}});
    auto city = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCitySpyBonus>(live, "2.99609375");
    auto cityEffect = std::static_pointer_cast<GameEffects::Effects::CityEffect>(city);
    check(Test::ApplyAmount(live, city, "m_iEspionageDefenseBonus") && live.city.GetEspionageDefenseBonus() == 2 &&
          Test::RemoveAmount(live, city, "m_iEspionageDefenseBonus") && !live.city.GetEspionageDefenseBonus(),
          "city spy defense dispatch");
    Test::DistrictAmountFixture site(f);
    auto district = Test::CreateAmount<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>(site, "4");
    w.districts[0] = {&site.site.work};
    auto roll = [&] { return w.ComputeNeededDieRoll(steal, f.actor, nullptr, away); };
    check(roll() == 12 && offense->Apply(live.recipient, 1) && roll() == 9, "offense bonus");
    live.upkeep.espionage = &f.defender;
    check(defense->Apply(live.recipient, 1) && roll() == 8 &&
          cityEffect->Apply(&f.city) && roll() == 10 &&
          district->Apply(site.subject, 1) && roll() == 14,
          "live global, city and district modifiers feed the die roll");
    check(defense->Remove(live.recipient, 1), "remove defensive player bonus");
    live.upkeep.espionage = &player;
    check(offense->Remove(live.recipient, 1) && cityEffect->Remove(&f.city) &&
          district->Remove(site.subject, 1) && roll() == 12, "remove all defenses");
    player.AddCounterSpyYieldAwardPerLevel(0, 9, 11);
    player.AddCounterSpyYieldAwardPerLevel(1, 7, 5);
    player.AddCounterSpyYieldAwardPerLevel(2, 8, 4);
    player.AddCounterSpyYieldAwardPerLevel(2, 8, 4);
    player.RemoveCounterSpyYieldAwardPerLevel(2, 7, 4);
    check(player.counter_yields.size() == 3 && !player.GetCounterSpyYieldAwardPerLevel(1) &&
          player.GetCounterSpyYieldAwardPerLevel(2) == 1024, "amount match precedes exact match");
    player.RemoveCounterSpyYieldAwardPerLevel(8, 9, 4);
    player.RemoveCounterSpyYieldAwardPerLevel(7, 9, 4);
    player.RemoveCounterSpyYieldAwardPerLevel(3, 9, 5);
    check(player.counter_yields.size() == 1, "divisor matches, single removal and miss");
    player.RemoveCounterSpyYieldAwardPerLevel(2, -1, -1);
    check(player.counter_yields.empty(), "yield alone matches");
    auto& yields = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    auto gold = std::make_unique<GameCore::Definition::Yield>();
    gold->SetYieldType("YIELD_GOLD");
    gold->SetCollectionIndex(2);
    yields.push_back(std::move(gold));
    auto award = Test::SpyEffect<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>(
        live, {{"YieldType", "YIELD_GOLD"}, {"Amount", "4.30078125"}, {"PerXLevels", "3"}});
    check(award->Apply(live.recipient, 1) && award->Apply(live.recipient, 1) &&
          player.GetCounterSpyYieldAwardPerLevel(2) == 682 && award->Remove(live.recipient, 1) &&
          player.GetCounterSpyYieldAwardPerLevel(2) == 341, "duplicate awards truncate before summation");
    player.ChangeTargetCitySpyYieldPercent(GameCore::YieldTypes{-1}, 10);
    check(!player.GetTargetCitySpyYieldPercent(GameCore::YieldTypes{-1}) && !player.GetTargetCitySpyYieldPercent(GameCore::YieldTypes{3}) &&
          player.target_yields.empty(), "invalid and absent target yields");
    player.ChangeTargetCitySpyYieldPercent(GameCore::YieldTypes{2}, 10);
    player.ChangeTargetCitySpyYieldPercent(GameCore::YieldTypes{2}, -10);
    auto yield = Test::SpyEffect<GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent>(
        live, {{"YieldType", "YIELD_GOLD"}, {"Percent", "-1.00390625"}});
    check(player.target_yields.size() == 1 && yield->Apply(live.recipient, 1) &&
          player.GetTargetCitySpyYieldPercent(GameCore::YieldTypes{2}) == -2 && yield->Remove(live.recipient, 1) &&
          !player.GetTargetCitySpyYieldPercent(GameCore::YieldTypes{2}) && player.target_yields.size() == 1,
          "inverse percentage leaves a zero row");
    player.target_yields.push_back({GameCore::YieldTypes{3}, 17});
    player.target_yields.push_back({GameCore::YieldTypes{3}, -9});
    player.ChangeTargetCitySpyYieldPercent(GameCore::YieldTypes{3}, -5);
    check(player.GetTargetCitySpyYieldPercent(GameCore::YieldTypes{3}) == 12 &&
          !player.GetTargetCitySpyYieldPercent(GameCore::YieldTypes{4}) &&
          player.target_yields.back().m_iPercent == -9, "first matching yield wins for edits and queries");
}

void player_lifecycle() {
    DistrictFixture f;
    auto& w = f.missions;
    auto& player = f.spies;
    auto& instance = f.game.players[1];
    instance.id = 1;
    Elimination::Captivity captives;
    w.captivity.emplace(1, captives);
    captives.spies = {SpyRecords::Captive(0, 15, 4, 1, {6})};
    player.off_map.emplace_back();
    player.Initialize(instance, w);
    const auto subscribed = [&] {
        return std::ranges::all_of(player.subscriptions, &GameCore::Message::Handle::get);
    };
    check(subscribed() && &player.GetPlayer() == &instance &&
          &player.EditPlayer() == &instance && player.archive_id == 0x1a0001 && player.major &&
          w.mission_success.size() == 10 && captives.spies.empty() && player.off_map.empty(),
          "attach owner and all signals, archive identity, then reset");
    for (auto hash : {rocket, heist, recruit, sabotage, siphon, steal, scandal, unrest, neutralize, breach})
        check(!w.mission_success.at(hash).Empty(), "all ten success listeners");
    auto& copy = f.defender;
    copy.capacity = 4;
    copy.global_offense = 2;
    copy.global_defense = 3;
    copy.extra_boosts = 6;
    copy.counter_yields.push_back({2, 7, 5});
    copy.target_yields.push_back({GameCore::YieldTypes{2}, 50});
    copy.history.emplace_back();
    copy.sources.push_back(SpyRecords::Source(f.city.key, 3));
    copy.off_map.emplace_back().m_iNameIndex = 93;
    f.prisoners.spies = {SpyRecords::Captive(0, 2, 4, 1, {9}), SpyRecords::Captive(1, 5, 8, 1)};
    player.Assign(copy, captives, f.prisoners);
    check(captives.GetNumSpiesCaptured() == 2 && captives.GetNthCapturedSpy(0)->m_iNameIndex == 4 &&
          !captives.GetNthCapturedSpy(-1) && !captives.GetNthCapturedSpy(2) &&
          &captives.GetCapturedSpies() == &captives.spies && player.owner == 1 && &player.GetPlayer() == &instance &&
          player.capacity == 4 && player.global_offense == 2 && player.global_defense == 3 &&
          player.extra_boosts == 6 && player.GetTargetCitySpyYieldPercent(GameCore::YieldTypes{2}) == 50 &&
          player.GetCounterSpyYieldAwardPerLevel(2) == 358 && player.history == copy.history &&
          player.sources == copy.sources && player.off_map == copy.off_map,
          "copy gameplay state without copying parent or subscribers");
    w.player_destroyed.Emit(0);
    check(captives.GetNumSpiesCaptured() == 1 && captives.GetNthCapturedSpy(0)->m_eOwningPlayer == GameCore::PlayerTypes(1) &&
          f.prisoners.GetNumSpiesCaptured() == 2, "player destruction removes own captives of lost player");
    player.Reset(captives);
    check(!player.capacity && !player.global_offense && !player.global_defense && !player.extra_boosts &&
          player.counter_yields.empty() && player.target_yields.empty() && player.history.empty() &&
          player.sources.empty() && player.off_map.empty() && captives.spies.empty() &&
          subscribed(), "reset keeps live subscriptions");
    copy.Reset(f.prisoners);

    auto& rates = f.city.yields.emplace(f.city.city, f.city.citizens, f.queue, f.yields, f.city.plot_state);
    rates.locked = true;
    rates.cache[2] = 513;
    player.ChangeTargetCitySpyYieldPercent(GameCore::YieldTypes{2}, -33);
    auto balance = [&] { return f.player.treasury.GetGoldBalance(); };
    const auto before = balance();
    player.OnSpySuccessful(w, -1, &f.city, true);
    player.OnSpySuccessful(w, 0, &f.city, false);
    player.OnSpySuccessful(w, 1, nullptr, true);
    check(balance() == before, "success with invalid player or city ignored");
    player.OnSpySuccessful(w, 1, &f.city, true);
    check(balance() == before - 169, "negative percentage truncates toward zero on detected success");
    player.ChangeTargetCitySpyYieldPercent(GameCore::YieldTypes{2}, 83);
    f.deploy(siphon, 3);
    f.state.ChangeSiphonedGold(-30);
    f.due();
    check(balance() == before - 169 + 256 + 30 * 256 && f.signals == std::vector<Hash>{siphon},
          "successful mission adds target city yield to live treasury alongside mission payment");
    player.Uninitialize();
    w.mission_success.at(siphon).Emit(1, &f.city, false);
    check(!player.parent && player.owner == -1 && player.archive_id == UINT32_MAX &&
          std::ranges::none_of(player.subscriptions, &GameCore::Message::Handle::get) &&
          w.city_captured.Empty() && w.player_destroyed.Empty() &&
          std::ranges::all_of(w.mission_success, [](const auto& row) { return row.second.Empty(); }) &&
          player.GetTargetCitySpyYieldPercent(GameCore::YieldTypes{2}) == 50 && balance() == before - 169 + 256 + 30 * 256,
          "uninitialize disconnects without resetting saved data");
    {
        GameCore::Player::Espionage temporary{1};
        temporary.Initialize(instance, w);
        temporary.off_map.push_back(SpyRecords::Traveler(19, 4, 2, 10, -1, 5, here, 0, {1, 3}));
        check(!w.city_captured.Empty() && !w.player_destroyed.Empty() &&
              std::ranges::all_of(w.mission_success, [](const auto& row) { return !row.second.Empty(); }),
              "temporary espionage owns all live subscriptions");
    }
    check(w.city_captured.Empty() && w.player_destroyed.Empty() &&
          std::ranges::all_of(w.mission_success, [](const auto& row) { return row.second.Empty(); }),
          "destructor detaches all signals without explicit uninitialization");
}

void captured_city() {
    DistrictFixture f;
    auto& w = f.missions;
    auto& player = f.spies;
    auto& instance = f.game.players[1];
    instance.id = 1;
    Elimination::Captivity captives;
    w.captivity.emplace(1, captives);
    player.Initialize(instance, w);
    f.deploy(steal, 3);
    auto& turn = f.game.turn_state(1);
    turn.alive = false;
    f.relations.SetIsAllied(1, 0, 0, 10);
    player.OnCityCaptured(w, 1, f.city);
    turn.alive = true;
    f.relations.SetIsAllied(1, 0, -1, -1);
    player.OnCityCaptured(w, 1, f.city);
    f.relations.SetIsAllied(1, 0, 0, 10);
    auto& plot = f.yields.plots.at(f.plot_id);
    plot.city_id = 41;
    player.OnCityCaptured(w, 1, f.city);
    plot.city_id = f.city.key.id;
    f.grants.types[0].spy = false;
    player.OnCityCaptured(w, 1, f.city);
    f.grants.types[0].spy = true;
    f.state.SetOperation(UINT32_MAX);
    player.OnCityCaptured(w, 1, f.city);
    check(f.operations.queue.size() == 1 && f.notices.empty(), "dead, foreign, wrong city, non-spy and idle");
    f.state.SetOperation(steal);
    w.manager = [&](Id owner, Hash id) -> GameCore::Unit::Operations::Manager& {
        check(owner == 1 && id == unit_id, "mission manager for deployed spy");
        return f.actor;
    };
    f.at_notification = [&](const auto& note) {
        check(f.operations.queue.empty() && f.operations.espionage_operation == -1 &&
              note.type == GameCore::Player::Espionage::mission_aborted, "queue cleared before abort notification");
    };
    w.city_captured.Emit(0, f.city);
    check(f.notices.size() == 1 && f.operations.location == here && !f.gameplay.GetCallCount(),
          "capture by ally aborts on owning city and consumes no draw");
    player.Uninitialize();
}

void police_and_loot() {
    DistrictFixture f;
    auto& w = f.missions;
    f.types.district_travel = {0, -1, 0, 0};
    check(!w.ArePoliceInPosition(f.actor) && !f.gameplay.GetCallCount(), "no travel routes, no draw");
    f.types.district_travel = {0, -1, 6, 0};
    f.state.SetEscapeRoute(0);
    check(w.ArePoliceInPosition(f.actor) && f.gameplay.GetCallCount() == 1,
          "no local routes still draws with zero bound and returns district zero");
    f.types.district_travel = {3, 1, 6, 0};
    // Global maximum 6 gives weights 4 and 6. Seed 2 picks index 5, then index 3.
    f.state.SetEscapeRoute(1);
    f.gameplay.Initialize(2);
    check(w.ArePoliceInPosition(f.actor) && !w.ArePoliceInPosition(f.actor) &&
          f.gameplay.GetCallCount() == 2 && f.gameplay.GetSeed() == 1495354192,
          "police choose among present districts in definition order");
    f.zone.complete = false;
    check(!w.ArePoliceInPosition(f.actor) && f.gameplay.GetCallCount() == 3, "unfinished route excluded");
    f.plot.city_id = 99;
    check(!w.ArePoliceInPosition(f.actor) && f.gameplay.GetCallCount() == 3, "missing city skips choice");
    f.plot.city_id = 42;
    f.operations.location = invalid;
    f.state.SetIsEscaping(true);
    w.ResolveEscape(f.actor);
    check(!w.ArePoliceInPosition(f.actor) && f.state.escaping && f.gameplay.GetCallCount() == 3,
          "undeployed spy rejected before any change");

    DistrictFixture loot;
    loot.deploy(steal, 2);
    loot.due();
    loot.state.SetStolenGreatWork(2);
    loot.state.ChangeSiphonedGold(9);
    loot.missions.AwardLoot(loot.actor);
    check(loot.gold.siphoned_gold == 9 && loot.player.treasury.GetGoldBalance() == 12 * 256 &&
          loot.boosted.empty() && loot.live.can_promote && loot.detected &&
          loot.signals == std::vector<Hash>{siphon}, "gold precedes stolen technology and art");
    loot.state.ChangeSiphonedGold(-10);
    loot.missions.AwardLoot(loot.actor);
    check(loot.boosted == std::vector<Id>{1} && loot.vault.GetGreatWorkInSlot(0, 0) == -1 &&
          loot.signals.back() == steal, "technology precedes great work");
    loot.state.SetStolenBoost(-1);
    loot.missions.AwardLoot(loot.actor);
    check(loot.gallery.GetGreatWorkInSlot(0, 2) == -1 && loot.vault.GetGreatWorkInSlot(0, 0) == 2 &&
          loot.state.GetStolenGreatWork() == 2 && loot.signals == std::vector<Hash>{siphon, steal, heist},
          "move carried art without clearing stored loot");
    loot.state.SetStolenGreatWork(-1);
    loot.missions.AwardLoot(loot.actor);
    check(loot.signals.size() == 3 && loot.gameplay.GetCallCount() == 1, "no loot skips signal");
}

void escape_resolution() {
    DistrictFixture f;
    f.deploy(steal, 2);
    f.due();
    f.types.district_travel = {3, 1, 6, 0};
    f.grants.economic = Economic{150};
    f.missions.escape_rules = {14, 2, -5, -2};
    f.state.SetEscapeRoute(1);
    f.spies.capital = [] { return PlotCoord{4,6}; };
    f.spies.destroy = [&](SpyUnit& spy, bool delayed, Id killer) {
        check(&spy == &f.spy && delayed && killer == -1 && !f.state.escaping && f.live.can_promote &&
              f.spies.off_map.size() == 1 && f.reports.empty() &&
              f.notices.back().type == 0x18051474 && f.notices.back().location == away &&
              f.enemy_notices.back().type == 0x18051474 && f.enemy_notices.back().location == here,
              "promotion and escape notifications precede return and destruction");
        f.cities.DelayedDestroy(&spy.experience.unit);
    };
    f.missions.ResolveEscape(f.actor);
    check(f.gameplay.GetCallCount() == 3 && f.gameplay.GetSeed() == 2818548041 &&
          f.boosted == std::vector<Id>{1} && f.signals == std::vector<Hash>{steal} && f.detected &&
          f.spies.off_map[0].m_kReturnLocation == PlotCoord{4,6} && f.spies.off_map[0].m_iReturnTurn == 14 &&
          f.spies.off_map[0].m_iExperiencePoints == 45 && f.spies.history[0].escape_result == 2 &&
          f.spies.history[0].level == 3 && f.reports == std::vector<Id>{0} &&
          f.operations.espionage_operation == -1 && f.mover.activity == ops::awake,
          "mission, police and escape draws, raw travel time, pending level, updated history");

    DistrictFixture homeless;
    homeless.deploy(steal, 1);
    homeless.due();
    homeless.types.district_travel = {1, 3, 0, 0};
    homeless.state.SetEscapeRoute(0);
    homeless.missions.escape_rules = {3,0,0,0};
    homeless.spies.capital = [] { return std::optional<PlotCoord>{}; };
    bool removed = false;
    homeless.spies.destroy = [&](SpyUnit&, bool delayed, Id killer) { removed = delayed && killer == -1; };
    homeless.missions.ResolveEscape(homeless.actor);
    check(removed && homeless.spies.off_map.empty() && homeless.spies.history[0].escape_result == 2 &&
          !homeless.live.can_promote && homeless.signals.empty(), "successful escape without capital or loot");

    for (Id outcome = 0; outcome <= 1; ++outcome) {
        DistrictFixture loss;
        loss.deploy(steal, 2);
        loss.due();
        loss.defender.AddCounterSpyYieldAwardPerLevel(2, 3, 1);
        loss.types.district_travel = {1, 2, 0, 0};
        loss.state.SetEscapeRoute(0);
        loss.missions.escape_rules = {12, 0, 0, 0};
        loss.gameplay.Initialize(outcome == 0 ? 3 : 1);
        loss.missions.ResolveEscape(loss.actor);
        check(loss.gameplay.GetCallCount() == 2 && !loss.state.escaping && loss.operations.IsDelayedDeath() &&
              loss.spies.history[0].escape_result == outcome && loss.spies.history[0].level == 2 &&
              loss.grants.State(0).treasury.GetGoldBalance() == 6 * 256 && loss.boosted.empty() &&
              loss.prisoners.GetNumSpiesCaptured() == Hash(outcome) && loss.spies.off_map.size() == Hash(outcome),
              "failed escape awards counter yield then kills or captures before history");
    }

    DistrictFixture minor;
    minor.config.slots[0].level = Contact::minor;
    minor.types.district_travel = {1, 2, 0, 0};
    minor.state.SetEscapeRoute(0);
    minor.missions.escape_rules = {12, 0, 0, 0};
    minor.gameplay.Initialize(1);
    minor.missions.ResolveEscape(minor.actor);
    check(minor.casualties == std::vector<Hash>{0x2abc3323} && minor.prisoners.spies.empty() &&
          minor.gameplay.GetCallCount() == 2, "capture in a minor city center becomes death");
}

void displace_spies() {
    DistrictFixture f;
    auto& w = f.missions;
    const auto reason = DisplacementReason::city_captured;
    f.deploy(siphon, 42);
    f.state.SetIsEscaping(true);
    f.state.SetEscapeRoute(2);
    f.state.ChangeSiphonedGold(35);
    f.state.SetStolenBoost(8);
    f.state.SetStolenGreatWork(11);
    auto displace = [&] { w.DisplacePlayerSpiesFromCity(&f.city, 1, reason); };
    w.DisplacePlayerSpiesFromCity(nullptr, 1, reason);
    w.DisplacePlayerSpiesFromCity(&f.city, -1, reason);
    f.operations.delayed_death = true;
    displace();
    f.operations.delayed_death = false;
    f.record.type = -1;
    displace();
    f.record.type = 1;
    displace();
    f.record.type = 0;
    f.operations.location = invalid;
    displace();
    f.operations.location = away;
    auto& plot = f.yields.plots.at(f.plot_id);
    plot.owner = 1;
    displace();
    plot.owner = 0;
    plot.city_id += 0x10000;
    displace();
    plot.city_id = f.city.key.id;
    check(f.operations.queue.size() == 1 && f.state.escaping && f.state.gold == 35 && f.notices.empty(),
          "invalid city, player, delayed, absent definition, civilian, off map, owner and serial rejected");

    w.manager = [&](Id owner, Hash id) -> GameCore::Unit::Operations::Manager& {
        check(owner == 1 && id == unit_id, "resolve matching visitor");
        return f.actor;
    };
    f.spies.capital = [&]() -> std::optional<PlotCoord> {
        check(f.operations.queue.empty() && f.operations.espionage_operation == -1 &&
              f.mover.activity == ops::awake && !f.state.escaping && !f.state.gold &&
              f.state.escape_route == -1 && f.state.stolen_boost == -1 && f.state.great_work == -1,
              "queue, activity and mission reset precede capital lookup");
        return f.home.location;
    };
    f.at_notification = [&](const GameCore::Reporting::Notification::Instance& note) {
        check(note.type == 0xb89fc9cc && note.location == f.home.location &&
              f.operations.location == note.location && f.group.location == note.location,
              "displacement reported at the unit position after placement");
    };
    displace();
    displace();
    check(f.notices.size() == 1 && f.spies.history.empty() && f.spies.off_map.empty() &&
          f.grants.occupants.IsUnitAt({PlayerTypes(1), unit_id, ComponentID::UNIT}, 4, 6, 0) && f.kills.empty() &&
          f.gameplay.GetSeed() == 42 && !f.gameplay.GetCallCount(),
          "deployed district spy relocated once with no mission resolution or random draws");
}

void alliance_displacement() {
    Fixture f;
    auto& w = f.missions;
    w.DisplaceSpiesOnAlliance(nullptr, 1);
    w.DisplaceSpiesOnAlliance(&f.city, -1);
    w.DisplaceSpiesOnAlliance(&f.city, 0);
    check(f.operations.location == here && f.log.empty(), "only the requested player's spies move");
    w.manager = [&](Id owner, Hash id) -> GameCore::Unit::Operations::Manager& {
        check(owner == 1 && id == unit_id, "alliance visitor");
        return f.actor;
    };
    f.spies.capital = [] { return away; };
    f.relations.sources[0].cities = &f.cities.players.at(0);
    w.BindAllianceDisplacement();
    f.relations.effects.recheck_visibility = [&](Id, Id) {
        check(f.operations.location == away && f.notices.size() == 1, "displace before visibility update");
    };
    f.diplomacy[0].SetHasAllied(1, 2, f.relations, 9);
    check(f.notices.front().type == 0xb89fc9cc && f.notices.front().location == away,
          "alliance displaces idle spies outside the living-major loop");
    f.city.identity.location = away;
    auto& plot = f.yields.plots.at(f.map.GetPlotIndex(away));
    plot.owner = 0;
    plot.city_id = 42;
    f.spies.capital = [] { return here; };
    w.DisplaceSpiesOnAlliance(&f.city, 1);
    check(f.operations.location == here && f.notices.size() == 2 && !f.gameplay.GetCallCount(),
          "direct alliance displacement uses current capital");
}

void city_displacement() {
    Fixture f;
    auto& w = f.missions;
    f.game.lists.majors = {0};
    w.DisplaceSpiesOnCityCapture(&f.city);
    check(f.operations.location == here && f.log.empty(), "absent major is skipped");
    f.game.lists.majors = {1, 0};
    w.DisplaceSpiesOnCityCapture(nullptr);
    w.DisplaceSpiesOnCityDestroy(nullptr);
    w.manager = [&](Id owner, Hash id) -> GameCore::Unit::Operations::Manager& {
        check(owner == 1 && id == unit_id, "city spy lookup");
        return f.actor;
    };
    f.spies.capital = [] { return away; };
    w.DisplaceSpiesOnCityCapture(&f.city);
    check(f.notices.size() == 1 && f.operations.location == away, "capture displaces visiting major");
    auto& plot = f.yields.plots.at(f.map.GetPlotIndex(away));
    plot.owner = f.city.key.owner;
    plot.city_id = f.city.key.id;
    f.spies.capital = [] { return here; };
    w.DisplaceSpiesOnCityDestroy(&f.city);
    check(f.notices.size() == 2 && f.operations.location == here, "destroy uses the same displacement pass");

    f.spies.capital = [] { return std::optional<PlotCoord>{}; };
    f.mover.activity = ops::sleep;
    f.state.SetIsEscaping(true);
    f.spies.destroy = [&](SpyUnit& victim, bool delayed, Id killer) {
        check(&victim == &f.spy && delayed && killer == -1 && !f.state.escaping &&
              f.mover.activity == ops::awake, "capital missing after reset requests delayed destruction");
        f.cities.DelayedDestroy(&victim.experience.unit);
    };
    UnitOperations::Worlds worlds{.spies = &w};
    f.game.operation_worlds = &worlds;
    CityTransfer::World transfers{f.cities};
    bool observed = false;
    transfers.effects.signal = [&](CityTransfer::Step step, auto& city, Id) {
        if (step != CityTransfer::Step::displace_spies) return;
        observed = true;
        check(f.operations.IsDelayedDeath() && city.identity.location == here,
              "city manager displaces before removing city placement");
    };
    transfers.Destroy(&f.city, false);
    check(observed && f.cities.players.at(0).cities.empty() && f.notices.size() == 2 &&
          f.spies.off_map.empty() && f.kills.empty() && !f.gameplay.GetCallCount(),
          "no capital skips notification, mission casualties, off-map returns and RNG");
}

void transfer_displacement() {
    Fixture f;
    auto& w = f.missions;
    f.game.lists.majors = f.game.lists.alive = f.game.lists.ever_alive = {1, 0};
    for (Id id : f.game.lists.majors)
        f.processor.players[id].major = f.processor.players[id].alive = true;
    f.cities.center_district = 0;
    f.cities.workers = [](GameCore::City::Instance& city) {
        WorkerInputs inputs{city.key};
        inputs.food_surplus_q8 = [] { return 0; };
        return inputs;
    };
    f.cities.yield_rules = &f.yields;
    CityTransfer::World transfers{f.cities};
    transfers.RefreshViews();
    auto* source = f.cities.Create(0, {0, false, false, init::none, 1, "Port"}, {7, 6}, false);
    auto* home = f.cities.Create(1, {1, true, true, init::none, 1, "Home"}, {11, 6}, false);
    check(source && home && f.plot.city_id == source->key.id, "spy on a purchased plot");
    transfers.RefreshViews();
    UnitOperations::Worlds worlds{.spies = &w};
    f.game.operation_worlds = &worlds;
    w.manager = [&](Id owner, Hash id) -> GameCore::Unit::Operations::Manager& {
        check(owner == 1 && id == unit_id && f.plot.owner == 1 && f.plot.city_id != home->key.id,
              "capture scans new owner's spies only after plot reassignment");
        return f.actor;
    };
    f.spies.capital = [&] { return f.game.players.at(1).capital; };
    auto* result = transfers.Transfer(*source, 1, CityTransfer::combat);
    check(result && result->key.id == f.plot.city_id && f.notices.size() == 1 &&
          f.operations.location == home->identity.location && !f.gameplay.GetCallCount(),
          "transfer skips old city displacement and moves spy to new owner's capital");
}

void emergency_spy() {
    DistrictFixture f;
    Congress::EmergencyStore store;
    Modifiers::Events::Objects objects{f.cities, f.yields, {}};
    GameEffects::Instance effects{objects.pool, {.objects = &objects}};
    effects.units()->spies = &f.missions;
    f.city.EditDistricts().Initialize(f.city, f.cities);
    GameCore::Map::Instance map{f.map, f.world};
    auto source = std::make_shared<GameEffects::Objects::Emergency>(
        objects, store, GameCore::City::CManager{map}, Congress::EmergencyStore::Key{1, 4, 12});
    f.game.player_to_index[0] = f.game.player_to_id[0] = f.game.players[0].id = 0;
    f.processor.players[0].valid = true;
    auto subject = objects.MakeObject(&f.city);
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(def), {}};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity> factory;
    auto effect = factory.Create(params);
    check(effect && !effect->SupportsRemove() && !effect->Apply(subject, 1), "missing emergency owner");
    params.Owner = source;
    check(effect->Initialize(params) && !effect->Apply({}, 1) && effect->Apply(subject, 1),
          "missing city fails, unknown emergency succeeds");
    store.entries.push_back({1,4,12});
    check(effect->Apply(subject, 1) && f.prisoners.spies.empty(), "skip ordinary unit layer");
    auto& occupants = f.grants.occupants;
    occupants.AddUnit({PlayerTypes(1), 27, ComponentID::UNIT}, here, 2, f.map);
    f.grants.State(0).units.try_emplace(5u, 0, 0, 5u);
    occupants.AddUnit({PlayerTypes(0), 5, ComponentID::UNIT}, here, 2, f.map);
    occupants.AddUnit({PlayerTypes(1), unit_id, ComponentID::UNIT}, here, 2, f.map);
    f.missions.manager = [&](Id owner, Hash id) -> GameCore::Unit::Operations::Manager& {
        check(owner == 1 && id == unit_id, "only target unit on spy layer");
        return f.actor;
    };
    check(effect->Apply(subject, 1) && f.prisoners.GetCapturedSpy(1, 38) &&
          f.casualties == std::vector<Hash>{0x71fac12e} && !effect->SupportsRemove() && !effect->Remove(subject, 1) &&
          f.prisoners.GetNumSpiesCaptured() == 1 && !f.gameplay.GetCallCount(),
          "emergency captures active target spy, skips stale and foreign units, no undo");
}

void result_probability() {
    DistrictFixture f;
    auto& w = f.missions;
    for (Id i = 0; i != 6; ++i) {
        for (Hash op : {gain, listen})
            check(w.GetResultProbability(i, f.types.GetIndex(op), f.actor, nullptr, invalid) ==
                  (i == 5 ? 256 : 0), "guaranteed mission succeeds only in the last bucket");
        for (Hash op : {travel, counter, ops::skip_hash, UINT32_MAX})
            check(w.GetResultProbability(i, op, f.actor, nullptr, invalid) == 256,
                  "other handlers return one for any requested result");
    }
    const Id expected[] = {4, 18, 42, 29, 64, 96};
    for (Hash op : {sabotage, siphon, steal, rocket, heist, recruit, scandal, unrest, neutralize, breach}) {
        f.types.missions[op] = {1, 13, 1, 2, 1};
        for (Id i = 0; i != 6; ++i) {
            check(w.GetResultProbability(i, op, f.actor, nullptr, away) == expected[i] &&
                  w.GetResultProbability(i, f.types.GetIndex(op), f.actor, nullptr, away) == expected[i],
                  "offensive mission weights truncate independently to Q8");
        }
    }
    check(w.GetResultProbability(5, siphon, f.actor, &f.state, away) == 23,
          "counterspy changes the threshold from twelve to fifteen");
    f.spies.sources.push_back(SpyRecords::Source(f.city.key, 20));
    check(w.GetResultProbability(5, siphon, f.actor, nullptr, away) == 160 &&
          w.GetResultProbability(5, siphon, f.actor, nullptr, invalid) == 96,
          "source bonus follows queried location");
    check(w.GetResultProbability(5, 0x8c676517, f.actor, nullptr, away) == 214 &&
          !f.gameplay.GetCallCount() && f.gameplay.GetSeed() == 917,
          "missing Zombify definition uses floor weights without consuming RNG");
}

void result_weights() {
    DistrictFixture f;
    auto& w = f.missions;
    check(!w.IsRequiredDistrictContaminated(nullptr, 1) && !w.IsRequiredDistrictContaminated(&f.city, 1),
          "no contamination");
    f.fallout = 3;
    check(w.IsRequiredDistrictContaminated(&f.city, 1), "district contamination");
    w.JumpToDistrict(f.actor, 2);
    check(f.kills == std::vector<Hash>{UINT32_MAX}, "jump lost district");
    w.JumpToDistrict(f.actor, 1);
    check(f.operations.location == away, "district jump");
    check(w.GetNumRollsForResult(8, 7) == 0 && w.GetNumRollsForResult(3, 18) == 216 &&
          w.GetNumRollsForResult(10, 11) == 54, "inclusive dice counts");
    check(w.ComputeNeededDieRoll(siphon, f.actor, nullptr, away) == 12 &&
          w.GetResultsArray(siphon, f.actor, nullptr, away) == std::array<Id, 6>{4,16,36,25,54,81},
          "six result weights");
    const Hash seeds[] = {0,4,1,5,2,3}, next[] = {12345,119106029,1103527590,1222621274,2207042835,3310558080};
    for (Id i = 0; i < 6; ++i) {
        f.gameplay.Initialize(seeds[i]);
        check(w.GetEspionageResult(siphon, f.actor, nullptr) == i && f.gameplay.GetCallCount() == 1 &&
              f.gameplay.GetSeed() == next[i], "one weighted gameplay draw");
    }
    f.types.missions.at(siphon).base_probability = -30;
    check(w.GetResultsArray(siphon, f.actor, nullptr, away) == std::array<Id, 6>{1,3,6,10,15,181},
          "floor weights");
    f.types.missions.at(siphon).base_probability = 40;
    check(w.GetResultsArray(siphon, f.actor, nullptr, away) == std::array<Id, 6>{181,15,10,6,3,1},
          "ceiling weights");
    f.types.missions.at(siphon).base_probability = 13;
    f.state.bonuses = {{UnitOperationTypes(4), false, 13}, {UnitOperationTypes(4), true, 3}, {UnitOperationTypes(4), true, 7}};
    check(f.state.GetEspionageBonus(siphon, true) == 3 && !f.state.GetEspionageBonus(steal, true),
          "first matching side and operation");
    f.spies.sources.push_back(SpyRecords::Source(f.city.key, 20));
    f.spies.global_offense = 1;
    f.defender.global_defense = 2;
    DistrictConstruction::Placed local(f.yields, *f.map.GetPlot(away), 0), nearby(f.yields, *f.p, 0);
    local.work.SetLocation(f.map, away.x, away.y);
    nearby.work.SetLocation(f.map, f.p->location.x, f.p->location.y);
    local.state.complete = nearby.state.complete = true;
    w.districts[0] = {&local.work, &nearby.work};
    local.instance.ChangeWithinOneHexEspionageDefenseBonus(2);
    nearby.instance.ChangeWithinOneHexEspionageDefenseBonus(3);
    f.city.ChangeEspionageDefenseBonus(1);
    check(w.ComputeNeededDieRoll(siphon, f.actor, nullptr, away) == 14, "city, district and source bonuses");
    local.state.pillaged = true;
    check(w.ComputeNeededDieRoll(siphon, f.actor, nullptr, away) == 12, "pillaged district excluded");
    check(!w.GetCounterSpy(away) && !w.GetCounterSpy(invalid), "no counterspy");
}

void siphoning() {
    DistrictFixture f;
    f.deploy(siphon, 3);
    GameCore::Unit::Operations::XP1::SpySiphonFunds funds(f.missions);
    f.ctx.turn = 11;
    check(!funds.TurnStartCheck(&f.actor) && f.state.gold == -24 && !f.gold.siphoned_gold,
          "whole yield plus one times duration");
    f.gold.yield_q8 = 3 * 256;
    f.start.TurnStartCheck(unit_id);
    check(f.state.gold == -24 && !f.gameplay.GetCallCount(), "falling target leaves amount");
    f.gold.yield_q8 = 9 * 256;
    f.start.TurnStartCheck(unit_id);
    check(f.state.gold == -30, "higher yield replaces amount");
    f.gold.yield_q8 = 12 * 256;
    f.due();
    check(f.player.treasury.GetGoldBalance() == 33 * 256 && f.gold.siphoned_gold == 30 &&
          f.signals == std::vector<Hash>{siphon} && !f.detected && f.operations.location == here &&
          f.spies.history.front().result == 5 && f.spies.history.front().extra == 30 &&
          f.spies.history.front().level == 3 && f.live.can_promote && f.jumps == 3 &&
          f.notices.front().type == 0x9bb6e2cd && f.enemy_notices.front().type == 0x03147265 &&
          f.enemy_notices.front().location == here && !f.state.gold, "treasury, debt, level and notifications");
    TreasuryInputs tax{.cities = {&f.gold, 1}};
    auto& treasury = f.grants.State(0).treasury;
    (void)treasury.DoTaxForGold(tax);
    check(!treasury.GetGoldBalance() && f.gold.siphoned_gold == 18, "debt withheld through treasury");

    DistrictFixture seen;
    seen.deploy(siphon, 2);
    seen.state.end_turn = 0;
    seen.types.turns[4] = 1;
    seen.gold.yield_q8 = 255;
    seen.start.TurnStartCheck(unit_id);
    check(!seen.state.gold && !seen.gameplay.GetCallCount(), "nonpositive deadline and single gold ignored");
    seen.gold.yield_q8 = 256;
    seen.start.TurnStartCheck(unit_id);
    check(seen.state.gold == -2, "two gold counts");
    seen.state.end_turn = 13;
    seen.due();
    check(seen.operations.location == away && seen.state.escaping && seen.state.gold == 2 &&
          seen.operations.espionage_operation == 4 && seen.spies.history.front().extra == 2 &&
          !seen.gold.siphoned_gold && seen.player.treasury.GetGoldBalance() == 3 * 256 &&
          seen.reports.empty() && seen.notices.size() == 2 && seen.signals.empty() &&
          seen.notices[0].type == GameCore::Player::Espionage::escape_route &&
          seen.notices[1].type == GameCore::Player::Espionage::dragnet_priority, "detected funds held until escape");
}

void stealing() {
    DistrictFixture f;
    GameCore::Unit::Operations::SpyStealTechBoost base(f.missions);
    GameCore::Unit::Operations::XP1::SpyStealTechBoost active(f.missions);
    Registry absent{f.definitions};
    check(base.BestBoostToSteal(1, 0) == 2 && active.BestBoostToSteal(1, 0) == 1 &&
          !f.spies.GetExtraStealTechBoosts() && active.FindBestBoostToSteal(f.registry, 1, 0) == 1 &&
          base.FindBestBoostToSteal(absent, 1, 0) == -1 && active.BestBoostToSteal(-1, 0) == -1 &&
          base.BestBoostToSteal(1, -1) == -1, "last critical in definition versus graph order");
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.espionage = &f.spies;
    auto effect = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerStealTechBoosts>(live, "1");
    check(effect->Apply(live.recipient, 0), "steal technology modifier");
    f.deploy(steal, 3);
    f.due();
    check(f.boosted == std::vector<Id>{1, 2} && f.player.techs.progress_q8[1] == 50 * 256 &&
          f.player.techs.progress_q8[2] == 50 * 256 && f.spies.history[0].extra == 1 &&
          f.spies.history[0].level == 3 && f.signals == std::vector<Hash>{steal} &&
          f.notices.size() == 2 && f.notices[1].type == 0x02166460 &&
          f.enemy_notices.size() == 2 && f.enemy_notices.front().location == away &&
          f.enemy_notices.front().type == 0x94c75967, "multiple stolen boosts reselect after each award");
    check(active.BestBoostToSteal(1, 0) == 0 && active.StealBoosts(f.actor) == 0 &&
          active.StealBoosts(f.actor) == -1, "ordinary fallback then exhaustion");
    std::vector<Hash> results;
    f.missions.target_plots = &results;
    check(!active.CanStart(f.actor, f.order(steal), here, false) && results.front() == Hash(f.plot_id) &&
          active.CanStart(f.actor, f.order(steal), here, true), "target written before no-tech rejection");
    f.player.techs.acquired.assign(4, true);
    check(!active.CanStart(f.actor, f.order(steal), here, true), "all known blocks preview");

    DistrictFixture seen;
    seen.deploy(steal, 2);
    seen.due();
    check(seen.spies.history.front().result == 4 && seen.spies.history.front().extra == 1 &&
          seen.state.stolen_boost == 1 && seen.state.escaping && seen.boosted.empty() &&
          !seen.live.can_promote && seen.signals.empty(), "detected mission carries one pending Eureka");
    DistrictFixture aborted;
    aborted.deploy(steal, 3);
    aborted.player.techs.acquired.assign(4, true);
    aborted.start.TurnStartCheck(unit_id);
    check(aborted.operations.queue.empty() && !aborted.gameplay.GetCallCount() &&
          aborted.notices.front().type == GameCore::Player::Espionage::mission_aborted, "new knowledge aborts early");
}

void dam_handler() {
    DistrictFixture f;
    using Handler = GameCore::Unit::Operations::XP2::SpyBreachDam;
    Handler handler(f.missions);
    check(Handler::GetOperationHash() == breach && handler.GetHash() == breach &&
          &Handler::Create(f.missions)->world == &f.missions &&
          Handler::GetOperationType(f.registry) == 14, "Breach Dam factory and local slot");
    const auto request = f.order(breach);
    const GameCore::Unit::Operations::Node node{request};
    const auto can = [&](bool preview = false) { return handler.CanStart(f.actor, request, here, preview); };
    check(!handler.CanStart(nullptr, request, here, true) && !handler.CanStart(f.actor, request, invalid, true) &&
          !handler.CanStart(f.actor, request, away, true) && !handler.HasDamToBreach(f.actor, nullptr) &&
          handler.HasDamToBreach(f.actor, &f.city) && can(), "deployed spy and city target");
    f.operations.location = invalid;
    check(!can(), "invalid spy location");
    f.operations.location = here;
    f.mover.type = 1;
    check(!can(), "non-spy definition");
    f.mover.type = 99;
    check(can(), "missing unit definition bypasses spy flag");
    f.mover.type = 0;
    f.plot.owner = 1;
    check(!can(), "domestic target");
    f.plot.owner = 0;
    f.relations.SetIsAllied(1, 0, 0, 10);
    check(!can(true), "alliance blocks admission");
    f.relations.SetIsAllied(1, 0, -1, -1);
    std::vector<Hash> targets{99};
    f.missions.target_plots = &targets;
    f.districts.districts.pop_back();
    check(!can() && !handler.HasDamToBreach(f.actor, &f.city), "missing dam");
    f.districts.districts.push_back(&f.work);
    f.fallout = 1;
    check(!can(true) && !handler.HasDamToBreach(f.actor, &f.city), "contaminated dam");
    f.fallout = 0;
    f.zone.complete = false;
    check(!can(), "unfinished dam");
    f.zone.complete = true;
    f.zone.pillaged = true;
    PlotYield::DistrictState second{1, true};
    DistrictWork backup{second, f.map.GetPlotIndex({7, 6})};
    f.districts.districts.push_back(&backup);
    check(!can(true) && targets == std::vector<Hash>{99}, "first dam controls admission and failure keeps output");
    f.districts.districts.pop_back();
    f.zone.pillaged = false;
    f.state.SetOperation(gain);
    f.config.slots[0].level = Contact::minor;
    auto& other = f.player.units.try_emplace(2u, 1, 0, 2u).first->second;
    other.operations.location = away;
    other.operations.espionage_operation = 14;
    check(can(true) && can() && targets == std::vector<Hash>{Hash(f.plot_id)},
          "XP2 accepts a busy spy, a minor city and a duplicate mission");
    check(handler.GetTimeToComplete(f.actor) == 3, "duration");
    ops::StartData start;
    handler.Start(f.actor, node, start);
    check(start.action && !start.remove && f.state.end_turn == 13 && f.operations.espionage_operation == 14 &&
          f.operations.location == away && !f.mover.CanMove() &&
          f.events.back() == ops::Event{ops::EventType::started, breach}, "start jumps and spends moves");
    f.mover.remaining_q8 = f.formation.remaining_q8 = 256;
    ops::ProcessingData data{.done = true, .action = true};
    check(!handler.Update(f.actor, node, data) && !data.done && data.action && !f.mover.CanMove(),
          "update finishes moves");
    data.done = true;
    check(handler.CheckComplete(f.actor, node, data) && !data.done && !handler.TurnStartCheck(&f.actor),
          "queue waits for activation");
    f.state.SetIsEscaping(true);
    check(!handler.Deactivate(f.actor, node) && f.state.escaping && f.operations.location == away,
          "escape retained on deactivation");
    f.state.SetIsEscaping(false);
    check(!handler.Deactivate(f.actor, node) && !f.state.end_turn && f.operations.location == here &&
          f.events.back().type == ops::EventType::deactivated, "ordinary deactivation resets spy");
    f.types.missions.erase(breach);
    start = {};
    handler.Start(f.actor, node, start);
    check(!can() && start.remove && !start.action, "missing operation row");
    f.plot.city_id = 999;
    f.state.SetOperation(breach);
    f.state.SetOperationEndTurn(8);
    handler.ResolveOperation(f.actor);
    check(f.operations.espionage_operation == -1 && !f.state.end_turn && f.spies.history.empty() &&
          !f.gameplay.GetCallCount(), "missing city clears state without rolling");
}

struct DamFixture : DistrictFixture {
    Id field = map.GetPlotIndex({7, 6});
    Id mill = map.GetPlotIndex({7, 7});
    GameCore::Map::River::Instance first{7, {field, mill}};
    GameCore::Map::River::Instance second{8, {plot_id, field}};
    GameCore::Map::River::Manager rivers{yields, {&first, &second}};
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras era{game, people, techs, culture, scores};
    std::vector<Id> changes;

    DamFixture() {
        first.id = 3;
        second.id = 6;
        rivers.plot_river_ids.resize(map.GetPlotCount());
        rivers.plot_river_ids[plot_id] = {6, 9, 3};
        damage.events.rivers = &rivers;
        damage.districts.emplace(plot_id, &work);
        for (auto index : {field, mill}) {
            auto& tile = yields.plots.at(index);
            tile.owner = 0;
            tile.city_id = city.key.id;
            tile.improvement = 0;
        }
        damage.improvement_pillaged = [&](Id plot) { changes.push_back(plot); };
        damage.district_pillaged = [&](auto&, auto& district) { changes.push_back(district.plot); };
        pillage.district_pillaged = [&](const DistrictWork& district) { changes.push_back(-district.plot); };
        missions.eras = &era;
        era.Reset();
        era.ChangePlayerEraScorePerSpySuccessfulMission(1, 1);
        scores.report = [&](Id owner, Id delta) {
            check(owner == 1 && delta == 1 && scores.current[1].vEraScores[15] == 1 &&
                  !live.can_promote && operations.location == away && spies.history.empty(),
                  "success award before promotion, movement and history");
            changes.push_back(-1);
        };
    }
};

void river_damage() {
    DamFixture f;
    f.first.floodplains = {f.field, f.plot_id, f.field, f.mill};
    f.damage.district_pillaged = [&](auto&, auto& district) {
        f.changes.push_back(district.plot);
        f.yields.plots.at(district.plot).improvement = 0;
    };
    f.rivers.DamageAllStructures(7, f.damage);
    check(f.changes == std::vector<Id>{f.field, -f.plot_id, f.plot_id, f.plot_id, f.field, f.mill} &&
          f.yields.plots.at(f.plot_id).pillaged && f.zone.pillaged &&
          f.pillaged == std::vector<Id>{0, 1, 2} && !f.rivers.GetNumFloods() &&
          !f.gameplay.GetCallCount(), "district precedes live improvement query, duplicate tiles retained");
    DamFixture direct;
    GameCore::Unit::Operations::XP2::SpyBreachDam handler(direct.missions);
    handler.ResolveBreachDam(direct.actor, nullptr);
    check(direct.changes.empty(), "no target city");
    direct.deploy(breach, 3);
    handler.ResolveBreachDam(direct.actor, &direct.city);
    check(direct.changes == std::vector<Id>{-direct.plot_id, -direct.plot_id, direct.plot_id,
          direct.field, direct.field, direct.mill} && direct.queue.GetZoningPlot(1) == direct.plot_id &&
          direct.signals.empty() && direct.spies.history.empty() && !direct.gameplay.GetCallCount(),
          "direct dam damage precedes all overlapping floodplains in plot river order");
}

void dam_outcomes() {
    for (Hash seed : {2, 3}) {
        DamFixture f;
        f.deploy(breach, seed);
        const bool detected = seed == 2;
        f.relations.SetIsAllied(1, 0, 0, 12);
        f.due();
        const auto& row = f.spies.history.front();
        check(f.changes == std::vector<Id>{-f.plot_id, -f.plot_id, f.plot_id, f.field, f.field, f.mill, -1} &&
              f.pillaged == std::vector<Id>{0, 1, 2} && f.zone.pillaged && !f.rivers.GetNumFloods() &&
              f.signals == std::vector<Hash>{breach} && f.detected == detected && f.live.can_promote &&
              f.notices.at(0).type == 0x4d5dfada && f.notices[0].target == target &&
              f.enemy_notices.at(0).type == 0x5def5a4f &&
              f.enemy_notices[0].location == (detected ? away : here) && f.state.escaping == detected &&
              f.operations.espionage_operation == (detected ? 14 : -1) && row.result == (detected ? 4 : 5) &&
              row.extra == -1 && row.level == 3 && f.gameplay.GetSeed() == (detected ? 2207042835u : 3310558080u),
              "due despite later alliance, with damage, era reward, spy promotion and notices");
    }
    DamFixture empty;
    empty.rivers.plot_river_ids[empty.plot_id].clear();
    empty.deploy(breach, 3);
    GameCore::Unit::Operations::XP2::SpyBreachDam(empty.missions).ResolveOperation(empty.actor);
    check(empty.changes == std::vector<Id>{-empty.plot_id, -1} && empty.zone.pillaged &&
          empty.pillaged.empty() && empty.spies.history.at(0).result == 5 &&
          empty.gameplay.GetCallCount() == 1, "no river membership still damages the dam");
    DamFixture cancelled;
    cancelled.deploy(breach, 3);
    cancelled.fallout = 1;
    cancelled.start.TurnStartCheck(unit_id);
    check(cancelled.operations.queue.empty() && cancelled.notices.at(0).type == GameCore::Player::Espionage::mission_aborted &&
          cancelled.changes.empty() && cancelled.spies.history.empty() && !cancelled.gameplay.GetCallCount(),
          "fallout cancels before deadline without damage, award or roll");
    DamFixture other;
    other.deploy(rocket, 3);
    other.due();
    check(other.scores.GetPlayerCurrentScore(1) == 1, "same era subscriber handles an existing district mission");
    DamFixture deferred;
    deferred.deploy(siphon, 2);
    deferred.due();
    check(deferred.state.escaping && deferred.spies.history.at(0).result == 4 &&
          !deferred.scores.GetPlayerCurrentScore(1), "a pending escape without a signal grants no points");
}

void disrupt_rocketry() {
    DistrictFixture f;
    GameCore::Unit::Operations::XP1::SpyDisruptRocketry handler(f.missions);
    f.zone.pillaged = true;
    check(!handler.CanStart(f.actor, {}, here, false), "all spaceports pillaged");
    PlotYield::DistrictState second{1, true};
    DistrictWork other{second, f.map.GetPlotIndex({7, 6})};
    f.districts.districts.push_back(&other);
    check(handler.CanStart(f.actor, {}, here, false), "one intact spaceport suffices");
    f.zone.pillaged = false;
    f.deploy(rocket, 3);
    f.fallout = 1;
    f.due();
    check(f.zone.pillaged && !second.pillaged && f.pillaged.empty() && f.queue.districts_q8[1] == 60*256 &&
          f.queue.GetZoningPlot(1) == f.plot_id && f.signals == std::vector<Hash>{rocket} && !f.detected &&
          f.live.can_promote && f.operations.location == here && f.spies.history[0].extra == -1 &&
          f.notices.at(0).type == 0xf133db78 && f.enemy_notices.at(0).type == 0xe61a977f &&
          f.enemy_notices[0].location == here, "disruption damages the district and ignores later fallout");

    DistrictFixture seen;
    seen.deploy(rocket, 2);
    GameCore::Unit::Operations::SpyDisruptRocketry(seen.missions).ResolveOperation(seen.actor);
    check(seen.state.escaping && seen.zone.pillaged && seen.detected && seen.live.can_promote &&
          seen.enemy_notices.at(0).location == away && seen.spies.history.at(0).result == 4 &&
          seen.gameplay.GetCallCount() == 1, "detected disruption still damages and promotes");

    DistrictFixture stopped;
    stopped.deploy(rocket, 3);
    stopped.zone.pillaged = true;
    stopped.start.TurnStartCheck(unit_id);
    check(stopped.operations.queue.empty() && stopped.notices.at(0).type == GameCore::Player::Espionage::mission_aborted &&
          stopped.spies.history.empty() && !stopped.gameplay.GetCallCount(), "damage aborts before deadline");
}

void great_work_heist() {
    DistrictFixture f;
    GameCore::Unit::Operations::SpyGreatWorkHeist base(f.missions);
    GameCore::Unit::Operations::XP1::SpyGreatWorkHeist active(f.missions);
    check(!HasSlotForGreatWork(f.recipient, 0) && HasSlotForGreatWork(f.recipient, 2) &&
          base.FindBestGreatWorkToSteal(1, nullptr) == -1 &&
          base.FindBestGreatWorkToSteal(1, &f.work) == 2 &&
          base.HasGreatWorkToSteal(f.actor, nullptr) == -1 && active.HasGreatWorkToSteal(f.actor, &f.city) == 2,
          "heist scans buildings by type then slot, skipping incompatible objects");
    f.fallout = 1;
    check(base.CanStart(f.actor, {}, here, true) && !active.CanStart(f.actor, {}, here, true),
          "XP1 checks district during preview");
    f.fallout = 0;
    f.zone.complete = false;
    std::vector<Hash> output{99};
    f.missions.target_plots = &output;
    check(active.CanStart(f.actor, {}, here, true) && output[0] == 99 &&
          !active.CanStart(f.actor, {}, here, false) && output[0] == Hash(f.plot_id),
          "heist output precedes the completed district check");
    f.zone.complete = true;
    f.deploy(heist, 3);
    check(RemoveGreatWork(f.gallery, 2, f.art) == 2 && RemoveGreatWork(f.gallery, 2, f.art) == -1,
          "remove first match and return its slot");
    f.due();
    check(f.spies.history[0].extra == 1 && f.gallery.GetGreatWorkInSlot(1, 0) == -1 &&
          f.gallery.GetGreatWorkInSlot(3, 0) == 3 && f.vault.GetGreatWorkInSlot(0, 0) == 1 &&
          f.city.identity.great_works == 2 && f.home.great_works == 1 && f.art.works[1].player == 0 &&
          f.signals == std::vector<Hash>{heist} && !f.detected && f.live.can_promote &&
          f.notices.at(0).type == 0x1bbd151d && f.enemy_notices.at(0).type == 0x8d6c281a &&
          f.enemy_notices[0].location == here, "reselect and move the work before returning to the center");

    DistrictFixture seen;
    seen.deploy(heist, 2);
    GameCore::Unit::Operations::SpyGreatWorkHeist(seen.missions).ResolveOperation(seen.actor);
    check(seen.state.escaping && seen.state.GetStolenGreatWork() == 2 && seen.signals.empty() &&
          seen.gallery.GetGreatWorkInSlot(0, 2) == 2 && seen.vault.GetGreatWorkInSlot(0, 0) == -1 &&
          seen.spies.history.at(0).extra == 2 && !seen.live.can_promote && seen.enemy_notices.empty() &&
          seen.gameplay.GetCallCount() == 1, "detected heist defers transfer and experience");

    DistrictFixture stopped;
    stopped.deploy(heist, 3);
    stopped.vault.works.clear();
    stopped.start.TurnStartCheck(unit_id);
    check(stopped.operations.queue.empty() && stopped.notices.at(0).type == GameCore::Player::Espionage::mission_aborted &&
          stopped.spies.history.empty() && !stopped.gameplay.GetCallCount(), "lost capacity cancels heist");

    DistrictFixture empty;
    empty.deploy(heist, 3);
    empty.gallery.works.clear();
    GameCore::Unit::Operations::SpyGreatWorkHeist(empty.missions).ResolveOperation(empty.actor);
    check(empty.live.can_promote && empty.operations.location == here && empty.spies.history.at(0).extra == -1 &&
          empty.signals.empty() && empty.notices.empty(), "no remaining work at resolution skips success notices");
}

void rebellion() {
    DistrictFixture f;
    auto& w = f.missions;
    w.rebellion_tags = {{2, 1, 70}, {3, 2, 71, 72}, {3, -1, 73}, {3, 1, 74}};
    check(!w.SpawnRebelPartisans(f.city, 3, nullptr), "no living barbarian");
    f.game.lists.barbarians = {2, 3};
    f.grants.types[1] = {.hash = 0x1000, .base_moves = 3, .combat = 18};
    bool reveal = true;
    f.grants.plot = [&](const auto&, const GameCore::Map::IInstance::Plot& p) {
        return init::PlacementPlot{.terrain = 0, .revealed = reveal && p.location == PlotCoord{10, 6}};
    };
    std::vector<Hash> tags;
    w.partisan_type = [&](Id owner, Hash tag, std::span<const Hash> forbidden) {
        check(owner == 0 && forbidden.back() == GameCore::Utilities::MakeHash("UNITTYPE_MAJOR_CIV_ONLY") &&
              (tag == 71 ? forbidden.size() == 2 && forbidden.front() == 72 : forbidden.size() == 1),
              "owner and excluded tags");
        tags.push_back(tag);
        return tags.size() == 2 ? 1 : -1;
    };
    Id created = 0;
    w.partisan_created = [&](const auto& unit, bool flag) {
        const auto& roster = f.grants.players.at(2).movement;
        const auto& moving = roster.units.at(unit.id);
        check(unit.owner == 2 && unit.type == 1 && unit.operations.location == PlotCoord{10, 6} &&
              !moving.CanMove() && !roster.formations.at(*moving.formation).remaining_q8 && !flag,
              "first living barbarian and finished moves before signal");
        ++created;
    };
    check(w.SpawnRebelPartisans(f.city, 3, nullptr) == 1 && created == 1 &&
          tags == std::vector<Hash>{71, 71, 74} && !f.gameplay.GetCallCount(),
          "matching rows, repeated choices, null origin uses city and radius four");
    reveal = false;
    w.partisan_type = [](Id, Hash, auto) { return 1; };
    const auto& rebels = f.grants.players.at(2);
    check(!w.SpawnRebelPartisans(f.city, 2, f.p) && created == 1 && rebels.units.size() == 1 &&
          rebels.peak_units == 2 && rebels.movement.formations.size() == 1 &&
          f.grants.occupants.GetUnits(here).size() == 1, "failed relocation immediately removes new unit");
}

void recruit_partisans() {
    DistrictFixture f;
    GameCore::Unit::Operations::SpyRecruitPartisans base(f.missions);
    GameCore::Unit::Operations::XP1::SpyRecruitPartisans active(f.missions);
    check(!AreAnyPillaged(f.city, 1) && !base.HasDistrictsToRecruit(nullptr) &&
          base.HasDistrictsToRecruit(&f.city), "recruitment needs an intact district");
    PlotYield::DistrictState second{1, true, true};
    DistrictWork other{second, f.map.GetPlotIndex({7, 6})};
    f.districts.districts.push_back(&other);
    check(!AreAnyPillaged(f.city, 1), "stale district without city ownership");
    f.yields.plots[other.plot].city_id = f.city.key.id;
    check(AreAnyPillaged(f.city, 1) && !base.HasDistrictsToRecruit(&f.city),
          "one pillaged district blocks recruitment");
    second.pillaged = false;
    f.deploy(recruit, 3);
    base.ResolveOperation(f.actor);
    check(f.state.end_turn == 13 && !f.gameplay.GetCallCount() && f.pillaged.empty(),
          "shared recruitment resolver has no effects");
    f.city.identity.original_owner = 1;
    f.city.identity.loyalty_q8 = 50*256-1;
    f.game.lists.barbarians = {2};
    f.grants.types[1] = {.hash = 0x1000, .base_moves = 2, .combat = 20};
    f.grants.plot = [](const auto&, const GameCore::Map::IInstance::Plot& p) {
        return init::PlacementPlot{.terrain = 0, .revealed = p.location == PlotCoord{1, 6}};
    };
    f.missions.rebellion_tags = {{1, 1, 90}, {2, 1, 91}, {3, 1, 92}};
    f.missions.partisan_type = [](Id, Hash tag, auto) {
        check(tag == 92, "captured city below half loyalty");
        return 1;
    };
    bool spawned = false;
    f.missions.partisan_created = [&](const auto& unit, bool) {
        check(unit.operations.location == PlotCoord{1, 6} && f.pillaged.empty() && !f.zone.pillaged,
              "district origin and spawn before damage");
        spawned = true;
    };
    f.pillage.district_pillaged = [&](const DistrictWork& work) {
        check(spawned && f.pillaged == std::vector<Id>{1, 2, 0} && &work == &f.work && f.signals.empty(),
              "district damaged after buildings and before signal");
    };
    f.due();
    check(f.zone.pillaged && !second.pillaged && f.signals == std::vector<Hash>{recruit} &&
          f.live.can_promote && f.notices.at(0).type == 0xfb13594a && f.enemy_notices.at(0).type == 0x65e11dd4 &&
          f.enemy_notices[0].location == here && f.gameplay.GetSeed() == 3310558080u,
          "recruitment success with live barbarian placement");

    DistrictFixture seen;
    seen.deploy(recruit, 2);
    seen.game.lists.barbarians = {2};
    seen.city.identity.original_owner = 0;
    Identity::Context identities;
    identities.rules.maximum = 101;
    seen.cities.identities = &identities;
    seen.city.identity.loyalty_q8 = 50 * 256;
    seen.missions.rebellion_tags = f.missions.rebellion_tags;
    Hash selected = 0;
    seen.missions.partisan_type = [&](Id, Hash tag, auto) { selected = tag; return -1; };
    GameCore::Unit::Operations::XP1::SpyRecruitPartisans(seen.missions).ResolveOperation(seen.actor);
    check(selected == 90 && seen.zone.pillaged && seen.live.can_promote && seen.state.escaping && seen.detected &&
          seen.enemy_notices.at(0).location == away && seen.gameplay.GetSeed() == 2207042835u,
          "original owner at truncated half maximum, detected success with no selection");

    DistrictFixture interrupted;
    interrupted.deploy(recruit, 5);
    interrupted.fallout = 1;
    interrupted.relations.SetIsAllied(1, 0, 0, 10);
    interrupted.start.TurnStartCheck(unit_id);
    check(interrupted.notices.size() == 3 && interrupted.notices[0].type == GameCore::Player::Espionage::mission_aborted &&
          interrupted.notices[1].type == GameCore::Player::Espionage::mission_aborted &&
          interrupted.spies.history.at(0).plot == interrupted.p->index &&
          interrupted.spies.history[0].result == 3 && interrupted.gameplay.GetCallCount() == 1,
          "both aborts fall through and resolve from the center");

    DistrictFixture center;
    center.deploy(recruit, 3);
    center.fallout = 1;
    center.missions.signal = {};
    center.start.TurnStartCheck(unit_id);
    check(center.district.IsPillaged() && !center.zone.pillaged && center.pillaged == std::vector<Id>{3} &&
          center.spies.history.at(0).plot == center.p->index && center.spies.history[0].result == 5 &&
          center.notices.at(0).type == GameCore::Player::Espionage::mission_aborted && center.gameplay.GetCallCount() == 1,
          "successful roll after an abort damages the center tile");

    DistrictFixture damage;
    damage.deploy(recruit, 3);
    GameCore::Unit::Operations::SpyRecruitPartisans(damage.missions).PillageAllBuildingsInTile(damage.actor);
    check(damage.pillaged == std::vector<Id>{1, 2, 0} && !damage.zone.pillaged, "shared building damage");
    active.PillageAllBuildingsInTile(f.actor);
    check(f.city.buildings.IsPillaged(3), "XP1 damage uses the current tile");
}

void mission_failures() {
    const Hash seeds[] = {0, 4, 1, 5};
    const Hash next[] = {12345, 119106029, 1103527590, 1222621274};
    for (const auto hash : {rocket, heist, recruit, breach}) {
        for (Id i = 0; i < 4; ++i) {
            DistrictFixture f;
            f.deploy(hash, seeds[i]);
            f.due();
            check(f.spies.history[0].result == i && f.spies.history[0].extra == -1 &&
                  f.gameplay.GetSeed() == next[i] && f.signals.empty() && f.pillaged.empty() &&
                  !f.zone.pillaged && f.vault.GetGreatWorkInSlot(0, 0) == -1 &&
                  f.state.escaping == (i == 2) && f.operations.IsDelayedDeath() == (i < 2),
                  "unsuccessful missions preserve targets with one weighted draw");
        }
    }
}

void sabotage_effects() {
    DistrictFixture f;
    GameCore::Unit::Operations::XP1::SpySabotageProduction handler(f.missions);
    check(!handler.HasBuildingToPillage(nullptr) && handler.HasBuildingToPillage(&f.city),
          "sabotage requires pillageable building");
    f.deploy(sabotage, 3);
    f.due();
    check(f.pillaged == std::vector<Id>{1,2,0} && !f.city.buildings.IsPillaged(3) && !f.zone.pillaged &&
          f.queue.buildings_q8 == std::vector<Id>{15*256,75*256,60*256,0} &&
          !handler.HasBuildingToPillage(&f.city) && f.operations.location == here &&
          f.spies.history[0].extra == -1 && f.notices[0].type == 0x85bb9ff0 &&
          f.enemy_notices[0].type == 0xb59013a5 && f.enemy_notices[0].location == here &&
          f.signals == std::vector<Hash>{sabotage} && !f.detected, "district buildings and repair progress");
    DistrictFixture seen;
    seen.deploy(sabotage, 2);
    seen.due();
    check(seen.detected && seen.state.escaping && seen.live.can_promote && seen.pillaged.size() == 3 &&
          seen.operations.location == away && seen.notices.size() == 3 &&
          seen.notices[1].type == GameCore::Player::Espionage::escape_route && seen.enemy_notices[0].location == away &&
          seen.spies.history.front().level == 3, "detected sabotage still damages and promotes");
    DistrictFixture aborted;
    aborted.deploy(sabotage, 3);
    GameCore::Unit::Operations::SpySabotageProduction interrupt(aborted.missions);
    interrupt.PillageAllBuildingsInTile(aborted.actor);
    check(aborted.pillaged.size() == 3 && interrupt.TurnStartCheck(&aborted.actor) &&
          aborted.notices[0].type == GameCore::Player::Espionage::mission_aborted &&
          !aborted.gameplay.GetCallCount(), "no eligible buildings aborts before deadline");
}

void failures() {
    DistrictFixture f;
    f.deploy(siphon, 5);
    f.state.gold = -21;
    f.due();
    check(f.operations.location == here && !f.state.gold && !f.state.escaping &&
          f.notices[0].type == 0xfb7aadb4 && f.spies.history[0].result == 3 &&
          !f.spies.history[0].extra && !f.live.can_promote, "failed spy resets");
    f.missions.ResetFailedSpy(steal, f.actor);
    check(f.notices.size() == 2 && f.events.back().type == ops::EventType(0xfa75d2aa), "failure event");
    DistrictFixture escape;
    escape.deploy(steal, 1);
    escape.due();
    check(escape.state.escaping && escape.state.stolen_boost == -1 && escape.reports.empty() &&
          escape.spies.history[0].result == 2 && escape.spies.history[0].extra == -1 &&
          escape.operations.espionage_operation == 5, "failed and detected");
    DistrictFixture aborted;
    aborted.deploy(siphon, 3);
    aborted.relations.SetIsAllied(1, 0, 0, 10);
    aborted.start.TurnStartCheck(unit_id);
    check(aborted.operations.queue.empty() && aborted.notices[0].type == GameCore::Player::Espionage::mission_aborted &&
          !aborted.gameplay.GetCallCount(), "alliance cancels funds");
}

void casualties() {
    DistrictFixture killed;
    killed.deploy(sabotage, 0);
    killed.defender.counter_yields = {{2,3,1}};
    killed.due();
    check(killed.spies.history[0].result == 0 && killed.casualties == std::vector<Hash>{0x2abc3323} &&
          killed.operations.IsDelayedDeath() && killed.operations.location == invalid &&
          killed.grants.State(0).treasury.GetGoldBalance() == 6 * 256 &&
          killed.notices[0].type == 0x97fde83a && killed.enemy_notices[0].type == 0x303db0e1 &&
          killed.pillaged.empty() && killed.incursions == 1, "death, counter yield and incursion");
    DistrictFixture captured;
    captured.deploy(steal, 4);
    captured.record.promotions.insert(8);
    captured.due();
    const auto* prisoner = captured.prisoners.GetCapturedSpy(1, 38);
    check(prisoner && std::ranges::equal(prisoner->m_ePromotions, SpyRecords::Promotions({8})) && prisoner->m_iLevel == 2 &&
          captured.spies.history[0].result == 1 && captured.casualties == std::vector<Hash>{0x71fac12e} &&
          captured.spies.off_map[0].m_iReturnTurn == -1 && captured.spies.off_map[0].m_kReturnLocation == invalid &&
          captured.notices[0].type == 0xfbfbde2b && captured.enemy_notices[0].type == 0xfc87bcf9 &&
          captured.incursions == 1 && captured.boosted.empty(), "captor and original owner both retain records");
    DistrictFixture direct;
    auto& w = direct.missions;
    direct.defender.counter_yields = {{2,1,2}, {3,2,1}, {2,2,4}, {2,9,0}, {4,-1,3}, {2,9,-1}};
    check(direct.defender.GetCounterSpyYieldAwardPerLevel(2) == 256 &&
          direct.defender.GetCounterSpyYieldAwardPerLevel(4) == -85 &&
          !direct.defender.GetCounterSpyYieldAwardPerLevel(5), "Q8 sum filters invalid divisors");
    direct.grants.economic = Economic{150};
    w.AwardCounterYield(nullptr, 0);
    w.AwardCounterYield(&direct.state, -1);
    w.AwardCounterYield(&direct.state, 0);
    check(direct.grants.State(0).treasury.GetGoldBalance() == 3 * 256 &&
          direct.grants.State(0).techs.overflow_q8 == 6 * 256, "speed before level and research overflow");
    direct.diplomacy[0].AddIncursionData(1, 0xc298a89c, 8);
    direct.diplomacy[0].AddIncursionData(1, 7, 9);
    w.AddEspionageIncursion(0, 1, 10);
    direct.relations.war_types.at(direct.relations.index(0,1)) = 0;
    w.AddEspionageIncursion(0, 1, 10);
    auto& defender = direct.diplomacy[0];
    check(direct.incursions == 1 && defender.GetIncursionsSince(1, 0xc298a89c, 7) == 2 &&
          defender.GetIncursionsSince(1, 0xc298a89c, 8) == 1 &&
          defender.incursions.at(1).at(7).at(0).turn == 9, "distinct promises and wartime suppression");
    w.KillSpy(siphon, direct.actor, nullptr);
    check(direct.casualties.size() == 1 && direct.incursions == 1, "wartime loss");
    DistrictFixture captive;
    captive.missions.CaptureSpy(steal, captive.actor, nullptr);
    check(captive.prisoners.GetCapturedSpy(1, 38) && captive.incursions == 1, "direct capture");
}

void counterspies() {
    DistrictFixture f;
    auto& w = f.missions;
    f.deploy(steal, 3);
    auto& other = f.grants.State(0);
    const Hash id = 2;
    auto& guard = other.units.try_emplace(id, 0, 0, id).first->second;
    guard.citizen_name = 23;
    guard.operations.location = here;
    guard.operations.queue.push_back({f.order(counter)});
    bool ready = false, notify = false;
    GameCore::Unit::Experience xp{guard, guard.health, f.promotions, ready, notify};
    xp.level = 2;
    SpyUnit spy{xp};
    auto& state = w.units[0].try_emplace(id, spy, f.types).first->second;
    state.bonuses = {{UnitOperationTypes(5), false, 2}};
    SpySubject live{f, guard};
    auto nearby = Test::SpyEffect<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>(live, {{"Amount", "1"}});
    check(nearby->Apply(live.subject, 1), "apply adjacent promotion");
    state.nerf_all_enemies = 2;
    state.boost_all = 5;
    check(w.GetPromotionGlobalOffenseBonus(0) == 5 && w.GetPromotionGlobalDefenseBonus(0) == 2 &&
          w.GetCounterSpy(away) == &state && w.ComputeNeededDieRoll(steal, f.actor, &state, away) == 20,
          "nearby guard level, promotion and operation defense");
    {
        auto unit = std::make_unique<GameCore::Definition::Unit>();
        unit->SetName("LOC_GUARD");
        const_cast<GameCore::Definition::UnitCollection&>(
            live.catalog.context.m_pkDefinitions->GetUnitDefinitions()).push_back(std::move(unit));
        const auto previous = std::exchange(f.operations.location, away);
        const auto name = f.state.GetPursuingSpyName(w);
        check(std::string_view(name.base.buffer.get(), name.base.length) == "LOC_GUARD",
              "pursuing spy uses guard unit name");
        f.operations.location = previous;
    }
    guard.operations.location = {9,6};
    auto& remote = f.yields.plots.at(f.map.GetPlotIndex(guard.operations.location));
    remote.owner = 0;
    remote.city_id = 42;
    check(!w.GetCounterSpy(away), "remote guard inactive");
    auto coverage = Test::SpyEffect<GameEffects::Effects::AdjustSpyCounterspyEntireCity>(live);
    check(coverage->Apply(live.subject, 1), "apply whole-city promotion");
    check(w.GetCounterSpy(away) == &state && w.ComputeNeededDieRoll(steal, f.actor, &state, away) == 19,
          "citywide guard loses adjacency bonus");
    guard.operations.delayed_death = true;
    check(!w.GetCounterSpy(away) && !w.GetPromotionGlobalDefenseBonus(0), "dying guard ignored");
    guard.operations.delayed_death = false;
    guard.operations.location = here;
    auto& mover = other.movement.units[id];
    mover.type = 0;
    mover.owner = 0;
    mover.domain = 2;
    auto context = f.ctx;
    context.owner = 0;
    context.unit_id = id;
    auto& effects = static_cast<ops::Effects&>(f);
    GameCore::Unit::Operations::Manager actor{mover, guard.operations, nullptr, context, effects, nullptr, &f.moves};
    w.max_level = 2;
    w.LevelUpSpy(actor);
    check(!ready, "maximum level caps promotion");
    w.max_level = 4;
    w.RewardCounterSpy(steal, 0, actor);
    check(ready && guard.operations.queue.empty() && mover.activity == ops::awake &&
          f.defender.history.size() == 1 && f.defender.history[0].operation == 6 &&
          f.defender.history[0].result == 5 && f.defender.history[0].level == 2 &&
          f.enemy_notices.back().type == 0xdd8850e6, "counterspy rewarded and removed from queue");
    guard.operations.queue.push_back({f.order(counter)});
    w.manager = [&](Id owner, Hash key) -> GameCore::Unit::Operations::Manager& {
        check(owner == 0 && key == id && f.operations.IsDelayedDeath() && f.spies.history.empty(),
              "counterspy rewarded between delayed death and mission history");
        return actor;
    };
    f.gameplay.Initialize(0);
    context.turn = 13;
    f.due();
    check(f.spies.history[0].result == 0 && f.defender.history.size() == 2 &&
          f.defender.history[1].turn == 13 && guard.operations.queue.empty(),
          "queued failure resolves both spies in order");
}

constexpr PlotCoord guard_site{4, 6};

struct Assignment : Fixture {
    GameCore::City::Instance& home = cities.players[1].cities.try_emplace(8, WorkerCityID{1, 8},
        player.religion).first->second;
    PlotYield::DistrictState capital{0, true}, zone{1, true};
    Id center_index = map.GetPlotIndex(away), site_index = map.GetPlotIndex(guard_site);
    DistrictWork capital_work{capital, center_index}, site_work{zone, site_index};
    GameCore::City::Districts domestic{district_owner, yields, {&capital_work, &site_work}};
    PlotYield::Plot& site = yields.plots.at(site_index);
    std::vector<GameCore::Player::ComponentID> keys = std::vector<GameCore::Player::ComponentID>(map.GetPlotCount(),
                                                                         GameCore::ObjectPairing::Manager::invalid);
    CaptureDistrict instances[2]{{{PlayerTypes(1), 9, ComponentID::DISTRICT}, center_index, 0}, {{PlayerTypes(1), 10, ComponentID::DISTRICT}, site_index, 0}};
    std::vector<Hash> targets;

    Assignment() {
        config.slots[0].team = 3;
        config.slots[1].team = 4;
        game.lists.alive = {1, 0};
        game.players[1].city_order = {8};
        game.players[0].city_order = {42};
        home.identity.location = away;
        home.queue.effects.districts = &domestic;
        domestic.fallout_turns = [&](Id index) { return index == site_index ? fallout : 0; };
        auto& origin = yields.plots.at(center_index);
        origin.owner = site.owner = 1;
        origin.city_id = site.city_id = 8;
        origin.district = &capital;
        site.district = &zone;
        for (auto& row : instances) keys.at(row.plot) = row.key;
        training.plots = keys;
        training.players.emplace(1, instances);
        types.district_travel = {3, 1, 5, -1};
        grants.types[0].hash = 0xa0bc1234;
        rules.players[1] = {};
        rules.definitions[0].spy = true;
        rules.occupants = [](auto, auto) { return Simulation::Movement::Occupants{}; };
        land.district_type = 0;
        spies.city_at = [&](PlotCoord coord) -> std::optional<WorkerCityID> {
            if (const auto* target = placement.GetCityAt(coord)) return target->key;
            return {};
        };
        spies.destroy = [&](SpyUnit& unit, bool delayed, Id killer) {
            check(&unit == &spy && delayed && killer == -1 && spies.off_map.size() == 1,
                  "travel saves state before delayed removal");
            cities.DelayedDestroy(&unit.experience.unit);
        };
    }

    void relocate() {
        placement.SetUnit(actor, away, 0, 0);
        jumps = 0;
        events.clear();
        log.clear();
    }

    ops::Request request(Hash hash, PlotCoord where) {
        ops::Request out;
        check(registry.MakeRequest(hash, {{UnitOperations::Key::x, Hash(where.x)},
            {UnitOperations::Key::y, Hash(where.y)}}, out) && out.parameters->target == where,
            "assignment accepts coordinate arguments");
        return out;
    }
};

template<class Shared, class Active>
void assignment_registration(Hash expected, Id index) {
    Fixture f;
    Registry registry{f.definitions};
    GameCore::Rules::Espionage::Shared::Instance world{f.placement, f.contacts, f.types, registry, 10, 3};
    Shared shared(world);
    Active active(world);
    check(shared.hash == expected && active.hash == expected && &active.world == &world &&
          Shared::GetOperationHash() == expected && Active::GetOperationHash() == expected &&
          Shared::Create(world)->GetHash() == expected && Active::Create(world)->GetHash() == expected,
          "assignment constructors and factories");
    check(Shared::GetOperationType(registry) == -1 && Active::GetOperationType(registry) == -1 &&
          Shared::Register(registry, world) && Shared::GetOperationType(registry) == index &&
          dynamic_cast<Shared*>(registry.GetHandler(index)) && Active::Register(registry, world) &&
          Active::GetOperationType(registry) == index && dynamic_cast<Active*>(registry.GetHandler(index)),
          "assignment registration and replacement");
    auto params = shared.MakeParameters();
    auto* location = dynamic_cast<GameCore::SharedParameters::SingleLocation*>(params.get());
    check(location && shared.EditParameters(params.get()) == location &&
          shared.GetParameters(params.get()) == location && location->AsLocation() == invalid &&
          !shared.EditParameters(nullptr) && !shared.GetParameters(nullptr), "single location identity");
}

void travel_time() {
    Assignment f;
    auto& w = f.missions;
    f.grants.economic = Economic{150};
    check(f.types.GetTravelTime(1) == 1 && w.GetTravelTime(nullptr, nullptr) == 150 &&
          w.GetTravelTime(nullptr, &f.home) == 1 && w.GetTravelTime(&f.actor, &f.city) == 4,
          "shortest completed travel district and default ceiling");
    f.zone.complete = false;
    check(w.GetTravelTime(&f.actor, &f.home) == 4, "unfinished district");
    f.zone.complete = true;
    f.zone.pillaged = true;
    f.defs.districts[2].replaced_by.push_back(1);
    f.types.district_travel = {110, -1, 0, -1};
    check(!w.GetTravelTime(&f.actor, &f.home) && w.GetTravelTime(&f.actor, &f.city) == 150,
          "completed replacement accepted, negatives ignored, zero allowed");
    check(!w.GetEstablishInCityTime(nullptr, &f.city) && !w.GetEstablishInCityTime(&f.actor, nullptr) &&
          !w.GetEstablishInCityTime(&f.actor, &f.home), "no establishment at home or missing endpoints");
    f.state.ChangeEstablishInCityTimeReduction(-10);
    check(w.GetEstablishInCityTime(&f.actor, &f.city) == 10, "negative reduction ignored");
    f.state.ChangeEstablishInCityTimeReduction(35);
    f.state.AddEspionageTimeReduction(gain, 50);
    GameCore::Unit::Operations::SpyTravelNewCity travel_handler(w);
    GameCore::Unit::Operations::SpyCounterspy guard(w);
    check(w.GetEstablishInCityTime(&f.actor, &f.city) == 7 && travel_handler.GetTimeToComplete(f.actor) == 4 &&
          guard.GetTimeToComplete(f.actor) == 3, "separate preview duration and establishment");
    f.state.ChangeEstablishInCityTimeReduction(80);
    check(!w.GetEstablishInCityTime(&f.actor, &f.city), "establishment capped at 100 percent");
    UnitOperations::Definitions empty{{}};
    Registry registry{empty};
    Simulation::SpyOperations::Types types{empty, {}};
    GameCore::Rules::Espionage::Shared::Instance missing{f.placement, f.contacts, types, registry, 10, 3};
    check(!missing.GetEstablishInCityTime(&f.actor, &f.city), "missing travel definition");
}

void travel_targets() {
    Assignment f;
    GameCore::Unit::Operations::SpyTravelNewCity base(f.missions);
    GameCore::Unit::Operations::XP1::SpyTravelNewCity active(f.missions);
    Registry absent{f.definitions};
    ops::Request order;
    order.runtime_id = 99;
    check(!base.MakeRequest(absent, here, order) && order.runtime_id == 99 &&
          base.MakeRequest(f.registry, here, order) && order.runtime_id == 7 &&
          order.parameters->target == here, "travel request needs a handler");
    check(!base.CanUnitEverTeleport(nullptr) && base.CanUnitEverTeleport(&f.actor) &&
          !base.IsValidTeleportDestination(nullptr, here) && !active.IsValidTeleportDestination(&f.actor, invalid)
          && !active.IsValidTeleportDestination(&f.actor, guard_site) &&
          !active.IsValidTeleportDestination(&f.actor, here), "city and location checks");
    f.mover.type = 1;
    check(!base.CanUnitEverTeleport(&f.actor) && !active.CanStart(f.actor, order, here, true),
          "non-spy travel");
    f.mover.type = -1;
    check(!base.CanUnitEverTeleport(&f.actor), "missing spy type");
    f.mover.type = 0;
    f.relocate();
    check(base.CanStart(f.actor, order, away, false) && active.CanStart(f.actor, order, away, false) &&
          !base.CanStart(f.actor, order, guard_site, false), "travel from a city");
    f.land.impassable = true;
    check(!active.IsValidTeleportDestination(&f.actor, here) &&
          active.IsValidTeleportDestination(&f.actor, away), "home bypasses placement and distance");
    f.config.slots[0].team = -1;
    check(base.IsValidTeleportDestination(&f.actor, here), "unassigned team bypass");
    f.config.slots[0].team = 4;
    f.land.impassable = false;
    check(!active.CanStart(f.actor, order, away, false), "same team foreign city");
    f.config.slots[0].team = 3;
    f.config.slots[0].level = Contact::minor;
    check(!base.IsValidTeleportDestination(&f.actor, here) &&
          active.IsValidTeleportDestination(&f.actor, here), "XP1 permits minor destinations");
    f.config.slots[0].level = init::barbarian;
    check(!active.IsValidTeleportDestination(&f.actor, here), "unrecognized civilization level");
    f.config.slots[0].level = init::major;
    f.relations.SetIsAllied(1, 0, 0, 10);
    check(!active.CanStart(f.actor, order, away, false) && !base.CanStart(f.actor, order, away, false) &&
          !active.CanStart(f.actor, {}, away, false), "alliance and missing result map");
    f.missions.target_plots = &f.targets;
    check(active.CanStart(f.actor, {}, away, false) &&
          f.targets == std::vector<Hash>{Hash(f.center_index), Hash(f.p->index)},
          "travel list follows alive order and does not check alliance");
    f.game.lists.alive.clear();
    check(!base.CanStart(f.actor, {}, away, false) && f.targets.size() == 2, "empty preserves outputs");
    f.relations.SetIsAllied(1, 0, -1, -1);
    f.state.SetOperation(gain);
    check(!active.CanStart(f.actor, order, away, false) && base.CanStart(f.actor, order, away, false),
          "only XP1 requires idle spy");
    f.state.SetOperation(UINT32_MAX);
    f.mover.remaining_q8 = 0;
    check(!base.CanStart(f.actor, order, away, false) && active.CanStart(f.actor, order, {}, true),
          "preview bypasses movement and origin");
    f.operations.location = invalid;
    check(!active.CanStart(f.actor, order, away, true) && !f.gameplay.GetCallCount(), "off-map rejected");
}

void travel_assignment() {
    Assignment f;
    GameCore::Unit::Operations::SpyTravelNewCity handler(f.missions);
    ops::StartData data;
    handler.Start(f.actor, {f.request(travel, invalid)}, data);
    handler.Start(f.actor, {f.request(travel, guard_site)}, data);
    check(!data.action && !data.remove && f.events.empty() && f.spies.off_map.empty(),
          "invalid or missing city leaves travel unchanged");
    f.diplomacy[1].SetVisibilityOn(0, 2, f.relations);
    f.log.clear();
    handler.Start(f.actor, {f.request(travel, away)}, data);
    check(!data.action && !data.remove && f.spies.off_map.at(0).m_iReturnTurn == 11 &&
          f.spies.off_map[0].m_eReturnCityOwner == GameCore::PlayerTypes(1) && f.operations.location == invalid &&
          f.operations.IsDelayedDeath() && f.grants.layer_zero_counts[f.p->index] == 0 &&
          f.log == std::vector<Hash>{0x3b09d4be, Hash(ops::EventType::started)} &&
          f.events.back() == ops::Event{ops::EventType::started, travel},
          "home travel saves only travel time then removes, refreshes visibility and reports");

    Assignment route;
    route.relocate();
    route.grants.economic = Economic{150};
    route.state.ChangeEstablishInCityTimeReduction(25);
    route.xp.points = 9;
    route.spy.controller = 23;
    check(route.actor.Execute(route.request(travel, here)) == ops::Result::started &&
          route.operations.IsDelayedDeath() && route.operations.espionage_operation == -1 &&
          route.spies.off_map.size() == 1 && !route.state.end_turn, "queued travel leaves the map");
    const auto& saved = route.spies.off_map.front();
    check(saved.m_eUnitTypeHash == 0xa0bc1234 && saved.m_iNameIndex == 38 && saved.m_iExperiencePoints == 9 && saved.m_iLevel == 2 &&
          saved.m_aiController == 23 && saved.m_iOldUnitID == unit_id && saved.m_kReturnLocation == here &&
          saved.m_eReturnCityOwner == GameCore::PlayerTypes(0) && saved.m_iReturnTurn == 21,
          "travel and establishment scaled separately");
    auto& replacement = route.player.units.try_emplace(37, 1, 0, 37).first->second;
    bool ready = false, notify = false;
    GameCore::Unit::Experience xp{replacement, replacement.health, route.promotions, ready, notify};
    SpyUnit returned{xp};
    int arrivals = 0;
    route.spies.init_unit = [&](Id owner, PlotCoord where, Hash type, bool flag) {
        check(owner == 1 && where == here && type == 0xa0bc1234 && flag, "return placement inputs");
        ++arrivals;
        return &returned;
    };
    route.spies.TurnStartReturnSpies(20);
    check(!arrivals && route.spies.off_map.size() == 1, "return waits until scheduled turn");
    route.spies.TurnStartReturnSpies(21);
    check(arrivals == 1 && route.spies.off_map.empty() && replacement.citizen_name == 38 &&
          xp.GetLevel() == 2 && xp.GetExperiencePoints() == 9 && !route.gameplay.GetCallCount() &&
          route.gameplay.GetSeed() == 917, "return restores experience without a random draw");
}

void travel_turn_start() {
    Assignment f;
    GameCore::Unit::Operations::SpyTravelNewCity handler(f.missions);
    f.state.SetOperation(travel);
    f.state.SetOperationEndTurn(11);
    f.state.SetOperationEndDestination(away);
    f.state.SetEscapeRoute(8);
    check(!handler.TurnStartCheck(nullptr) && !handler.TurnStartCheck(&f.actor), "travel before deadline");
    f.ctx.turn = 11;
    f.plot.city_id = 99;
    check(!handler.TurnStartCheck(&f.actor) && !f.jumps, "missing origin city waits");
    f.plot.city_id = 42;
    check(handler.TurnStartCheck(&f.actor) && f.jumps == 1 && f.operations.location == away &&
          f.group.location == away && !f.mover.CanMove() && f.operations.espionage_operation == -1 &&
          f.state.destination == invalid && !f.state.end_turn && f.state.escape_route == 8,
          "deployed travel completes in place and only clears its own fields");
    Assignment interrupted;
    GameCore::Unit::Operations::SpyTravelNewCity other(interrupted.missions);
    interrupted.relations.SetIsAllied(1, 0, 0, 10);
    interrupted.state.SetOperationEndTurn(20);
    check(other.TurnStartCheck(&interrupted.actor) && interrupted.notices.size() == 1 &&
          interrupted.notices[0].type == GameCore::Player::Espionage::mission_aborted &&
          !interrupted.state.end_turn, "alliance abort precedes deadline");
}

void counter_targets() {
    Assignment f;
    GameCore::Unit::Operations::SpyCounterspy base(f.missions);
    GameCore::Unit::Operations::XP1::SpyCounterspy active(f.missions);
    const auto order = f.request(counter, guard_site);
    check(!active.CanStart(nullptr, order, away, true) && !base.CanStart(f.actor, order, here, true) &&
          !base.IsValidTeleportDestination(nullptr, guard_site) &&
          !base.IsValidTeleportDestination(&f.actor, invalid) &&
          !base.IsValidTeleportDestination(&f.actor, guard_site), "foreign origin and wrong city ID");
    f.relocate();
    check(active.CanStart(f.actor, order, away, false) && base.CanStart(f.actor, order, away, false) &&
          !active.CanStart(f.actor, {}, away, false) && active.CanStart(f.actor, {}, away, true),
          "own city, explicit district or preview");
    f.mover.remaining_q8 = 0;
    check(active.CanStart(f.actor, order, away, false), "counterspy has no movement check");
    f.mover.type = 1;
    check(!active.CanStart(f.actor, order, away, true), "non-spy rejected");
    f.mover.type = 0;
    f.operations.location = guard_site;
    check(!base.CanStart(f.actor, order, away, true), "unit itself must occupy a city");
    f.operations.location = away;
    f.state.SetOperation(steal);
    check(!active.CanStart(f.actor, order, away, true) && base.CanStart(f.actor, order, away, true),
          "XP1 idle check precedes preview");
    f.state.SetOperation(UINT32_MAX);
    f.config.slots[1].level = Contact::minor;
    check(!active.CanStart(f.actor, order, away, true) && base.CanStart(f.actor, order, away, true),
          "XP1 minor owner check");
    f.config.slots[1].level = init::major;
    f.missions.target_plots = &f.targets;
    auto listed = [&] {
        check(active.CanStart(f.actor, {}, away, false), "city center available");
        return f.targets.size() == 2;
    };
    check(listed() && f.targets == std::vector<Hash>{Hash(f.center_index), Hash(f.site_index)},
          "ordered district targets");
    f.zone.complete = false;
    check(!listed() && active.CanStart(f.actor, order, away, false), "completion only checked for list");
    f.zone.complete = true;
    f.fallout = 2;
    check(!listed() && active.CanStart(f.actor, order, away, false), "fallout only checked for list");
    f.fallout = 0;
    f.site.wonder = 1;
    check(!listed() && !base.IsValidTeleportDestination(&f.actor, guard_site), "wonder excluded");
    f.site.wonder = -1;
    f.defs.districts[1].internal_only = true;
    check(!listed() && !active.CanStart(f.actor, order, away, false), "internal district excluded");
    f.defs.districts[1].internal_only = false;
    f.land.impassable = true;
    check(listed() && !base.CanStart(f.actor, order, away, false), "placement only checked for explicit order");
    f.land.impassable = false;
    auto& peer = f.player.units.try_emplace(11, 1, 0, 11).first->second;
    peer.operations.location = guard_site;
    peer.operations.espionage_operation = 6;
    check(!listed() && active.CanStart(f.actor, order, away, false) &&
          base.CanStart(f.actor, {}, away, false) && f.targets.size() == 2,
          "XP1 filters duplicates only when enumerating");
    f.capital.complete = false;
    check(!active.CanStart(f.actor, {}, away, false) && f.targets.size() == 2, "empty output left untouched");
    f.site.city_id = 77;
    check(f.actor.Execute(order) == ops::Result::rejected_retained && f.operations.queue.size() == 1 &&
          !f.jumps && f.spies.history.empty() && !f.state.end_turn, "moved unit keeps a rejected order");
    f.mover.remaining_q8 = f.formation.remaining_q8 = 512;
    check(f.actor.Activate() == ops::Result::rejected_removed && f.operations.queue.empty() &&
          f.operations.location == away && f.jumps == 1 && f.state.end_turn == 0 && !f.gameplay.GetCallCount(),
          "bad district rejected through queue");
}

void counter_assignment() {
    Assignment f;
    f.relocate();
    f.grants.economic = Economic{150};
    f.state.AddEspionageTimeReduction(gain, 50);
    GameCore::Unit::Operations::SpyCounterspy guard(f.missions);
    ops::StartData start;
    guard.Start(f.actor, {f.request(counter, invalid)}, start);
    check(!start.action && !start.remove && !f.jumps && f.events.empty(), "invalid assignment no-op");
    const GameCore::Unit::Operations::Node node{f.request(counter, guard_site)};
    f.operations.queue.push_back(node);
    f.moves.ordinary.report_move = [&](auto&, auto) {
        if (!f.jumps) check(f.events == std::vector<ops::Event>{{ops::EventType::started, counter}} &&
                           f.mover.CanMove(), "first report precedes placement and movement charge");
        ++f.jumps;
    };
    guard.Start(f.actor, node, start);
    check(start.action && !start.remove && f.operations.location == guard_site &&
          !f.mover.CanMove() && f.operations.espionage_operation == 6 && f.state.end_turn == 17 &&
          f.events.size() == 2 && f.events.front() == f.events.back() &&
          f.missions.GetCounterSpy(away) == &f.state, "counterspy actual deadline ignores reductions");
    f.mover.remaining_q8 = f.formation.remaining_q8 = 512;
    ops::ProcessingData data{.done = true, .action = true};
    check(!guard.Update(f.actor, node, data) && !data.done && data.action && !f.mover.CanMove(),
          "counterspy update consumes movement");
    data.done = true;
    check(guard.CheckComplete(f.actor, node, data) && !data.done && !guard.TurnStartCheck(&f.actor),
          "assignment remains pending");
    f.state.ChangeSiphonedGold(4);
    f.ctx.turn = 17;
    f.live.can_promote = true;
    guard.ResolveOperation(&f.actor);
    const auto& history = f.spies.history.at(0);
    check(f.operations.location == away && f.mover.activity == ops::awake && f.state.gold == 0 &&
          f.operations.espionage_operation == -1 && !f.state.end_turn && history.name == 38 &&
          history.operation == 6 && history.target == 1 && history.city == 8 && history.turn == 17 &&
          history.plot == f.site_index && history.level == 2 && history.result == 5 && history.extra == -1,
          "resolve stores original plot and current level after reset");
    check(!guard.Deactivate(f.actor, node) && f.jumps == 3 &&
          f.events.back().type == ops::EventType::deactivated, "deactivation repeats center jump");

    Assignment missing;
    missing.relocate();
    UnitOperations::Definitions empty{{}};
    Simulation::SpyOperations::Types types{empty, {}};
    Registry registry{empty};
    GameCore::Rules::Espionage::Shared::Instance world{missing.placement, missing.contacts, types, registry, 10, 3};
    GameCore::Unit::Operations::SpyCounterspy absent(world);
    ops::StartData failure;
    absent.Start(missing.actor, node, failure);
    check(failure.remove && !failure.action && missing.events.size() == 1 && !missing.mover.CanMove() &&
          missing.operations.location == guard_site && !missing.state.end_turn,
          "missing definition removes after placement");
    GameCore::Unit::Operations::SpyCounterspy handler(missing.missions);
    missing.state.SetOperation(counter);
    missing.state.SetOperationEndTurn(30);
    missing.state.SetEscapeRoute(2);
    missing.site.city_id = 99;
    handler.ResolveOperation(nullptr);
    handler.ResolveOperation(&missing.actor);
    check(missing.mover.activity == ops::awake && missing.operations.espionage_operation == -1 &&
          !missing.state.end_turn && missing.state.escape_route == 2 && missing.spies.history.empty(),
          "missing city clears only operation and deadline");
    handler.Deactivate(missing.actor, node);
    check(missing.kills == std::vector<Hash>{UINT32_MAX} && missing.state.escape_route == -1,
          "deactivation delegates lost-city kill with sentinel");
}

void queued_counterspy() {
    Assignment f;
    f.relocate();
    check(f.actor.Execute(f.request(counter, guard_site)) == ops::Result::continued &&
          f.operations.queue.size() == 1 && f.state.end_turn == 15 && f.operations.location == guard_site,
          "queued counterspy places the guard");
    f.ctx.turn = 14;
    f.start.TurnStartCheck(unit_id);
    check(f.operations.queue.size() == 1 && f.spies.history.empty(), "early activation");
    f.ctx.turn = 15;
    f.start.TurnStartCheck(unit_id);
    check(f.operations.queue.empty() && f.operations.location == away && f.jumps == 3 &&
          f.spies.history.size() == 1 && !f.missions.GetCounterSpy(guard_site) &&
          f.gameplay.GetSeed() == 917 && !f.gameplay.GetCallCount(),
          "due activation resolves, deactivates and removes the order");
}
} // namespace

int main() {
    try {
        rule_component();
        escape_wake();
        registration();
        archived_registry();
        ::unit_state();
        timing();
        ::history();
        eligibility();
        spy_visibility();
        gain_handler();
        post_handler();
        abort_mission();
        queued();
        interrupted();
        district_handler<GameCore::Unit::Operations::SpyDisruptRocketry, GameCore::Unit::Operations::XP1::SpyDisruptRocketry>(rocket, 8);
        district_handler<GameCore::Unit::Operations::SpyGreatWorkHeist, GameCore::Unit::Operations::XP1::SpyGreatWorkHeist>(heist, 9);
        district_handler<GameCore::Unit::Operations::SpyRecruitPartisans, GameCore::Unit::Operations::XP1::SpyRecruitPartisans>(recruit, 10);
        district_handler<GameCore::Unit::Operations::SpySabotageProduction, GameCore::Unit::Operations::XP1::SpySabotageProduction>(sabotage, 3);
        district_handler<GameCore::Unit::Operations::SpySiphonFunds, GameCore::Unit::Operations::XP1::SpySiphonFunds>(siphon, 4);
        district_handler<GameCore::Unit::Operations::SpyStealTechBoost, GameCore::Unit::Operations::XP1::SpyStealTechBoost>(steal, 5);
        city_mission_rules();
        city_handler<GameCore::Unit::Operations::XP1::SpyFabricateScandal>(scandal, 11);
        city_handler<GameCore::Unit::Operations::XP1::SpyFomentUnrest>(unrest, 12);
        city_handler<GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor>(neutralize, 13);
        envoy_distribution();
        scandal_effects();
        unrest_effects();
        neutralization_effects();
        zombify_handler();
        zombify_outcomes();
        zombify_spawn();
        idle_spy_activation();
        city_state_detection();
        city_outcomes();
        unit_modifiers();
        escape_rolls();
        player_modifiers();
        player_lifecycle();
        captured_city();
        police_and_loot();
        escape_resolution();
        displace_spies();
        alliance_displacement();
        city_displacement();
        transfer_displacement();
        emergency_spy();
        result_probability();
        result_weights();
        siphoning();
        stealing();
        dam_handler();
        river_damage();
        dam_outcomes();
        disrupt_rocketry();
        great_work_heist();
        rebellion();
        recruit_partisans();
        mission_failures();
        sabotage_effects();
        failures();
        casualties();
        counterspies();
        assignment_registration<GameCore::Unit::Operations::SpyTravelNewCity, GameCore::Unit::Operations::XP1::SpyTravelNewCity>(travel, 7);
        assignment_registration<GameCore::Unit::Operations::SpyCounterspy, GameCore::Unit::Operations::XP1::SpyCounterspy>(counter, 6);
        travel_time();
        travel_targets();
        travel_assignment();
        travel_turn_start();
        counter_targets();
        counter_assignment();
        queued_counterspy();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}


// XP2 test 0x2c16680 Espionage::toString


// XP2 test 0x2daec10 SpyDisruptRocketry::GetOperationConfirmationText
// XP2 test 0x2daecd0 SpyDisruptRocketry::GetOperationDetailText

// XP2 test 0x2dafb90 SpyGainSources::GetOperationConfirmationText
// XP2 test 0x2dafc50 SpyGainSources::GetOperationDetailText

// XP2 test 0x2db0730 SpyGreatWorkHeist::GetOperationConfirmationText
// XP2 test 0x2db07f0 SpyGreatWorkHeist::GetOperationDetailText

// XP2 test 0x2db1a90 SpyListeningPost::GetOperationConfirmationText
// XP2 test 0x2db1af0 SpyListeningPost::GetOperationDetailText

// XP2 test 0x2db2210 SpyRecruitPartisans::GetOperationConfirmationText
// XP2 test 0x2db22d0 SpyRecruitPartisans::GetOperationDetailText

// XP2 test 0x2db2ac0 SpySabotageProduction::GetOperationConfirmationText
// XP2 test 0x2db2b80 SpySabotageProduction::GetOperationDetailText

// XP2 test 0x2db3c60 SpySiphonFunds::GetOperationConfirmationText
// XP2 test 0x2db3d40 SpySiphonFunds::GetOperationDetailText

// XP2 test 0x2db4c80 SpyStealTechBoost::GetOperationConfirmationText
// XP2 test 0x2db4d40 SpyStealTechBoost::GetOperationDetailText

// XP2 test 0x2dbb2e0 SpyFabricateScandal::GetOperationConfirmationText
// XP2 test 0x2dbb3a0 SpyFabricateScandal::GetOperationDetailText

// XP2 test 0x2dbd2c0 SpyFomentUnrest::GetOperationConfirmationText
// XP2 test 0x2dbd380 SpyFomentUnrest::GetOperationDetailText

// XP2 test 0x2dbed80 SpyNeutralizeGovernor::GetOperationConfirmationText
// XP2 test 0x2dbee40 SpyNeutralizeGovernor::GetOperationDetailText

// XP2 test 0x2dc9290 SpyBreachDam::GetOperationConfirmationText
// XP2 test 0x2dc9350 SpyBreachDam::GetOperationDetailText
