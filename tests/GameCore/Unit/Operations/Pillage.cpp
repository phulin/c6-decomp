#include "Simulation/Score/Player.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GrowthProductFixture.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Operations/XP2/Repair.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/Effects/Religion.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/Effects/CulturalIdentity.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"

#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::UnitPillage;
namespace init = Simulation::Initialization;
namespace ops = Simulation::SkipTurn;
namespace py = Simulation::PlotYield;

constexpr Hash actor = 196610, capital = 65536, farm_hash = 168372657;
constexpr Id farm = 1, pillage_id = 44, repair_id = 45, cut_id = 46, mend_id = 47;
constexpr PlotCoord raid{28, 17}, home{19, 11};

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Combat::HealthEffects,
                 Simulation::Movement::Reporter, ops::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay{true}, map_rng;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    py::Player owner{};
    GameCore::Map::Improvement::Builder build{cities, yields};
    UnitPillage::World w{build, *this};
    GameCore::Unit::Operations::XP2::Pillage pillage{w};
    GameCore::Unit::Operations::XP2::Repair repair{w};
    GameCore::Unit::Operations::PillageRoute cut{w};
    GameCore::Unit::Operations::RepairRoute mend{w};
    ops::Context context{0, actor, 0, -1, 5, 17, 8, true, true, true, false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    std::vector<ops::Event> events;
    std::vector<Id> faith_changes;
    std::vector<std::pair<Id, Id>> heals;
    GameCore::Player::Congress congress;
    Score::Player score;
    std::optional<GameCore::Player::Stats> stats{};
    const Plot& p;
    py::Plot& plot;

    explicit Fixture(bool builder = false)
        : p(*map.GetPlot(builder ? home : raid)), plot(yields.plots.at(p.index)) {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, init::major};
        game.grants = &grants;
        processor.players[0].valid = true;
        techs.definitions.resize(2);
        Simulation::Test::SetResearchNodes(techs, {{0}});
        techs.iteration = {GameCore::TechTypes{0}};
        culture.definitions.resize(2);
        grants.types.resize(22);
        const Id type = builder ? 1 : 21;
        auto& def = grants.types[type];
        def.hash = GameCore::Utilities::MakeHash(builder ? "UNIT_BUILDER" : "UNIT_WARRIOR");
        def.base_moves = 2;
        def.combat = builder ? 0 : 20;
        def.build_charges = builder ? 1 : 0;
        auto& state = grants.State(0);
        state.units.emplace(actor, GameCore::Unit::Instance{0, type, actor});
        state.movement.units.try_emplace(actor);
        grants.InitializeUnit(unit());
        grants.CreateFormation(unit());
        moving().activity = ops::awake;
        unit().operations.location = p.location;
        state.movement.formations.at(*moving().formation).location = p.location;
        context.handlers = {{pillage_id, &pillage}, {repair_id, &repair}, {cut_id, &cut}, {mend_id, &mend}};
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        stats.emplace(state.treasury, congress).score = &score;
        w.players[0].stats = &*stats;
        w.at_war = [](Id us, Id them) { return us == 0 && them == 1; };
        plot.owner = builder ? 0 : 1;
        plot.city_id = capital;
        yields.players.slots[plot.owner] = {plot.owner, &owner};
        cities.players[plot.owner].cities.try_emplace(capital, WorkerCityID{plot.owner, capital},
                                                      grants.State(plot.owner).religion);
        cities.plots.resize(map.GetPlotCount());
        cities.plots[p.index].owner = plot.owner;
        cities.plots[p.index].improvement = plot.improvement = farm;
        plot.pillaged = builder;
        defs.improvements = {{11}, {farm_hash}};
        build.definitions.resize(2);
        w.improvements[farm] = {0xd3765604, 50};
        gameplay.Initialize(3017048674u);
        gameplay.SetSynchronous(true);
        gameplay.calls = 601;
    }

    GameCore::City::Instance& city() { return cities.players.at(plot.owner).cities.at(capital); }
    void Kill(Combat::MeleeUnit&, bool, Id) override { throw std::runtime_error("unexpected death"); }
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override { throw std::runtime_error("unexpected clear"); }
    void UnitHealed(const Combat::MeleeUnit&, Id request, Id actual) override { heals.emplace_back(request, actual); }
    init::GrantPlayer& roster() { return grants.players.at(0); }
    GameCore::Unit::Instance& unit() { return roster().units.at(actor); }
    Simulation::Movement::Unit& moving() { return roster().movement.units.at(actor); }
    GameCore::Unit::Operations::Manager manager() { return {moving(), unit().operations, &cache, context, *this}; }
    ops::Result execute(Id id) {
        auto m = manager();
        ops::FormationState group{roster().movement.formations.at(*moving().formation), p.location,
                                  [&](Hash member) { return member == actor ? &m : nullptr; }};
        m.formation = &group;
        return m.Execute(ops::Request{{id}});
    }
    void Send(Simulation::Movement::Event) override {}
    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id amount) override { faith_changes.push_back(amount); }
    void Report(Id, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override {}
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return true; }
    void Send(Id, Hash, ops::Event event) override { events.push_back(event); }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

template<class Handler, class... Args>
void registration(UnitOperations::Registry& registry, Args&... args) {
    const auto standalone = Handler::Create(args...);
    check(standalone->GetHash() == Handler::GetOperationHash() && standalone->GetType() == -1,
          "factory returns an unregistered handler");
    check(Handler::Register(registry, args...), "definition accepts handler");
    auto* bound = registry.GetHandlerFromHash(standalone->GetHash());
    check(dynamic_cast<Handler*>(bound) && bound != standalone.get() &&
          registry.GetHandler(bound->GetType()) == bound, "registration creates and owns its handler");
}

