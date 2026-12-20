#include "DiplomaticSubjects.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameEffects/Effects/Visibility.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {
using namespace Simulation;
using namespace Simulation::Visibility;
namespace init = Simulation::Initialization;
using enum State;

void check(bool success, const char* message) {
    if (!success) throw std::runtime_error(message);
}

enum class Event { begin, resource, full, detection, view, end };
using enum Event;
struct Action {
    Event kind;
    Id plot = -1;
    State state = unknown;
    bool first = false;
    bool operator==(const Action&) const = default;
};

struct Fixture : init::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_random;
    Simulation::Map::LiveCityMap grid{4, 3, true, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &grid};
    GameCore::Map::Player::Visibility::Manager manager{game};
    GameCore::Game::DiplomaticRelations relations{8};
    std::vector<Action> log;
    std::vector<std::pair<Id, Id>> rechecks;

    Fixture() {
        game.allocation = {7, 2, 5};
        game.lists.alive = {7, 2};
        game.lists.ever_alive = game.allocation;
        game.local_observer = 7;
        game.visibility = &manager;
        manager.Initialize(4, 3, true, false);
        relations.effects.visibility = [&](Id a, Id b, bool add) {
            if (add) manager.AddOutgoingVisibility(a, b);
            else manager.RemoveOutgoingVisibility(a, b);
        };
    }

    void record() {
        manager.effects.report_block = [&](Index event, bool opening) {
            check(event == 0x5a9a0329, "sharing report type");
            log.push_back({opening ? begin : end});
        };
        manager.effects.update_revealed_at = [&](const GameCore::Map::IInstance::Plot* plot, Id player) {
            check(player == 7 && plot == grid.GetPlot(plot->index), "resource uses live plot and recipient");
            const auto& to = manager.GetVisibility(player);
            check(to.IsRevealed(plot->index), "discovery precedes resource");
            log.push_back({resource, plot->index, to.GetRevealedState(plot->index)});
        };
        manager.effects.propagate = [&](Id player, Id plot, State state, Index mask, bool first, Id origin,
                                        Id range, GameCore::Player::ComponentID source) {
            check(player == 7 && origin == -1 && range == 0 && source == no_source, "sharing observer defaults");
            check(mask == 0x80 || mask == 0xff, "sharing masks");
            log.push_back({mask == 0xff ? full : detection, plot, state, first});
        };
        manager.effects.view_plot_contents = [&](Id player, Id plot, Id origin, bool first, State state,
                                                GameCore::Player::ComponentID source) {
            check(player == 7 && origin == -1 && source == no_source, "visitor defaults");
            log.push_back({view, plot, state, first});
        };
    }

    void Run(init::Step step, Id a, Id b) override {
        if (step == init::Step::permanent_alliance) relations.SetPermanentAlliance(a, b, game.GetCurrentGameTurn());
        else if (step == init::Step::recheck_visibility) rechecks.emplace_back(a, b);
        else throw std::logic_error("unexpected setup step");
    }
    bool AIActive() const override { return false; }
    Index ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 7; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Index) override { throw std::logic_error("unexpected setup error"); }
};

