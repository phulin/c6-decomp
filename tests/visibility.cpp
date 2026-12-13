#include "c6/visibility.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {
using namespace c6;
using namespace c6::visibility;
namespace init = c6::initialization;

void check(bool success, const char* message) {
    if (!success) throw std::runtime_error(message);
}

struct Fixture : init::Effects {
    init::Configuration config;
    Processor processor;
    Random gameplay, map_random;
    Map grid{5, 4, true, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &grid};
    Manager manager{game};

    Fixture() {
        game.allocation = {7, 2, 63};
        game.lists.alive = {7, 2};
        game.lists.ever_alive = {7, 2, 63};
        game.local_observer = 7;
        manager.Initialize(5, 4, true, false);
    }

    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Index ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 7; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Index) override { throw std::logic_error("Unexpected setup error"); }
};

void layer_storage() {
    Instance::Layer layer{99, 3};
    check(!layer.IsInitialized() && layer.GetIndex() == 3 && layer.GetSize() == 0, "empty layer");
    layer.Clear(-1);
    layer.Initialize(8, 4);
    check(layer.IsInitialized() && layer.GetSize() == 8 && !layer.GetCount(7), "zero fill");
    layer.Clear(-1);
    check(layer.GetCount(0) == -1 && layer.GetCount(7) == -1 && layer.GetCount(8) == 0, "read bounds");
    layer.SetCount(5, 65537);
    layer.Initialize(8, 2);
    check(*layer.GetEntry(5) == 1 && layer.width == 2, "same size preserves data");
    check(layer.ChangeCount(5, 32767) == -32768 && layer.ChangeCount(5, -1) == 32767, "low word addition");
    layer.Initialize(6, 3);
    check(layer.GetCount(5) == 0 && layer.GetSize() == 6, "resize reallocates");
    auto* entry = layer.GetEntry(2);
    *entry = -7;
    Instance::Layer moved{10, 2};
    moved.MoveCopy(std::move(layer));
    check(moved.id == 99 && moved.index == 3 && moved.width == 3 && moved.GetEntry(2) == entry &&
          moved.GetCount(2) == -7 && !layer.IsInitialized() && !layer.GetSize() &&
          layer.id == 99 && layer.index == 3 && layer.width == 3, "move transfers only storage ownership");
    Instance::Layer again{std::move(moved)};
    check(again.GetEntry(2) == entry && !moved.IsInitialized() && moved.width == 3,
          "layer relocation preserves count addresses");
    layer.Initialize(6, 3);
    check(!layer.GetCount(2) && again.GetCount(2) == -7, "moved source can allocate independently");
    layer.Destroy();
    check(!layer.IsInitialized() && layer.GetCount(1) == 0, "destroy clears storage");
}

void layers() {
    Instance v;
    check(v.Initialize(nullptr, 7, 5, 4, true, false), "initial allocation");
    v.InitializeVisibilityLayer();
    check(v.GetLayerIDIndex(sight) == 0 && v.GetLayerIDIndex(17) == UINT32_MAX, "sight layer");
    v.AddLayer(own, 17).SetCount(8, 2);
    const auto& read = std::as_const(v);
    check(v.FindLayer(own, 17) == read.GetLayerIndex(own, 1) &&
          !read.FindLayer(combined, 17)->IsInitialized(), "aligned slots with sparse storage");
    check(!v.FindLayer(own, 19) && !read.FindLayer(combined, 19) && !read.GetLayerIndex(own, 2),
          "absent layer");
    check(v.GetVisibilityCount(8, 17) == 2 && !v.IsLayerVisible(8, 17) &&
          v.IsGroupLayerVisible(own, 8, 17) && !v.IsGroupLayerVisible(own, 8, 19),
          "count can fall back to own, visibility checks just one group");
    v.EditLayer(combined, 17);
    check(v.GetVisibilityCount(8, 17) == 0 && v.GetVisibilityCount(8, 19) == 0, "initialized zero wins");
    check(!v.EditLayerEntry(own, 8, 19) && v.ChangeGroupVisibilityCount(own, 8, 1, 19) == 0,
          "missing layer edits");
    *v.EditLayerEntry(combined, 8, 17) = -1;
    check(v.ChangeGroupVisibilityCount(combined, 8, 3, 17) == 2 &&
          v.IsLayerVisible({3, 1}, 17) && v.IsLayerVisible(3, 1, 17), "layer coordinates");
    for (Index i = 30; i < 50; ++i) v.AddLayer(own, i);
    v.SetGroupVisibilityCount(own, 8, 4);
    check(v.ChangeGroupVisibilityCount(combined, 8, 2) == 2 &&
          v.GetGroupVisibilityCount(own, 8) == 4, "sight survives layer array growth");
    check(!v.Initialize(nullptr, 7, 4, 5, true, false) && v.GetVisibilityCount({3, 1}) == 2,
          "same area and wrapping skip reinitialization");
    v.SetGroupRevealed(own, 8, true);
    check(v.Initialize(nullptr, 2, 5, 4, true, false) && !v.IsRevealed(8) && v.GetVisibilityCount(8) == 2,
          "same size reuses layer counts but clears discovery");
    v.Destroy();
    check(!v.IsValid(0u) && !v.FindLayer(own, sight), "instance releases layers");
}