void operation_requests() {
    namespace uo = Simulation::UnitOperations;
    Fixture f;
    const uo::Improvements types{f.build};
    check(types.GetTypeIndex(farm) == farm && types.GetTypeIndex(farm_hash) == farm &&
          types.GetTypeIndex(11) == -1 && types.GetIndex(UINT32_MAX) == -1 &&
          types.GetIndex(farm_hash) == farm, "improvement hash and collection ID");
    const Hash build_hash = GameCore::Unit::Operations::XP2::BuildImprovement::GetOperationHash();
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest_world{f.build, sight};
    ReligiousUnits::SpreadRules spread{f.cities, {}, {}, f.defs.types};
    UnitStart activation{};
    RestRepair::Rules rest{activation};
    const uo::Definitions definitions({
        {f.repair.hash}, {build_hash}, {f.pillage.hash}, {f.cut.hash}, {f.mend.hash},
        {GameCore::Unit::Operations::FoundCity::GetOperationHash()}, {GameCore::Unit::Operations::SpreadReligion::GetOperationHash()},
        {GameCore::Unit::Operations::RemoveHeresy::GetOperationHash()}, {GameCore::Unit::Operations::HarvestResource::GetOperationHash()},
        {GameCore::Unit::Operations::XP2::RemoveFeature::GetOperationHash()}, {GameCore::Unit::Operations::Heal::GetOperationHash()},
        {GameCore::Unit::Operations::Fortify::GetOperationHash()}, {GameCore::Unit::Operations::Alert::GetOperationHash()},
        {GameCore::Unit::Operations::RestRepair::GetOperationHash()}, {GameCore::Unit::Operations::Sleep::GetOperationHash()}});

    uo::Registry registry(definitions);
    registry.Initialize();
    registration<GameCore::Unit::Operations::FoundCity>(registry, f.cities);
    registration<GameCore::Unit::Operations::RemoveHeresy>(registry, spread);
    registration<GameCore::Unit::Operations::SpreadReligion>(registry, spread);
    registration<GameCore::Unit::Operations::XP2::BuildImprovement>(registry, f.build);
    registration<GameCore::Unit::Operations::HarvestResource>(registry, harvest_world);
    registration<GameCore::Unit::Operations::Sleep>(registry);
    registration<GameCore::Unit::Operations::Fortify>(registry, rest);
    registration<GameCore::Unit::Operations::RestRepair>(registry, rest);
    registration<GameCore::Unit::Operations::Heal>(registry, rest);
    registration<GameCore::Unit::Operations::PillageRoute>(registry, f.w);
    registration<GameCore::Unit::Operations::XP2::RemoveFeature>(registry, harvest_world);
    registration<GameCore::Unit::Operations::Repair>(registry, f.w);
    registration<GameCore::Unit::Operations::XP2::Repair>(registry, f.w);
    registration<GameCore::Unit::Operations::RepairRoute>(registry, f.w);
    registration<GameCore::Unit::Operations::Alert>(registry, rest);
    registration<GameCore::Unit::Operations::Pillage>(registry, f.w);
    registration<GameCore::Unit::Operations::XP2::SpreadReligion>(registry, spread);
    registry.Uninitialize();
    registry.Initialize();
    const uo::Worlds worlds{.cities = &f.cities, .spread = &spread, .build = &f.build,
                            .harvest = &harvest_world, .rest = &rest, .pillage = &f.w};
    f.game.operations = &registry;
    f.game.operation_worlds = &worlds;
    f.game.InitializeComponents();
    registry.Bind(f.context);
    check(f.context.handlers.size() == definitions.size() && f.context.skip_id == -1 &&
          f.context.move_to_id == -1 && GameCore::Unit::Operations::Alert::GetOperationType(f.context) == 12 &&
          GameCore::Unit::Operations::SpreadReligion::GetOperationType(f.context) == 6 &&
          dynamic_cast<GameCore::Unit::Operations::XP2::SpreadReligion*>(registry.GetHandler(6)),
          "available handlers use loaded IDs and later XP2 override");
    const GameCore::Unit::Operations::XP2::BuildImprovement build(f.build);
    const auto b = build.MakeParameters();
    const auto p = f.pillage.MakeParameters();
    const auto r = f.repair.MakeParameters();
    check(b->improvement == 0 && p->improvement == 0 && r->improvement == -1,
          "individual factory defaults");
    for (const auto& params : {b, p, r}) {
        check(params->Read({{uo::Key::improvement, farm_hash}}) && params->improvement == farm &&
              params->Read({}) && params->improvement == -1, "typed improvement read and reset");
    }
    for (const auto& params : {b, p, r}) {
        params->improvement = farm;
        params->modifiers = 23;
        std::stringstream saved;
        params->WriteStream(saved);
        params->improvement = -1;
        params->modifiers = 0;
        params->ReadStream(saved);
        check(saved.str().size() == 12 && params->improvement == farm && params->modifiers == 23,
              "improvement stream");
        for (int i = 0; i < 4; ++i)
            check(static_cast<unsigned char>(saved.str()[8 + i]) == ((farm_hash >> (8 * i)) & 255),
                  "improvement hash byte");
    }
    const uo::Arguments args{{uo::Key::improvement, farm_hash}, {uo::Key::modifiers, 23}};
    ops::Request request;
    check(registry.MakeRequest(build_hash, args, request) && request.runtime_id == 1 &&
          build.GetRequestImprovementType(request) == farm && request.parameters->modifiers == 23,
          "independent improvement and modifier fields");
    Data::TypedVariantMap encoded;
    encoded.SetVariant(uo::Key::modifiers, 100);
    const auto& build_params = dynamic_cast<const uo::BuildParameters&>(*request.parameters);
    check(build_params.Write(encoded) && encoded.GetSize() == 2 &&
          encoded.at(0xcbcb6fb5).type == 3 && encoded.at(0xcbcb6fb5).AsUnsigned() == farm &&
          encoded.at(uo::Key::modifiers).AsInt() == 100, "write resolved improvement, preserve modifiers");
    build.SetAsRequestImprovementType(&request, -1);
    check(build_params.Write(encoded) && encoded.at(0xcbcb6fb5).AsUnsigned() == UINT32_MAX,
          "overwrite with unsigned no-improvement sentinel");
    build.SetAsRequestImprovementType(&request, 0);
    check(request.parameters->improvement == 0 && request.parameters->modifiers == 23,
          "programmatic edit preserves modifiers");
    check(build.MakeRequest(f.context, farm, request) && request.runtime_id == 1 &&
          request.parameters->improvement == farm, "existing request path uses bound builder");
    check(registry.MakeRequest(f.pillage.hash, args, request) && request.runtime_id == 2 &&
          request.parameters->improvement == farm && request.parameters->modifiers == 23,
          "registered pillage parameters");
    auto manager = f.manager();
    check(manager.Execute(request) == ops::Result::started && f.plot.pillaged &&
          f.score.tiles_pillaged == 1 && f.moving().remaining_q8 == 0 && f.gameplay.calls == 601 &&
          f.gameplay.seed == 3017048674u, "registered handler executes against live farm");
}

