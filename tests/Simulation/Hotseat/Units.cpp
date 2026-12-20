#include "Simulation/FoundCity/Parameters.hpp"
#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/Hotseat.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Rules/Movement/Definitions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
using Id = std::int32_t;
constexpr Simulation::Movement::Id builder_id = 65536;

void check(bool result, const std::string& what) {
    if (!result) throw std::runtime_error(what);
}

void definitions() {
    Simulation::Movement::TerrainDefinition terrain{-3};
    Initialization::UnitType unit{.base_moves = -4, .build_charges = 7};
    check(terrain.GetMovementCost() == -3 && Simulation::Movement::GetBaseMoves(unit) == -4 &&
          Simulation::Movement::GetBuildCharges(unit) == 7, "signed movement and Builder definition fields");
    terrain.movement_cost = 2;
    unit.base_moves = 5;
    unit.build_charges = -6;
    check(terrain.GetMovementCost() == 2 && Simulation::Movement::GetBaseMoves(unit) == 5 &&
          Simulation::Movement::GetBuildCharges(unit) == -6, "reread changed definition fields");
}

struct Scenario {
    GameSession session;
    Scenario() {
        for (auto line : {"setup 11 22 33", "city 9 1 0", "city 6 1 0", "hotseat 9 6"}) run(line);
    }

    std::string random() const {
        const auto& game = session.game;
        std::ostringstream out;
        for (const auto* rng : {&game.gameplay, &game.map, &game.policy})
            out << rng->seed << ' ' << rng->calls << ' ' << rng->resets << ' ' << rng->locks << ' '
                << unsigned(rng->sync) << ' ';
        return out.str();
    }

    std::string run(const std::string& line) {
        auto before = random();
        std::istringstream fields(line);
        std::ostringstream result;
        try { game_command(fields, result, session); }
        catch (const std::exception& error) { throw std::runtime_error(line + " failed: " + error.what()); }
        if (line != "step" && !line.starts_with("setup")) check(random() == before, "RNG on " + line);
        return result.str();
    }

    std::string snapshot() {
        const auto& world = session.units();
        std::ostringstream out;
        out << random() << session.has_pending_messages() << ' ' << run("status");
        for (Id owner : {0, 1}) {
            out << run("inspect " + std::to_string(owner));
            const auto& units = world.players.at(owner);
            out << units.units.Slots().Generation() << ' ' << units.GetCount() << ' ' << units.GetPeakUnits();
            if (!units.GetCount()) continue;
            out << run("unit " + std::to_string(owner));
            const auto& unit = units.units.at(builder_id);
            const auto& group = *units.movement.GetFormation(builder_id);
            out << unit.operations.timer << ' ' << unit.operations.GetNeedsMovementCompletion()
                << ' ' << units.movement.units.at(builder_id).activity << ' ' << group.cache.path.size()
                << ' ' << group.cache.location.x << ' ' << group.cache.location.y;
        }
        for (const auto& [plot, count] : world.layer_zero_counts) {
            out << ' ' << plot << ' ' << unsigned(count);
            for (auto key : world.occupants.GetUnits(world.game.map->GetPlotXY(plot)))
                out << ' ' << int(key.GetOwner()) << ' ' << key.GetID();
        }
        return out.str();
    }

    void reject(const std::string& line) {
        const auto before = snapshot();
        const auto turns = session.turns();
        std::istringstream fields(line);
        std::ostringstream result;
        try { game_command(fields, result, session); }
        catch (const std::invalid_argument&) {
            check(result.str().empty() && turns == session.turns() && before == snapshot(), "mutation on " + line);
            return;
        }
        throw std::runtime_error("accepted " + line);
    }