void setup() {
    Fixture f;
    auto& m = f.manager;
    Manager late{f.game};
    late.InitializePlayer(7);
    check(!late.IsValid(7), "uninitialized manager");
    f.game.DisableVisibilityUpdateMessages(true);
    late.Initialize(5, 4, true, false);
    check(!late.AreVisibilityUpdateMessagesDisabled() && late.GetPlayerCount() == 3, "initialize manager");
    check(m.IsValid(63) && !m.IsValid(-1) && !m.IsValid(64) && !m.IsValid(1000) && !m.IsValid(3),
          "allocation and player range");
    auto& v = m.EditVisibility(2);
    check(&v == &m.GetVisibility(2) && v.GetPlayerID() == 2 && v.GetVisibilityCount(0, 0xd180288f) == -1,
          "nonidentity slot mapping and initial content");
    check(m.GetVisibility(-1).GetPlayerID() == -1 && !m.GetVisibility(3).IsVisible(1u) &&
          m.GetVisibility(1000).IsVisible(19) && m.EditVisibility(1000).GetNumRevealedHexes() == 20,
          "empty and all visibility");
    m.EditVisibility(1000).SetGroupRevealed(own, 1, false);
    m.InitializeCachedValues();
    check(m.GetVisibility(1000).IsRevealed(1) && m.GetHiddenVisibilityLayerID(0) == 0xc1f3bebd,
          "cached views rebuilt and stealth hash");
    v.SetGroupVisibilityCount(combined, 5, 2);
    m.InitializePlayer(2);
    m.InitializePlayer(1);
    check(v.GetVisibilityCount(5) == 2 && !m.IsValid(1), "duplicate and absent slots");
    f.game.allocation.push_back(1);
    f.game.lists.ever_alive.push_back(1);
    m.InitializePlayer(1);
    check(m.GetPlayerCount() == 4 && m.GetVisibility(1).GetPlayerID() == 1, "late player");
    check(m.IsVisibleToAnyPlayer(5) && m.IsVisibleToAnyPlayer(0, 1), "any alive player");
    f.game.lists.alive = {7};
    check(!m.IsVisibleToAnyPlayer(5), "removed player excluded");
}