void registered_pillage() {
    using XP2Pillage = GameCore::Unit::Operations::XP2::Pillage;
    Fixture f;
    auto m = f.manager();
    UnitOperations::Definitions rows{{{f.cut.hash}, {f.pillage.hash}}};
    UnitOperations::Registry registry{rows};
    registry.Initialize();
    registration<GameCore::Unit::Operations::Pillage>(registry, f.w);
    registry.Bind(f.context);
    auto order = GameCore::Unit::Operations::Pillage::MakeRequest(f.context);
    check(order.runtime_id == 1 && order.directive == -1 && !order.parameters &&
          !order.flags && !order.from_user && !order.append, "unparameterized pillage order");
    GameCore::Unit::Operations::Pillage::SetAsRequestImprovementType(order.parameters, farm);
    check(!order.parameters && GameCore::Unit::Operations::Pillage::GetRequestImprovementType(order.parameters) == -1,
          "empty shared parameter reference stays empty");
    f.plot.impassable = true;
    check(registry.GetHandler(1)->CanStart(m, order, raid, false), "base allows impassable plot");
    registration<XP2Pillage>(registry, f.w);
    registry.Bind(f.context);
    check(XP2Pillage::GetOperationType(f.context) == order.runtime_id &&
          !registry.GetHandler(1)->CanStart(m, order, raid, true), "XP2 replaces base in the same slot");
    registry.RegisterAvailable({.pillage = &f.w});
    registry.Bind(f.context);
    check(dynamic_cast<XP2Pillage*>(registry.GetHandler(1)) &&
          m.Execute(order) == ops::Result::rejected_removed && !f.plot.pillaged &&
          f.moving().remaining_q8 == 512 && f.score.tiles_pillaged == 0, "queue uses XP2 legality");
    f.plot.impassable = false;
    f.build.definitions[farm].m_ImprovementType = "IMPROVEMENT_FARM";
    auto params = registry.GetHandler(1)->MakeParameters();
    params->modifiers = -1;
    std::weak_ptr<ops::Parameters> weak = params;
    GameCore::Unit::Operations::Pillage::SetAsRequestImprovementType(params, farm);
    check(params.use_count() == 1 && GameCore::Unit::Operations::Pillage::GetRequestImprovementType(params) == farm &&
          GameCore::Unit::Operations::Pillage::GetParameters(params.get())->toString() ==
          "improvement type: 1 (IMPROVEMENT_FARM), uiModifiers: 4294967295",
          "shared improvement edits retain modifiers");
    order.parameters = std::move(params);
    GameCore::Unit::Operations::Pillage::SetAsRequestImprovementType(order.parameters, 0);
    f.unit().build_charges = 3;
    f.w.improvements[farm] = {0x3df735fb, 7};
    check(m.Execute(order) == ops::Result::started && f.plot.pillaged &&
          f.roster().treasury.GetGoldBalance() == 7 * 256 && f.unit().build_charges == 3 &&
          f.score.tiles_pillaged == 1 && f.moving().remaining_q8 == 0 &&
          f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u,
          "current plot takes priority over supplied improvement and spends only movement");
    order.parameters.reset();
    check(weak.expired(), "removed order releases its parameter reference");
}

void captures() {
    for (bool builder : {false, true}) {
        Fixture f(builder);
        auto& unit = f.unit();
        unit.health.damage = builder ? 0 : 35;
        check(f.moving().remaining_q8 == 512 && unit.build_charges == (builder ? 1 : 0),
              "archived phase 1 charges and movement");
        check(f.execute(builder ? repair_id : pillage_id) == ops::Result::started, "farm queue admission");
        check(f.moving().remaining_q8 == 0 && unit.health.damage == 0 &&
              unit.build_charges == (builder ? 1 : 0) && !unit.operations.delayed_death &&
              unit.operations.timer == 0 && f.moving().activity == ops::awake,
              "archived phase 4 actor fields");
        check(f.gameplay.seed == 3017048674u && f.gameplay.calls == 601 && !f.gameplay.resets &&
              !f.gameplay.locks && f.gameplay.sync == 1, "archived synchronous RNG");
        const Hash hash = builder ? f.repair.hash : f.pillage.hash;
        check(unit.operations.queue.empty() && f.plot.pillaged != builder &&
              f.score.tiles_pillaged == (builder ? 0 : 1) &&
              std::ranges::count(f.events, ops::Event{ops::EventType::started, hash, farm}) == 1,
              "queue, map, stats and operation report");
    }
}

