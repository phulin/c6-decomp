#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameEffects/Effects/Production.hpp"
#include "GameCore/Unit/Commands/Production.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <stdexcept>

namespace {
using namespace Simulation;
namespace pc = ProductionCommands;
namespace ops = SkipTurn;
using ops::EventType;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Test::ConstructionFixture, ops::Effects {
    Initialization::GrantPlayer& player = grants.players.at(0);
    GameCore::Unit::Instance& unit = player.units.try_emplace(91, 0, 7, 91).first->second;
    Simulation::Movement::Unit& mover = player.movement.units[unit.id];
    ops::Context context{0, unit.id, 0, -1, 1, 8, 10, true, true, true, false,
                         false, true, true, 1, 1};
    GameCore::Unit::Operations::Manager operations{mover, unit.operations, nullptr, context, *this};
    pc::Actor actor{operations, unit};
    GameCore::XP2::Unit::Commands::Manager manager;
    pc::World commands{builder};
    GameCore::Player::Instance& owner = game.players[0];
    GameCore::Map::Player::Visibility::Instance sight;
    std::vector<ops::Event> events;
    PlotYield::DistrictState district{1, true};
    DistrictWork district_work{district, p->index, 83};
    ZoningDefinition zones[3]{};
    GameCore::Player::Districts zoning{zones, {0, 100, 100}};
    GameCore::City::Districts districts{zoning, yields, {&district_work}};
    BuildingWork work;
    BuildingCompletion completion{city.buildings, 3};
    BuildingDefinition building;
    BuildingProduction buildings{std::span{&building, 1}};
    Wonders::Construction construction{world, city};
    ProjectDefinition project;
    ProjectStats stats{{0}};
    ProjectProduction projects{std::span{&project, 1}, stats};

    Fixture() {
        gameplay.Initialize(12345);
        unit.build_charges = 3;
        unit.operations.location = p->location;
        mover.base_moves = 2;
        mover.remaining_q8 = 512;
        mover.formation = unit.id;
        player.movement.formations[unit.id].members = {unit.id};
        grants.occupants.Initialize(16, 12);
        grants.occupants.AddUnit({GameCore::PlayerTypes(0), unit.id, GameCore::Player::ComponentID::UNIT}, p->location, 0, map);
        grants.layer_zero_counts[p->index] = 1;
        sight.Initialize(nullptr, 0, 16, 12, true, false);
        sight.SetGroupVisibilityCount(Visibility::combined, p->index, 1);
        commands.local_visibility = &sight;
        commands.observer_can_see = [](int id) { return id == 0; };
        manager.worlds.production = &commands;
        manager.Initialize();
        plot.district = &district;
        queue.effects.districts = &districts;
        queue.districts_q8.resize(3);
        queue.district_multipliers_q8.assign(3, 256);
        queue.zoning_plots.assign(3, -1);
        queue.SetZoningPlot(1, p->index);
        completion.work = &work;
        building.completion = &completion;
        building.rules.cost = 101;
        queue.effects.buildings = &buildings;
        queue.buildings_q8 = {0};
        queue.construction_plots = {-1};
        queue.SetConstructionPlot(0, p->index);
        project.cost = 109;
        project.prerequisite_district = 1;
        queue.effects.projects = &projects;
        queue.projects_q8 = {0};
        queue.project_multipliers_q8 = {256};
        queue.entries = {{{ProductionKind::building, 0}, 0, p->index}};
    }

    void wonder() {
        plot.wonder = 0;
        plot.district = nullptr;
        world.definitions[0] = {};
        building.rules.wonder = true;
        buildings.wonders = &construction;
        owner.modifiers.wonder_percent = 15;
    }

    void unchanged_rng() const {
        check(gameplay.seed == 12345 && gameplay.calls == 0 && gameplay.resets == 0,
              "production command changed gameplay RNG");
    }

    void Send(int owner, Simulation::Movement::Id id, ops::Event event) override {
        check(owner == 0 && id == unit.id, "wrong reporting actor");
        events.push_back(event);
    }
    std::optional<bool> CanStartOperation(int, int, int) override { throw std::logic_error("script"); }
    void ProcessPending() override { throw std::logic_error("pending"); }
    void UpdateEndTurnBlockingState(int) override { throw std::logic_error("blocking"); }
};

void factories() {
    Fixture f;
    GameCore::XP2::Unit::Commands::Manager registry;
    using namespace Simulation::ProductionCommands;
    check(GameCore::Unit::Commands::DistrictProduction::Create(f.commands)->GetHash() == district, "DistrictProduction factory");
    GameCore::Unit::Commands::DistrictProduction::Register(registry, f.commands);
    check(dynamic_cast<GameCore::Unit::Commands::DistrictProduction*>(registry.GetHandlerFromHash(district)), "DistrictProduction registration");
    check(GameCore::Unit::Commands::WonderProduction::Create(f.commands)->GetHash() == wonder, "WonderProduction factory");
    GameCore::Unit::Commands::WonderProduction::Register(registry, f.commands);
    check(dynamic_cast<GameCore::Unit::Commands::WonderProduction*>(registry.GetHandlerFromHash(wonder)), "WonderProduction registration");
    check(GameCore::Unit::Commands::HarvestWonder::Create(f.commands)->GetHash() == harvest_wonder, "HarvestWonder factory");
    GameCore::Unit::Commands::HarvestWonder::Register(registry, f.commands);
    check(dynamic_cast<GameCore::Unit::Commands::HarvestWonder*>(registry.GetHandlerFromHash(harvest_wonder)), "HarvestWonder registration");
    check(GameCore::Unit::Commands::BuildingProduction::Create(f.commands)->GetHash() == building, "BuildingProduction factory");
    GameCore::Unit::Commands::BuildingProduction::Register(registry, f.commands);
    check(dynamic_cast<GameCore::Unit::Commands::BuildingProduction*>(registry.GetHandlerFromHash(building)), "BuildingProduction registration");
    check(GameCore::Unit::Commands::ProjectProduction::Create(f.commands)->GetHash() == project, "ProjectProduction factory");
    GameCore::Unit::Commands::ProjectProduction::Register(registry, f.commands);
    check(dynamic_cast<GameCore::Unit::Commands::ProjectProduction*>(registry.GetHandlerFromHash(project)), "ProjectProduction registration");
    check(GameCore::Unit::Commands::XP2::DistrictProduction::Create(f.commands)->GetHash() == district, "XP2DistrictProduction factory");
    GameCore::Unit::Commands::XP2::DistrictProduction::Register(registry, f.commands);
    check(dynamic_cast<GameCore::Unit::Commands::XP2::DistrictProduction*>(registry.GetHandlerFromHash(district)), "XP2DistrictProduction registration");
}

void registration() {
    Fixture f;
    GameCore::XP2::Unit::Commands::Manager empty;
    check(GameCore::Unit::Commands::DistrictProduction::MakeRequest(empty).runtime_id == -1 &&
          static_cast<std::int32_t>(GameCore::Unit::Commands::BuildingProduction::GetCommandType(empty)) == -1,
          "absent command");
    check(static_cast<std::int32_t>(GameCore::Unit::Commands::BuildingProduction::GetCommandType(f.manager)) == 18 &&
          GameCore::Unit::Commands::DistrictProduction::MakeRequest(f.manager).runtime_id == 6 &&
          GameCore::Unit::Commands::WonderProduction::MakeRequest(f.manager).runtime_id == 11 &&
          GameCore::Unit::Commands::HarvestWonder::MakeRequest(f.manager).runtime_id == 12 &&
          GameCore::Unit::Commands::ProjectProduction::MakeRequest(f.manager).runtime_id == 35, "request IDs");
    check(dynamic_cast<GameCore::Unit::Commands::XP2::DistrictProduction*>(f.manager.GetHandler(6)) &&
          dynamic_cast<GameCore::Unit::Commands::WonderProduction*>(f.manager.GetHandler(11)) &&
          dynamic_cast<GameCore::Unit::Commands::HarvestWonder*>(f.manager.GetHandler(12)) &&
          dynamic_cast<GameCore::Unit::Commands::BuildingProduction*>(f.manager.GetHandler(18)) &&
          dynamic_cast<GameCore::Unit::Commands::ProjectProduction*>(f.manager.GetHandler(35)), "registered production commands");
    GameCore::Unit::Commands::Request req;
    check(f.manager.MakeRequest(pc::building, {}, req) && req.runtime_id == 18 &&
          !req.parameters && !req.from_user && !req.flags, "base request without parameters");
    auto& mods = f.owner;
    mods.EditUnitModifiedDistrictPercent(25);
    mods.EditUnitModifiedDistrictPercent(-10);
    mods.EditUnitModifiedProjectPercent(-3);
    mods.EditUnitModifiedWonderPercent(INT32_MAX);
    mods.EditUnitModifiedWonderPercent(1);
    check(mods.GetUnitModifiedDistrictPercent() == 15 && mods.GetUnitModifiedProjectPercent() == -3 &&
          mods.GetUnitModifiedWonderPercent() == INT32_MIN, "signed additive modifiers");
}

void buildings() {
    Fixture f;
    GameCore::Unit::Commands::BuildingProduction command(f.commands);
    GameCore::Unit::Commands::Request request;
    f.manager.MakeRequest(command.GetHash(), {}, request);
    pc::Values out;
    out.scalars[2] = 4;
    const auto eligible = [&] { return command.CanStart(f.actor, request, true, &out); };
    int percent = 99;
    f.commands.buildings = {{-1,7,2}, {0,-1,3}, {1,7,7}, {0,6,11}};
    check(!command.CanAddProduction(f.unit, 0, percent) && percent == 99 && !eligible(), "missing pair");
    command.Start(f.actor, request);
    check(f.events.empty() && f.unit.build_charges == 3, "direct start rechecks pair");
    f.commands.buildings.push_back({0,7,17});
    f.commands.buildings.push_back({0,7,22});
    check(command.CanAddProduction(f.unit, 0, percent) && percent == 17 && eligible(), "first matching row");
    f.unit.build_charges = 0;
    check(!eligible(), "empty charges");
    f.unit.build_charges = 3;
    f.unit.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(1), GameCore::GreatPersonClassTypes(1), 0);
    check(!eligible(), "great person");
    f.unit.EditGreatPerson().Set(f.unit.GetGreatPerson().GetIndividual(), GameCore::GreatPersonClassTypes(-1), 0);
    f.mover.remaining_q8 = 0;
    check(!eligible(), "spent movement");
    f.mover.remaining_q8 = 512;
    f.unit.operations.location = Initialization::invalid;
    check(!eligible(), "off map");
    f.unit.operations.location = f.p->location;
    f.plot.owner = 1;
    check(!eligible(), "foreign");
    f.plot.owner = 0;
    f.plot.district = nullptr;
    check(!eligible(), "absent district");
    f.plot.district = &f.district;
    f.district.complete = false;
    check(!eligible(), "unfinished district");
    f.district.complete = true;
    f.defs.districts[1].internal_only = true;
    check(!eligible(), "internal district");
    f.defs.districts[1].internal_only = false;
    f.queue.entries.front().item.kind = ProductionKind::unit;
    check(!eligible(), "no current building");
    f.queue.entries.front().item.kind = ProductionKind::building;
    f.queue.SetConstructionPlot(0, 10);
    f.manager.Execute(f.actor, request);
    check(!eligible() && f.events.empty() && !f.queue.GetCurrentBuildProgress(), "wrong construction plot");
    f.queue.SetConstructionPlot(0, f.p->index);
    check(eligible() && out.scalars.size() == 1 && out.scalars.at(2) == 4 && out.arrays.empty(), "preview");
    f.building.rules.multiplier_q8 = 384;
    f.building.rules.cost = 12;
    f.config.eras = {{0x1234, 0}};
    f.config.start_eras = {{0x1234, -4000}};
    f.config.start_era = 0;
    const int rates[]{50};
    BuildingCosts costs{f.config, rates};
    f.buildings.costs = &costs;
    f.completion.definition_cost = 202;
    f.queue.overflow_q8 = 1;
    f.manager.Execute(f.actor, request);
    check(f.queue.buildings_q8[0] == 6594 && !f.queue.overflow_q8 && f.unit.build_charges == 2 &&
          !f.mover.remaining_q8 && !f.unit.operations.delayed_death, "fractional Q8 before multiplier");
    check(f.events == std::vector<ops::Event>{
        {EventType(0xb6b48d9c), 0, 6, 6}, {EventType::activity, 0, int(0xb164c04c)},
        {EventType(0xb2176dc4), 0, 2, 3}, {UnitCommands::command_started, pc::building}},
        "visible activity, charge and command order");
    f.unchanged_rng();
}