void grants() {
    Fixture f;
    auto& m = f.manager;
    const auto hidden = m.GetHiddenVisibilityLayerID(0);
    auto& from = m.EditVisibility(2);
    auto& to = m.EditVisibility(7);
    m.ChangeVisibilityCount(2, 0, 3, 0);
    m.ChangeVisibilityCount(2, 1, 0);
    from.EditLayer(own, hidden).SetCount(1, 2);
    m.ChangeVisibilityCount(2, 2, 1, 0);
    m.ChangeVisibilityCount(7, 2, 1, 0);
    m.ChangeVisibilityCount(2, 3, 2, 0);
    m.ChangeVisibilityCount(7, 3, 0);
    m.ChangeVisibilityCount(2, 4, 1, 0);
    m.ChangeVisibilityCount(7, 4, 1);
    from.SetGroupVisibilityCount(combined, 5, 4); // Already shared from elsewhere.
    from.SetGroupVisibilityCount(own, 6, -1);
    from.EditLayer(own, hidden).SetCount(6, -1);
    m.SetRevealedRouteType(2, 0, 14);
    f.record();
    const auto update = m.effects.update_revealed_at;
    m.effects.update_revealed_at = [&](const GameCore::Map::IInstance::Plot* plot, Id player) {
        if (plot->index == 0)
            check(to.GetVisibilityCount(0) == 3 && !to.GetVisibilityCount(0, hidden),
                  "resource update occurs between ordinary sight and detection");
        update(plot, player);
    };
    check(!m.AddOutgoingVisibility(2, 7) && from.HasOutgoingVisibilityTo(7), "first grant returns false");
    check(f.log == std::vector<Action>{
        {begin}, {resource, 0, visible}, {full, 0, visible, true}, {view, 0, visible, true},
        {resource, 1, revealed}, {detection, 1, revealed}, {full, 1, revealed}, {view, 1, unknown, true},
        {full, 3, visible}, {view, 3, visible}, {detection, 4, visible},
        {resource, 5, revealed}, {full, 5, revealed}, {view, 5, unknown, true}, {end}},
        "increasing plot order, resource and visitor states, detection before discovery-only refresh");
    check(to.GetVisibilityCount(0) == 3 && !to.GetGroupVisibilityCount(own, 0) &&
          to.GetVisibilityCount(0, hidden) == 3 && to.GetVisibilityCount(2, hidden) == 2 &&
          to.GetVisibilityCount(2) == 2 && to.GetRevealedState(5) == revealed &&
          to.GetVisibilityCount(6) == 0 && to.GetVisibilityCount(6, hidden) == 0 &&
          m.GetRevealedRouteType(7, 0) == -1, "only positive own counts transfer, content stays local");

    f.log.clear();
    check(!m.AddOutgoingVisibility(2, 7) && m.GetOutgoingVisibility(2).back().uCount == 2 &&
          to.GetVisibilityCount(0) == 3 && f.log.empty(), "duplicate only increases references");
    check(!m.RemoveOutgoingVisibility(2, 7) && to.GetVisibilityCount(0) == 3 && f.log.empty(),
          "intermediate withdrawal");
    to.SetGroupVisibilityCount(combined, 0, 1);
    to.EditLayer(combined, hidden).SetCount(0, 1);
    check(!m.RemoveOutgoingVisibility(2, 7) && !from.HasOutgoingVisibilityTo(7), "withdraw last grant");
    check(f.log == std::vector<Action>{{begin}, {full, 0, revealed}, {detection, 1, revealed},
          {detection, 2, visible}, {full, 3, revealed}, {detection, 4, visible}, {end}},
          "withdrawal detection refresh includes remaining detection");
    check(!to.GetVisibilityCount(0) && !to.GetVisibilityCount(0, hidden) && to.GetVisibilityCount(2) == 1 &&
          to.GetVisibilityCount(2, hidden) == 1 && to.GetNumRevealedHexes() == 6, "clamp and preserve memory");
    f.log.clear();
    check(!m.RemoveOutgoingVisibility(2, 7) && f.log.empty(), "missing reference");
}

void blockers() {
    Fixture f;
    auto& m = f.manager;
    const auto hidden = m.GetHiddenVisibilityLayerID(0);
    auto& to = m.EditVisibility(7);
    m.ChangeVisibilityCount(2, 0, 2, 0);
    m.ChangeVisibilityCount(2, 1, 1);
    m.ChangeVisibilityCount(7, 1, 1);
    m.AddOutgoingVisibility(2, 7);
    f.record();
    check(!m.AddOutgoingVisibilityBlocker(2, 7) && to.GetRevealedState(0u) == revealed &&
          to.GetVisibilityCount(0, hidden) == 2 && to.GetVisibilityCount(1) == 1 &&
          f.log == std::vector<Action>{{full, 0, revealed}}, "blocker withdraws regular sight only");
    f.log.clear();
    const auto& blockers = m.GetOutgoingVisibilityBlockers(2);
    check(!m.AddOutgoingVisibilityBlocker(2, 7) && blockers.size() == 1 && blockers[0].ePlayer == GameCore::PlayerTypes{7} &&
          blockers[0].uCount == 2 && &blockers == &m.GetVisibility(2).GetOutgoingVisibilityBlockers(),
          "live blocker references");
    m.effects = {};
    m.ChangeVisibilityCount(2, 0, 3, 0);
    m.ChangeVisibilityCount(2, 2, 0);
    m.ChangeVisibilityCount(2, 3, 1, 0);
    f.record();
    check(!m.RemoveOutgoingVisibilityBlocker(2, 7) && blockers[0].uCount == 1 &&
          !to.IsVisible(0u) && !to.IsRevealed(2u) && f.log.empty(), "intermediate unblock");
    check(!m.RemoveOutgoingVisibilityBlocker(2, 7) && blockers.empty() &&
          to.GetVisibilityCount(0) == 5 && to.GetVisibilityCount(0, hidden) == 2 &&
          to.GetVisibilityCount(1) == 2 && !to.GetVisibilityCount(3, hidden), "unblock uses current own sight");
    check(f.log == std::vector<Action>{{full, 0, visible}, {view, 0, visible},
          {resource, 2, revealed}, {full, 2, revealed}, {view, 2, revealed, true},
          {resource, 3, visible}, {full, 3, visible, true}, {view, 3, visible, true}},
          "unblock visitor gets actual discovery state, no reporting block");

    f.log.clear();
    m.AddOutgoingVisibilityBlocker(2, 7);
    f.log.clear();
    m.RemoveOutgoingVisibility(2, 7);
    m.AddOutgoingVisibility(2, 7);
    m.RemoveOutgoingVisibility(2, 7);
    m.RemoveOutgoingVisibilityBlocker(2, 7);
    m.AddOutgoingVisibilityBlocker(2, 7);
    m.RemoveOutgoingVisibilityBlocker(2, 7);
    check(f.log.empty() && !to.IsVisible(0u) && to.GetVisibilityCount(0, hidden) == 2,
          "blocked grants and unrelated blockers only edit references");
}