void pillage_checks() {
    Fixture f;
    auto m = f.manager();
    auto& h = f.pillage;
    auto& u = m.unit;
    check(h.hash == 0x4885d724 && h.GetOperationHash() == h.hash && CanPillage(u) &&
          h.CanStart(m, {}, raid, false) && h.BaseCanStart(m, raid, false), "combatant full moves");
    u.combat = 0;
    check(!CanPillage(u), "civilian");
    u.ranged_combat = 1;
    u.embarked = true;
    check(!CanPillage(u), "embarked without ability");
    u.fight_while_embarked = true;
    check(CanPillage(u), "embarked combat ability");
    u.domain = 1;
    check(!CanPillage(u), "air");
    u.domain = 2;
    u.remaining_q8 = 511;
    check(!h.CanStart(m, {}, raid, false) && h.CanStart(m, {}, raid, true), "partial moves");
    Preview preview, base;
    f.game.players[0].additional_pillage = {{int(Plunder::gold), farm, -1, 5}, {int(Plunder::heal), farm, -1, 3}};
    check(!h.CanStart(m, raid, false, &preview) && preview.insufficient_moves &&
          preview.amounts == std::vector<std::pair<Plunder, Id>>{{Plunder::gold, 5}, {Plunder::heal, 53}} &&
          !h.BaseCanStart(m, raid, false, &base) && base.insufficient_moves &&
          base.amounts == std::vector<std::pair<Plunder, Id>>{{Plunder::heal, 50}},
          "XP2 previews all positive kinds before checking movement");
    f.unit().health.SetAdvancedPillaging(true);
    u.remaining_q8 = 256;
    check(f.unit().health.GetAdvancedPillaging() && h.CanStart(m, {}, raid, false),
          "exact advanced cost");
    u.remaining_q8 = 0;
    check(!h.CanStart(m, {}, raid, true), "no movement even in preview");
    u.remaining_q8 = 512;
    f.plot.impassable = true;
    check(!h.CanStart(m, {}, raid, true) && h.BaseCanStart(m, raid, false), "XP2 terrain gate");
    f.plot.impassable = false;
    f.plot.owner = 0;
    check(!h.CanStart(m, {}, raid, true), "not at war");
    f.plot.owner = -1;
    check(h.CanStart(m, {}, raid, false) && !h.CanStart(m, {}, {}, true), "unowned and absent plots");
    f.w.clans_active = true;
    f.build.definitions[farm].camp = true;
    check(!h.CanStart(m, {}, raid, true), "active clan camp");
    f.w.clans_active = false;
    f.config.slots[0].level = init::barbarian;
    f.plot.owner = 1;
    f.w.bribe_turns[{3, 1}] = 1;
    u.tribe = 3;
    check(!h.CanStart(m, {}, raid, false), "bribed tribe");
    f.w.clan_exclusions.insert(u.type);
    check(h.CanStart(m, {}, raid, false), "bribe exclusion");
    f.plot.pillaged = true;
    check(!h.CanStart(m, {}, raid, true) && f.execute(pillage_id) == ops::Result::rejected_removed &&
          f.score.tiles_pillaged == 0 && u.remaining_q8 == 512 && f.gameplay.calls == 601,
          "rejected pillage has no target effects");
}

void clan_pillage() {
    Fixture f;
    auto m = f.manager();
    f.config.slots[0].level = init::barbarian;
    f.w.routes.at(f.p.index).type = 2;
    std::vector<NpcUnitDefinition> definitions(f.grants.types.size());
    NpcPlayer npc{0, f.yields, definitions};
    GameCore::Barbarian::ClansManager clans{0, 0, 0};
    GameCore::Barbarian::Manager barbarians;
    barbarians.clans = &clans;
    barbarians.player = &npc;
    f.grants.barbarians = &barbarians;
    auto& tribe = barbarians.tribes.emplace_back();
    tribe.bribes.resize(2);
    const auto allowed = [&](bool expected) {
        return f.pillage.CanStart(m, {}, raid, false) == expected &&
               f.pillage.CanStart(m, {}, raid, true) == expected &&
               f.pillage.BaseCanStart(m, raid, false) == expected &&
               f.cut.CanStart(m, {}, raid, false) == expected;
    };
    tribe.SetPlayerBribeTurnsRemaining(npc, 1, 2);
    f.unit().SetBarbarianTribeIndex(3);
    check(allowed(true), "missing tribe does not veto pillage");
    f.unit().SetBarbarianTribeIndex(0);
    check(!f.grants.clans_active && allowed(false), "pillage checks bribes independently of clan activation");
    check(f.execute(pillage_id) == ops::Result::rejected_removed && !f.plot.pillaged &&
          !f.score.tiles_pillaged && m.unit.remaining_q8 == 512 && f.gameplay.calls == 601,
          "live bribe rejects the queued order without consuming moves or RNG");
    definitions[f.unit().GetType()].clan_excluded = true;
    check(allowed(true), "CLAN_EXCLUDE_UNIT_TYPE exempts improvement and route pillage");
    definitions[f.unit().GetType()].clan_excluded = false;
    f.config.slots[0].level = init::major;
    check(allowed(true), "nonbarbarian never consults a matching tribe");
    f.config.slots[0].level = init::barbarian;
    tribe.ChangePlayerBribeTurnsRemaining(npc, 1, -1);
    check(allowed(false), "last turn of a live bribe");
    tribe.ChangePlayerBribeTurnsRemaining(npc, 1, -1);
    check(allowed(true) && f.execute(pillage_id) == ops::Result::started && f.plot.pillaged &&
          f.score.tiles_pillaged == 1 && !m.unit.remaining_q8 && f.gameplay.calls == 601,
          "expiry restores the queued pillage and charges movement without a draw");
}