void districts() {
    Fixture f;
    f.district.complete = false;
    f.queue.entries.front().item = {ProductionKind::district, 1};
    GameCore::Unit::Commands::DistrictProduction base(f.commands);
    GameCore::Unit::Commands::XP2::DistrictProduction xp2(f.commands);
    const auto request = base.MakeRequest(f.manager);
    f.manager.hold_cycling[pc::district] = true;
    const auto eligible = [&](auto& handler) { return handler.CanStart(f.actor, request, false, nullptr); };
    int percent = -7;
    check(!f.manager.HoldCycling(f.actor) && !eligible(base) && !eligible(xp2) &&
          !xp2.CanAddProduction(f.unit, 1, percent) && percent == -7,
          "no base or table modifier");
    xp2.Start(f.actor, request);
    check(f.events.empty() && f.unit.build_charges == 3, "no XP2 direct effect without rule");
    f.commands.districts = {{1,6,3}, {1,7,13}, {1,7,18}};
    f.owner.modifiers.district_percent = -1;
    check(f.manager.HoldCycling(f.actor) && !eligible(base) && eligible(xp2) &&
          xp2.CanAddProduction(f.unit, 1, percent) &&
          percent == 13, "XP2 fallback");
    f.owner.modifiers.district_percent = 20;
    check(eligible(base) && eligible(xp2) && xp2.CanAddProduction(f.unit, 1, percent) &&
          percent == 20, "positive player modifier wins");
    f.district.complete = true;
    check(!eligible(base) && !eligible(xp2), "complete district");
    f.district.complete = false;
    f.defs.districts[1].internal_only = true;
    check(!eligible(base) && !eligible(xp2), "internal district");
    f.defs.districts[1].internal_only = false;
    f.queue.entries.front().item.index = 2;
    check(!eligible(base) && !eligible(xp2), "district mismatch");
    f.queue.entries.front().item.index = 1;
    f.commands.observer_can_see = {};
    f.commands.local_visibility = nullptr;
    base.Start(f.actor, request);
    check(f.queue.districts_q8[1] == 4249 && f.unit.build_charges == 2 &&
          f.events.size() == 2 && !f.mover.remaining_q8, "base district uses locked cost");
    f.owner.modifiers.district_percent = 0;
    f.mover.remaining_q8 = 256;
    f.manager.Execute(f.actor, request);
    check(f.queue.districts_q8[1] == 4249 + 2762 && f.unit.build_charges == 1 &&
          !f.mover.remaining_q8, "XP2 dispatch");
    f.mover.remaining_q8 = 256;
    f.commands.districts[1].percent = 0;
    check(eligible(xp2), "zero matching percentage is allowed");
    xp2.Start(f.actor, request);
    check(f.queue.districts_q8[1] == 7011 && f.unit.operations.IsDelayedDeath() &&
          !f.unit.build_charges && !f.unit.operations.location.IsValid(), "last charge destroys even at zero");
    f.unchanged_rng();
}
void projects() {
    Fixture f;
    GameCore::Unit::Commands::ProjectProduction command(f.commands);
    const auto request = command.MakeRequest(f.manager);
    const auto eligible = [&] { return command.CanStart(f.actor, request, false, nullptr); };
    f.queue.entries.front().item = {ProductionKind::project, 0};
    check(!eligible(), "no project modifier");
    Test::GrantAmountFixture live{f};
    auto effect = Test::CreateAmount<GameEffects::Effects::AdjustPlayerUnitProjectPercent>(live, "7.75");
    check(effect->Apply(live.recipient, 0) && f.owner.GetUnitModifiedProjectPercent() == 7,
          "factory updates the command owner's whole project percentage");
    f.queue.entries.front().item.index = 12;
    check(!eligible(), "unknown project");
    f.queue.entries.front().item.index = 0;
    f.project.prerequisite_district = -1;
    check(!eligible(), "project has no district");
    f.project.prerequisite_district = 2;
    check(!eligible(), "wrong project district");
    f.defs.districts[2].replaced_by = {1};
    f.district.complete = false;
    f.defs.districts[1].internal_only = true;
    check(eligible(), "command accepts replacement without completion and internal checks");
    f.city.turn.SetProjectProduction(true);
    check(!eligible(), "city project flag");
    f.manager.Execute(f.actor, request);
    check(!f.queue.GetCurrentBuildProgress() && f.unit.build_charges == 3 && f.events.empty(),
          "rejected repeat project");
    f.city.turn.SetProjectProduction(false);
    f.district.complete = true;
    f.defs.districts[1].internal_only = false;
    f.project.replacements = f.defs.districts[2].replaced_by;
    f.projects.can_ever_zone = [](int type) { return type == 1; };
    bool progress = false, death = false;
    f.projects.report = [&](ProjectEvent event, int, int) {
        if (event != ProjectEvent::progress) return;
        check(!f.city.turn.GetProjectProduction() && f.unit.build_charges == 3 && f.events.empty(),
              "progress precedes project flag and action reports");
        progress = true;
    };
    f.cities.dispatch = [&](FoundCity::Step step, auto*, auto* unit, int) {
        if (step != FoundCity::Step::delayed_death) return;
        check(progress && f.city.turn.GetProjectProduction() && unit == &f.unit &&
              unit->build_charges == 6 && f.events.size() == 4, "charge delta precedes death");
        death = true;
    };
    command.Start(f.actor, request);
    check(death && f.queue.projects_q8[0] == 5859 && f.city.turn.GetProjectProduction() &&
          f.unit.health.delayed_death && f.unit.operations.IsDelayedDeath() && f.unit.build_charges == 6 &&
          !f.unit.operations.location.IsValid() && !f.grants.layer_zero_counts[f.p->index] &&
          f.mover.remaining_q8 == 512 && f.player.units.contains(f.unit.id), "project uses all charges");
    check(f.events == std::vector<ops::Event>{
        {EventType(0xb6b48d9c), 0, 6, 6}, {EventType(0x981a9186), 0xb164c04c},
        {EventType(0xb2176dc4), 0, 6, 3}, {EventType(0xc1300ee7), 0, 0},
        {UnitCommands::command_started, pc::project}}, "project reports doubled count before destruction");
    f.unchanged_rng();

    check(effect->Remove(live.recipient, 0) && !f.owner.GetUnitModifiedProjectPercent(),
          "project removal restores the command owner");
    Fixture incomplete;
    incomplete.owner.modifiers.project_percent = 10;
    incomplete.queue.entries.front().item = {ProductionKind::project, 0};
    incomplete.district.complete = false;
    check(incomplete.manager.CanStart(incomplete.actor, request) && !incomplete.queue.CanAdvance(0),
          "project command eligibility and queue validation differ");
    incomplete.manager.Execute(incomplete.actor, request);
    check(incomplete.queue.entries.empty() && !incomplete.queue.projects_q8[0] &&
          incomplete.city.turn.GetProjectProduction() && incomplete.unit.operations.IsDelayedDeath(),
          "rejected queue update still sets the flag and destroys the unit");
    incomplete.unchanged_rng();
}

