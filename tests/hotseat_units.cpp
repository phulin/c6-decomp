#include "c6/hotseat.hpp"
#include "c6/movement_definitions.hpp"
#include "c6/starting_grants.hpp"
#include "c6/unit_activation.hpp"
#include "c6/upkeep.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace c6;
using Id = std::int32_t;
constexpr movement::Id builder_id = 65536;

void check(bool result, const std::string& what) {
    if (!result) throw std::runtime_error(what);
}

void definitions() {
    movement::TerrainDefinition terrain{-3};
    initialization::UnitType unit{.base_moves = -4, .build_charges = 7};
    check(terrain.GetMovementCost() == -3 && movement::GetBaseMoves(unit) == -4 &&
          movement::GetBuildCharges(unit) == 7, "signed movement and Builder definition fields");
    terrain.movement_cost = 2;
    unit.base_moves = 5;
    unit.build_charges = -6;
    check(terrain.GetMovementCost() == 2 && movement::GetBaseMoves(unit) == 5 &&
          movement::GetBuildCharges(unit) == -6, "reread changed definition fields");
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
        out << random() << session.pending() << ' ' << run("status");
        for (Id owner : {0, 1}) {
            out << run("inspect " + std::to_string(owner));
            const auto& units = world.players.at(owner);
            out << units.unit_slots.serial << ' ' << units.GetCount() << ' ' << units.GetPeakUnits();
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
            for (auto key : world.occupants.GetUnits(world.game.map->GetPlotXY(plot), 0))
                out << ' ' << key.owner << ' ' << key.id;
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
              record.GetDefinition(world)->hash == initialization::MakeHash("UNIT_BUILDER") &&
              group.GetOwner() == owner && group.GetUnits() == std::vector{builder_id} &&
              &turn.operations == &record.operations && &turn.movement == &moving &&
              &turn.health == &record.health, "shared roster, formation and activation state");
        check(turn.location == pos && record.GetLocation() == pos && group.GetLocation() == pos &&
              record.trade.plot == plot && record.GetLocationLayer(world.occupants) == 0 &&
              world.occupants.IsUnitAt({owner, builder_id}, pos.x, pos.y, 0) &&
              world.layer_zero_counts.at(plot) == 1 && world.occupants.GetUnitCount(pos, 0) == 1,
              "shared placement on " + std::to_string(plot));
        check(moving.GetMovesRemaining() == remaining && group.GetMovesRemaining() == remaining &&
              group.HasMoved() == moved && record.build_charges == 3 &&
              !record.operations.IsBusy() && !record.operations.GetNeedsMovementCompletion() &&
              record.GetOperationQueue().empty() && group.cache.path.empty() &&
              moving.activity == skip_turn::awake, "movement budget and completed operations");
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

void admission() {
    Scenario s;
    s.reject("builders 1");
    s.reject("unit 0");
    s.reject("move 0 65536 503");
    s.run("step");
    s.reject("builders");
    s.run("step");
    s.reject("builders");
    s.reject("move 0 65536 503");
    for (auto line : {"end 0", "step", "end 1", "end 62", "step", "end 63", "step"}) s.run(line);
    check(s.run("status") == "1 -1 -1 0 0\n", "first round end shares the initial status");
    s.reject("builders");
    check(s.session.units().occupants.layers.empty(), "default scenario stays unitless");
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
    for (auto line : {"end 1", "end 62", "step", "end 63", "step", "step", "step",
                      "end 0", "step"}) s.run(line);
    s.move(1, 484, 0);
    check(!s.session.units().layer_zero_counts.at(527), "wrapped path cleared the intermediate tile");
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
        advance("end 62");
        s.reject("move 0 65536 505");
        for (auto line : {"step", "end 63", "step", "step", "step"}) advance(line);
    }
    check(s.session.game.gameplay.calls == 12 && s.session.game.gameplay.seed == 65001183,
          "only the twelve capital border choices consumed gameplay draws");
}
} // namespace

int main() {
    try { definitions(); admission(); costs_and_wrap(); walking(); }
    catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