void registered_repair() {
    using XP2Repair = GameCore::Unit::Operations::XP2::Repair;
    static_assert(std::is_base_of_v<GameCore::Unit::Operations::Repair, XP2Repair>);
    Fixture f(true);
    const UnitOperations::Definitions rows({{f.cut.hash}, {f.mend.hash}, {f.repair.hash}});
    UnitOperations::Registry registry(rows);
    registry.Initialize();
    ops::Request order;
    order.parameters = f.repair.MakeParameters();
    order.runtime_id = 17;
    order.append = true;
    std::weak_ptr<ops::Parameters> old = order.parameters;
    check(!GameCore::Unit::Operations::Repair::MakeRequest(registry, farm, order) && !old.expired() && order.runtime_id == 17,
          "missing repair handler leaves request alone");
    check(GameCore::Unit::Operations::Repair::Register(registry, f.w), "base repair registration");
    auto manager = f.manager();
    f.build.tiles[f.p.index].flooded = true;
    check(registry.GetHandler(2)->CanStart(manager, order, home, false), "base repair permits flood");
    registry.RegisterAvailable({.pillage = &f.w});
    registry.Bind(f.context);
    auto* repair = dynamic_cast<XP2Repair*>(registry.GetHandler(2));
    check(repair && !repair->CanStart(manager, order, home, false) &&
          GameCore::Unit::Operations::Repair::GetOperationType(f.context) == 2 && XP2Repair::GetOperationType(f.context) == 2 &&
          GameCore::Unit::Operations::PillageRoute::GetOperationType(f.context) == 0 && GameCore::Unit::Operations::RepairRoute::GetOperationType(f.context) == 1,
          "registered XP2 repair vetoes flood and shares base ID");
    f.build.tiles[f.p.index].flooded = false;
    f.build.definitions[farm].m_ImprovementType = "IMPROVEMENT_FARM";
    check(GameCore::Unit::Operations::Repair::MakeRequest(registry, farm, order) && old.expired() && order.append &&
          order.runtime_id == 2 && GameCore::Unit::Operations::Repair::GetParameters(order.parameters.get())->toString() ==
          "improvement type: 1 (IMPROVEMENT_FARM), uiModifiers: 0", "replace request parameters");
    f.game.local_observer = 0;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    f.game.allocation = {0};
    f.game.lists.ever_alive = {0};
    sight.Initialize(44, 26, true, false);
    f.game.visibility = &sight;
    f.processor.local_player = 0;
    sight.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, f.p.index, 1);
    ops::StartData data;
    repair->Start(manager, order, data);
    check(data.action && data.remove && !f.plot.pillaged && !manager.unit.CanMove() &&
          f.unit().build_charges == 1 && f.gameplay.calls == 601 &&
          f.events == std::vector<ops::Event>{{ops::EventType(0xb6b48d9c), 0, home.x, home.y},
              {ops::EventType::started, repair->hash, farm}, {ops::EventType(0x981a9186), 0x81e30c58}},
          "inherited repair start reports observer, target, then visibility");
}

void repair_checks() {
    Fixture f(true);
    auto m = f.manager();
    auto& h = f.repair;
    auto can = [&] { return h.CanStart(m, {}, home, false); };
    check(h.hash == 0x08ca367f && h.GetOperationHash() == h.hash && can() && h.BaseCanStart(m, home),
          "repair eligibility");
    f.unit().build_charges = 0;
    check(!can(), "no charges");
    f.unit().build_charges = 1;
    m.unit.remaining_q8 = 0;
    check(!can(), "no moves");
    m.unit.remaining_q8 = 1;
    f.unit().EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), GameCore::GreatPersonClassTypes(0), 0);
    check(can(), "improvement repair has no great-person exclusion");
    auto& def = f.build.definitions[farm];
    def.units = {{21}, {0}};
    f.w.repair_only[farm] = {0, 1};
    check(!can() && !h.BaseCanStart(m, home), "all repair-only rows mismatch");
    def.mode = Builder::Mode::industry;
    check(can(), "industry ignores restrictions");
    def.mode = Builder::Mode::ordinary;
    f.grants.types[0].hash = f.grants.types[1].hash;
    check(can(), "unit type hash match");
    def.units = {{21}};
    f.w.repair_only.clear();
    check(can(), "ordinary row permits other units");
    f.build.tiles[f.p.index].flooded = true;
    check(!h.CanStart(m, {}, home, true) && h.BaseCanStart(m, home), "flooded XP2 plot");
    f.build.tiles[f.p.index].flooded = false;
    f.plot.owner = 1;
    f.yields.players.slots[1] = {1, &f.owner};
    check(!can(), "foreign plot");
    f.owner.suzerain = 0;
    check(can(), "suzerain");
    f.plot.owner = -1;
    f.yields.climate.droughts.push_back(py::Drought{3, true, {f.p.index}});
    f.build.drought_improvements[3] = {farm};
    check(!can() && h.CanStart(m, {}, home, true) && h.BaseCanStart(m, home), "drought preview");
    Preview preview;
    check(h.CanStart(m, home, true, &preview) && !preview.drought &&
          !h.CanStart(m, home, false, &preview) && preview.drought, "full drought result");
    f.build.drought_improvements.clear();
    check(can(), "unrelated drought");
    f.plot.pillaged = false;
    check(!can(), "intact improvement");
    f.plot.improvement = -1;
    ops::StartData data;
    h.Start(m, {}, data);
    check(data.remove && !data.action && m.unit.remaining_q8 == 1 && f.events.empty(), "missing repair target");
    f.plot.improvement = farm;
    f.plot.pillaged = true;
    h.Start(m, {}, data);
    check(data.action && !f.plot.pillaged && !m.unit.remaining_q8 && f.unit().build_charges == 1,
          "direct repair finishes moves");
}

void resources() {
    Fixture f;
    auto& w = f.w;
    auto& p = f.p;
    f.defs.resources = PlotRows::resources({{12, 14, "bonus"}});
    f.owner.unlocked = {true};
    f.plot.resource = 0;
    f.build.tiles[p.index].resource_count = 2;
    f.build.definitions[farm].resources = {{0}};
    GameCore::Player::Resources stock{Economic{100}, {std::nullopt}};
    f.build.players[1].stock = &stock;
    const auto amount = [&] { return stock.GetResourceAmount(0, ResourceOwnership::Owned); };
    w.OnImprovementRepaired(1, &p, farm);
    w.OnImprovementPillaged(0, &p, farm);
    check(amount() == 2, "only resource owner reacts");
    w.OnImprovementPillaged(1, &p, farm);
    w.OnImprovementRepaired(0, &p, farm);
    check(amount() == 0, "remove extractable deposit");
    w.OnImprovementRepaired(1, &p, farm);
    std::string order;
    w.improvement_changed = [&](const Plot& tile, Id type, bool flag) {
        check(&tile == &p && type == farm && f.plot.pillaged == flag, "flag before signal");
        order += flag ? 'p' : 'r';
    };
    f.build.boosts = {{0x15, farm, 1}};
    f.build.trigger_boost = [&](Id player, const Builder::Boost&) {
        check(player == 1 && amount() == 0, "boost before deposit");
        order += 'b';
    };
    w.notify_owner = [&](const Plot&, Id who) {
        check(who == 0 && amount() == 0, "notification after deposit removal");
        order += 'n';
    };
    w.update_appeal = [&](const Plot&) { order += 'a'; };
    w.SetImprovementPillaged(nullptr, true, 0);
    f.plot.impassable = true;
    w.SetImprovementPillaged(&p, true, 0);
    check(order.empty() && amount() == 2 && !f.plot.pillaged, "impassable and absent no-op");
    f.plot.impassable = false;
    w.SetImprovementPillaged(&p, true, 0);
    w.SetImprovementPillaged(&p, true, 0);
    check(order == "pna" && amount() == 0 && f.build.StockpilePlot(1, p).improvement_pillaged, "single transition");
    w.SetImprovementPillaged(&p, false, -1);
    check(order == "pnarba" && amount() == 2 && !f.plot.pillaged, "repair signal order");
    w.messages_disabled = true;
    w.SetImprovementPillaged(&p, true, -1);
    check(order == "pnarbap", "anonymous actor and disabled visibility messages");
}