void wonder_production() {
    Fixture f;
    f.wonder();
    GameCore::Unit::Commands::WonderProduction command(f.commands);
    const auto request = command.MakeRequest(f.manager);
    const auto eligible = [&] { return command.CanStart(f.actor, request, false, nullptr); };
    f.owner.modifiers.wonder_percent = 0;
    check(!eligible(), "no wonder modifier");
    f.owner.modifiers.wonder_percent = 15;
    f.plot.wonder = -1;
    check(!eligible(), "no wonder");
    f.plot.wonder = 0;
    f.city.buildings.SetBuildingLocation(0, f.p->index);
    check(!eligible(), "already complete");
    f.city.buildings.SetBuildingLocation(0, -1);
    f.queue.entries.front().item.index = 1;
    check(!eligible(), "different current building");
    f.queue.entries.front().item.index = 0;
    f.commands.wonder_max_era = 3;
    check(eligible(), "no prerequisite references");
    f.building.technology = f.building.civic = 0;
    f.culture.definitions = {{1, 0}};
    f.techs.definitions = {{1, 0}};
    f.culture.eras = {{4}};
    f.techs.eras = {{3}};
    check(!eligible(), "civic era too late");
    f.culture.eras[0].chronology = 3;
    f.techs.eras[0].chronology = 4;
    check(!eligible(), "technology era too late");
    f.commands.wonder_max_era = 0;
    check(eligible(), "no era limit");
    f.commands.wonder_max_era = 3;
    f.techs.eras[0].chronology = 3;
    check(eligible(), "inclusive era limit");
    f.queue.buildings_q8[0] = 99 * 256;
    f.queue.overflow_q8 = 2;
    f.context.local_player = 1;
    f.commands.observer_can_see = [](int) { return false; };
    command.Start(f.actor, request);
    check(f.queue.entries.empty() && !f.queue.overflow_q8 && f.city.buildings.HasBuilding(0) &&
          f.yields.IsWonderComplete(f.plot) && f.unit.build_charges == 2 && !f.mover.remaining_q8,
          "wonder completion carries no excess grant");
    check(f.events == std::vector<ops::Event>{{EventType::activity, 0, int(0xa2ae6a48)},
          {EventType(0xb2176dc4), 0, 2, 3}}, "visible wonder action for nonlocal owner");
    f.unchanged_rng();
}