void indexed_views() {
    Instance empty;
    check(empty.GetPlayerID() == -1 && !empty.IsValid(0u) && !empty.GetLayerCount() &&
          !empty.GetNumRevealedHexes() && empty.GetOutgoingVisibility().empty() &&
          empty.GetOutgoingVisibilityBlockers().empty(), "unbound visibility state");
    Fixture f;
    Manager m{f.game};
    check(!m.InitializeIndex(1, 2), "uninitialized manager rejects indexed allocation");
    m.Initialize(5, 4, true, false);
    check(!m.InitializeIndex(-1, 2) && m.GetVisibilityByIndex(1).GetPlayerID() == 2,
          "negative index leaves allocation intact");
    auto& v = m.EditVisibilityByIndex(1);
    check(&m.GetVisibility(2) == &v && &m.GetVisibilityByIndex(1) == &v &&
          &v.EditGroupLayerArray(own).front() == v.FindLayer(own, sight) &&
          &v.EditGroupLayerArray(combined).front() == v.FindLayer(combined, sight) &&
          &v.EditGroupLayerArray(Group(7)) == &v.EditGroupLayerArray(combined),
          "indexed lookups and nonzero group selection");
    v.SetGroupRevealed(own, 8, true);
    check(m.InitializeIndex(1, 2) && !m.GetVisibility(2).IsRevealed(8) &&
          m.GetVisibility(2).GetLayerCount() == 1 && m.GetPlayerCount() == 3,
          "indexed initialization replaces the view with sight only");
    check(m.InitializeIndex(8, 41) && m.GetVisibilityByIndex(8).GetPlayerID() == 41 &&
          m.GetVisibilityByIndex(8).IsValid(19u) && !m.GetVisibilityByIndex(8).IsValid(20u) &&
          m.GetVisibilityByIndex(0).GetPlayerID() == 7, "sparse growth with manager dimensions");
}

void validate_contents() {
    test::ConstructionFixture world;
    world.defs.resources.resize(2);
    world.defs.resources[1].hash = 0xfffffffe;
    world.defs.improvements.resize(1);
    world.defs.improvements[0].hash = 7;
    Instance empty;
    empty.Validate(world.builder);
    check(!empty.GetLayerCount(), "validation never creates missing layers");
    Fixture f;
    auto& m = f.manager;
    auto& view = m.EditVisibility(7);
    m.SetRevealedResourceType(7, 0, 3);
    m.SetRevealedResourceType(7, 1, 1);
    m.SetRevealedResourceType(7, 2, -2);
    m.SetRevealedImprovementType(7, 0, 0);
    m.SetRevealedImprovementType(7, 1, 7);
    m.SetRevealedImprovementType(7, 19, 1);
    m.SetRevealedRouteType(7, 1, 11);
    view.AddLayer(combined, 0xd180288f).SetCount(0, 3);
    view.Validate(world.builder);
    check(m.GetRevealedResourceType(7, 0) == -1 && m.GetRevealedResourceType(7, 1) == 1 &&
          m.GetRevealedResourceType(7, 2) == -2 && m.GetRevealedResourceType(7, 3) == -1 &&
          m.GetRevealedImprovementType(7, 0) == 0 && m.GetRevealedImprovementType(7, 1) == -1 &&
          m.GetRevealedImprovementType(7, 19) == -1 && m.GetRevealedRouteType(7, 1) == 11 &&
          view.FindLayer(combined, 0xd180288f)->GetCount(0) == 3, "only invalid own content cleared");
}

void contents() {
    Fixture f;
    auto& m = f.manager;
    auto& view = m.EditVisibility(7);
    check(view.EditLayerIndex(own, 1)->id == 0xf7a356cf && !view.EditLayerIndex(own, 9) &&
          !view.EditLayerIndexEntry(combined, 0, 9), "content layer indices");
    check(m.GetRevealedImprovementType(7, 0) == -1 && m.GetRevealedRouteType(-1, 0) == -1 &&
          m.GetRevealedResourceType(7, 20) == 0, "missing layer and out of range plot differ");
    check(m.SetRevealedImprovementType(7, 0, 5) && m.SetRevealedResourceType(7, 0, 65534) &&
          m.SetRevealedRouteType(7, 0, 11) && !m.SetRevealedRouteType(7, 0, 11),
          "persistent content writes");
    check(m.GetRevealedImprovementType(7, 0) == 5 && m.GetRevealedResourceType(7, 0) == -2 &&
          *view.EditLayerIndexEntry(own, 0, 3) == 11 && m.GetRevealedRouteType(7, 0) == 11 &&
          m.GetRevealedRouteType(2, 0) == -1 && !view.IsRevealed(0), "independent content memories");
}