void route_pillage() {
    Fixture f;
    auto m = f.manager();
    auto& road = f.w.routes[f.p.index];
    check(f.cut.hash == 0xcd8cd1ee && f.cut.GetOperationHash() == f.cut.hash &&
          f.mend.hash == 0x0d9c021e && f.mend.GetOperationHash() == f.mend.hash, "route hashes");
    ops::StartData data;
    f.cut.Start(m, {}, data);
    check(!road.IsRoute() && data.remove && !data.action && !f.cut.CanStart(m, {}, raid, true),
          "missing road");
    f.context.has_plot = false;
    road.type = 2;
    f.cut.Start(m, {}, data);
    check(!data.action && data.remove && !road.IsRoutePillaged() && f.events.empty(),
          "route start needs the acting unit plot");
    f.context.has_plot = true;
    road.type = -2;
    check(road.IsRoute() && road.GetRouteType() == -2 && !road.IsRoutePillaged(), "signed route type");
    road.type = 3;
    road.movement.cost = 0.5f;
    auto route_limit = [&] {
        GameCore::Rules::Movement::Instance step{{1, 2, 2, 2}, {44, 26, true, false}, {}, {}, {}, true, false, false,
                            {2, 512, 512}};
        step.from.route = Simulation::Movement::Route{false, false, 0.5f};
        step.to.route = road.movement;
        Simulation::Movement::Values values;
        step.AlongRoute(values);
        return values.soft_maximum_q8;
    };
    int changes = 0;
    f.w.connectivity = [&](const Plot& tile, Hash mask) {
        check(&tile == &f.p && mask == 63 && road.movement.pillaged == (changes % 2 == 0), "route state before update");
        ++changes;
    };
    f.w.SetRoutePillaged(f.p, true);
    f.w.SetRoutePillaged(raid, true);
    f.w.SetRoutePillaged(raid, false);
    check(changes == 2 && road.IsRoute() && route_limit() == 128, "duplicate writes suppressed");
    f.plot.impassable = true;
    py::DistrictState district{0};
    f.plot.district = &district;
    check(!f.cut.CanStart(m, {}, raid, true), "no route pillage on a district");
    f.plot.district = nullptr;
    m.unit.remaining_q8 = 511;
    check(f.cut.CanStart(m, {}, raid, true) && !f.cut.CanStart(m, {}, raid, false), "route preview");
    f.unit().health.SetAdvancedPillaging(true);
    check(f.cut.CanStart(m, {}, raid, false), "advanced route cost");
    f.unit().build_charges = 2;
    check(f.execute(cut_id) == ops::Result::started && f.unit().build_charges == 2 &&
          f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u,
          "registered route order spends neither charges nor RNG");
    f.unit().build_charges = 0;
    check(f.unit().operations.queue.empty() && m.unit.remaining_q8 == 255 && road.IsRoutePillaged() && !f.plot.pillaged &&
          route_limit() > 128 && f.score.tiles_pillaged == 0 && !f.cut.CanStart(m, {}, raid, true), "only the route is damaged");
    check(!f.mend.CanStart(m, {}, raid, true), "no charges");
    f.unit().build_charges = 2;
    f.unit().EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(1), GameCore::GreatPersonClassTypes(1), 0);
    check(!f.mend.CanStart(m, {}, raid, true), "great person cannot repair routes");
    f.unit().EditGreatPerson().Set(f.unit().GetGreatPerson().GetIndividual(), GameCore::GreatPersonClassTypes(-1), 0);
    check(f.mend.CanStart(m, {}, raid, false), "route repair ignores ownership");
    ops::StartData repaired;
    f.mend.Start(m, {}, repaired);
    check(repaired.remove && repaired.action && !road.movement.pillaged && !m.unit.remaining_q8 &&
          f.unit().build_charges == 2 && route_limit() == 128 && changes == 4 &&
          std::ranges::count(f.events, ops::Event{ops::EventType::started, f.cut.hash, 3}) == 1 &&
          f.events.back() == ops::Event{ops::EventType::started, f.mend.hash, 3}, "repair route finishes moves");
}

struct EndEffects : CityEndEffects {
    void StartDestroy(Hash, int) override {}
    std::span<const Hash> DistrictOrder(Hash) const override { return {}; }
    TurnDistrict* FindDistrict(int, Hash) override { return nullptr; }
    void SignalBesieged(Hash) override {}
    void NotifyBesieged(int, Hash, Hash) override {}
    int GarrisonHeal() const override { return 0; }
    bool IsMajor(int) const override { return true; }
    bool CanRaze(Hash, int) const override { return false; }
    void ReportDamage(Hash, Hash, int, int) override {}
};