void edges() {
    Fixture f;
    auto& m = f.manager;
    f.record();
    for (const auto mutate : {&GameCore::Map::Player::Visibility::Manager::AddOutgoingVisibility, &GameCore::Map::Player::Visibility::Manager::RemoveOutgoingVisibility,
                              &GameCore::Map::Player::Visibility::Manager::AddOutgoingVisibilityBlocker, &GameCore::Map::Player::Visibility::Manager::RemoveOutgoingVisibilityBlocker}) {
        for (Id bad : {-1, 6, 64, 1000})
            check(!(m.*mutate)(bad, 7) && !(m.*mutate)(2, bad) &&
                  m.GetOutgoingVisibilityBlockers(bad).empty(), "reject invalid source or recipient");
    }
    check(m.GetOutgoingVisibility(2).size() == 1 && m.GetOutgoingVisibilityBlockers(2).empty() &&
          f.log.empty(), "rejection preserves state");
    auto& from = m.EditVisibility(2);
    auto& to = m.EditVisibility(7);
    from.SetGroupVisibilityCount(own, 0, 1);
    to.SetGroupVisibilityCount(combined, 0, 32767);
    from.SetGroupVisibilityCount(own, 1, 3);
    from.SetGroupVisibilityCount(combined, 1, 3);
    f.game.visibility_disabled = true;
    m.AddOutgoingVisibility(2, 7);
    check(to.GetVisibilityCount(0) == -32768 && f.log == std::vector<Action>{
          {begin}, {resource, 1, visible}, {view, 1, visible, true}, {end}},
          "compare before narrowing, disabled messages leave discovery active");
    f.game.visibility_disabled = false;
    f.game.local_observer = 2;
    f.log.clear();
    m.RemoveOutgoingVisibility(2, 7);
    check(f.log == std::vector<Action>{{begin}, {end}} && !to.GetVisibilityCount(0),
          "remote recipient skips observer message");
    m.effects = {};
    m.AddOutgoingVisibilityBlocker(2, 2);
    check(!from.GetVisibilityCount(1) && from.GetGroupVisibilityCount(own, 1) == 3 &&
          !from.HasOutgoingVisibilityBlocker(2), "self blocker withdraws once, future checks ignore self");
    m.RemoveOutgoingVisibilityBlocker(2, 2);
    check(from.GetVisibilityCount(1) == 3, "self blocker restores own amount to combined");
}

void recalculate() {
    Fixture f;
    auto& m = f.manager;
    const auto hidden = m.GetHiddenVisibilityLayerID(0);
    auto& from = m.EditVisibility(5);
    auto& to = m.EditVisibility(7);
    auto& blocked = m.EditVisibility(2);
    from.AddOutgoingVisibility(7);
    from.AddOutgoingVisibility(7);
    from.AddOutgoingVisibility(2);
    from.AddOutgoingVisibilityBlocker(2);
    from.SetGroupVisibilityCount(own, 0, 3);
    from.EditLayer(own, hidden).SetCount(0, 2);
    from.SetGroupVisibilityCount(own, 1, -1);
    from.EditLayer(own, hidden).SetCount(1, -2);
    to.SetGroupVisibilityCount(own, 0, 1);
    to.SetGroupVisibilityCount(combined, 0, 5);
    to.EditLayer(combined, hidden).SetCount(0, 80);
    to.EditLayer(own, hidden).SetCount(0, 4);
    blocked.EditLayer(combined, hidden).SetCount(0, 17);
    to.SetGroupVisibilityCount(combined, 1, -32768);
    f.game.lists.ever_alive.push_back(-1);
    f.record();
    m.RecalculateOutgoingVisibility();
    check(to.GetVisibilityCount(0) == 9 && to.GetVisibilityCount(0, hidden) == 6 &&
          !blocked.GetVisibilityCount(0) && !blocked.GetVisibilityCount(0, hidden) &&
          from.GetVisibilityCount(0) == 3 && from.GetVisibilityCount(0, hidden) == 2 &&
          to.GetVisibilityCount(1) == 32767 && to.GetVisibilityCount(1, hidden) == -2,
          "all ever alive, count once per unblocked entry, wrap signed counts");
    m.RecalculateOutgoingVisibility();
    check(to.GetVisibilityCount(0) == 13 && to.GetVisibilityCount(0, hidden) == 6 &&
          !to.IsRevealed(0u) && f.log.empty(), "only detection resets, no discovery or events");
}