void plot_queries() {
    Fixture f;
    auto& m = f.manager;
    auto& v = m.EditVisibility(7);
    check(v.IsValid(19u) && !v.IsValid(20u) && v.IsValid({-1, 1}) && v.IsValid(5, 0) &&
          !v.IsValid(-1, 0), "linearized validity");
    check(v.GetRevealedState(5u) == State::unknown && v.GetNumRevealedHexes() == 0, "unseen");
    v.SetGroupRevealed(own, 5, true);
    check(&v.GetGroupRevealedStateArray(own) == &v.GetGroupRevealedStateArray(combined) &&
          v.IsRevealedToGroup(combined, 5) && v.IsRevealed(5) && v.IsRevealed({0, 1}) &&
          v.IsRevealed(5, 0) && v.GetRevealedState({0, 1}) == State::revealed, "shared reveal byte");
    check(!m.SetGroupRevealed(combined, 7, 5, true) && m.SetGroupRevealed(own, 7, 4, true),
          "manager detects actual changes");
    check(v.GetNumRevealedHexes() == 2 && v.GetNumRevealedHexes() == 2, "lazy count");
    check(v.GetAdjacentRevealedCount(0, 0) == 2 && v.GetAdjacentNonRevealedCount(0, 0) == 2 &&
          v.GetAdjacentNonRevealedCount({0, 0}) == 2, "seam adjacency excludes off-map neighbors");
    v.SetGroupVisibilityCount(own, 5, 1);
    check(!v.IsVisible(5u), "own count alone");
    v.SetGroupVisibilityCount(combined, 5, 2);
    check(v.IsVisible(5u) && v.IsVisible({0, 1}) && v.IsVisible(0, 1) && !v.IsVisible(20u) &&
          v.GetRevealedState(0, 1) == State::visible, "combined sight");
    Builder builder{m};
    builder.SetRevealed(7, 5, false);
    check(!v.IsRevealed(5) && v.GetNumRevealedHexes() == 1 && v.GetRevealedState(5u) == State::visible,
          "plot visibility takes precedence");
    builder.SetRevealed(8, 4, false);
    check(!builder.ChangeVisibilityCount(8, 4, 3) && builder.ChangeVisibilityCount(7, 5, -3) == -1 &&
          v.GetGroupVisibilityCount(own, 5) == -2 && !v.IsVisible(5u) && v.IsRevealed(4),
          "builder rejects absent player and preserves negative counts");
}

void unit_queries() {
    Fixture f;
    auto& m = f.manager;
    auto& v = m.EditVisibility(7);
    movement::Unit movement;
    combat::MeleeUnit health;
    skip_turn::Operations ops;
    TurnUnit unit{movement, health, ops};
    std::optional<bool> team = false;
    m.effects.team_visibility = [&](const TurnUnit&) { return team; };
    check(!v.IsVisible(nullptr) && !v.IsVisible(&unit) && v.GetRevealedState(nullptr) == State::unknown &&
          v.GetRevealedState(&unit) == State::unknown, "null and unplaced");
    movement.owner = 2;
    unit.location = {1, 1};
    v.SetGroupVisibilityCount(combined, 6, 1);
    check(v.IsVisible(&unit) && v.GetRevealedState(&unit) == State::unknown, "unit requires reveal first");
    v.SetGroupRevealed(own, 6, true);
    movement.hidden_visibility = true;
    check(!v.IsVisible(&unit) && v.GetRevealedState(&unit) == State::revealed, "undetected unit");
    check(m.ChangeGroupHiddenVisibilityCount(combined, 7, 6, 0, 1) &&
          v.GetRevealedState(&unit) == State::visible, "detected unit");
    team = true;
    check(!v.IsVisible(&unit), "team visibility requires owner ID");
    movement.owner = 7;
    m.ChangeGroupHiddenVisibilityCount(combined, 7, 6, 0, -3);
    check(v.IsVisible(&unit), "owner bypasses stealth");
    team.reset();
    check(!v.IsVisible(&unit), "missing definition");
    team = false;
    v.SetGroupVisibilityCount(combined, 6, 0);
    check(!v.IsVisible(&unit), "owner still needs plot sight");
}

