#include "c6/research_init.hpp"

#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {

using namespace c6;
using namespace c6::research;

void expect(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

using IDs = std::vector<std::int32_t>;

void nodes() {
    GameTechs t;
    civics::GameCulture c;
    t.nodes = {{1}, {1}, {3}, {8}, {-1}};
    c.nodes = {{1}, {1}, {3}, {8}, {-1}};
    auto* tech = t.EditTechNode(1);
    auto* civic = c.EditCivicNode(1);
    expect(tech == &t.nodes[1] && t.EditTechNode(3) == &t.nodes[2] &&
           !t.EditTechNode(7) && !t.EditTechNode(-1), "mutable tech lookup");
    expect(civic == &c.nodes[1] && c.EditCivicNode(3) == &c.nodes[2] &&
           !c.EditCivicNode(7) && !c.EditCivicNode(-1), "mutable civic lookup");
    for (int id : {3, 2, 3, 1}) {
        tech->AddPrereq(id);
        civic->AddPrereq(id);
    }
    expect(tech->prerequisites == IDs{3, 2, 1} && civic->prerequisites == IDs{3, 2, 1},
           "first occurrence including self");
    t.iteration = c.iteration = {1, 2};
    t.ClearTechs();
    c.ClearCivics();
    expect(t.nodes.empty() && c.nodes.empty() && t.iteration.empty() && c.iteration.empty(),
           "clear graph and iteration");
}

void fixed_graphs() {
    Random random;
    GameTechs t;
    civics::GameCulture c;
    t.definitions = {{40}, {25}, {25}, {20}};
    c.definitions = {{40}, {25}, {25}, {20}};
    t.definitions[1].present = c.definitions[1].present = false;
    t.definitions[0].prerequisites = c.definitions[0].prerequisites = {3, 1, -1, 2, 3};
    t.definitions[3].random_prereqs = c.definitions[3].random_prereqs = true;
    t.definitions[3].prerequisites = c.definitions[3].prerequisites = {0};
    t.nodes = {{23}};
    c.nodes = {{45}};
    t.InitializeNewGame(random);
    c.InitializeNewGame(random);
    expect(t.GetNumTechs() == 4 && c.GetNumCivics() == 4 && t.nodes.size() == 3 &&
           c.nodes.size() == 3 && t.iteration == IDs{0, 2, 3} && c.iteration == t.iteration,
           "definition count includes null slots and iteration skips them");
    expect(t.nodes[0].prerequisites == IDs{3, 2} && c.nodes[0].prerequisites == IDs{3, 2} &&
           t.nodes[2].prerequisites.empty() && c.nodes[2].prerequisites.empty() &&
           random.calls == 0, "ordered static links and no pool for cheapest group");
    PlayerTechs techs(t);
    civics::PlayerCulture culture(c);
    expect(!techs.CanResearch(t, 0) && !culture.CanProgress(c, 0), "prerequisites enforced");
    for (int id : {2, 3}) {
        techs.SetTech(t, id, true);
        culture.SetCivic(c, id, true);
    }
    expect(techs.CanResearch(t, 0) && culture.CanProgress(c, 0), "live ownership checked");
    t.Reset();
    c.Reset();
    expect(t.nodes.empty() && c.nodes.empty() && t.iteration.empty() && c.iteration.empty() &&
           t.GetNumTechs() == 4 && c.GetNumCivics() == 4, "reset preserves definitions");
    t.nodes = {{0}};
    c.iteration = {0};
    t.definitions.front().random_costs = c.definitions.front().random_costs = {700};
    t.BuildTechs(random, false);
    c.BuildCivics(random, false);
    expect(t.nodes.empty() && c.iteration.empty() && !random.calls, "clear before null game");
    t.definitions.clear();
    c.definitions.clear();
    t.BuildTechs(random);
    c.BuildCivics(random);
    expect(t.nodes.empty() && c.nodes.empty() && !random.calls, "empty catalogs");
}

void player_reset() {
    GameTechs t;
    t.definitions.resize(3);
    PlayerTechs p(t);
    p.queue = {2, 1};
    p.modified_boost = p.overflow_q8 = p.science_rate_change_q8 = 77;
    p.free_boosts_on_new_era = p.repeated = p.free_boost_wonder_era = 9;
    p.acquired[0] = p.boost_triggered[0] = true;
    p.progress_q8[0] = 91;
    t.definitions.resize(2);
    p.Reset(t);
    expect(p == PlayerTechs(t) && p.acquired == std::vector<bool>(2) &&
           p.boost_triggered == std::vector<bool>(2) && p.progress_q8 == IDs{0, 0},
           "fresh player and reset of populated player");
}

void draws() {
    Random random;
    random.Initialize(2);
    expect(ChooseRandomCost(IDs{256, 512}, random) == 512 &&
           ChooseRandomCost(IDs{41}, random) == 41 && random.seed == 1495354192u &&
           random.calls == 2, "cost draws include singleton");
    try {
        (void)ChooseRandomCost({}, random);
        throw std::runtime_error("empty random cost pool accepted");
    } catch (const std::invalid_argument&) {
        expect(random.calls == 2, "empty cost pool rejected before draw");
    }
    for (auto draw : {ChooseTechByWeight, ChooseCivicByWeight}) {
        random.Initialize(2);
        const WeightedPrereq options[]{{2, 1}, {5, 1}};
        expect(draw(std::span{options}, random) == 5 && draw(std::span{options}, random) == 2,
               "weight threshold is strict");
        const WeightedPrereq wrapped[]{{4, 1}, {8, 65536}};
        expect(draw(std::span{wrapped}, random) == 4 && draw({}, random) == 0 &&
               random.calls == 4 && random.seed == 2993822286u, "16 bit total and empty pool");
    }
}

void random_graphs() {
    GameTechs t;
    civics::GameCulture c;
    Random random;
    t.definitions.resize(9, {10});
    c.definitions.resize(9, {10});
    for (int i : {6, 7, 8}) {
        t.definitions[i].cost = c.definitions[i].cost = 99;
        t.definitions[i].random_costs = c.definitions[i].random_costs = {10};
    }
    t.BuildTechs(random);
    c.BuildCivics(random);
    expect(random.calls == 1 && t.GetTechCost(6) == 10 && t.GetTechCost(7) == 99 &&
           c.GetCivicCost(6) == 99 && c.GetCivicCost(7) == 99, "different random cost caps");
    t.definitions = {{80}, {20}, {20}};
    t.definitions[0].random_costs = {90, 100};
    random.Initialize(2);
    t.BuildTechs(random);
    expect(t.nodes[0].cost_q8 == 25600 && t.GetTechCost(0) == 100 &&
           random.calls == 1 && random.seed == 2207042835u, "row order and live random cost");
    t.definitions[0].random_costs.clear();
    c.definitions = {{80}, {20}, {20}};
    t.definitions[0].random_prereqs = c.definitions[0].random_prereqs = true;
    random.Initialize(182);
    t.BuildTechs(random);
    expect(t.nodes[0].prerequisites == IDs{1} && random.seed == 6836365 && random.calls == 3,
           "repeated weighted tech draw uses RNG without adding duplicate");
    random.Initialize(182);
    c.BuildCivics(random);
    expect(c.nodes[0].prerequisites == IDs{1} && random.seed == 6836365 && random.calls == 3,
           "repeated weighted civic draw uses RNG without adding duplicate");
    t.definitions.push_back(t.definitions[0]);
    random.Initialize(1);
    t.InitializeNewGame(random);
    expect(t.nodes[0].prerequisites == IDs{2} && t.nodes[3].prerequisites == IDs{1} &&
           random.calls == 4 && random.seed == 3295386429u, "weights persist across sibling nodes");
    c.definitions.assign(258, {20, -1, false, false, {}, true});
    c.definitions[0].cost = 10;
    c.InitializeNewGame(random);
    expect(c.nodes.back().prerequisites.empty() && random.calls == 4,
           "tiny ratio truncates to zero before ceiling");
}

void listeners() {
    Random random;
    GameTechs t;
    civics::GameCulture c;
    t.definitions = {{10}, {40}, {40}};
    c.definitions = {{10}, {40}, {40}};
    t.boosts = {{1, 50}, {2, 50}};
    c.boosts = {{1, 50}, {2, 50}};
    t.InitializeNewGame(random);
    c.InitializeNewGame(random);
    PlayerTechs techs(t);
    civics::PlayerCulture culture(c);
    BoostManager manager;
    ResearchEffects effects{.player = 3, .boost_manager = &manager};
    culture.owner = 3;
    culture.boost_manager = &manager;
    BoostPlayer player{techs, culture, effects};
    const BoostRule from_tech{10, 0, -1, -1, 1};
    const BoostRule from_civic{39, -1, 0, 1};
    int lookups = 0;
    BoostWorld world{t, c, {from_tech, from_civic, {42, 0, 0, 2, 2}}};
    world.player = [&](int owner) -> std::optional<BoostPlayer> {
        ++lookups;
        if (owner == 3) return player;
        return std::nullopt;
    };
    manager.Initialize(nullptr);
    expect(!manager.parent, "ignore null parent");
    manager.Initialize(&world);
    manager.OnResearchedTech(3, 1, from_tech);
    manager.OnCulturvatedCivic(3, 1, from_civic);
    manager.OnCulturvatedCivic(3, -1, from_tech);
    manager.OnResearchedTech(3, -1, from_civic);
    expect(!lookups, "resolve player only for matching references");
    manager.OnResearchedTech(99, 0, from_tech);
    expect(lookups == 1 && !culture.boost_triggered[1], "absent owner");
    manager.OnResearchedTech(3, 0, from_tech);
    manager.OnCulturvatedCivic(3, 0, from_civic);
    expect(culture.progress_q8[1] == 5120 && techs.progress_q8[1] == 5120,
           "cross-tree boost handlers");

    const BoostRule both{10, 0, -1, 2, 2};
    player.barbarian = true;
    manager.TriggerBoost(both, &player);
    player.barbarian = false;
    player.scratch = true;
    manager.TriggerBoost(both, &player);
    player.scratch = false;
    expect(!techs.boost_triggered[2] && !culture.boost_triggered[2], "excluded players");
    int reports = 0;
    effects.boost = [&](BoostReport, int id, int before, int source) {
        expect(id == 2 && !before && !source && !culture.boost_triggered[2],
               "technology boost first with source zero");
        ++reports;
    };
    manager.TriggerBoost(both, &player);
    manager.TriggerBoost(both, &player);
    manager.TriggerBoost({}, &player);
    expect(reports == 2 && techs.progress_q8[2] == 5120 && culture.progress_q8[2] == 5120,
           "both references, no second award");

    IDs order;
    manager.requirements = {[&] { order.push_back(1); }, {}, [&] { order.push_back(2); }};
    manager.handles = {[&] {
        expect(manager.requirements.empty(), "requirements released before handles");
        order.push_back(3);
        manager.parent = nullptr;
    }};
    manager.Reset();
    expect(manager.parent == &world && order == IDs{1, 2, 3} && manager.handles.empty(),
           "reset restores original parent and renews listeners");
    techs.Reset(t);
    culture = civics::PlayerCulture(c);
    culture.owner = 3;
    culture.boost_manager = &manager;
    effects.boost = {};
    lookups = 0;
    techs.DoResearch(t, 2560, effects);
    techs.SetTech(t, 0, false, effects);
    culture.SetCivic(c, 0, false);
    expect(!lookups, "unselected and negative writes do not dispatch");
    techs.SetResearchingTech(t, 0, InsertMode::Replace);
    techs.DoResearch(t, 0, effects);
    culture.SetCulturalProgress(c, 0, 2560);
    expect(lookups == 2 && techs.boost_triggered[1] && culture.boost_triggered[1] &&
           !techs.boost_triggered[2] && !culture.boost_triggered[2] && !random.calls,
           "live acquisition listeners run once, ignoring unrelated kinds");
    manager.TriggerBoost({10, 0, -1, 0, 0}, &player);
    expect(!techs.boost_triggered[0] && !culture.boost_triggered[0], "already acquired");
    world.game_present = false;
    manager.requirements = {[&] { order.push_back(4); }};
    manager.handles = {[&] { order.push_back(5); }};
    manager.Uninitialize();
    manager.TechAcquired(3, 0);
    manager.CivicAcquired(3, 0);
    expect(order.size() == 3 && manager.requirements.size() == 1 && manager.handles.empty()
           && lookups == 2, "absent game retains requirements and drops ordinary handles");
    world.game_present = true;
    manager.Uninitialize();
    expect(order == IDs{1, 2, 3, 4}, "deferred requirement unsubscribe");
}

template<class Game>
void archived(Game& game, Random& random) {
    std::size_t count;
    std::cin >> count;
    game.definitions.resize(count);
    for (auto& row : game.definitions) {
        std::size_t prerequisites, costs;
        std::cin >> row.cost >> row.random_prereqs >> prerequisites >> costs;
        row.prerequisites.resize(prerequisites);
        row.random_costs.resize(costs);
        for (auto& id : row.prerequisites) std::cin >> id;
        for (auto& cost : row.random_costs) std::cin >> cost;
    }
    game.InitializeNewGame(random);
    std::cout << random.calls << ' ' << random.seed << '\n';
    for (const auto& node : game.nodes) {
        std::cout << node.type << ' ' << node.active << ' ' << node.cost_q8;
        for (auto ref : node.prerequisites) std::cout << ' ' << ref;
        std::cout << '\n';
    }
    for (auto id : game.iteration) std::cout << id << ' ';
    std::cout << '\n';
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--archive") {
            std::cin.exceptions(std::ios::failbit | std::ios::badbit);
            Random random;
            std::cin >> random.calls >> random.seed;
            civics::GameCulture culture;
            GameTechs techs;
            archived(culture, random);
            archived(techs, random);
            return 0;
        }
        expect(argc == 1, "unexpected arguments");
        nodes();
        fixed_graphs();
        player_reset();
        draws();
        random_graphs();
        listeners();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
