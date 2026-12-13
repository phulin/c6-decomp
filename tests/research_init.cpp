#include "c6/research_init.hpp"
#include "c6/research_catalog.hpp"
#include "c6/relics.hpp"
#include "c6/research_stream.hpp"
#include "c6/message_stream.hpp"
#include "c6/starting_grants.hpp"
#include "c6/score.hpp"
#include "c6/stats.hpp"
#include "c6/trade.hpp"
#include "c6/tourism.hpp"
#include "c6/player_events.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {

using namespace c6;
using namespace c6::research;

void expect(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

using IDs = std::vector<std::int32_t>;

void graph_stream() {
    using namespace research::stream;
    GameTechs graph;
    graph.definitions = {{33}, {15}, {77}};
    graph.definitions[0].hash = 0x12345678;
    graph.definitions[1].hash = 0xbcdef012;
    graph.definitions[2].hash = 0x12349876;
    graph.nodes = {{1, false, -9, {2, 0, 2}}, {0}, {2}};
    graph.iteration = {0, 2, 1, 0};
    const TechId high = static_cast<TechId>(0xbcdef012u);
    expect(IndexToHash(graph, 1) == 0xbcdef012u && IndexToHash(graph, high) == 0xbcdef012u &&
           IndexToHash(graph, 99) == UINT32_MAX && HashToIndex(graph, high) == 1 &&
           HashToIndex(graph, 2) == 2 && HashToIndex(graph, 99) == no_tech, "stream hash conversion");
    std::stringstream ids;
    WriteIndexToHash(ids, graph, 0);
    WriteTechnology(ids, graph, 1);
    TechId id;
    ReadTechnology(ids, graph, id);
    expect(id == 0 && ids.str() == std::string("\x78\x56\x34\x12\x12\xf0\xde\xbc", 8),
           "unsigned little-endian technology hashes");
    ReadTechnology(ids, graph, id);
    expect(id == 1, "high-bit technology hash");
    TechNode node;
    std::stringstream one;
    WriteNode(one, graph, graph.nodes[0]);
    ReadNode(one, graph, node);
    expect(node.type == 1 && !node.active && node.cost_q8 == -9 && node.prerequisites == IDs{2, 0, 2},
           "node preserves signed raw cost and duplicate links");
    for (int version : {1, 2}) {
        std::stringstream old;
        message_stream::Write(old, version);
        WriteTechnology(old, graph, 1);
        if (version == 2) message_stream::Write(old, false);
        message_stream::Write(old, 0);
        ReadNode(old, graph, node);
        expect(node.active == (version == 1) && node.cost_q8 == -256 && node.prerequisites.empty(),
               "historical node defaults");
    }
    std::stringstream nodes;
    WriteNodes(nodes, graph);
    auto loaded = graph;
    std::swap(loaded.definitions[0], loaded.definitions[1]);
    loaded.definitions.resize(2);
    ReadNodes(nodes, loaded);
    expect(loaded.nodes.size() == 3 && loaded.nodes[2].type == no_tech &&
           loaded.nodes.front().prerequisites == IDs{-1, 1, -1}, "node sequence before validation");
    std::stringstream all;
    WriteTechs(all, graph);
    all.put('!');
    ReadTechs(all, loaded);
    expect(loaded.nodes.size() == 2 && loaded.nodes[0].type == 0 && loaded.nodes[1].type == 1 &&
           loaded.nodes[0].prerequisites == IDs{1} && loaded.iteration == IDs{1, 0, 1} &&
           all.get() == '!', "full graph remaps definitions, validates deleted rows and preserves alignment");
}

void tech_component() {
    components::Context context;
    Random stream;
    stream.Initialize(2);
    components::XP2Game game{context, [](auto, auto) -> components::Factory {
        return [] { return std::make_unique<components::Component>(); };
    }};
    game.RegisterComponents();
    expect(game.techs_index == 25 && game.techs_hash == initialization::MakeHash("Techs") &&
           !GameTechs::Get(game) && !GameTechs::Edit(game), "typed access before creation");
    GameTechs::RegisterComponent(game, "Techs", [&] { return GameTechs::CreateComponent(&stream); });
    expect(game.techs_index == 25 && game.factories.size() == 34, "replace factory in place");
    game.CreateComponents();
    auto* t = GameTechs::Edit(game);
    expect(t && GameTechs::Get(game) == t && game.GetComponentByIndex(25) == t &&
           !game.GetComponentByIndex(34) && !game.GetComponentByIndex(UINT32_MAX) &&
           t->archive_id == 0x51ffff && t->nodes.empty(), "registered technology component and archive ID");
    t->definitions = {{12}};
    t->definitions[0].random_costs = {25, 35};
    t->iteration = {4};
    t->nodes = {{4}};
    t->Initialize();
    expect(t->iteration.empty() && t->nodes.empty() && !stream.calls, "component init clears both vectors");
    t->InitializePostLoad();
    expect(t->iteration == IDs{0} && t->GetTechCost(0) == 35 && stream.calls == 1,
           "both vectors absent rebuild the graph from gameplay RNG");
    t->iteration.push_back(99);
    t->InitializePostLoad();
    expect(t->iteration == IDs{0, 99} && stream.calls == 1, "populated post-load skips validation and RNG");
    t->iteration.clear();
    t->InitializePostLoad();
    expect(t->iteration == IDs{0} && t->GetTechCost(0) == 25 && stream.calls == 2 &&
           stream.seed == 1495354192u, "missing iteration rebuilds nodes too");
    t->nodes.clear();
    t->InitializePostLoad();
    expect(t->nodes.size() == 1 && stream.calls == 3, "missing nodes rebuild iteration");
    game.UninitializeComponents();
    expect(t->iteration.empty() && t->nodes.empty(), "reverse shutdown clears graph");
    t->InitializeNewGame();
    expect(stream.calls == 4 && t->nodes.size() == 1, "uninitialize retains parent");
    t->Initialize(nullptr);
    t->InitializePostLoad();
    expect(t->iteration.empty() && t->nodes.empty() && stream.calls == 4, "detached lifecycle");
}

void culture_component() {
    Random stream;
    stream.Initialize(2);
    relics::Rules rules;
    relics::Culture works{stream, rules};
    works.works.emplace_back(67, 0, "old", 12);
    components::Context context;
    components::XP2Game game{context, [](auto, auto) -> components::Factory {
        return [] { return std::make_unique<components::Component>(); };
    }};
    game.RegisterComponents();
    std::vector<std::uint32_t> hashes;
    const auto index = [&](std::uint32_t key) {
        expect(works.works.empty(), "clear works before type lookups");
        hashes.push_back(key);
        return hashes.size() == 19 ? -1 : static_cast<int>(hashes.size());
    };
    auto id = game.RegisterComponent("Culture", [&] {
        auto component = std::make_unique<civics::GameCulture>();
        component->works = &works;
        component->slot_index = index;
        component->object_index = [&](std::uint32_t key) {
            expect(works.slots && works.slots->art == 1 && works.slots->product == 9,
                   "resolve slots before objects");
            return index(key);
        };
        return component;
    });
    game.CreateComponents();
    auto& c = dynamic_cast<civics::GameCulture&>(*game.EditComponentByIndex(id));
    c.nodes = {{8}};
    c.iteration = {8};
    c.Initialize();
    std::vector<std::uint32_t> expected;
    for (const auto* key : {"GREATWORKSLOT_ART", "GREATWORKSLOT_ARTIFACT", "GREATWORKSLOT_CATHEDRAL",
             "GREATWORKSLOT_MUSIC", "GREATWORKSLOT_PALACE", "GREATWORKSLOT_RELIC", "GREATWORKSLOT_WRITING",
             "GREATWORKSLOT_HERO", "GREATWORKSLOT_PRODUCT", "GREATWORKOBJECT_SCULPTURE",
             "GREATWORKOBJECT_PORTRAIT", "GREATWORKOBJECT_LANDSCAPE", "GREATWORKOBJECT_RELIGIOUS",
             "GREATWORKOBJECT_ARTIFACT", "GREATWORKOBJECT_WRITING", "GREATWORKOBJECT_MUSIC",
             "GREATWORKOBJECT_RELIC", "GREATWORKOBJECT_HERO", "GREATWORKOBJECT_PRODUCT"})
        expected.push_back(initialization::MakeHash(key));
    expect(hashes == expected && works.objects && works.objects->artifact == 14 &&
           works.RelicObject() == 17 && works.objects->product == -1 &&
           c.HasCivic(8) && c.iteration == IDs{8} && !stream.calls, "ordered lookups retain graph");
    c.definitions = {{12}};
    c.definitions[0].random_costs = {25, 35};
    c.InitializePostLoad();
    expect(c.HasCivic(8) && !stream.calls, "nonempty post-load does not validate or reroll");
    works.works.emplace_back(0, 1, "", 9);
    c.iteration.clear();
    c.InitializePostLoad();
    expect(c.iteration == IDs{0} && c.GetCivicCost(0) == 35 && stream.calls == 1,
           "missing iteration rebuilds both vectors");
    c.nodes.clear();
    c.InitializePostLoad();
    expect(c.GetCivicCost(0) == 25 && stream.calls == 2 && stream.seed == 1495354192u,
           "missing nodes rebuild using shared RNG");
    c.Reset();
    expect(works.works.size() == 1 && c.nodes.empty(), "reset retains works");
    c.InitializeNewGame();
    expect(stream.calls == 3 && c.nodes.size() == 1, "registered new game");
    game.UninitializeComponents();
    expect(works.works.empty() && c.iteration.empty() && c.nodes.empty(), "shutdown clears both stores");
}

void validate_civics() {
    civics::GameCulture game;
    const auto key = static_cast<civics::CivicId>(0xabcd0123u);
    game.definitions = {{53}, {5}, {9}, {2}};
    game.definitions[0].hash = key;
    game.definitions[1].present = false;
    game.definitions[3].hash = 1;
    game.nodes = {{1}, {2, false, -23, {3, -1, key, 1, 3, 99}}, {key}, {2}, {77}};
    game.iteration = {99, 0, 3, 1, key, 0, -1};
    const auto& node = game.nodes[1];
    expect(node.GetType() == 2 && !node.IsActive() && node.GetCost() == -23 &&
           &node.GetPrereqs() == &node.prerequisites && civics::detail::MatchesCivic(node, 2) &&
           !civics::detail::MatchesCivic(node, 7), "node fields and exact lookup predicate");
    expect(game.FindCivic(key) == &game.definitions[0] && game.FindCivic(3) == &game.definitions[3] &&
           !game.FindCivic(1) && !game.FindCivic(99) && game.GetCivicCost(1) == -1 &&
           game.GetCivicCost(key) == 53, "index before hash, including null entries");
    expect(civics::detail::InvalidCivicNode(game, game.nodes[0]) &&
           !civics::detail::InvalidCivicNode(game, node) &&
           civics::detail::InvalidIterationCivic(game, 1) && !civics::detail::InvalidIterationCivic(game, key) &&
           civics::detail::InvalidCivicPrereq(game, -1) && !civics::detail::InvalidCivicPrereq(game, 3),
           "independent filters use definition presence");
    game.ValidateCivics();
    expect(game.nodes.size() == 3 && game.nodes[0].type == 2 && !game.nodes[0].active &&
           game.nodes[0].cost_q8 == -23 && game.nodes[0].prerequisites == IDs{3, key, 3} &&
           game.nodes[1].type == key && game.nodes[2].type == 2 && game.HasCivic(2) &&
           game.iteration == IDs{0, 3, key, 0}, "filter without deduplication or cross-list checks");
    game.definitions.clear();
    game.ValidateCivics();
    expect(game.iteration.empty() && game.nodes.empty(), "no surviving definitions");
}

void validate_techs() {
    GameTechs t;
    const TechId hash = static_cast<TechId>(0xf0421021u);
    t.definitions = {{40}, {55}, {23}, {18}};
    t.definitions[0].hash = hash;
    t.definitions[1].present = false;
    t.definitions[2].hash = 1;
    t.nodes = {{-1}, {1}, {2, false, 123, {1, 3, -1, 3, 42, hash}}, {hash}, {2}, {42}};
    t.iteration = {1, 2, 42, 0, 3, 2, hash, -1};
    expect(t.FindTechnology(hash) == &t.definitions[0] && t.FindTechnology(2) == &t.definitions[2] &&
           !t.FindTechnology(1) && !t.FindTechnology(42), "index first even for a null slot, then hash");
    expect(detail::InvalidTechNode(t, t.nodes.front()) && !detail::InvalidTechNode(t, t.nodes[2]) &&
           detail::InvalidIterationTech(t, 1) && !detail::InvalidIterationTech(t, hash) &&
           detail::InvalidPrereq(t, 42) && !detail::InvalidPrereq(t, 3), "independent validation predicates");
    t.ValidateTechs();
    expect(t.nodes.size() == 3 && t.nodes[0].type == 2 && !t.nodes[0].active && t.nodes[0].cost_q8 == 123 &&
           t.nodes[0].prerequisites == IDs{3, 3, hash} && t.nodes[1].type == hash && t.nodes[2].type == 2 &&
           t.iteration == IDs{2, 0, 3, 2, hash}, "stable filters preserve duplicates and unpaired definitions");
    expect(t.begin() == t.iteration.begin() && t.end() == t.iteration.end() && t.GetTechCost(hash) == 40,
           "iteration range and definition fallback on a saved hash");
    PlayerTechs player{t};
    expect(!player.CanResearch(t, hash), "research takes collection indexes only");
    t.definitions.clear();
    t.ValidateTechs();
    expect(t.nodes.empty() && t.begin() == t.end(), "missing catalog removes everything");
}

void tech_owner() {
    GameTechs t;
    t.definitions = {{22}, {88}};
    initialization::Player first, second;
    first.id = 42;
    first.ever_alive = true;
    PlayerTechs p{&second};
    expect(&p.GetPlayer() == &second && p.acquired.empty(), "construction precedes player initialization");
    p.Initialize(t, first);
    expect(&p.GetPlayer() == &first && &p.EditPlayer() == &first && p.archive_id == 0x22002a &&
           p.NumTechs(t) == 2 && p.progress_q8 == IDs{0, 0}, "participant binding and component ID");
    p.queue = {1};
    p.progress_q8[1] = 984;
    p.Uninitialize();
    expect(p.archive_id == UINT32_MAX && &p.GetPlayer() == &first && p.queue == IDs{1} &&
           p.progress_q8[1] == 984, "uninitialize clears archive ID only");
    t.definitions.resize(1);
    expect(p.NumTechs(t) == 1 && p.acquired.size() == 2, "NumTechs reads current definitions");
    p.Initialize(t, second);
    expect(&p.EditPlayer() == &second && p.archive_id == UINT32_MAX && p.queue.empty() &&
           p.progress_q8 == IDs{0}, "nonparticipant rebind resets data and uses unsigned sentinel");
}

void nodes() {
    TechNode empty;
    TechNode populated{3, false, -7};
    expect(empty.GetType() == no_tech && empty.GetCost() == -256 && empty.IsActive() &&
           empty.GetPrereqs().empty() && populated.GetType() == 3 && !populated.IsActive() &&
           populated.GetCost() == -7, "default and typed node fields");
    populated.AddPrereq(4);
    expect(populated.GetPrereqs().data() == populated.prerequisites.data() &&
           detail::MatchesPrereq(4, 4) && !detail::MatchesPrereq(4, 5) &&
           detail::MatchesTech(populated, 3) && !detail::MatchesTech(populated, 4) &&
           detail::MatchesEditableTech(populated, 3) && !detail::MatchesEditableTech(populated, 4),
           "prerequisite view and fallback predicates");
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
    auto set = std::make_shared<requirements::TestAll>();
    manager.requirements = {{set, [&] { order.push_back(1); }}, {}, {set, [&] { order.push_back(2); }}};
    manager.handles.push_back([&] {
        expect(manager.requirements.empty(), "requirements released before handles");
        order.push_back(3);
        manager.parent = nullptr;
    });
    manager.Reset();
    expect(manager.parent == &world && order == IDs{1, 2, 3} && manager.handles.size() == 3,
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
    manager.requirements = {{set, [&] { order.push_back(4); }}};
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

struct BoostFixture {
    Random random;
    GameTechs t;
    civics::GameCulture c;
    PlayerTechs a{t}, b{t};
    civics::PlayerCulture culture{c};
    ResearchEffects first{.player = 1}, second{.player = 2}, third{.player = 3};
    Treasury treasury{1};
    congress::Player congress;
    score::Player score;
    stats::Stats stats{treasury, congress}, other_stats{treasury, congress};
    BoostPlayer players[3]{{a, culture, first, false, false, true, &stats},
                           {b, culture, second, false, false, true, &other_stats},
                           {b, culture, third}};
    BoostWorld world{t, c};
    BoostManager manager;
    IDs lookups, awards;

    BoostFixture() {
        t.definitions.resize(64, {40});
        for (int i = 0; i < 64; ++i) t.boosts.push_back({i, 50});
        t.InitializeNewGame(random);
        a.Reset(t);
        b.Reset(t);
        stats.score = &score;
        world.player = [&](int owner) -> std::optional<BoostPlayer> {
            lookups.push_back(owner);
            if (owner == 1 || owner == 2) return players[owner - 1];
            return {};
        };
        first.boost = [&](BoostReport report, int id, int, int) {
            if (report == BoostReport::triggered) awards.push_back(id);
        };
        second.boost = [&](BoostReport report, int id, int, int) {
            if (report == BoostReport::triggered) awards.push_back(-id);
        };
        manager.Initialize(&world);
    }

    void bind(std::vector<BoostRule> rows) {
        world.definitions = std::move(rows);
        manager.Reset();
        a.Reset(t);
        b.Reset(t);
        awards.clear();
        lookups.clear();
    }
};

BoostRule rule(int kind, int count = 1, int unit = -1) {
    return {.kind = kind, .technology = kind, .num_items = count, .unit = unit};
}

void combat_boosts() {
    BoostFixture f;
    auto& m = f.manager;
    BoostUnit attacker{1, 4}, defender{2, 5};
    BoostDistrict district{2, 3, true};
    const auto specific = rule(49, 1, 7);
    const auto with = rule(5, 1, 4);
    const auto barb = rule(37, 2);
    f.world.same_or_replacement = [](int actual, int base) {
        return actual == base || (actual == 5 && base == 7);
    };
    m.CheckKillSpecificUnit({&attacker, &defender}, rule(49));
    m.CheckKillSpecificUnit({nullptr, &defender}, specific);
    expect(f.lookups.empty(), "specific target needs reference and attacking unit");
    m.CheckKillSpecificUnit({&attacker, &defender}, specific);
    expect(f.lookups == IDs{1} && f.awards.empty(), "owner resolved before target death");
    defender.dead = true;
    m.CheckKillSpecificUnit({&attacker, &defender}, specific);
    expect(f.awards == IDs{49}, "specific replacement killed");

    m.CheckKillWith({&attacker, &defender}, rule(5));
    defender.dead = false;
    m.CheckKillWith({&attacker, &defender}, with);
    expect(f.awards == IDs{49}, "surviving target");
    m.CheckKillWith({&attacker, &defender, nullptr, &district}, with);
    expect(f.awards == IDs{49, 5}, "max damage district also qualifies");
    attacker.dead = true;
    m.CheckKillWith({&attacker, &defender}, rule(5, 1, 7));
    expect(f.awards == IDs{49, 5, -5}, "defending replacement kills attacker");
    f.bind({with});
    defender = {2, 4, true};
    m.CheckKillWith({&attacker, &defender}, with);
    expect(f.awards == IDs{5} && f.lookups == IDs{1}, "attacker wins simultaneous match");

    m.CheckNumBarbKills({&attacker, &defender}, barb);
    attacker.barbarian = defender.barbarian = true;
    m.CheckNumBarbKills({&attacker}, barb);
    expect(!f.stats.GetBarbariansKilled() && !f.other_stats.GetBarbariansKilled(),
           "nonbarbarian deaths and absent killer");
    m.CheckNumBarbKills({&attacker, nullptr, nullptr, &district}, barb);
    district.owner = 1;
    m.CheckNumBarbKills({nullptr, &defender, &district}, barb);
    expect(f.stats.GetBarbariansKilled() == 1 && f.other_stats.GetBarbariansKilled() == 1,
           "both district fallbacks");
    m.CheckNumBarbKills({&attacker, &defender, &district, &district}, barb);
    expect(f.awards == IDs{5, -37, 37}, "credit opposing units in dead member order");

    defender.type = 5;
    f.bind({specific, with, barb});
    m.signals.combat.Emit({&attacker, &defender});
    m.signals.combat.Emit({&attacker, &defender});
    expect(f.awards == IDs{49, 5, -37, 37} && f.stats.GetBarbariansKilled() == 4 &&
           f.other_stats.GetBarbariansKilled() == 4 && !f.random.calls,
           "ordered listeners and stats advance after award");
}

void unit_boosts() {
    BoostFixture f;
    auto& m = f.manager;
    BoostUnit unit{1, 8};
    const auto own = rule(9, 2, 3);
    auto two = rule(3, 100, 3);
    two.unit2 = 4;
    IDs order;
    f.players[0].build_unit = [&](int type) { order.push_back(type); return type + 5; };
    int count = 1;
    f.players[0].units_of_type = [&](int type) { order.push_back(-type); return count; };
    f.world.same_or_replacement = [&](int base, int actual) {
        order.push_back(100);
        return base == 3 && actual == 8;
    };
    m.OnUnitCreated(unit, rule(9));
    m.OnUnitCreated({1, 3}, own);
    m.OnUnitCreated(unit, own);
    expect(order == IDs{3, 100, 3, 100, -8} && f.awards.empty(), "lookup before matching and counting");
    count = 2;
    f.lookups.clear();
    m.OnUnitCreated(unit, own);
    expect(f.lookups == IDs{1, 1} && f.awards == IDs{9}, "resolve owner again before award");
    order.clear();
    count = 0;
    m.CheckForTwoUnitTypes(unit, own);
    m.CheckForTwoUnitTypes(unit, two);
    expect(order == IDs{3, 4, -3, -4} && !f.a.boost_triggered[3], "count both original IDs");
    count = 2;
    m.CheckForTwoUnitTypes(unit, two);
    m.OnEncounterUnit(1, 7, rule(1, 1, 3));
    expect(f.awards == IDs{9, 3}, "positive pair and failed encounter");
    m.OnEncounterUnit(1, 8, rule(1, 1, 3));
    f.world.barbarian_camp = 6;
    m.OnCampDestroyed(5, unit, rule(6));
    expect(f.awards == IDs{9, 3, 1}, "encounter replacement and camp mismatch");
    m.OnCampDestroyed(6, unit, rule(6));
    expect(f.a.boost_triggered[6], "camp owner");

    combat::MeleeUnit corps{}, army{};
    corps.combat = army.combat = 1;
    corps.formation = combat::MilitaryFormation::corps;
    army.formation = combat::MilitaryFormation::army;
    stats::Unit military[]{{corps, 3, 2}, {army, 3, 2}, {army, 3, 0}, {corps, 3, 0}};
    f.stats.units = military;
    m.CheckNumLandUnits(unit, rule(28, 3));
    m.CheckNumArmies(unit, rule(61, 3));
    m.CheckNumCorps(unit, rule(47, 2));
    expect(f.awards == IDs{9, 3, 1, 6}, "land excludes naval, corps excludes fleets");
    m.CheckNumLandUnits(unit, rule(28, 2));
    m.CheckNumArmies(unit, rule(61, 2));
    m.CheckNumCorps(unit, rule(47));
    expect(f.awards == IDs{9, 3, 1, 6, 28, 61, 47}, "armadas count as armies");

    f.bind({rule(1, 1, 3), rule(2, 1, 3), two, rule(6), own, rule(28), rule(47), rule(61)});
    m.signals.unit_encountered.Emit(1, 8);
    m.signals.camp_destroyed.Emit(6, unit);
    m.signals.unit_created.Emit(unit);
    expect(f.awards == IDs{1, 6, 2, 3, 9, 28, 47, 61}, "creation and encounter callbacks");
    f.a.Reset(f.t);
    f.awards.clear();
    m.signals.army_formed.Emit(unit);
    m.signals.corps_formed.Emit(unit);
    expect(f.awards == IDs{61, 47}, "formation signals");
}

void building_boosts() {
    BoostFixture f;
    auto& m = f.manager;
    test::ConstructionFixture game;
    found_city::Record city{{1, 40}, game.grants.State(1).religion};
    city.buildings.entries = {{}, {7, -1, true}};
    score::CityView cities[]{{city.city, city.buildings}};
    score::BuildingDefinition flags[]{{false}, {true}};
    f.score.cities = cities;
    f.score.building_definitions = flags;
    BuildingDefinition definitions[2];
    definitions[0].rules.prerequisite_district = 0;
    PlayerBuildingProduction owner;
    owner.build_buildings = {-1, 1};
    BuildingProduction buildings{definitions};
    buildings.player = &owner;
    city.queue.effects.buildings = &buildings;
    auto built = rule(4, 99), count = rule(16), mountain = rule(41);
    m.OnBuildingConstructed(city, 1, built);
    m.CheckNumBuildings(city, 1, count);
    m.CheckBuildingMountain(city, 1, mountain);
    expect(f.lookups.empty(), "missing building reference avoids player lookup");
    built.building = count.building = mountain.building = 0;
    m.OnBuildingConstructed(city, -1, built);
    m.CheckNumBuildings(city, -1, count);
    owner.build_buildings[0] = 1;
    m.OnBuildingConstructed(city, 0, built);
    m.CheckNumBuildings(city, 0, count);
    count.num_items = 2;
    m.CheckNumBuildings(city, 1, count);
    m.CheckNumWonders(city, 0, rule(31, 2));
    expect(f.awards.empty(), "unbuildable, wrong type and counts below threshold");
    f.lookups.clear();
    m.OnBuildingConstructed(city, 1, built);
    expect(f.lookups == IDs{1, 1}, "construction resolves owner again for the award");
    count.num_items = 1;
    m.CheckNumBuildings(city, 1, count);
    m.CheckNumWonders(city, 0, rule(31));
    expect(f.awards == IDs{4, 16, 31}, "replacement counted and wonder total ignores event type");

    ZoningDefinition zones[2];
    PlayerDistrictProduction player{zones, {}};
    const int replacements[]{1, 1};
    player.build_districts = replacements;
    plot_yield::DistrictState state{0};
    DistrictWork work{state, game.p->index};
    DistrictProduction districts{player, game.yields, {&work}};
    city.queue.effects.districts = &districts;
    game.other(5).terrain = 2;
    m.CheckBuildingMountain(city, 1, mountain);
    state.type = 1;
    m.CheckBuildingMountain(city, 0, mountain);
    game.other(5).terrain = 1;
    game.plot.terrain = 2;
    m.CheckBuildingMountain(city, 1, mountain);
    expect(f.awards.size() == 3, "missing district replacement, wrong building or mountain only at center");
    game.other(5).terrain = 14;
    m.CheckBuildingMountain(city, 1, mountain);
    expect(f.awards.back() == 41, "original building prerequisite, replaced district, last neighbor");

    auto& wonder = definitions[1];
    f.c.definitions = {{20, 0}};
    f.c.eras = {{6}};
    f.t.definitions[0].era = 0;
    f.t.eras = {{8}};
    m.CheckWonderPastEra(city, 1, rule(42, 0));
    wonder.rules.wonder = true;
    m.CheckWonderPastEra(city, 1, rule(42));
    wonder.civic = 0;
    m.CheckWonderPastEra(city, 1, rule(42, 7));
    expect(f.awards.size() == 4, "ordinary building, no prerequisites and early civic");
    wonder.technology = 0;
    m.CheckWonderPastEra(city, 1, rule(42, 8));
    expect(f.awards.back() == 42, "later technology chronology meets inclusive threshold");

    relics::Rules slots;
    slots.buildings.resize(2);
    slots.buildings[1].rows = {{0, 1, 10}};
    relics::Culture works{game.gameplay, slots};
    works.works.emplace_back(0, 1, "", 0);
    relics::Buildings collection{city.identity, city.buildings, {{1, {{0}}}}};
    tourism::Rules rules{game.cities};
    rules.great_works = &works;
    tourism::City view{city, rules, &collection};
    tourism::Player tourism_player{1, {&view, 1}};
    f.congress.visitor_stats = &tourism_player;
    m.CheckNumThemedBuildings(city, 0, rule(52));
    expect(f.awards.size() == 5, "empty slot blocks theme");
    collection.works[0].slots[0].work = 0;
    m.CheckNumThemedBuildings(city, 0, rule(52));
    expect(f.awards.back() == 52, "themed count ignores event building");

    f.t.eras[0].chronology = 3;
    f.world.game_signals = &game.game.GetSignals();
    f.bind({count, rule(31), mountain, built, rule(42, 6), rule(52)});
    const auto calls = f.random.GetCallCount();
    f.world.game_signals->building_constructed.Emit(&city, 1, -1, false);
    expect(f.awards == IDs{16, 31, 41, 4, 42}, "construction order, false built flag, later civic");
    works.themed = [&](const relics::Buildings&, int type) { m.signals.building_themed.Emit(city, type); };
    collection.CheckForThemedBuilding(1, works);
    expect(f.awards.back() == 52 && f.random.GetCallCount() == calls && !game.gameplay.GetCallCount(),
           "themed producer and no gameplay draws");
    m.Uninitialize();
    f.lookups.clear();
    f.world.game_signals->building_constructed.Emit(&city, 1, 7, true);
    collection.CheckForThemedBuilding(1, works);
    expect(f.lookups.empty() && m.signals.building_themed.Empty(), "building listeners detached");
}

void city_boosts() {
    BoostFixture f;
    auto& m = f.manager;
    City small{3, 0}, large{4, 0};
    CityBuildings buildings{};
    score::CityView cities[]{{small, buildings}, {large, buildings}};
    f.score.cities = cities;
    BoostDistrict district{1, 1};
    m.OnCityPopulationChanged(1, small, 10, rule(30, 4));
    m.OnCityPopulationChanged(1, large, 10, rule(29, 8));
    m.CheckNumCities(district, rule(22, 3));
    expect(f.awards.empty(), "current population replaces event delta");
    m.OnCityPopulationChanged(1, large, -1, rule(30, 4));
    m.OnCityPopulationChanged(1, small, -2, rule(29, 7));
    m.CheckNumCities(district, rule(22, 2));
    expect(f.awards == IDs{30, 29, 22}, "city and empire thresholds");

    score::DistrictDefinition definitions[]{{false}, {true}, {true}, {true}};
    score::District districts[]{{0, true, false}, {1, true, false}, {1, true, true},
                                {2, false, false}, {3, true, true}};
    int replacements[]{0, 1, 1, 3};
    f.score.district_definitions = definitions;
    f.score.districts = districts;
    f.score.build_districts = replacements;
    expect(f.players[0].GetNumUniqueDistrictsCompleted(true) == 2 &&
           f.players[0].GetNumUniqueDistrictsCompleted(false) == 3, "unique completed incl pillaged");
    m.CheckUniqueSpecialtyDistricts(1, rule(33, 3));
    auto typed = rule(20, 2);
    typed.district = 2;
    m.CheckNumDistricts({1, 2}, typed);
    expect(f.awards.size() == 3, "wrong replacement and insufficient unique types");
    m.CheckUniqueSpecialtyDistricts(1, rule(33, 2));
    m.CheckNumDistricts(district, typed);
    expect(f.awards == IDs{30, 29, 22, 33, 20}, "specialties and replacement type");

    Map map{44, 26, true, false};
    trade::Manager trade{map};
    f.world.trade = &trade;
    WorkerCityID from{1, 4}, to{2, 8};
    trade.cities = {{from}, {to}};
    f.lookups.clear();
    m.CheckNumTradeRoutes({-1, 2}, from, rule(19, 0));
    m.CheckNumTradeRoutes(from, to, rule(19));
    expect(f.lookups.empty(), "missing and insufficient origin skip lookup");
    trade.graph.AddPath(from, to, {1, 2});
    trade.graph.AddRoute(from, to, {});
    m.CheckNumTradeRoutes(to, from, rule(19));
    m.CheckNumTradeRoutes(from, from, rule(19));
    expect(f.lookups == IDs{1} && f.a.boost_triggered[19], "only origin outgoing total matters");
    f.bind({rule(29, 7), rule(30, 3), typed, rule(22), rule(33), rule(19)});
    m.signals.population_changed.Emit(1, small, 0);
    m.signals.district_constructed.Emit(district);
    m.signals.trade_route.Emit(from, to);
    expect(f.awards == IDs{29, 30, 20, 22, 33, 19}, "city listeners");
}

void contact_boosts() {
    BoostFixture f;
    auto& m = f.manager;
    auto& first = f.players[0];
    auto& second = f.players[1];
    auto meet = rule(0);
    meet.technology = 4;
    first.major = false;
    m.OnCivsMet(first, second, meet);
    first.major = true;
    second.major = false;
    m.OnCivsMet(first, second, meet);
    expect(f.awards.empty(), "both must be major");
    second.major = true;
    m.OnCivsMet(first, second, meet);
    expect(f.awards == IDs{4, -4}, "major award ordering");

    first.minors_met = [] { return 2; };
    second.minors_met = [] { return 1; };
    m.CheckNumCityStatesMet(first, nullptr, rule(35, 2));
    expect(f.awards.size() == 2, "city state listener needs other player");
    m.CheckNumCityStatesMet(first, &second, rule(35, 2));
    expect(f.awards == IDs{4, -4, 35}, "minor totals checked independently");

    auto percent = rule(13, 67);
    percent.district = 3;
    m.CheckPercentCivsMetAndDistrict(first, &second, percent);
    f.world.alive_majors = f.players;
    m.CheckPercentCivsMetAndDistrict(first, &second, rule(13));
    first.majors_met = [] { return 2; };
    second.majors_met = [] { return 3; };
    int queries = 0;
    first.districts = [&](int id) { ++queries; return id == 3; };
    second.districts = [](int) { return 0; };
    m.CheckPercentCivsMetAndDistrict(first, &second, percent);
    expect(!queries && f.awards.size() == 3, "truncate percentage before district query");
    percent.num_items = 66;
    m.CheckPercentCivsMetAndDistrict(first, nullptr, percent);
    expect(queries == 1 && f.a.boost_triggered[13], "single owner district path");
    second.districts = first.districts;
    f.bind({meet, rule(35), percent});
    m.signals.players_met.Emit(first, second);
    expect(f.awards == IDs{4, -4, 35, -35, 13, -13}, "pair signal award order");
    f.a.Reset(f.t);
    m.signals.district_constructed.Emit({1, 9});
    expect(f.a.boost_triggered[13] && f.lookups == IDs{1}, "district listener checks owner alone");
}

void resource_boosts() {
    BoostFixture f;
    auto& m = f.manager;
    auto row = rule(11, 99);
    row.improvement = 4;
    row.resource = 6;
    row.valid_improvements = {7, 8, 8};
    plot_yield::Plot plot{.owner = 1, .improvement = 8};
    const auto check = [&](const BoostRule& test) { m.PlayerResourceCheck(f.players[0], 6, plot, test); };
    auto wrong = row;
    wrong.kind = 21;
    check(wrong);
    wrong = row;
    wrong.improvement = -1;
    check(wrong);
    wrong = row;
    wrong.resource = -1;
    check(wrong);
    m.PlayerResourceCheck(f.players[0], 5, plot, row);
    plot.owner = 2;
    check(row);
    plot.owner = 1;
    plot.pillaged = true;
    check(row);
    plot.pillaged = false;
    plot.improvement = 4;
    check(row);
    expect(f.awards.empty(), "references, resource, owner, pillage and valid improvements");
    plot.improvement = 8;
    check(row);
    expect(f.awards == IDs{11}, "accept any valid improvement and suppress duplicate award");
    f.bind({row, rule(21), rule(18)});
    IDs calls;
    f.world.improvement = [&](const plot_yield::Plot& p, int type, const BoostRule& r) {
        expect(&p == &plot, "forward plot");
        calls.push_back(100 * r.kind + type);
    };
    m.signals.resource_revealed.Emit(f.players[0], 6, plot);
    m.signals.improvement_constructed.Emit(plot, 9);
    m.signals.plot_acquired.Emit(plot);
    m.signals.repaired.Emit(plot, 4);
    expect(calls == IDs{1109, 2109, 2108, 2104} && f.awards == IDs{11, 18}, "improvement subscriptions");
}

void owner_boosts() {
    BoostFixture f;
    auto& m = f.manager;
    BoostUnit unit{1, 2};
    m.TriggerFromPlot({}, rule(18));
    expect(f.lookups.empty(), "no player lookup for unowned plot");
    m.TriggerFromPlayer(1, rule(8));
    m.TriggerFromUnit(unit, rule(17));
    m.TriggerFromPlot({.owner = 1}, rule(18));
    m.OnArtifactExtracted(unit, rule(43));
    expect(f.awards == IDs{8, 17, 18, 43}, "owner resolution");
    f.bind({rule(8), rule(17), rule(25), rule(32), rule(36), rule(43), rule(51)});
    m.signals.natural_wonder.Emit(1);
    m.signals.pillaged.Emit(unit);
    m.signals.conquered_city.Emit(1);
    m.signals.pantheon.Emit(1);
    m.signals.religion.Emit(1);
    m.signals.artifact_extracted.Emit(unit);
    m.signals.national_park.Emit(1);
    expect(f.awards == IDs{8, 17, 25, 32, 36, 43, 51}, "direct owner callbacks");
}

void registration() {
    BoostFixture f;
    auto& m = f.manager;
    using enum BoostSignal;
    using Binding = std::pair<int, BoostSignal>;
    std::vector<Binding> subscribed, removed;
    f.world.subscribe = [&](BoostSignal signal, const BoostRule& row) {
        subscribed.emplace_back(row.kind, signal);
        return [&, binding = subscribed.back()] { removed.push_back(binding); };
    };
    std::vector<BoostRule> rows;
    for (int i = -1; i <= 64; ++i) rows.push_back(rule(i));
    f.bind(rows);
    expect(m.handles.size() == 73 && subscribed == std::vector<Binding>{
        {7, city_founded}, {12, improvement_constructed},
        {14, gold_changed}, {15, unit_created}, {15, gold_changed},
        {23, unit_promoted}, {24, unit_promoted}, {26, government_changed}, {26, policy_enacted},
        {27, war_declared}, {34, continent_discovered},
        {40, policy_enacted},
        {44, alliance_declared}, {45, city_religion_changed}, {46, district_constructed},
        {50, research_agreement}, {53, war_declared},
        {54, improvement_constructed}, {54, district_constructed}, {55, great_person_activated},
        {56, city_religion_changed}, {57, player_activation}, {58, player_activation},
        {59, suzerain_changed}, {60, unit_created}, {60, improvement_constructed},
        {62, alliance_declared}, {62, alliance_level_changed}, {63, government_changed}},
        "all switch values, external subscription order, null names and unused kind 48");
    m.Uninitialize();
    expect(removed == subscribed, "ordinary handles preserve registration order");
    m.signals.natural_wonder.Emit(1);
    expect(f.lookups.empty(), "removed local listener");

    // A host binding can join a local signal between two stock callbacks.
    f.world.subscribe = [&](BoostSignal signal, const BoostRule& row) -> BoostHandle {
        if (signal != unit_created) return {};
        return m.signals.unit_created.Subscribe([&, kind = row.kind](const BoostUnit&) {
            f.awards.push_back(kind);
        });
    };
    f.bind({rule(28, 0), rule(15), rule(61, 0)});
    m.signals.unit_created.Emit({1, 4});
    expect(f.awards == IDs{28, 15, 61}, "host and local callbacks interleave by definition order");
    m.Uninitialize();
    m.signals.unit_created.Emit({1, 4});
    expect(f.awards.size() == 3, "detach mixed subscriptions");
}

void requirement_boosts() {
    BoostFixture f;
    auto& m = f.manager;
    auto first = std::make_shared<requirements::TestAll>();
    auto second = std::make_shared<requirements::TestAll>();
    f.world.alive_majors = f.players;
    IDs requests;
    f.world.requirement_set = [&](const BoostPlayer& player, std::string_view id) -> BoostSet {
        expect(id == "condition", "nonempty requirement ID");
        requests.push_back(player.effects.player);
        if (&player == &f.players[0]) return first;
        if (&player == &f.players[1]) return second;
        return {};
    };
    auto row = rule(38);
    row.requirement_set = "condition";
    f.bind({rule(38), row});
    expect(requests == IDs{1, 2, 3} && m.requirements.size() == 2, "one set per alive major, skip missing");
    first->SetState(requirements::MetOnce, true);
    first->SetState(requirements::NeverMet, true);
    expect(f.awards.empty(), "ignore triggered and unmet states");
    second->SetState(requirements::AlwaysMet, true);
    expect(f.awards == IDs{-38} && m.requirements.size() == 2, "nonfront subscriber remains");
    m.RemoveRequirement(second.get());
    expect(m.requirements.size() == 2, "no search past front");
    m.requirements.push_back({});
    first->SetState(requirements::Met, true);
    expect(f.awards == IDs{-38, 38} && m.requirements.size() == 1 &&
           m.requirements.front().set == second, "front removal and null compaction");
    m.RemoveRequirement(second.get());
    f.b.Reset(f.t);
    second->SetState(requirements::Met, true);
    expect(m.requirements.empty() && !f.b.boost_triggered[38], "removed listener stays detached");
    m.Reset();
    expect(m.requirements.size() == 2 && !f.b.boost_triggered[38], "no initial state poll");
    f.a.Reset(f.t);
    f.players[0].scratch = true;
    first->SetState(requirements::AlwaysMet, true);
    expect(!f.a.boost_triggered[38] && m.requirements.size() == 1, "live flags and removal after rejected award");
    m.Uninitialize();
    second->SetState(requirements::AlwaysMet, true);
    expect(!f.b.boost_triggered[38], "uninitialize detaches requirement");
}

template<class Game>
void archived(Game& game, Random& random) {
    for (const auto& row : game.definitions) {
        std::cout << row.hash << ' ' << row.era << ' ' << row.cost << ' ' << row.repeatable
                  << ' ' << row.hidden_until_prereq_complete << ' ' << row.random_prereqs
                  << ' ' << row.prerequisites.size() << ' ' << row.random_costs.size();
        for (auto id : row.prerequisites) std::cout << ' ' << id;
        for (auto cost : row.random_costs) std::cout << ' ' << cost;
        std::cout << '\n';
    }
    game.InitializeNewGame(random);
    if constexpr (std::is_same_v<Game, civics::GameCulture>) {
        game.ValidateCivics();
        game.InitializePostLoad();
    }
    std::cout << random.calls << ' ' << random.seed << '\n';
    for (const auto& node : game.nodes) {
        std::cout << node.GetType() << ' ' << node.IsActive() << ' ' << node.GetCost();
        for (auto ref : node.GetPrereqs()) std::cout << ' ' << ref;
        std::cout << '\n';
    }
    for (auto id : game.iteration) std::cout << id << ' ';
    std::cout << '\n';
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 3 && std::string_view(argv[1]) == "--tech-stream") {
            GameTechs techs;
            civics::GameCulture culture;
            LoadResearchCatalog(argv[2], techs, culture);
            research::stream::ReadTechs(std::cin, techs);
            expect(std::cin.peek() == EOF, "trailing technology data");
            research::stream::WriteTechs(std::cout, techs);
            return 0;
        }
        if (argc == 3 && std::string_view(argv[1]) == "--archive") {
            std::cin.exceptions(std::ios::failbit | std::ios::badbit);
            Random random;
            std::cin >> random.calls >> random.seed;
            civics::GameCulture culture;
            GameTechs techs;
            LoadResearchCatalog(argv[2], techs, culture);
            archived(culture, random);
            archived(techs, random);
            return 0;
        }
        expect(argc == 1, "unexpected arguments");
        graph_stream();
        tech_component();
        validate_techs();
        culture_component();
        validate_civics();
        tech_owner();
        nodes();
        fixed_graphs();
        player_reset();
        draws();
        random_graphs();
        listeners();
        combat_boosts();
        unit_boosts();
        building_boosts();
        city_boosts();
        contact_boosts();
        resource_boosts();
        owner_boosts();
        registration();
        requirement_boosts();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Boost::Manager
// XP2 test 0x2849900
void test_0x2849900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2849900";
}
// XP2 test 0x2849d10
void test_0x2849d10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2849d10";
}
// XP2 test 0x2849d40
void test_0x2849d40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2849d40";
}
// XP2 test 0x283ea20
void test_0x283ea20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x283ea20";
}
// XP2 test 0x283ea40
void test_0x283ea40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x283ea40";
}
// XP2 test 0x283ea60
void test_0x283ea60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x283ea60";
}
// XP2 test 0x283eae0
void test_0x283eae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x283eae0";
}
// XP2 test 0x283eb70
void test_0x283eb70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x283eb70";
}
// XP2 test 0x283eb80
void test_0x283eb80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x283eb80";
}
// XP2 test 0x2842da0
void test_0x2842da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2842da0";
}
// XP2 test 0x2842ed0
void test_0x2842ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2842ed0";
}
// XP2 test 0x2843050
void test_0x2843050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2843050";
}
// XP2 test 0x2843100
void test_0x2843100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2843100";
}
// XP2 test 0x2843160
void test_0x2843160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2843160";
}
// XP2 test 0x2843750
void test_0x2843750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2843750";
}
// XP2 test 0x2843940
void test_0x2843940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2843940";
}
// XP2 test 0x2843af0
void test_0x2843af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2843af0";
}
// XP2 test 0x2843d60
void test_0x2843d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2843d60";
}
// XP2 test 0x2843fb0
void test_0x2843fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2843fb0";
}
// XP2 test 0x2844070
void test_0x2844070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2844070";
}
// XP2 test 0x28440a0
void test_0x28440a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28440a0";
}
// XP2 test 0x2844120
void test_0x2844120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2844120";
}
// XP2 test 0x2844180
void test_0x2844180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2844180";
}
// XP2 test 0x2844300
void test_0x2844300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2844300";
}
// XP2 test 0x2844750
void test_0x2844750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2844750";
}
// XP2 test 0x28447e0
void test_0x28447e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28447e0";
}
// XP2 test 0x2844690
void test_0x2844690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2844690";
}
// XP2 test 0x2844c20
void test_0x2844c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2844c20";
}
// XP2 test 0x2844e70
void test_0x2844e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2844e70";
}
// XP2 test 0x2844ec0
void test_0x2844ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2844ec0";
}
// XP2 test 0x2844f00
void test_0x2844f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2844f00";
}
// XP2 test 0x2845060
void test_0x2845060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2845060";
}
// XP2 test 0x2842390
void test_0x2842390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2842390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement
// XP2 test 0x297f860
void test_0x297f860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297f860";
}
// XP2 test 0x297f9f0
void test_0x297f9f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297f9f0";
}
#endif // XP2 scaffold