void sharing() {
    Fixture f;
    auto& m = f.manager;
    auto& v = m.EditVisibility(7);
    auto& to = m.EditVisibility(2);
    const auto& list = v.GetOutgoingVisibility();
    check(&m.GetOutgoingVisibility(7) == &list && list.size() == 1 && list.front().player == 7 &&
          list.front().count == 1 && m.GetOutgoingVisibility(64).empty(), "initial recipients");
    check(!v.AddOutgoingVisibility(-1) && !v.HasOutgoingVisibilityTo(8) &&
          v.AddOutgoingVisibility(2) && !v.AddOutgoingVisibility(2) && list.back().count == 2 &&
          v.HasOutgoingVisibilityTo(2), "reference counted grants");
    check(!v.AddOutgoingVisibilityBlocker(9) && v.AddOutgoingVisibilityBlocker(7) &&
          !v.HasOutgoingVisibilityBlocker(7) && v.AddOutgoingVisibilityBlocker(2) &&
          !v.AddOutgoingVisibilityBlocker(2) && v.GetOutgoingVisibilityBlockers().back().count == 2 &&
          v.HasOutgoingVisibilityBlocker(2), "self ignores blocker");
    check(!v.RemoveOutgoingVisibilityBlocker(2) && m.ChangeVisibilityCount(7, 6, 1) == State::visible &&
          v.IsVisible(6) && !to.IsRevealed(6), "remaining blocker");
    check(v.RemoveOutgoingVisibilityBlocker(2) && !v.RemoveOutgoingVisibilityBlocker(2), "last blocker");
    f.game.local_observer = 2;
    std::vector<Id> visited;
    m.effects.view_plot_contents = [&](Id player, Id, Id, bool, State, NotificationTarget) {
        visited.push_back(player);
    };
    check(m.ChangeVisibilityCount(7, 6, 1, 0) == State::visible && visited == std::vector<Id>{2} &&
          to.GetVisibilityCount(6) == 1 && to.GetGroupVisibilityCount(own, 6) == 0 &&
          to.IsLayerVisible(6, m.GetHiddenVisibilityLayerID(0)) &&
          !to.IsGroupLayerVisible(own, 6, m.GetHiddenVisibilityLayerID(0)), "shared once per recipient");
    check(m.ChangeVisibilityCount(7, 8, 1) == State::visible && visited == std::vector<Id>{2, 7, 2},
          "insertion order");
    check(!v.RemoveOutgoingVisibility(2) && v.RemoveOutgoingVisibility(2) &&
          !v.RemoveOutgoingVisibility(2) && !v.HasOutgoingVisibilityTo(2), "last grant");
    check(v.RemoveOutgoingVisibility(7) && v.HasOutgoingVisibilityTo(7) &&
          m.ChangeVisibilityCount(7, 8, -1) == State::unknown && v.IsVisible(8),
          "empty outgoing list and self identity are distinct");
}