void check_harvest() {
    Fixture f;
    f.wonder();
    GameCore::Unit::Commands::HarvestWonder command(f.commands);
    const auto request = command.MakeRequest(f.manager);
    f.queue.buildings_q8[0] = 31 * 256 + 255;
    check(!command.CanStart(f.actor, request, true, nullptr) &&
          !command.CanStart(f.actor, request, false, nullptr), "harvest always disabled");
    f.manager.Execute(f.actor, request);
    check(f.events.empty() && f.queue.GetCurrentBuildProgress() == 8191 &&
          !f.player.treasury.GetGoldBalance() && f.unit.build_charges == 3, "execute never harvests");
    f.plot.city_id = 77;
    command.Start(f.actor, request);
    check(f.events.empty() && !f.player.treasury.GetGoldBalance(), "missing city");
    f.plot.city_id = 42;
    std::vector<int> order;
    f.player.treasury.gold_signal = [&](int owner, int amount) {
        check(!owner && amount == 15 && f.queue.GetCurrentBuildProgress() == 8191, "gold first");
        order.push_back(1);
    };
    f.work.report = [&](BuildingEvent event, int, int, int) {
        if (event == BuildingEvent::progress) {
            check(f.queue.GetCurrentBuildProgress() == 8191 + 3968, "production after gold");
            order.push_back(2);
        }
        if (event == BuildingEvent::removed) order.push_back(3);
    };
    command.Start(f.actor, request);
    check(order == std::vector{1,2,3} && f.player.treasury.GetGoldBalance() == 3968 &&
          f.queue.entries.empty() && !f.queue.buildings_q8[0] && f.plot.wonder == -1 &&
          f.queue.GetConstructionPlot(0) == -1 && f.unit.build_charges == 2 &&
          !f.mover.remaining_q8, "two halves of whole progress then removal");
    check(f.events.size() == 4 && f.events[1] == ops::Event{EventType(0x981a9186), 0xa2ae6a48} &&
          f.events.back() == ops::Event{UnitCommands::command_started, pc::harvest_wonder},
          "harvest event subtype");
    f.unchanged_rng();

    Fixture vacant;
    vacant.wonder();
    vacant.queue.entries.clear();
    vacant.queue.buildings_q8[0] = 11 * 256;
    GameCore::Unit::Commands::HarvestWonder(vacant.commands).Start(vacant.actor, request);
    check(vacant.queue.overflow_q8 == 1408 && vacant.player.treasury.GetGoldBalance() == 1408 &&
          vacant.plot.wonder == -1, "harvest calls one-argument progress on an empty queue");
}
} // namespace

int main() {
    factories();
    registration();
    buildings();
    districts();
    projects();
    wonder_production();
    check_harvest();
}
