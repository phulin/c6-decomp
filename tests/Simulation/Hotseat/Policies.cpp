#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Simulation/Hotseat.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
using Id = std::int32_t;

void check(bool test, const std::string& message) {
    if (!test) throw std::runtime_error(message);
}

void definitions() {
    GameCore::Definition::Government g{3, 100, 1};
    check(g.GetInfluencePointsPerTurn() == 3 && g.GetInfluencePointsThreshold() == 100 &&
          g.GetInfluenceTokensPerThreshold() == 1, "whole government values");
    Policies::UnlockRules rules;
    rules.speed = GameCore::Definition::GameSpeed{71, 33, -7};
    check(rules.speed->GetCivicUnlockMaxCost() == 71 && rules.speed->GetCivicUnlockMinCost() == 33 &&
          rules.speed->GetCivicUnlockPerTurnDrop() == -7 && !rules.GovernmentUnlockWithFaith(),
          "read signed unlock fields");
    rules.with_faith = true;
    check(rules.GovernmentUnlockWithFaith(), "faith switch");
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
        const auto before = random();
        std::istringstream in(line);
        std::ostringstream out;
        try { game_command(in, out, session); }
        catch (const std::exception& e) { throw std::runtime_error(line + " failed: " + e.what()); }
        if (line != "step" && !line.starts_with("setup")) check(random() == before, "RNG changed on " + line);
        return out.str();
    }

    const Policies::PlayerPolicies& state(Id id) const { return *session.player(id).culture_turn.policies; }
    std::vector<Id> changes(Id id) const {
        std::vector<Id> values;
        for (const auto& row : session.capital(id).yields->effects) values.push_back(row.change);
        return values;
    }

    std::string snapshot() {
        std::ostringstream out;
        out << random() << session.has_pending_messages();
        for (Id id : {0, 1}) {
            const auto& u = session.player(id);
            const auto& p = state(id);
            out << run("inspect " + std::to_string(id)) << run("policies " + std::to_string(id))
                << p.adopted << ' ' << p.policy_change_turn << ' ' << u.culture.CivicCompletedThisTurn()
                << u.culture.GovernmentChangeConsidered() << u.influence.GetTokensToGive();
            for (auto flag : p.active) out << flag;
            for (auto flag : p.enacted) out << flag;
            for (auto delta : changes(id)) out << ' ' << delta;
        }
        return out.str();
    }

    void reject(const std::string& line) {
        const auto turns = session.turns();
        const auto before = snapshot();
        std::istringstream in(line);
        std::ostringstream out;
        try { game_command(in, out, session); }
        catch (const std::invalid_argument&) {
            check(out.str().empty() && turns == session.turns() && before == snapshot(), "mutation on " + line);
            return;
        }
        throw std::runtime_error("invalid order accepted " + line);
    }

    void next() {
        if (session.ready(0)) {
            run("end 0");
            run("step");
            check(session.ready(1), "second decision");
        } else {
            for (auto line : {"end 1", "step", "step", "step", "step", "step"}) run(line);
            check(session.ready(0), "first decision");
        }
    }
};

// Capture-specific offsets in the supplied Linux action. The short scenario
// earns influence for a different number of turns before the first packet.
void archived(const std::filesystem::path& root, const std::string& checkpoint, const Scenario& s) {
    if (root.empty()) return;
    const auto path = root / (checkpoint.empty() ? "before" : "government-" + checkpoint + "/after");
    std::ifstream in(path.string() + "-player-0-0.bin", std::ios::binary);
    const auto read = [&] {
        Id value;
        MessageStream::Read(in, value);
        return value;
    };
    in.seekg(1180);
    const auto& player = s.session.player(0);
    const auto& definitions = s.session.capital(0).yields->rules.defs.yields;
    check(read() == std::ssize(definitions), "archive yield count");
    const auto changes = s.changes(0);
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        check(std::uint32_t(read()) == definitions[i].hash && read() == changes[i], "archive yield " + checkpoint);
    }
    in.seekg(33550);
    const auto& slots = s.state(0).slots;
    check(read() == std::ssize(slots) && read() == std::ssize(slots), "archive slot counts");
    for (const auto& slot : slots) {
        const auto hash = slot.policy == -1 ? UINT32_MAX : player.culture_turn.context->rules.policies.at(slot.policy).hash;
        check(std::uint32_t(read()) == hash && read() == slot.type, "archive card and slot " + checkpoint);
    }
    in.seekg(checkpoint == "autocracy" ? 74612 : 74580);
    check(read() == 768 && read() == player.influence.base_points_per_turn_q8, "archive influence " + checkpoint);
    std::ifstream before(root / "before-random.bin", std::ios::binary);
    std::ifstream after(path.string() + "-random.bin", std::ios::binary);
    const auto bytes = [](std::istream& in) { return std::string(std::istreambuf_iterator<char>(in), {}); };
    const auto initial = bytes(before);
    check(initial.size() == 18 && bytes(after) == initial, "archive RNG " + checkpoint);
}