    void unit(Id owner, Id plot, Id remaining, bool moved) {
        const auto& world = session.units();
        const auto& roster = world.players.at(owner);
        const auto& record = roster.units.at(builder_id);
        const auto& moving = roster.movement.units.at(builder_id);
        const auto& group = *roster.movement.GetFormation(builder_id);
        const auto& turn = session.player(owner).unit_activation->units.at(builder_id).unit;
        const auto pos = world.game.map->GetPlotXY(plot);
        check(roster.GetCount() == 1 && roster.GetPeakUnits() == 1 && record.GetOwner() == owner &&
              record.GetDefinition(world)->hash == GameCore::Utilities::MakeHash("UNIT_BUILDER") &&
              group.GetOwner() == owner && group.GetUnits() == std::vector{builder_id} &&
              &turn.operations == &record.operations && &turn.movement == &moving &&
              &turn.health == &record.health, "shared roster, formation and activation state");
        check(turn.location == pos && record.GetLocation() == pos && group.GetLocation() == pos &&
              record.trade.plot == plot && record.GetLocationLayer(world.occupants) == 0 &&
              world.occupants.IsUnitAt({GameCore::PlayerTypes(owner), builder_id, GameCore::Player::ComponentID::UNIT}, pos.x, pos.y, 0) &&
              world.layer_zero_counts.at(plot) == 1 && world.occupants.GetUnitCount(pos, 0) == 1,
              "shared placement on " + std::to_string(plot));
        check(moving.GetMovesRemaining() == remaining && group.GetMovesRemaining() == remaining &&
              group.HasMoved() == moved && record.build_charges == 3 &&
              !record.operations.IsBusy() && !record.operations.GetNeedsMovementCompletion() &&
              record.GetOperationQueue().empty() && group.cache.path.empty() &&
              moving.activity == SkipTurn::awake, "movement budget and completed operations");
    }

    void move(Id owner, Id dest, Id remaining) {
        const auto& world = session.units();
        const auto& record = world.players.at(owner).units.at(builder_id);
        const auto old = record.GetPlot(*world.game.map)->index;
        const auto status = run("status");
        const auto other = "unit " + std::to_string(1 - owner);
        const auto untouched = run(other);
        const auto line = "move " + std::to_string(owner) + " 65536 " + std::to_string(dest);
        check(run(line) == status && run(other) == untouched && session.ready(owner),
              "dispatch and retain active human on " + line);
        check(!world.layer_zero_counts.at(old) &&
              !world.occupants.GetUnitCount(world.game.map->GetPlotXY(old), 0), "vacated source");
        unit(owner, dest, remaining, true);
    }
};

void freeCityPlacement() {
    Scenario scenario;
    auto& game = scenario.session.units().game;
    auto& roster = *game.players.at(62).roster;
    auto& world = roster.player.world;
    auto& wonders = game.GetSignals().wonder_started;
    const auto initial = wonders.GetSubscriptionCount();
    const auto before = scenario.random();
    // Enter the recipient half of placement with a detached original owner.
    // Neither human capital changes hands in this synthetic session.
    auto* city = world.cities.Create(62, {.original_owner = 0}, PlotCoord{15, 5}, true);
    check(city && city->HasCityBuildAI() && city->yields && wonders.GetSubscriptionCount() == initial + 1,
          "Free Cities placement allocates its own build receiver");
    world.RefreshViews();
    auto& build = city->EditCityBuildAI();
    const auto slot = city->city_build_ai_id;
    build.CalculateYields();
    // AcquirePlots visits the full first ring even at a zero starting count.
    // DoFoundCity works the center without spending the population worker.
    check(city->city.GetPopulation() == 1 && city->turn.culture.plots_acquired == 6 &&
          city->citizens.GetPlotIndexWorkers(0) == 1 && city->citizens.GetPlotIndexWorkers(1) == 1 &&
          !city->citizens.GetNumUnassignedCitizens() && city->yields->GetYieldFromTiles(1) == 512,
          "the center and first ring each contribute one Production");
    check(build.GetCityBaseYield(GameCore::YieldTypes{1}).raw == 512 &&
          build.GetCityYield(GameCore::YieldTypes{1}).raw == 461,
          "two worked Production receive the live one-amenity deficit");
    city->ChangeAmenitiesFromStartingEra(1);
    roster.ActivateCity(city->GetID());
    build.CalculateYields();
    check(city->yields->happiness == Happiness::Content && build.GetCityBaseYield(GameCore::YieldTypes{1}).raw == 512 &&
          build.GetCityYield(GameCore::YieldTypes{1}).raw == 512 &&
          city->queue.IsEmpty(), "a fresh amenity changes activation and AI rates without a production order");
    world.Destroy(city, true);
    check(!roster.city_manager->Find(slot) && wonders.GetSubscriptionCount() == initial &&
          roster.CityOrder().empty() && scenario.random() == before, "Free Cities removal releases the build without a draw");
}