void transitions() {
    Fixture f;
    auto& m = f.manager;
    auto& v = m.EditVisibility(7);
    const NotificationTarget source{7, 4, 123};
    const auto stealth = m.GetHiddenVisibilityLayerID(0);
    std::string order;
    Id last_origin = -3, last_range = 0, view_origin = -3;
    bool first = false;
    State reported = State::unknown;
    Index mask = 0;
    m.effects.update_revealed_at = [&](const Map::Plot* plot, Id player) {
        check(player == 7 && plot == f.grid.GetPlot(8) && v.IsRevealed(8) && v.IsVisible(8),
              "resource update sees committed discovery and sight");
        order += 'R';
    };
    m.effects.propagate = [&](Id player, Id plot, State state, Index bits, bool initial,
                              Id origin, Id range, NotificationTarget unit) {
        check(player == 7 && plot == 8 && state == v.GetRevealedState(8) &&
              unit == (bits == 3 ? no_source : source), "observer arguments");
        order += 'P';
        reported = state;
        mask = bits;
        first = initial;
        last_origin = origin;
        last_range = range;
    };
    m.effects.view_plot_contents = [&](Id player, Id plot, Id origin, bool initial, State state,
                                      NotificationTarget unit) {
        check(player == 7 && plot == 8 && state == v.GetRevealedState(8) &&
              initial == first && unit == source, "view arguments");
        view_origin = origin;
        order += 'V';
    };
    auto change = [&](Id delta, Id type = -1, bool force = false, Id origin = -1) {
        order.clear();
        return m.ChangeVisibilityCount(7, 8, delta, type, true, force, origin, 4, source);
    };
    check(m.ChangeVisibilityCount(-1, 8, 1) == State::unknown && change(-4) == State::unknown &&
          !v.IsRevealed(8) && !v.GetGroupVisibilityCount(own, 8) && !v.GetVisibilityCount(8) &&
          order.empty(), "invalid player and underflow");
    check(change(0, -1, false, 12) == State::revealed && order == "PV" && first && mask == 255 &&
          last_origin == 12 && last_range == 4 && view_origin == -1 && !v.IsVisible(8),
          "zero delta permanent discovery");
    check(change(0) == State::unknown && order.empty(), "discovery is not repeated");
    check(change(1) == State::visible && order == "RPV" && !first && last_origin == 8 &&
          view_origin == 8 && reported == State::visible, "sight gained after discovery");
    check(change(1, -1, true) == State::unknown && order == "P" && mask == 128 &&
          v.IsLayerVisible(8, stealth) && v.IsGroupLayerVisible(own, 8, stealth),
          "hidden transition while visible");
    check(change(1, 0) == State::unknown && order.empty() && v.GetVisibilityCount(8, stealth) == 2,
          "hidden sight stacks silently");
    check(change(-2, 0) == State::unknown && order == "P" && !v.IsLayerVisible(8, stealth),
          "hidden loss only");
    check(change(-2) == State::revealed && order == "P" && mask == 255 && !first &&
          reported == State::revealed && !v.GetVisibilityCount(8), "loss preserves discovery");
    v.SetGroupRevealed(own, 8, false);
    check(change(1, 0, false, 3) == State::visible && order == "RPV" && first && view_origin == 3 &&
          last_range == 4, "initial sight");
    check(change(32767) == State::revealed && !v.GetVisibilityCount(8) &&
          !v.GetGroupVisibilityCount(own, 8), "negative low word clamped after addition");
    check(!m.ChangeGroupHiddenVisibilityCount(combined, 7, 8, 0, 32767) &&
          v.GetVisibilityCount(8, stealth) == -32768, "hidden compares positive sum before truncation");
    check(!m.ChangeGroupHiddenVisibilityCount(own, -1, 8, -1, 0), "zero delta skips lookup");
    order.clear();
    m.RefreshVisibility(7, 8, State::revealed, 3);
    check(order == "P" && last_origin == -1 && last_range == 1 && !first, "explicit refresh");
    f.game.DisableVisibilityUpdateMessages(true);
    m.RefreshVisibility(7, 8, State::revealed, 3);
    check(order == "P" && change(1) == State::visible && order == "RV", "disabled observer only");
    f.game.DisableVisibilityUpdateMessages(false);
    f.game.local_observer = 2;
    check(change(-1) == State::revealed && order.empty() && change(1) == State::visible && order == "RV",
          "nonlocal still views contents");
    check(f.gameplay.calls == 0 && f.map_random.calls == 0, "no random consumption");
}

void discovery() {
    Fixture f;
    auto& m = f.manager;
    auto& v = m.EditVisibility(7);
    std::vector<Id> seen;
    m.effects.propagate = [&](Id, Id plot, State state, Index mask, bool first,
                              Id origin, Id range, NotificationTarget source) {
        check(state == State::revealed && mask == 255 && first && origin == plot &&
              range == 1 && source == no_source, "radius arguments");
        seen.push_back(plot);
    };
    m.ChangeRadiusPlot(7, 0, nullptr);
    m.ChangeRadiusVisibilityCount(7, 0, -1, 1);
    m.ChangeRadiusVisibilityCount(7, 20, 1, 1);
    f.game.map = nullptr;
    m.ChangeRadiusVisibilityCount(7, 0, 1, 1);
    m.RevealAllPlots(7);
    check(v.GetNumRevealedHexes() == 0, "missing map, center or invalid radius");
    f.game.map = &f.grid;
    m.ChangeRadiusPlot(7, 0, f.grid.GetPlot(10));
    m.ChangeRadiusVisibilityCount(7, 0, 1, 0);
    check(seen == std::vector<Id>{10, 0, 5, 4, 1, 9} && !v.IsVisible(9), "wrapping radius order");
    m.RevealAllPlots(7);
    check(v.GetNumRevealedHexes() == 20 && seen.size() == 20 && seen[6] == 2 && seen.back() == 19 &&
          !v.IsVisible(19), "full discovery skips prior reveals in dense plot order");
    m.effects.propagate = {};
    m.ChangeRadiusVisibilityCount(7, 2, 0, 2);
    check(v.GetVisibilityCount(2) == 2 && !v.IsVisible(1), "radius zero visits only center");
}
} // namespace