void layers() {
    Fixture f;
    auto& m = f.manager;
    auto& v = m.EditVisibility(2);
    check(v.GetLayerCount() == 5 && v.GetLayerIndexID(0) == sight &&
          v.GetLayerIndexID(4) == m.GetHiddenVisibilityLayerID(0) && v.GetLayerIndexID(5) == UINT32_MAX,
          "own layer directory");
    v.AddLayer(combined, 71);
    check(v.GetLayerCount() == 6 && v.GetLayerIndexID(5) == 71 && m.GetLayerCount() == 5 &&
          m.GetLayerIndexID(5) == UINT32_MAX, "manager uses observer directory");
    m.EditVisibility(1000).AddLayer(own, 21);
    check(m.GetLayerCount() == 6 && m.GetLayerIndexID(5) == 21, "live observer layer change");
}

void recipients() {
    Fixture f;
    auto& m = f.manager;
    constexpr Index minor = 0xc2577075;
    f.config.slots[5].SetAsHuman();
    f.config.slots[7].SetAsHuman();
    f.config.slots[2].SetAsAI();
    f.config.slots[2].level = init::barbarian;
    f.config.slots[7].level = minor;
    m.ChangeVisibilityCount(5, 6, 1);
    m.ChangeVisibilityCount(2, 6, 1);
    check(!m.IsVisibleToAnyHuman(6) && !m.IsVisibleToAnyHuman(2, 1) && !m.IsVisibleToAnyHuman({2, 1}) &&
          !m.IsVisibleToPlayerOfCivLevel(6, init::major) && !m.IsVisibleToPlayerOfCivLevel(6, minor) &&
          m.IsVisibleToPlayerOfCivLevel(6, init::free_cities), "alive humans only, unfiltered levels");
    Simulation::Movement::Unit movement;
    Combat::MeleeUnit health;
    SkipTurn::Operations ops;
    TurnUnit unit{movement, health, ops};
    unit.location = {2, 1};
    movement.owner = 2;
    m.effects.team_visibility = [](const TurnUnit&) { return false; };
    check(!m.IsVisibleToNonOwner(&unit), "exclude owner and dead viewers");
    m.AddOutgoingVisibility(2, 7);
    check(m.IsVisibleToAnyHuman(6) && m.IsVisibleToAnyHuman(2, 1) && m.IsVisibleToAnyHuman({-2, 2}) &&
          m.IsVisibleToPlayerOfCivLevel(6, minor) && !m.IsVisibleToPlayerOfCivLevel(6, init::major) &&
          m.IsVisibleToNonOwner(&unit), "shared sight reaches humans and minor civilizations");
    movement.hidden_visibility = true;
    check(!m.IsVisibleToNonOwner(&unit), "foreign detection required");
    m.ChangeVisibilityCount(2, 6, 1, 0);
    f.config.slots[7].level = init::free_cities;
    check(m.IsVisibleToNonOwner(&unit) && m.IsVisibleToPlayerOfCivLevel(6, init::major),
          "shared detection, free cities pass major filter");
    m.effects.team_visibility = [](const TurnUnit&) { return true; };
    check(!m.IsVisibleToNonOwner(&unit), "unit definition still restricts visibility");
}