void admission() {
    Scenario s;
    s.reject("builders 1");
    s.reject("unit 0");
    s.reject("improve 0 65536 0");
    s.reject("move 0 65536 503");
    s.run("step");
    s.reject("builders");
    s.run("step");
    s.reject("builders");
    s.reject("move 0 65536 503");
    for (auto line : {"end 0", "step", "end 1", "step", "step", "step"}) s.run(line);
    check(s.run("status") == "1 -1 -1 0 0\n", "first round end shares the initial status");
    s.reject("builders");
    check(s.session.units().occupants.GetLayers().empty(), "default scenario stays unitless");
}

void movement_restrictions() {
    Scenario s;
    for (auto line : {"builders", "step", "step"}) s.run(line);
    auto& player = s.session.units().game.players.at(0).roster->grants;
    auto& builder = player.units.at(builder_id);
    auto& type = builder.roster->types.at(builder.GetType());
    const auto move = "move 0 65536 503";
    builder.SetImmobile(true);
    s.reject(move);
    builder.SetImmobile(false);
    type.spy = true;
    s.reject(move);
    type.spy = false;
    type.trader = true;
    s.reject(move);
    type.trader = false;
    builder.disabled_operations->SetOperationDisabled(SkipTurn::move_to_hash, true);
    s.reject(move);
    builder.disabled_operations->SetOperationDisabled(SkipTurn::move_to_hash, false);
    s.move(0, 503, 256);
}

void costs_and_wrap() {
    Scenario s;
    for (auto line : {"builders", "step", "step"}) s.run(line);
    const auto& map = *s.session.units().game.map;
    check(map.GetPlotDistance(502, 546) == 1 && map.GetPlotDistance(546, 501) == 1,
          "both targets adjacent to the first stop");
    s.move(0, 546, 256);
    s.reject("move 0 65536 501");
    s.move(0, 502, 0);
    s.run("end 0");
    s.run("step");
    s.move(1, 526, 0);
    for (auto line : {"end 1", "step", "step", "step", "step", "step",
                      "end 0", "step"}) s.run(line);
    s.move(1, 484, 0);
    check(!s.session.units().layer_zero_counts.at(527), "wrapped path cleared the intermediate tile");
}

void improvements() {
    Scenario s;
    s.run("builders");
    s.reject("improve 0 65536 0");
    s.run("step");
    s.run("step");
    const auto& city = s.session.capital(0);
    const auto& rules = city.yields->rules;
    const auto& unit = s.session.units().players.at(0).units.at(builder_id);
    s.reject("improve 0 65536 0");
    s.move(0, 503, 256);
    for (auto order : {"improve 0 65536 1", "improve 1 65536 0", "improve 0 0 0",
                       "improve 0 65536 -1", "improve 0 65536 2", "improve 0 65536 0 extra"})
        s.reject(order);
    const auto before = city.yields->GetYield(0);
    s.run("improve 0 65536 0");
    check(unit.build_charges == 2 && rules.plots.at(503).improvement == 0 &&
          city.yields->GetYield(0) == before + 256 && city.citizens.IsPlotWorked(rules.map, rules.map.GetPlot(503)) &&
          unit.GetOperationQueue().empty(), "Farm consumes a charge, adds food and reallocates a citizen");
    s.reject("move 0 65536 502");
    s.reject("improve 0 65536 0");
    const auto food = city.city.growth.GetFood();
    s.run("end 0");
    s.run("step");
    s.move(1, 523, 0);
    s.reject("improve 1 65536 1");
    for (auto line : {"end 1", "step", "step", "step", "step", "step"}) s.run(line);
    check(city.city.growth.GetFood() == food + 3 * 256 && unit.build_charges == 2,
          "improved plot feeds the next city activation");
    s.reject("improve 0 65536 0");
    s.session.player(0).treasury.SetGoldBalance(50 * 256);
    s.run("buy-plot 0 9 547");
    s.run("buy-plot 0 9 546");
    s.run("move 0 65536 547");
    s.run("improve 0 65536 0");
    check(unit.build_charges == 1 && GameCore::City::Growth::GetHousingFromImprovements(city.growth.housing) == 1,
          "two Farms on working plots supply one housing");
    s.run("end 0");
    s.run("step");
    s.reject("improve 1 65536 1");
    s.run("research 1 0");
    for (auto line : {"end 1", "step", "step", "step", "step", "step"}) s.run(line);
    s.run("move 0 65536 546");
    s.run("improve 0 65536 0");
    check(unit.operations.IsDelayedDeath() && !unit.build_charges && s.run("unit 0") == "-1\n" &&
          !s.session.units().occupants.GetUnitCount(rules.map.GetPlotXY(546), 0) &&
          rules.plots.at(546).improvement == 0, "final charge removes the Builder from the map");
    s.reject("move 0 65536 502");
    s.reject("improve 0 65536 0");
    s.run("end 0");
    s.run("step");
    const auto& other = s.session.capital(1);
    const auto production = other.yields->GetYield(1);
    s.run("improve 1 65536 1");
    check(rules.plots.at(523).improvement == 1 && other.yields->GetYield(1) == production + 256 &&
          unit.build_charges == 0 && s.session.units().players.at(1).units.at(builder_id).build_charges == 2,
          "research unlocks Mine on rough terrain and raises production");
}