int main() {
    try {
        layer_storage();
        layers();
        setup();
        indexed_views();
        validate_contents();
        contents();
        plot_queries();
        unit_queries();
        sharing();
        transitions();
        discovery();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Map::Player::Visibility::Instance
// XP2 test 0x2bbb130
void test_0x2bbb130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bbb130";
}
// XP2 test 0x2bbb6d0
void test_0x2bbb6d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bbb6d0";
}
// XP2 test 0x28e04c0
void test_0x28e04c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e04c0";
}
// XP2 test 0x2bbb890
void test_0x2bbb890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bbb890";
}
// XP2 test 0x2bba740
void test_0x2bba740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bba740";
}
// XP2 test 0x2bbb760
void test_0x2bbb760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bbb760";
}
// XP2 test 0x2bbb120
void test_0x2bbb120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bbb120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Player::Visibility::Instance::Layer
// XP2 test 0x2bbfb90
void test_0x2bbfb90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bbfb90";
}
// XP2 test 0x2bbaa40
void test_0x2bbaa40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bbaa40";
}
// XP2 test 0x2bba9e0
void test_0x2bba9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bba9e0";
}
// XP2 test 0x2bba5f0
void test_0x2bba5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bba5f0";
}
// XP2 test 0x2bba970
void test_0x2bba970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bba970";
}
// XP2 test 0x2bba830
void test_0x2bba830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bba830";
}
// XP2 test 0x2bbab20
void test_0x2bbab20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bbab20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Player::Visibility::Manager
// XP2 test 0x2bc14d0
void test_0x2bc14d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bc14d0";
}
// XP2 test 0x2bc1510
void test_0x2bc1510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bc1510";
}
// XP2 test 0x2bc5210
void test_0x2bc5210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bc5210";
}
// XP2 test 0x2bc5230
void test_0x2bc5230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bc5230";
}
// XP2 test 0x2c91ea0
void test_0x2c91ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c91ea0";
}
// XP2 test 0x2c91ec0
void test_0x2c91ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c91ec0";
}
// XP2 test 0x2c91f00
void test_0x2c91f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c91f00";
}
// XP2 test 0x2bc1430
void test_0x2bc1430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bc1430";
}
// XP2 test 0x2bc5250
void test_0x2bc5250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bc5250";
}
// XP2 test 0x2bc13d0
void test_0x2bc13d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bc13d0";
}
// XP2 test 0x2bc5220
void test_0x2bc5220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bc5220";
}
// XP2 test 0x2bc5240
void test_0x2bc5240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bc5240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis
// XP2 test 0x2435f70
void test_0x2435f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435f70";
}
// XP2 test 0x2585ab0
void test_0x2585ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2585ab0";
}
// XP2 test 0x23a59a0
void test_0x23a59a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a59a0";
}
// XP2 test 0x23a59b0
void test_0x23a59b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a59b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AllianceGrantSharedVis
// XP2 test 0x24366b0
void test_0x24366b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24366b0";
}
// XP2 test 0x24366e0
void test_0x24366e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24366e0";
}
// XP2 test 0x2597910
void test_0x2597910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2597910";
}
// XP2 test 0x23aa050
void test_0x23aa050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa050";
}
// XP2 test 0x23aa060
void test_0x23aa060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aa060";
}
#endif // XP2 scaffold