void structures() {
    Fixture f;
    auto m = f.manager();
    auto& city = f.city();
    auto& queue = city.queue;
    auto& w = f.w;
    const auto plot = f.p.index;
    f.plot.improvement = -1;
    f.defs.buildings.resize(2);
    f.defs.districts = {{43}};
    py::DistrictState state{0, true};
    f.plot.district = &state;
    ZoningDefinition definition{};
    GameCore::Player::Districts player{{&definition, 1}, {20}};
    DistrictWork work{state, plot, 20};
    GameCore::City::Districts districts{player, f.yields, {&work}};
    queue.effects.districts = &districts;
    queue.buildings_q8.resize(2);
    queue.districts_q8.resize(1);
    queue.zoning_plots = {-1};
    city.buildings.entries.resize(2);
    for (Id i : {0, 1}) city.buildings.SetBuildingLocation(i, plot);
    ResourceClimate resources{};
    GameCore::Game::Climate::Manager climate{resources, &f.yields};
    GameCore::Unit::Manager lifetime{f.cities};
    EndEffects end;
    GameCore::Game::RandomEvents damage{climate, f.build, lifetime, f, end};
    damage.buildings = {{10}, {20}};
    w.first_pillagable_building = [&](const GameCore::City::Instance& owner, const DistrictWork& target) {
        return damage.GetFirstPillagableBuilding(owner, target);
    };
    w.production_cost = [](const GameCore::City::Instance&, Id building) { return building == 1 ? 40 : 20; };
    std::vector<std::pair<Id, Id>> targets;
    w.on_pillage = [&](GameCore::Unit::Instance&, Id improvement, Id building, Id district, Id index) {
        check(improvement == -1 && index == plot && m.unit.remaining_q8 == 512, "district signal before cost");
        targets.emplace_back(building, district);
    };
    f.defs.districts[0].internal_only = true;
    check(!f.pillage.CanStart(m, {}, raid, true), "internal district");
    f.defs.districts[0].internal_only = false;
    state.complete = false;
    check(!f.pillage.CanStart(m, {}, raid, true), "incomplete district");
    state.complete = true;
    for (Id i = 0; i < 3; ++i) {
        m.unit.remaining_q8 = 512;
        check(f.pillage.CanStart(m, {}, raid, false), "eligible district");
        ops::StartData data;
        f.pillage.Start(m, {}, data);
        check(data.remove && data.action && !m.unit.remaining_q8 && state.pillaged == (i == 2),
              "buildings before district");
    }
    check(targets == std::vector<std::pair<Id, Id>>{{1, -1}, {0, -1}, {-1, 0}} &&
          city.buildings.IsPillaged(1) && city.buildings.IsPillaged(0) &&
          queue.buildings_q8 == std::vector<Id>{15 * 256, 30 * 256} && queue.districts_q8[0] == 15 * 256,
          "base-cost order, city costs and shared repair progress");
    m.unit.remaining_q8 = 512;
    ops::StartData failed;
    check(!f.pillage.CanStart(m, {}, raid, true), "pillaged district");
    f.pillage.Start(m, {}, failed);
    check(failed.remove && !failed.action && f.score.tiles_pillaged == 4 && m.unit.remaining_q8 == 512 &&
          targets.size() == 3, "failed start counts before district rejection");
}

void plunder() {
    Fixture f;
    auto& w = f.w;
    auto& unit = f.unit();
    auto& player = w.players[0];
    check(NameToPlunderType(0x0b90a0a5) == Plunder::science &&
          NameToPlunderType(0x3df735fb) == Plunder::gold &&
          NameToPlunderType(0xda2e0de6) == Plunder::culture &&
          NameToPlunderType(0xc3e39b3a) == Plunder::faith &&
          NameToPlunderType(0xd3765604) == Plunder::heal &&
          NameToPlunderType(0) == Plunder::none && w.GetPlunderType(f.p) == Plunder::heal,
          "five native plunder hashes and fallback");
    w.improvements[farm] = {0x3df735fb, 10};
    f.roster().techs.acquired[0] = true;
    check(w.CalculateImprovementPlunder(&unit, farm) == 55 &&
          w.CalculateImprovementPlunder(nullptr, farm) == 10 &&
          w.CalculateAdditionalPlunder(&unit, farm, 1) == 5 &&
          w.CalculateAdditionalPlunder(&unit, -1, 6) == 0, "50 percent progress on model 1");
    GameCore::Player::Instance live;
    live.modifiers.pillage_improvement = 100;
    player.live = &live;
    check(w.GetPlunderAmount(unit, f.p, false) == 20, "live improvement percentage");
    player.live = nullptr;
    player.improvement_percent = 50;
    f.game.players[0].additional_pillage = {{int(Plunder::gold), farm, -1, 1}, {int(Plunder::gold), 0, 0, 2},
                         {int(Plunder::gold), farm, -1, 1}, {int(Plunder::science), farm, -1, 9}};
    check(f.game.players[0].GetAdditionalPillagingAmountImprovement(farm, int(Plunder::gold)) == std::vector<Id>{1, 1} &&
          f.game.players[0].GetAdditionalPillagingAmountDistrict(0, int(Plunder::gold)) == std::vector<Id>{2},
          "shared vector filters by target type and plunder kind");
    check(w.GetPlunderAmount(unit, f.p, false) == 15 && w.GetPlunderAmount(unit, f.p, true) == 82 &&
          w.GetAdditionalPlunderAmounts(&unit, f.p, true, Plunder::gold) == 15 &&
          w.GetAdditionalPlunderAmounts(nullptr, f.p, true, Plunder::gold) == 0,
          "each extra scales separately before improvement percentage");
    f.defs.districts = {{17}};
    py::DistrictState district{0, true};
    f.plot.district = &district;
    w.districts[0] = {0xda2e0de6, 20};
    live.modifiers.pillage_district = 50;
    player.live = &live;
    check(w.GetPlunderAmount(unit, f.p, false) == 30, "live district percentage");
    player.live = nullptr;
    player.district_percent = 25;
    check(w.GetPlunderType(f.p) == Plunder::culture && w.CalculateDistrictPlunder(&unit, 0) == 110 &&
          w.CalculateAdditionalDistrictPlunder(&unit, 0, 10) == 55 &&
          w.CalculateAdditionalDistrictPlunder(nullptr, 0, 10) == 10 &&
          w.CalculateAdditionalDistrictPlunder(&unit, -1, 10) == 0 &&
          w.GetPlunderAmount(unit, f.p, true) == 137 &&
          w.GetAdditionalPlunderAmounts(&unit, f.p, true, Plunder::gold) == 16, "district priority");
    f.plot.improvement = -1;
    check(w.GetAdditionalPlunderAmounts(&unit, f.p, true, Plunder::gold) == 0 &&
          w.GetAdditionalPlunderAmounts(&unit, f.p, false, Plunder::gold) == 3,
          "district extra uses improvement scale and modifier");
    Test::UnitAmountFixture amounts{f.cities, unit};
    auto district_faith = Test::CreateAmount<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>(amounts, "3.99609375");
    auto improvement_faith = Test::CreateAmount<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>(amounts, "-0.00390625");
    check(district_faith->Apply(amounts.subject, 1) && improvement_faith->Apply(amounts.subject, 2) &&
          unit.religion.GetImprovementFaithOnPlunder() == -1, "separate signed plunder bonuses");
    w.AwardPlunder(unit, f.p);
    check(f.roster().culture.overflow_q8 == 137 * 256 && f.faith.players[0].faith_q8 == 3 * 256,
          "district culture and faith");
    f.plot.district = nullptr;
    f.plot.improvement = farm;
    f.roster().techs.acquired[0] = false;
    player.improvement_percent = -25;
    f.game.players[0].additional_pillage = {{int(Plunder::science), farm, -1, 7}, {int(Plunder::culture), farm, -1, 5},
                         {int(Plunder::faith), farm, -1, 9}, {int(Plunder::heal), farm, -1, 1}};
    check(district_faith->Remove(amounts.subject, 1) && !unit.religion.GetDistrictFaithOnPlunder() &&
          improvement_faith->Remove(amounts.subject, 2) && !unit.religion.GetImprovementFaithOnPlunder(), "remove plunder");
    improvement_faith = Test::CreateAmount<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>(amounts, "2.00390625");
    check(improvement_faith->Apply(amounts.subject, 3),
          "removals reverse the configured amounts and improvement faith can be reapplied");
    unit.health.damage = 23;
    Id queries = 0;
    w.joint_war = [&](Id us, Id enemy) {
        check(us == 0 && enemy == 1, "joint war participants");
        ++queries;
        return Partners{{0, 1}, 50};
    };
    w.AwardPlunder(unit, f.p);
    auto& partner = f.grants.players.at(1);
    check(queries == 5 && f.roster().techs.overflow_q8 == 7 * 256 && partner.techs.overflow_q8 == 3 * 256 &&
          f.roster().treasury.GetGoldBalance() == 10 * 256 && partner.treasury.GetGoldBalance() == 5 * 256 &&
          f.roster().culture.overflow_q8 == 142 * 256 && partner.culture.overflow_q8 == 2 * 256 &&
          f.faith.players[0].faith_q8 == 22 * 256 && f.faith.players[1].faith_q8 == 4 * 256 &&
          unit.health.damage == 13 && f.heals.empty(),
          "truncated partner share, bonus faith per positive kind and recomputed base healing");
    f.grants.economic = Economic{150};
    check(w.CalculateImprovementPlunder(&unit, farm) == 15, "game speed");
    check(improvement_faith->Remove(amounts.subject, 3) && !unit.religion.GetImprovementFaithOnPlunder(),
          "remove second improvement bonus");
}