void walking() {
    Scenario s, control;
    check(s.run("builders") == "1 -1 -1 0 0\n" && s.random() == control.random(), "opt in at setup");
    check(s.run("unit 0") == "65536 65536 502 0 512 512 3 0 0\n" &&
          s.run("unit 1") == "65536 65536 524 0 512 512 3 0 0\n", "owner-local IDs");
    s.unit(0, 502, 512, false);
    s.unit(1, 524, 512, false);
    for (auto line : {"builders", "unit 2", "unit -1", "unit 62", "unit 0 extra", "move 0 65536 503"})
        s.reject(line);
    const auto advance = [&](const char* line) {
        check(s.run(line) == control.run(line) && s.random() == control.random(),
              std::string("scheduler and three RNG streams on ") + line);
    };
    advance("step");
    s.reject("move 0 65536 503");
    advance("step");
    for (auto line : {"move 1 65536 523", "move -1 65536 501", "move 62 65536 501", "move 64 65536 501",
                      "move 0 0 503", "move 0 131072 503", "move 0 65536 502", "move 0 65536 -1",
                      "move 0 65536 1144", "move 0 65536 505", "move 0 65536 524", "move 0 65536 503 extra"})
        s.reject(line);
    for (Id round = 1; round <= 6; ++round) {
        if (round == 1) {
            s.move(0, 503, 256);
            s.reject("move 0 65536 505");
            s.move(0, 504, 0);
            s.reject("move 0 65536 505");
            check(s.run("unit 0") == "65536 65536 504 0 0 0 3 1 0\n", "two separate steps");
        } else {
            s.unit(0, 500 + round * 2, 512, false);
            s.unit(1, 527 - round * 2, 0, true);
            if (round < 6) s.move(0, 502 + round * 2, 0);
            else s.move(0, 513, 256);
        }
        advance("end 0");
        s.reject("move 1 65536 523");
        advance("step");
        if (round == 1) s.move(1, 523, 0);
        else {
            s.unit(1, 527 - round * 2, 512, false);
            if (round == 6) {
                s.reject("move 1 65536 513");
                s.move(1, 514, 256);
                s.reject("move 1 65536 513");
                s.unit(0, 513, 256, true);
            } else s.move(1, 525 - round * 2, 0);
        }
        if (round == 6) break;
        advance("end 1");
        advance("step");
        s.reject("move 0 65536 505");
        for (auto line : {"step", "step", "step", "step"}) advance(line);
    }
    check(s.session.game.gameplay.calls == 12 && s.session.game.gameplay.seed == 65001183,
          "only the twelve capital border choices consumed gameplay draws");
}
} // namespace

int main() {
    try { definitions(); freeCityPlacement(); admission(); movement_restrictions(); costs_and_wrap(); walking(); improvements(); }
    catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