void alliance_effects() {
    Fixture f;
    auto& m = f.manager;
    m.ChangeVisibilityCount(2, 0, 1);
    m.ChangeVisibilityCount(7, 1, 1);
    Test::PlayerAmountFixture live;
    Test::DefinitionContext context{f.game};
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, f.relations, sessions, 4};
    Deals::Context deals;
    Diplomacy::WarContext wars{deals};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState state{contacts, proposals};
    f.game.player_lifecycle.diplomacy = &state;
    for (int id : {2, 7}) {
        f.processor.players[id].valid = true;
        f.game.players[id].id = f.game.player_to_index[id] = f.game.player_to_id[id] = id;
    }
    auto pair = std::make_shared<Test::AllianceSubject>(42, Modifiers::Collections::AllianceReference{2, 7, 0});
    const auto count = live.owner.use_count();
    auto effect = Test::CreateAmount<GameEffects::Effects::AllianceGrantSharedVis>(live, nullptr);
    check(live.owner.use_count() == count + 1, "retain modifier owner");
    check(effect->Initialize({live.effects, live.ref, {}}) && live.owner.use_count() == count, "release previous owner");
    f.relations.SetAlliesShareVisFlag(false);
    check(effect->Apply(pair, 0) && !m.GetVisibility(7).IsVisible(0u), "disabled grant succeeds");
    std::vector<Id> order;
    m.effects.view_plot_contents = [&](Id player, Id, Id, bool, State, GameCore::Player::ComponentID) {
        order.push_back(player);
    };
    f.relations.SetAlliesShareVisFlag(true);
    check(effect->Apply(pair, 0) && order == std::vector<Id>{7, 2}, "grant both ways in argument order");
    f.relations.SetAlliesShareVisFlag(false);
    check(effect->Remove(pair, 0) && m.GetVisibility(2).IsVisible(1u), "check flag again on removal");

    GameCore::Player::Diplomacy a, b;
    a.player = 2;
    b.player = 7;
    f.relations.players[2] = &a;
    f.relations.players[7] = &b;
    live.upkeep.diplomacy = &a;
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>(
        live, live.recipient, "ShareVis", false, [&] { return a.IsAlliancesProvideSharedVis(); });
    auto all = Test::CreateAmount<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>(live, nullptr);
    check(all->Remove(live.recipient, 0) && a.shared_visibility, "missing ShareVis removes to true");
    live.upkeep.diplomacy = &b;
    live.definition->arguments = {{"ShareVis", "true"}};
    check(all->Initialize(live.params) && all->Apply(live.recipient, 0) && b.shared_visibility, "enable alliance sight");
    f.relations.SetIsAllied(2, 7, 0, 1);
    check(m.GetOutgoingVisibility(2).back().uCount == 2 && m.GetVisibility(7).GetVisibilityCount(0) == 1,
          "player alliance grant and pair modifier stack without duplicating sight");
    f.relations.SetAlliesShareVisFlag(true);
    check(effect->Remove(pair, 0) && m.GetOutgoingVisibility(7).back().uCount == 1 &&
          m.GetVisibility(2).IsVisible(1u), "pair removal preserves alliance grant");
    f.relations.SetIsAllied(2, 7, -1, 2);
    check(!m.GetVisibility(2).IsVisible(1u) && !m.GetVisibility(7).IsVisible(0u) &&
          all->Remove(live.recipient, 0) && !b.shared_visibility, "ending alliance withdraws remaining references");
}

void teams() {
    Fixture f;
    auto& m = f.manager;
    for (Id id : f.game.allocation) f.config.slots[id].team = 3;
    m.ChangeVisibilityCount(2, 1, 2, 0);
    m.ChangeVisibilityCount(7, 2, 1);
    f.game.InitializeTeams();
    check(f.relations.IsPermanentlyAllied(2, 7) && !m.GetVisibility(7).IsVisible(1u) &&
          !m.GetVisibility(2).IsVisible(2u), "permanent alliance honors sharing option");
    f.relations.allies_share_visibility = true;
    f.rechecks.clear();
    f.game.InitializeTeams();
    check(m.GetOutgoingVisibility(2).size() == 2 && m.GetOutgoingVisibility(2)[1].uCount == 2 &&
          m.GetOutgoingVisibility(7).size() == 2 && m.GetOutgoingVisibility(7)[1].uCount == 2 &&
          m.GetOutgoingVisibility(5).size() == 1 && m.GetVisibility(7).GetVisibilityCount(1) == 2 &&
          m.GetVisibility(2).GetVisibilityCount(2) == 1 &&
          f.rechecks == std::vector<std::pair<Id, Id>>{{2, 7}, {7, 2}},
          "both permanent alliance calls issue reciprocal grants once, only living team members");
    m.ChangeVisibilityCount(2, 1, 1, 0);
    check(m.GetVisibility(7).GetVisibilityCount(1) == 3 &&
          m.GetVisibility(7).GetVisibilityCount(1, m.GetHiddenVisibilityLayerID(0)) == 3 &&
          !f.gameplay.GetCallCount() && !f.map_random.GetCallCount(), "future deltas apply once without random draws");
}
} // namespace

int main() {
    try {
        grants();
        blockers();
        edges();
        recalculate();
        layers();
        recipients();
        teams();
        alliance_effects();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