void hotseat(const std::filesystem::path& archive) {
    Scenario s;
    const auto& game = s.session;
    const auto& turns = game.turns();
    const auto& p = s.state(0);
    const auto& q = s.state(1);
    const auto& first = game.player(0);
    const auto& second = game.player(1);
    const auto& a = first.influence;
    const auto& b = second.influence;
    const auto faith = [](const PlayerUpkeep& u) {
        return u.faith->inputs.world.players[u.influence.GetPlayer()].faith_q8;
    };

    check(s.run("policies 1") == "0 -1 -1 0 0 256 2 1 -1 0 -1 -1 -1\n", "initial Chiefdom");
    s.reject("government 0 1");
    s.run("step");
    s.reject("policy 0 0 0");
    s.run("step");
    for (const auto* line : {"policies -1", "policies 62", "policies 1 extra", "policy 0 0 0",
                             "policy 1 0 0", "government 0 1", "government 0 9", "unlock-policies 0",
                             "clear-policy 0 1", "policy 0 1 0 extra", "consider-government 0"})
        s.reject(line);
    for (Id id : {0, 1}) {
        const auto owner = std::to_string(id);
        s.run("civic " + owner + " 0");
        s.run("research " + owner + " 0");
        s.run("build " + owner + (id ? " 6 0" : " 9 0"));
        s.next();
    }
    for (Id id : {0, 1}) {
        s.run("research " + std::to_string(id) + " 1");
        s.next();
    }
    check(turns.turn == 3 && first.culture.HasCivic(first.civic_rules, 0) && a.GetPointsEarned() == 768,
          "first civic earned alongside three Chiefdom payments");
    s.run("civic 0 1");
    check(std::uint32_t(turns.players[0].blocking_state) == 0xa0064eea, "first player must fill slots");
    s.reject("government 0 1");
    s.next();
    s.run("civic 1 1");
    for (const auto* line : {"policy 1 3 0", "policy 1 0 -1", "policy 1 0 2", "policy 1 4 1", "policy 0 0 0"})
        s.reject(line);
    s.run("policy 1 1 0");
    s.run("policy 1 2527634200 1");
    check(q.slots == std::vector<Policies::Slot>{{1, 1}, {0, 2}} && !turns.players[1].blocking_state &&
          p.GetNumPolicySlotsOpen() == 2 && s.changes(1) == std::vector<Id>{0, 0, 1, 0, 0, 1},
          "only player one chose Survey and God King");
    s.reject("policy 1 1 0");
    s.run("clear-policy 1 1");
    check(s.changes(1) == std::vector<Id>(6) && !q.IsPolicyActive(2) && q.HasPolicyBeenEnacted(2),
          "clearing detaches both modifiers and retains history");
    s.reject("clear-policy 1 1");
    s.run("policy 1 2 1");
    const auto balance = second.treasury.GetGoldBalance();
    const auto old_faith = faith(second);
    const auto income = second.treasury.GetGoldYield(second.gold);
    s.next();
    s.next();
    check(second.treasury.GetGoldBalance() == balance + income && income == 6 * 256 &&
          faith(second) >= old_faith + 256 && second.culture_turn.context->turn == 4,
          "God King applies during live upkeep");
    s.reject("policy 1 3 1");
    s.reject("clear-policy 1 0");
    s.reject("unlock-policies 1");
    s.next();
    s.next();
    const auto gold = second.treasury.GetGoldBalance();
    const auto production = game.capital(1).yields->GetProductionYield();
    s.run("unlock-policies 1");
    check(second.culture.CivicCompletedThisTurn() && second.treasury.GetGoldBalance() == gold - 20 * 256,
          "next turn reduced price charged through player operation");
    s.reject("unlock-policies 1");
    s.run("policy 1 3 1");
    check(game.capital(1).yields->GetProductionYield() == production + 256 &&
          s.changes(1) == std::vector<Id>{0, 1, 0, 0, 0, 0}, "paid replacement removes God King");
    s.next();

    while (!first.culture.HasCivic(first.civic_rules, 1) && turns.turn < 12) {
        s.next();
        s.next();
    }
    check(first.culture.HasCivic(first.civic_rules, 1) && !first.culture.GovernmentChangeConsidered(),
          "second civic unlocks a government");
    // Compare the four six-yield arrays from linux-small-city-government
    // before and after each external order. The scenario uses shorter prerequisites.
    const auto earned = a.GetPointsEarned();
    const auto updates = turns.players[0].turn_updates;
    archived(archive, "", s);
    check(s.changes(0) == std::vector<Id>(6), "initial city changes");
    s.run("policy 0 1795855951 0");
    archived(archive, "discipline", s);
    check(s.changes(0) == std::vector<Id>(6) && a.GetPointsEarned() == earned, "Discipline unchanged");
    s.run("policy 0 1036612372 1");
    archived(archive, "urban-planning", s);
    check(a.GetPointsEarned() == earned && s.changes(0) == std::vector<Id>{0, 1, 0, 0, 0, 0} &&
          turns.players[0].blocking_state == 0x57bcfe42, "Urban Planning and government blocker");
    s.run("government 0 1163285806");
    archived(archive, "autocracy", s);
    check(turns.players[0].turn_updates == updates + 3 && p.current == 1 && p.adopted == turns.turn &&
          p.slots == std::vector<Policies::Slot>{{1, 0}, {0, 3}, {4}, {4}} && p.IsPolicyActive(3) &&
          s.changes(0) == std::vector<Id>(6, 1), "slot restoration did not re-enact Urban Planning");
    check(a.GetPointsEarned() == earned && a.base_points_per_turn_q8 == 768 && a.GetPointsThreshold() == 100 &&
          a.GetTokensPerThreshold() == 1 && b.base_points_per_turn_q8 == 256 && q.current == 0,
          "only the switching player's influence rate changes");
    s.reject("government 0 1");
    s.reject("government 0 0");
    s.reject("policy 0 3 3");
    s.run("consider-government 0");
    s.reject("consider-government 0");
    s.run("policy 0 1 2");
    s.run("policy 0 2 3");
    check(!turns.players[0].blocking_state && s.changes(0) == std::vector<Id>{1, 1, 2, 1, 1, 2},
          "wildcards accept both types and clear the blocker");
    s.next();
    s.run("government 1 1");
    check(q.current == 1 && b.base_points_per_turn_q8 == 768 && s.changes(1) == std::vector<Id>(6, 1),
          "independent second government");
    s.next();
    check(a.GetPointsEarned() == earned + 768 && s.run("policies 0").ends_with(" 3 -1\n"),
          "Autocracy payment and Chiefdom reuse preview");
    const auto start = turns.turn;
    s.run("government 0 0");
    check(p.current == -1 && p.pending == 0 && p.anarchy_end == start + 3 && p.slots.empty() &&
          s.changes(0) == std::vector<Id>(6) && a.base_points_per_turn_q8 == 0 && !a.GetPointsThreshold(),
          "anarchy retracts government and live modifiers");
    check(!first.culture.GetCultureYield(first.culture_turn.yield), "anarchy applies to queried culture");
    s.reject("government 0 1");
    s.reject("policy 0 0 0");
    s.reject("unlock-policies 0");
    const auto frozen = first.treasury.GetGoldBalance();
    const auto frozen_faith = faith(first);
    const auto science = first.techs.overflow_q8;
    const auto culture = first.culture.overflow_q8;
    for (Id i : {1, 2, 3}) {
        s.next();
        s.next();
        check(first.treasury.GetGoldBalance() == frozen && first.techs.overflow_q8 == science,
              "tax and research precede restoration");
        if (i < 3) check(p.current == -1 && faith(first) == frozen_faith && first.culture.overflow_q8 == culture &&
                         a.GetPointsEarned() == earned + 768, "suspended faith, culture and influence");
    }
    check(p.current == 0 && p.anarchy_end == -1 && p.adopted == start + 3 && a.GetPointsEarned() == earned + 1024 &&
          first.culture.overflow_q8 > culture && faith(first) > frozen_faith && q.current == 1,
          "culture restores Chiefdom before faith and influence");
    s.next();
    s.next();
    check(first.treasury.GetGoldBalance() > frozen && first.techs.overflow_q8 > science, "income resumes");
}

} // namespace

int main(int argc, char** argv) {
    try {
        definitions();
        hotseat(argc > 1 ? argv[1] : "");
        if (argc > 1) std::cout << "Matched 24 city changes, 10 slots, 4 influence rates and unchanged RNG\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