void post_effects() {
    Fixture f;
    auto& w = f.w;
    auto& unit = f.unit();
    auto& player = w.players[0];
    auto& effect = player.units[actor];
    effect.heal = 20;
    unit.health.damage = 15;
    w.ExecutePostPillageEffects(nullptr, raid);
    w.ExecutePostPillageEffects(&unit, {-9999, -9999});
    f.plot.city_id = UINT32_MAX;
    w.ExecutePostPillageEffects(&unit, raid);
    check(f.heals.empty() && unit.health.damage == 15, "missing city skips property");
    f.plot.city_id = capital;
    player.foreign_loyalty = -4;
    Identity::Context identity;
    f.cities.identities = &identity;
    f.city().identity.always_loyal = 1;
    w.ExecutePostPillageEffects(&unit, raid);
    check(f.city().identity.loyalty_q8 == 96 * 256 && unit.health.damage == 0 &&
          f.heals == std::vector<std::pair<Id, Id>>{{20, 15}}, "post-pillage loyalty and clamped heal signal");
    Test::GrantAmountFixture live{f};
    live.transfers.loyalty = {{0}};
    identity.alive = live.transfers.loyalty;
    auto loyalty = Test::CreateGrowthProduct<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>(
        live, {{"Amount", "-5"}, {"AffectLocal", "false"}});
    check(loyalty->Apply(live.recipient, 0), "apply foreign loyalty to the raider");
    auto m = f.manager();
    unit.health.damage = 85;
    w.on_pillage = [&](GameCore::Unit::Instance& actor_unit, Id improvement, Id building, Id district, Id index) {
        check(&actor_unit == &unit && improvement == farm && building == -1 && district == -1 &&
              index == f.p.index && f.plot.pillaged && f.score.tiles_pillaged == 1 &&
              unit.health.damage == 85 && m.unit.remaining_q8 == 512, "map and stats before signal");
        unit.health.SetAdvancedPillaging(true);
    };
    w.joint_war = [&](Id, Id) {
        check(m.unit.remaining_q8 == 256 && unit.health.damage == 65, "plunder after cost and property");
        return Partners{};
    };
    ops::StartData data;
    f.pillage.Start(m, {}, data);
    check(data.remove && data.action && m.unit.remaining_q8 == 256 && unit.health.damage == 15 &&
          f.city().identity.loyalty_q8 == 91 * 256 && f.heals.size() == 2,
          "live modifier, post effects, then unscaled farm healing");
}

} // namespace

int main() {
    check(Simulation::UnitPillage::Base::Pillage::GetOperationHash() == 0x4885d724 &&
          Simulation::UnitPillage::Base::Repair::GetOperationHash() == 0x08ca367f, "base operation hashes");
    try {
        operation_requests();
        registered_pillage();
        captures();
        pillage_checks();
        clan_pillage();
        registered_repair();
        repair_checks();
        resources();
        route_pillage();
        structures();
        plunder();
        post_effects();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
