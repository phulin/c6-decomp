#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/Score/Player.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/Analysis/GraphPredicates.hpp"
#include "GameEffects/Requirements/ResearchHashes.hpp"
#include <unordered_set>
#include "GameCore/Congress/Manager.hpp"
#include "Simulation/Religion/Statistics.hpp"
#include "GameComponentFixture.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include <climits>
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Definition/ResearchCatalog.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "Serialization/ResearchStream.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Definition/StockCatalog.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {
using Tech = GameCore::TechTypes;
using Civic = GameCore::CivicTypes;

using namespace Simulation;
using namespace Simulation::Research;

void expect(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

using IDs = std::vector<std::int32_t>;

template<class Node, class Id>
void analysis_lifetime() {
    Node empty;
    expect(empty.nodeID == Id{-1} && empty.previousNodeID == Id{-1} &&
           empty.distanceCost == INT_MAX && empty.preReqs.empty(), "analysis node sentinels");
    Node original{Id{5}};
    const GameCore::Analysis::GreaterDistance<Node> greater;
    const GameCore::Analysis::MatchesNode<Node> matches{Id{5}};
    expect(matches(original) && !matches(empty), "graph compares the active ID");
    expect(!greater(&empty, &original) && greater(nullptr, &original) &&
           greater(&empty, nullptr) && greater(nullptr, nullptr), "equal costs and null branches");
    original.distanceCost = -1;
    expect(greater(&empty, &original) && !greater(&original, &empty), "signed descending costs");
    original.distanceCost = 9;
    original.previousNodeID = Id{1};
    original.preReqs = {Id{2}, Id{1}};
    Node copy{original};
    empty = original;
    original.preReqs.clear();
    Node moved{std::move(copy)};
    original = std::move(empty);
    for (const auto* node : {&original, &moved})
        expect(node->nodeID == Id{5} && node->previousNodeID == Id{1} && node->distanceCost == 9 &&
               node->preReqs.size() == 2 && node->preReqs.front() == Id{2}, "analysis node lifetime");
}

template<class Id, class Hash>
void research_hash() {
    static_assert(std::is_same_v<decltype(Hash{}(Id{})), int>);
    expect(Hash{}(Id{-1}) == -1 && Hash{}(Id{INT_MIN}) == INT_MIN && Hash{}(Id{42}) == 42,
           "research hash preserves the signed ID");
    std::unordered_set<Id, Hash> seen{Id{0}, Id{-1}, Id{0}};
    expect(seen.size() == 2 && seen.contains(Id{-1}) && !seen.contains(Id{1}), "unique requirement IDs");
}

void analysis_graphs() {
    research_hash<Tech, TechTypesHash>();
    research_hash<Civic, CivicTypesHash>();
    analysis_lifetime<GameCore::Analysis::Technology::GraphSearchNode, Tech>();
    analysis_lifetime<GameCore::Analysis::Civic::GraphSearchNode, Civic>();
    GameCore::Game::Techs techs{300};
    GameCore::Game::Culture culture{150};
    GameCore::Analysis::Manager analysis;
    analysis.Bind(techs, culture);
    analysis.InitializePostLoad();
    const auto& science = analysis.GetTechnology().Graph();
    const auto& civics = analysis.GetCivic().Graph();
    expect(science.empty() && civics.empty(), "analysis accepts empty active lists");

    techs.definitions = {{4}, {4}, {7}, {8}, {3}};
    Test::SetResearchNodes(techs, {{0}, {1}, {2, true, 5 * 256 + 1, {0, 1, 1}},
                                   {3, true, -256, {2, 0}}, {4}});
    techs.iteration = {Tech{3}, Tech{2}, Tech{0}, Tech{1}};
    culture.definitions = {{10}, {15}, {3}};
    Test::SetResearchNodes(culture, {{0}, {1, true, -256, {2, 0}}, {2}});
    culture.iteration = {Civic{0}, Civic{1}, Civic{2}};
    analysis.InitializePostLoad();
    expect(science.size() == 4 && science[0].nodeID == Tech{3} &&
           science[0].previousNodeID == Tech{0} && science[0].distanceCost == 12 &&
           science[0].preReqs == GameCore::Game::TechList{Tech{0}, Tech{2}},
           "active order and non-improving incoming edge");
    expect(science[1].distanceCost == 9 && science[1].previousNodeID == Tech{0} &&
           science[1].preReqs == GameCore::Game::TechList{Tech{1}, Tech{1}, Tech{0}},
           "last equal distance wins, duplicate edges survive, saved base cost floors");
    expect(civics.size() == 3 && civics[1].distanceCost == 18 &&
           civics[1].previousNodeID == Civic{2} &&
           civics[1].preReqs == GameCore::Game::CivicList{Civic{2}, Civic{0}},
           "civic base costs independent of speed");
    expect(techs.nodes[2].GetPrereqs().front() == Tech{0} &&
           techs.nodes[2].GetPrereqs().size() == 3, "analysis leaves source order intact");
    // The queue addresses vector slots directly, so restore canonical order
    // before following the shared and repeated edges.
    techs.iteration = {Tech{0}, Tech{1}, Tech{2}, Tech{3}};
    techs.definitions[3].hash = 0x123456;
    techs.definitions[3].SetCollectionIndex(3);
    analysis.Initialize();
    GameCore::Analysis::Technology::TechPath research{Tech{99}};
    GameCore::Analysis::Civic::CivicPath culture_path{Civic{99}};
    analysis.GetTechnology().FindFullResearchPath(Tech{0x123456}, research);
    analysis.GetCivic().FindFullCulturePath(Civic{1}, culture_path);
    expect(research == GameCore::Game::TechList{Tech{0}, Tech{1}, Tech{2}, Tech{3}} &&
           analysis.GetTechnology().ComputeScienceCost(research) == 21,
           "last prerequisite visit wins before reversal, saved base cost");
    expect(culture_path == GameCore::Game::CivicList{Civic{0}, Civic{2}, Civic{1}} &&
           analysis.GetCivic().ComputeCultureCost(culture_path) == 28,
           "civic path reverses the queue and excludes game speed");
    analysis.GetTechnology().FindFullResearchPath(Tech{4}, research);
    analysis.GetCivic().FindFullCulturePath(Civic{-1}, culture_path);
    expect(research.empty() && culture_path.empty() &&
           analysis.GetTechnology().ComputeScienceCost(research) == 0 &&
           analysis.GetCivic().ComputeCultureCost({Civic{0}, Civic{0}, Civic{99}}) == 19,
           "invalid graph indices clear paths, explicit costs retain repeats and missing rows");
    techs.iteration.clear();
    culture.iteration = {Civic{1}};
    analysis.InitializePostLoad();
    expect(science.empty() && civics.size() == 1 && civics[0].previousNodeID == Civic{-1} &&
           civics[0].distanceCost == INT_MAX && civics[0].preReqs.empty(),
           "reinitialize drops stale nodes and edges, unreachable node keeps sentinels");
    analysis.Uninitialize();
}

template<class Graph>
void dump_analysis(const Graph& graph) {
    for (const auto& node : graph) {
        std::cout << static_cast<int>(node.nodeID) << ' ' << static_cast<int>(node.previousNodeID)
                  << ' ' << node.distanceCost;
        for (auto id : node.preReqs) std::cout << ' ' << static_cast<int>(id);
        std::cout << '\n';
    }
}

void graph_stream() {
    using namespace Research::Stream;
    GameCore::Game::Techs graph;
    graph.definitions = {{33}, {15}, {77}};
    graph.definitions[0].hash = 0x12345678;
    graph.definitions[1].hash = 0xbcdef012;
    graph.definitions[2].hash = 0x12349876;
    Simulation::Test::SetResearchNodes(graph, {{1, false, -9, {2, 0, 2}}, {0}, {2}});
    graph.iteration = {Tech{0}, Tech{2}, Tech{1}, Tech{0}};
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
    GameCore::Game::TechNode node;
    std::stringstream one;
    WriteNode(one, graph, graph.nodes[0]);
    ReadNode(one, graph, node);
    expect(node.m_eType == Tech{1} && !node.m_bActive && node.m_xCost.raw == -9 && node.m_vPrereqs == GameCore::Game::TechList{Tech{2}, Tech{0}, Tech{2}},
           "node preserves signed raw cost and duplicate links");
    for (int version : {1, 2}) {
        std::stringstream old;
        MessageStream::Write(old, version);
        WriteTechnology(old, graph, 1);
        if (version == 2) MessageStream::Write(old, false);
        MessageStream::Write(old, 0);
        ReadNode(old, graph, node);
        expect(node.m_bActive == (version == 1) && node.m_xCost.raw == -256 && node.m_vPrereqs.empty(),
               "historical node defaults");
    }
    std::stringstream nodes;
    WriteNodes(nodes, graph);
    GameCore::Game::Techs loaded;
    loaded.definitions = graph.definitions;
    std::swap(loaded.definitions[0], loaded.definitions[1]);
    loaded.definitions.resize(2);
    ReadNodes(nodes, loaded);
    expect(loaded.nodes.size() == 3 && loaded.nodes[2].m_eType == Tech{no_tech} &&
           loaded.nodes.front().m_vPrereqs == GameCore::Game::TechList{Tech{-1}, Tech{1}, Tech{-1}}, "node sequence before validation");
    std::stringstream all;
    WriteTechs(all, graph);
    all.put('!');
    ReadTechs(all, loaded);
    expect(loaded.nodes.size() == 2 && loaded.nodes[0].m_eType == Tech{0} && loaded.nodes[1].m_eType == Tech{1} &&
           loaded.nodes[0].m_vPrereqs == GameCore::Game::TechList{Tech{1}} && loaded.iteration == GameCore::Game::TechList{Tech{1}, Tech{0}, Tech{1}} &&
           all.get() == '!', "full graph remaps definitions, validates deleted rows and preserves alignment");
}

void tech_component() {
    Components::Context context;
    GameCore::Random stream;
    stream.Initialize(2);
    GameCore::XP2::Game::Instance game{context, [](auto, auto) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    game.resolve_game = Simulation::Test::GameFactory;
    game.RegisterComponents();
    expect(game.techs_index == 25 && game.techs_hash == GameCore::Utilities::MakeHash("Techs") &&
           !GameCore::Game::Techs::Get(game) && !GameCore::Game::Techs::Edit(game), "typed access before creation");
    GameCore::Game::Techs::RegisterComponent(game, "Techs", [] { return GameCore::Game::Techs::CreateComponent().release(); });
    expect(game.techs_index == 25 && game.m_kComponentRegistry.size() == 34, "replace factory in place");
    game.resolve_map = Simulation::Test::MapFactory;
    game.CreateComponents();
    auto* t = GameCore::Game::Techs::Edit(game);
    expect(t && GameCore::Game::Techs::Get(game) == t && game.GetComponentByIndex(25) == t &&
           !game.GetComponentByIndex(34) && !game.GetComponentByIndex(UINT32_MAX) &&
           t->archive_id == 0x51ffff && t->nodes.empty(), "registered technology component and archive ID");
    t->BindGameplay(stream);
    t->definitions = {{12}};
    t->definitions[0].random_costs = {25, 35};
    t->iteration = {Tech{4}};
    t->nodes.emplace_back(Tech{4}, true, -1);
    t->Initialize(&game);
    expect(t->iteration.empty() && t->nodes.empty() && !stream.calls, "component init clears both vectors");
    t->InitializePostLoad();
    expect(t->iteration == GameCore::Game::TechList{Tech{0}} && t->GetTechCost(0) == 35 && stream.calls == 1,
           "both vectors absent rebuild the graph from gameplay RNG");
    t->iteration.push_back(static_cast<GameCore::TechTypes>(99));
    t->InitializePostLoad();
    expect(t->iteration == GameCore::Game::TechList{Tech{0}, Tech{99}} && stream.calls == 1, "populated post-load skips validation and RNG");
    t->iteration.clear();
    t->InitializePostLoad();
    expect(t->iteration == GameCore::Game::TechList{Tech{0}} && t->GetTechCost(0) == 25 && stream.calls == 2 &&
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
    GameCore::Random stream;
    stream.Initialize(2);
    Relics::Rules rules;
    Relics::Culture works{stream, rules};
    works.works.emplace_back(67, 0, "old", 12);
    Components::Context context;
    GameCore::XP2::Game::Instance game{context, [](auto, auto) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    game.resolve_game = Simulation::Test::GameFactory;
    game.RegisterComponents();
    std::vector<std::uint32_t> hashes;
    const auto index = [&](std::uint32_t key) {
        expect(works.works.empty(), "clear works before type lookups");
        hashes.push_back(key);
        return hashes.size() == 19 ? -1 : static_cast<int>(hashes.size());
    };
    expect(game.culture_index == 9 && game.culture_hash == GameCore::Utilities::MakeHash("Culture")
           && !GameCore::Game::Culture::Get(game) && !GameCore::Game::Culture::Edit(game), "culture registration");
    GameCore::Game::Culture::RegisterComponent(game, "Culture", [&] {
        auto component = GameCore::Game::Culture::CreateComponent();
        component->works = &works;
        component->slot_index = index;
        component->object_index = [&](std::uint32_t key) {
            expect(works.slots && works.slots->art == 1 && works.slots->product == 9,
                   "resolve slots before objects");
            return index(key);
        };
        return component.release();
    });
    game.resolve_map = Simulation::Test::MapFactory;
    game.CreateComponents();
    auto* live = GameCore::Game::Culture::Edit(game);
    expect(live && live == game.GetComponentByIndex(9) && GameCore::Game::Culture::Get(game) == live
           && live->archive_id == 0x5ffff && live->nodes.empty() && live->iteration.empty(),
           "culture factory binds the registered component and game archive");
    auto& c = *live;
    Simulation::Test::SetResearchNodes(c, {{8}});
    c.iteration = {Civic{8}};
    c.Initialize(&game);
    std::vector<std::uint32_t> expected;
    for (const auto* key : {"GREATWORKSLOT_ART", "GREATWORKSLOT_ARTIFACT", "GREATWORKSLOT_CATHEDRAL",
             "GREATWORKSLOT_MUSIC", "GREATWORKSLOT_PALACE", "GREATWORKSLOT_RELIC", "GREATWORKSLOT_WRITING",
             "GREATWORKSLOT_HERO", "GREATWORKSLOT_PRODUCT", "GREATWORKOBJECT_SCULPTURE",
             "GREATWORKOBJECT_PORTRAIT", "GREATWORKOBJECT_LANDSCAPE", "GREATWORKOBJECT_RELIGIOUS",
             "GREATWORKOBJECT_ARTIFACT", "GREATWORKOBJECT_WRITING", "GREATWORKOBJECT_MUSIC",
             "GREATWORKOBJECT_RELIC", "GREATWORKOBJECT_HERO", "GREATWORKOBJECT_PRODUCT"})
        expected.push_back(GameCore::Utilities::MakeHash(key));
    expect(hashes == expected && works.objects && works.objects->artifact == 14 &&
           works.RelicObject() == 17 && works.objects->product == -1 &&
           c.HasCivic(8) && c.iteration == GameCore::Game::CivicList{Civic{8}} && !stream.calls, "ordered lookups retain graph");
    c.definitions = {{12}};
    c.definitions[0].random_costs = {25, 35};
    c.InitializePostLoad();
    expect(c.HasCivic(8) && !stream.calls, "nonempty post-load does not validate or reroll");
    works.works.emplace_back(0, 1, "", 9);
    c.iteration.clear();
    c.InitializePostLoad();
    expect(c.iteration == GameCore::Game::CivicList{Civic{0}} && c.GetCivicCost(0) == 35 && stream.calls == 1,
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
    GameCore::Game::Culture game;
    const auto key = static_cast<Simulation::Civics::CivicId>(0xabcd0123u);
    game.definitions = {{53}, {5}, {9}, {2}};
    game.definitions[0].hash = key;
    game.definitions[1].present = false;
    game.definitions[3].hash = 1;
    Simulation::Test::SetResearchNodes(game, {{1}, {2, false, -23, {3, -1, key, 1, 3, 99}}, {key}, {2}, {77}});
    game.iteration = {Civic{99}, Civic{0}, Civic{3}, Civic{1}, Civic{key}, Civic{0}, Civic{-1}};
    const auto& node = game.nodes[1];
    expect(node.GetType() == Civic{2} && !node.IsActive() && node.GetCost().GetRaw() == -23 &&
           &node.GetPrereqs() == &node.m_vPrereqs && Simulation::Civics::Detail::MatchesCivic(node, 2) &&
           !Simulation::Civics::Detail::MatchesCivic(node, 7), "node fields and exact lookup predicate");
    expect(game.FindCivic(key) == &game.definitions[0] && game.FindCivic(3) == &game.definitions[3] &&
           !game.FindCivic(1) && !game.FindCivic(99) && game.GetCivicCost(1) == -1 &&
           game.GetCivicCost(key) == 53, "index before hash, including null entries");
    expect(Simulation::Civics::Detail::InvalidCivicNode(game, game.nodes[0]) &&
           !Simulation::Civics::Detail::InvalidCivicNode(game, node) &&
           Simulation::Civics::Detail::InvalidIterationCivic(game, 1) && !Simulation::Civics::Detail::InvalidIterationCivic(game, key) &&
           Simulation::Civics::Detail::InvalidCivicPrereq(game, -1) && !Simulation::Civics::Detail::InvalidCivicPrereq(game, 3),
           "independent filters use definition presence");
    game.ValidateCivics();
    expect(game.nodes.size() == 3 && game.nodes[0].m_eType == Civic{2} && !game.nodes[0].m_bActive &&
           game.nodes[0].m_xCost.raw == -23 && game.nodes[0].m_vPrereqs == GameCore::Game::CivicList{Civic{3}, Civic{key}, Civic{3}} &&
           game.nodes[1].m_eType == Civic{key} && game.nodes[2].m_eType == Civic{2} && game.HasCivic(2) &&
           game.iteration == GameCore::Game::CivicList{Civic{0}, Civic{3}, Civic{key}, Civic{0}}, "filter without deduplication or cross-list checks");
    game.definitions.clear();
    game.ValidateCivics();
    expect(game.iteration.empty() && game.nodes.empty(), "no surviving definitions");
}

void validate_techs() {
    GameCore::Game::Techs t;
    const TechId hash = static_cast<TechId>(0xf0421021u);
    t.definitions = {{40}, {55}, {23}, {18}};
    t.definitions[0].hash = hash;
    t.definitions[1].present = false;
    t.definitions[2].hash = 1;
    Simulation::Test::SetResearchNodes(t, {{-1}, {1}, {2, false, 123, {1, 3, -1, 3, 42, hash}}, {hash}, {2}, {42}});
    t.iteration = {Tech{1}, Tech{2}, Tech{42}, Tech{0}, Tech{3}, Tech{2}, Tech{hash}, Tech{-1}};
    expect(t.FindTechnology(hash) == &t.definitions[0] && t.FindTechnology(2) == &t.definitions[2] &&
           !t.FindTechnology(1) && !t.FindTechnology(42), "index first even for a null slot, then hash");
    expect(Research::Detail::InvalidTechNode(t, t.nodes.front()) && !Research::Detail::InvalidTechNode(t, t.nodes[2]) &&
           Research::Detail::InvalidIterationTech(t, 1) && !Research::Detail::InvalidIterationTech(t, hash) &&
           Research::Detail::InvalidPrereq(t, 42) && !Research::Detail::InvalidPrereq(t, 3), "independent validation predicates");
    t.ValidateTechs();
    expect(t.nodes.size() == 3 && t.nodes[0].m_eType == Tech{2} && !t.nodes[0].m_bActive && t.nodes[0].m_xCost.raw == 123 &&
           t.nodes[0].m_vPrereqs == GameCore::Game::TechList{Tech{3}, Tech{3}, Tech{hash}} && t.nodes[1].m_eType == Tech{hash} && t.nodes[2].m_eType == Tech{2} &&
           t.iteration == GameCore::Game::TechList{Tech{2}, Tech{0}, Tech{3}, Tech{2}, Tech{hash}}, "stable filters preserve duplicates and unpaired definitions");
    expect(t.begin() == t.iteration.begin() && t.end() == t.iteration.end() && t.GetTechCost(hash) == 40,
           "iteration range and definition fallback on a saved hash");
    GameCore::Player::Techs player{t};
    expect(!player.CanResearch(t, hash), "research takes collection indexes only");
    t.definitions.clear();
    t.ValidateTechs();
    expect(t.nodes.empty() && t.begin() == t.end(), "missing catalog removes everything");
}

void tech_owner() {
    GameCore::Game::Techs t;
    t.definitions = {{22}, {88}};
    GameCore::Player::Instance first, second;
    first.id = 42;
    first.ever_alive = true;
    GameCore::Player::Techs p{&second};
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

template<class Node, class Type>
void node_lifetime() {
    using GameCore::FixedPoint;
    using List = eastl::vector<Type>;
    Node empty;
    expect(empty.GetType() == Type{-1} && empty.IsActive() && empty.GetCost() == FixedPoint{-1} &&
           empty.GetPrereqs().empty(), "default node sentinels");

    Node source{Type{7}, false, FixedPoint::FromRaw(-17)};
    source.m_vPrereqs = {Type{2}, Type{1}, Type{2}};
    const auto intact = [](const Node& node) {
        return node.GetType() == Type{7} && !node.IsActive() && node.GetCost().GetRaw() == -17 &&
               node.GetPrereqs() == List{Type{2}, Type{1}, Type{2}};
    };
    Node copy{source};
    empty.AddPrereq(Type{5});
    expect(&(empty = source) == &empty, "copy assignment returns destination");
    source.m_vPrereqs.clear();
    expect(intact(copy) && intact(empty), "independent copies retain duplicate links and signed cost");

    const auto* links = copy.GetPrereqs().data();
    Node moved{std::move(copy)};
    expect(intact(moved) && moved.GetPrereqs().data() == links, "move construction transfers storage");
    expect(&(empty = std::move(moved)) == &empty && intact(empty) && empty.GetPrereqs().data() == links,
           "move assignment replaces populated storage");
    copy.AddPrereq(Type{9});
    expect(intact(empty), "moved-from node can be reused");
}

void nodes() {
    GameCore::Game::TechNode empty;
    GameCore::Game::TechNode populated{Tech{3}, false, GameCore::FixedPoint::FromRaw(-7)};
    expect(empty.GetType() == Tech{no_tech} && empty.GetCost().GetRaw() == -256 && empty.IsActive() &&
           empty.GetPrereqs().empty() && populated.GetType() == Tech{3} && !populated.IsActive() &&
           populated.GetCost().GetRaw() == -7, "default and typed node fields");
    populated.AddPrereq(Tech{4});
    expect(populated.GetPrereqs().data() == populated.m_vPrereqs.data() &&
           Research::Detail::MatchesPrereq(Tech{4}, Tech{4}) && !Research::Detail::MatchesPrereq(Tech{4}, Tech{5}) &&
           Research::Detail::MatchesTech(populated, 3) && !Research::Detail::MatchesTech(populated, 4) &&
           Research::Detail::MatchesEditableTech(populated, 3) && !Research::Detail::MatchesEditableTech(populated, 4),
           "prerequisite view and fallback predicates");
    GameCore::Game::Techs t;
    GameCore::Game::Culture c;
    Simulation::Test::SetResearchNodes(t, {{1}, {1}, {3}, {8}, {-1}});
    Simulation::Test::SetResearchNodes(c, {{1}, {1}, {3}, {8}, {-1}});
    auto* tech = t.EditTechNode(1);
    auto* civic = c.EditCivicNode(1);
    expect(tech == &t.nodes[1] && t.EditTechNode(3) == &t.nodes[2] &&
           !t.EditTechNode(7) && !t.EditTechNode(-1), "mutable tech lookup");
    expect(civic == &c.nodes[1] && c.EditCivicNode(3) == &c.nodes[2] &&
           !c.EditCivicNode(7) && !c.EditCivicNode(-1), "mutable civic lookup");
    for (int id : {3, 2, 3, 1}) {
        tech->AddPrereq(Tech{id});
        civic->AddPrereq(Civic{id});
    }
    expect(tech->m_vPrereqs == GameCore::Game::TechList{Tech{3}, Tech{2}, Tech{1}} && civic->m_vPrereqs == GameCore::Game::CivicList{Civic{3}, Civic{2}, Civic{1}},
           "first occurrence including self");
    t.iteration = {Tech{1}, Tech{2}};
    c.iteration = {Civic{1}, Civic{2}};
    t.ClearTechs();
    c.ClearCivics();
    expect(t.nodes.empty() && c.nodes.empty() && t.iteration.empty() && c.iteration.empty(),
           "clear graph and iteration");
}

void fixed_graphs() {
    GameCore::Random random;
    GameCore::Game::Techs t;
    GameCore::Game::Culture c;
    t.definitions = {{40}, {25}, {25}, {20}};
    c.definitions = {{40}, {25}, {25}, {20}};
    t.definitions[1].present = c.definitions[1].present = false;
    GameCore::Definition::TechnologyPrereq tech[5];
    GameCore::Definition::CivicPrereq civic[5];
    for (unsigned i = 0; i < 4; ++i) {
        t.definitions[i].SetCollectionIndex(i);
        c.definitions[i].SetCollectionIndex(i);
        tech[i].SetPrereqTechReference(&t.definitions[i]);
        civic[i].SetPrereqCivicReference(&c.definitions[i]);
    }
    for (int i : {3, 1, 4, 2, 3}) {
        t.definitions[0].prerequisites.push_back(&tech[i]);
        c.definitions[0].prerequisites.push_back(&civic[i]);
    }
    t.definitions[3].random_prereqs = c.definitions[3].random_prereqs = true;
    t.definitions[3].prerequisites.push_back(&tech[0]);
    c.definitions[3].prerequisites.push_back(&civic[0]);
    Simulation::Test::SetResearchNodes(t, {{23}});
    Simulation::Test::SetResearchNodes(c, {{45}});
    t.InitializeNewGame(random);
    c.InitializeNewGame(random);
    expect(t.GetNumTechs() == 4 && c.GetNumCivics() == 4 && t.nodes.size() == 3 &&
           c.nodes.size() == 3 && t.iteration == GameCore::Game::TechList{Tech{0}, Tech{2}, Tech{3}} && c.iteration == GameCore::Game::CivicList{Civic{0}, Civic{2}, Civic{3}},
           "definition count includes null slots and iteration skips them");
    expect(t.nodes[0].m_vPrereqs == GameCore::Game::TechList{Tech{3}, Tech{2}} && c.nodes[0].m_vPrereqs == GameCore::Game::CivicList{Civic{3}, Civic{2}} &&
           t.nodes[2].m_vPrereqs.empty() && c.nodes[2].m_vPrereqs.empty() &&
           random.calls == 0, "ordered static links and no pool for cheapest group");
    GameCore::Player::Techs techs(t);
    GameCore::Player::Culture culture(c);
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
    Simulation::Test::SetResearchNodes(t, {{0}});
    c.iteration = {Civic{0}};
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
    GameCore::Game::Techs t;
    t.definitions.resize(3);
    GameCore::Player::Techs p(t);
    p.queue = {2, 1};
    p.modified_boost = p.overflow_q8 = p.science_rate_change_q8 = 77;
    p.free_boosts_on_new_era = p.repeated = p.free_boost_wonder_era = 9;
    p.acquired[0] = p.boost_triggered[0] = true;
    p.progress_q8[0] = 91;
    t.definitions.resize(2);
    p.Reset(t);
    expect(p == GameCore::Player::Techs(t) && p.acquired == std::vector<bool>(2) &&
           p.boost_triggered == std::vector<bool>(2) && p.progress_q8 == IDs{0, 0},
           "fresh player and reset of populated player");
}

template<class Type>
void weighted_draws(auto draw) {
    GameCore::Random random;
    random.Initialize(2);
    GameCore::Utilities::WeightedVector<Type, 1> options;
    options.push_back(Type{2}, 1);
    options.push_back(Type{5}, 1);
    expect(draw(options, random) == Type{5} && draw(options, random) == Type{2}, "weight threshold is strict");
    options.clear();
    options.push_back(Type{4}, 1);
    options.push_back(Type{8}, 65536);
    expect(draw(options, random) == Type{4} && draw({}, random) == Type{0} &&
           random.calls == 4 && random.seed == 2993822286u, "16 bit total and empty pool");
}

void draws() {
    GameCore::Utilities::WeightedVector<GameCore::FixedPoint, 1> costs;
    costs.push_back(1, 1);
    costs.push_back(2, 1);
    GameCore::Random random;
    random.Initialize(2);
    expect(ChooseRandomCost(costs, random).GetRaw() == 512, "random cost in whole units");
    costs.clear();
    costs.push_back(GameCore::FixedPoint::FromRaw(41), 1);
    expect(ChooseRandomCost(costs, random).GetRaw() == 41 && random.seed == 1495354192u &&
           random.calls == 2, "cost draws include singleton");
    try {
        (void)ChooseRandomCost({}, random);
        throw std::runtime_error("empty random cost pool accepted");
    } catch (const std::invalid_argument&) {
        expect(random.calls == 2, "empty cost pool rejected before draw");
    }
    weighted_draws<Tech>(ChooseTechByWeight);
    weighted_draws<Civic>(ChooseCivicByWeight);
}

template<class Game>
void ordered_groups() {
    using List = decltype(Game::iteration);
    using Type = typename List::value_type;
    Game game;
    game.definitions = {{40}, {20}, {-2}, {99}, {-2}, {40}};
    game.definitions[3].random_costs = {20, 20, 10};
    for (auto& row : game.definitions) row.random_prereqs = true;
    GameCore::Random random;
    random.Initialize(2);
    game.InitializeNewGame(random);
    expect(game.iteration == List{Type{0}, Type{1}, Type{2}, Type{3}, Type{4}, Type{5}} &&
           game.nodes[3].GetCost() == GameCore::FixedPoint{20}, "cost assignment preserves catalog order");
    expect(game.nodes[2].GetPrereqs().empty() && game.nodes[4].GetPrereqs().empty() &&
           game.nodes[1].GetPrereqs() == List{Type{4}} && game.nodes[3].GetPrereqs() == List{Type{2}} &&
           game.nodes[0].GetPrereqs() == List{Type{1}} && game.nodes[5].GetPrereqs() == List{Type{3}},
           "signed cost order, first-seen ties and a fresh pool per group");
    expect(random.calls == 9 && random.seed == 3478047627u, "one cost draw and four count/weight pairs");
}

void random_graphs() {
    GameCore::Game::Techs t;
    GameCore::Game::Culture c;
    GameCore::Random random;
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
    expect(t.nodes[0].m_xCost.raw == 25600 && t.GetTechCost(0) == 100 &&
           random.calls == 1 && random.seed == 2207042835u, "row order and live random cost");
    t.definitions[0].random_costs.clear();
    c.definitions = {{80}, {20}, {20}};
    t.definitions[0].random_prereqs = c.definitions[0].random_prereqs = true;
    random.Initialize(182);
    t.BuildTechs(random);
    expect(t.nodes[0].m_vPrereqs == GameCore::Game::TechList{Tech{1}} && random.seed == 6836365 && random.calls == 3,
           "repeated weighted tech draw uses RNG without adding duplicate");
    random.Initialize(182);
    c.BuildCivics(random);
    expect(c.nodes[0].m_vPrereqs == GameCore::Game::CivicList{Civic{1}} && random.seed == 6836365 && random.calls == 3,
           "repeated weighted civic draw uses RNG without adding duplicate");
    t.definitions.push_back(t.definitions[0]);
    random.Initialize(1);
    t.InitializeNewGame(random);
    expect(t.nodes[0].m_vPrereqs == GameCore::Game::TechList{Tech{2}} && t.nodes[3].m_vPrereqs == GameCore::Game::TechList{Tech{1}} &&
           random.calls == 4 && random.seed == 3295386429u, "weights persist across sibling nodes");
    c.definitions.assign(258, {20});
    for (auto& row : c.definitions) row.random_prereqs = true;
    c.definitions[0].cost = 10;
    c.InitializeNewGame(random);
    expect(c.nodes.back().m_vPrereqs.empty() && random.calls == 4,
           "tiny ratio truncates to zero before ceiling");
}

void boost_component() {
    Components::Context context;
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    BoostWorld world{techs, culture, {{BoostRule::research_tech}}};
    GameCore::XP2::Game::Instance game{context, [](auto, auto) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    game.resolve_game = Simulation::Test::GameFactory;
    game.RegisterComponents();
    expect(game.boost_index == 33 && game.boost_hash == GameCore::Utilities::MakeHash("BoostManager")
           && !GameCore::Boost::Manager::Get(game) && !GameCore::Boost::Manager::Edit(game), "boost registration");
    GameCore::Boost::Manager::RegisterComponent(game, "BoostManager", [] { return GameCore::Boost::Manager::CreateComponent().release(); });
    game.resolve_map = Simulation::Test::MapFactory;
    game.CreateComponents();
    auto* live = GameCore::Boost::Manager::Edit(game);
    expect(live && live == GameCore::Boost::Manager::Get(game) && game.GetComponentByIndex(33) == live
           && live->handles.empty() && live->requirements.empty() && !live->GetParent()
           && !live->EditParent(), "empty live manager before parent binding");
    live->world = &world;
    live->Initialize(&game);
    expect(live->EditParent() == &game && live->GetParent() == &game && live->handles.size() == 1,
           "game component initializes subscriptions on its bound world");
    game.UninitializeComponents();
    GameCore::Game::Signals signals;
    world.game_signals = &signals;
    world.definitions = {{4}};
    {
        auto detached = GameCore::Boost::Manager::CreateComponent();
        detached->world = &world;
        detached->Initialize(&game);
        expect(!signals.building_constructed.Empty(), "registered boost listener");
    }
    expect(signals.building_constructed.Empty(), "destruction releases a live subscription");
    expect(live->handles.empty() && live->GetParent() == &game, "game shutdown removes subscriptions");
}

void listeners() {
    GameCore::Random random;
    GameCore::Game::Techs t;
    GameCore::Game::Culture c;
    t.definitions = {{10}, {40}, {40}};
    c.definitions = {{10}, {40}, {40}};
    t.boosts = {{1, 50}, {2, 50}};
    c.boosts = {{1, 50}, {2, 50}};
    t.InitializeNewGame(random);
    c.InitializeNewGame(random);
    GameCore::Player::Techs techs(t);
    GameCore::Player::Culture culture(c);
    GameCore::Boost::Manager manager;
    Research::ResearchEffects effects{.player = 3, .boost_manager = &manager};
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
    manager.Subscribe(world);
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
    auto set = std::make_shared<GameEffects::RequirementSets::TestAll>();
    manager.requirements = {{set, [&] { order.push_back(1); }}, {}, {set, [&] { order.push_back(2); }}};
    manager.handles.push_back([&] {
        expect(manager.requirements.empty(), "requirements released before handles");
        order.push_back(3);
        manager.world = nullptr;
    });
    manager.Reset();
    expect(manager.world == &world && order == IDs{1, 2, 3} && manager.handles.size() == 3,
           "reset restores original parent and renews listeners");
    techs.Reset(t);
    culture = GameCore::Player::Culture(c);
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
    GameCore::Random random;
    GameCore::Game::Techs t;
    GameCore::Game::Culture c;
    GameCore::Player::Techs a{t}, b{t};
    GameCore::Player::Culture culture{c};
    Research::ResearchEffects first{.player = 1}, second{.player = 2}, third{.player = 3};
    GameCore::Player::Treasury treasury{1};
    GameCore::Player::Congress congress;
    Score::Player score;
    GameCore::Player::Stats stats{treasury, congress}, other_stats{treasury, congress};
    Policies::Rules unit_policy_rules{};
    Initialization::GrantPlayer unit_roster;
    BoostPlayer players[3];
    BoostWorld world{t, c};
    GameCore::Boost::Manager manager;
    IDs lookups, awards;

    BoostFixture()
        : unit_roster{GameCore::Player::Treasury{1}, GameCore::Player::Religion{1}, GameCore::Player::Techs{t},
                      GameCore::Player::Culture{c}, Policies::PlayerPolicies{unit_policy_rules}},
          players{BoostPlayer{a, culture, first, false, false, true, &stats},
                  BoostPlayer{b, culture, second, false, false, true, &other_stats},
                  BoostPlayer{b, culture, third}} {
        t.definitions.resize(64, {40});
        for (int i = 0; i < 64; ++i) t.boosts.push_back({i, 50});
        t.InitializeNewGame(random);
        a.Reset(t);
        b.Reset(t);
        unit_roster.build_units.resize(64);
        for (std::size_t i = 0; i < unit_roster.build_units.size(); ++i)
            unit_roster.build_units[i] = static_cast<std::int32_t>(i);
        players[0].unit_roster = &unit_roster;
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
        manager.Subscribe(world);
    }

    void add_unit(std::int32_t owner, std::int32_t type, std::int32_t id) {
        unit_roster.units.emplace(id, GameCore::Unit::Instance{owner, type, static_cast<Simulation::Movement::Id>(id)});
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
    f.unit_roster.build_units[3] = 8;
    f.unit_roster.build_units[4] = 9;
    f.add_unit(1, 8, 0);
    IDs replacement_queries;
    f.world.same_or_replacement = [&](int base, int actual) {
        replacement_queries.push_back(100);
        return base == 3 && actual == 8;
    };
    m.OnUnitCreated(unit, rule(9));
    m.OnUnitCreated({1, 3}, own);
    m.OnUnitCreated(unit, own);
    expect(replacement_queries == IDs{100, 100} && f.unit_roster.GetBuildUnit(3) == 8 &&
           f.unit_roster.GetNumUnitsOfType(8) == 1 && f.awards.empty(),
           "live unit replacement and count reject insufficient units");
    f.add_unit(1, 8, 1);
    f.lookups.clear();
    m.OnUnitCreated(unit, own);
    expect(f.lookups == IDs{1, 1} && f.awards == IDs{9}, "resolve owner again before award");
    m.CheckForTwoUnitTypes(unit, own);
    m.CheckForTwoUnitTypes(unit, two);
    expect(f.unit_roster.GetNumUnitsOfType(3) == 0 && f.unit_roster.GetNumUnitsOfType(4) == 0 &&
           !f.a.boost_triggered[3], "two type boost reads live original type counts");
    f.add_unit(1, 3, 2);
    f.add_unit(1, 4, 3);
    m.CheckForTwoUnitTypes(unit, two);
    m.OnEncounterUnit(1, 7, rule(1, 1, 3));
    expect(f.awards == IDs{9, 3}, "positive pair and failed encounter");
    m.OnEncounterUnit(1, 8, rule(1, 1, 3));
    f.world.barbarian_camp = 6;
    m.OnCampDestroyed(5, unit, rule(6));
    expect(f.awards == IDs{9, 3, 1}, "encounter replacement and camp mismatch");
    m.OnCampDestroyed(6, unit, rule(6));
    expect(f.a.boost_triggered[6], "camp owner");

    Combat::MeleeUnit corps{}, army{};
    corps.combat = army.combat = 1;
    corps.formation = Combat::MilitaryFormation::corps;
    army.formation = Combat::MilitaryFormation::army;
    Stats::Unit military[]{{corps, 3, 2}, {army, 3, 2}, {army, 3, 0}, {corps, 3, 0}};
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
    Test::ConstructionFixture game;
    GameCore::City::Instance city{{1, 40}, game.grants.State(1).religion};
    city.buildings.entries = {{}, {7, -1, true}};
    Score::CityView cities[]{{city.city, city.buildings}};
    Score::BuildingDefinition flags[]{{false}, {true}};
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
    GameCore::Player::Districts player{zones, {}};
    const int replacements[]{1, 1};
    player.build_districts = replacements;
    PlotYield::DistrictState state{0};
    DistrictWork work{state, game.p->index};
    GameCore::City::Districts districts{player, game.yields, {&work}};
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

    Relics::Rules slots;
    slots.buildings.resize(2);
    slots.buildings[1].rows = {{0, 1, 10}};
    Relics::Culture works{game.gameplay, slots};
    works.works.emplace_back(0, 1, "", 0);
    Relics::Buildings collection{city.identity, city.buildings, {{1, {{0}}}}};
    Tourism::Rules rules{game.cities};
    rules.great_works = &works;
    Tourism::City view{city, rules, &collection};
    Tourism::Player tourism_player{1, {&view, 1}};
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
    works.themed = [&](const Relics::Buildings&, int type) { m.signals.building_themed.Emit(city, type); };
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
    GameCore::City::Buildings buildings{};
    Score::CityView cities[]{{small, buildings}, {large, buildings}};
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

    Score::DistrictDefinition definitions[]{{false}, {true}, {true}, {true}};
    Score::District districts[]{{0, true, false}, {1, true, false}, {1, true, true},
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

    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::Trade::Manager trade{map};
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
    PlotYield::Plot plot{.owner = 1, .improvement = 8};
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
    f.world.improvement = [&](const PlotYield::Plot& p, int type, const BoostRule& r) {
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

void map_boosts() {
    Test::ConstructionFixture game;
    BoostFixture f;
    auto& m = f.manager;
    auto& signals = game.game.GetSignals();
    f.world.game_signals = &signals;
    f.world.build = &game.builder;
    const int slots[]{1, 0, 2};
    f.world.district_air_slots = slots;
    auto& plot = game.plot;
    plot.owner = 1;
    plot.continent = 3;
    auto& tile = game.cities.plots.at(game.p->index);
    tile.improvement_owner = 2;
    game.builder.definitions.resize(2);
    game.builder.definitions[1].air_slots = 1;
    plot.improvement = 1;
    auto& first = game.cities.players[1];
    game.cities.players[2].home_continent = -1;
    PlotYield::DistrictState state{0};
    plot.district = &state;
    const auto index = game.p->index;
    auto air = rule(54);
    first.home_continent = 4;
    m.CheckAirbaseForeignContinent(index, air);
    state.type = 1;
    m.CheckAirbaseForeignContinent(index, air);
    state.type = 2;
    first.home_continent = -1;
    m.CheckAirbaseForeignContinent(index, air);
    first.home_continent = 3;
    m.CheckAirbaseForeignContinent(index, air);
    expect(f.awards.empty(), "district overrides improvement, center, slots, unknown and domestic capital");
    first.home_continent = 2;
    m.CheckAirbaseForeignContinent(index, air);
    plot.district = nullptr;
    tile.improvement_owner = -1;
    m.CheckAirbaseForeignContinent(index, air);
    expect(f.awards == IDs{54}, "district credits plot owner, missing improvement owner skipped");
    tile.improvement_owner = 2;
    m.CheckAirbaseForeignContinent(index, air);
    expect(f.awards == IDs{54, -54}, "improvement owner can have an unknown capital continent");

    GameCore::City::Instance city{{1, 41}, game.grants.State(1).religion};
    city.identity.location = {5, 6};
    tile.water = true;
    tile.landmass = 4;
    game.cities.landmass_sizes[4] = 9;
    m.CheckCoastalCity(city, false, rule(7));
    game.cities.landmass_sizes[4] = 10;
    f.lookups.clear();
    m.CheckCoastalCity(city, true, rule(7));
    expect(f.lookups.empty() && f.awards.size() == 2, "copied city and sea below default minimum");
    m.CheckCoastalCity(city, false, rule(7));
    expect(f.awards.back() == 7, "coastal land at minimum water size");

    auto appeal = rule(46, 4);
    BoostDistrict site{1, 2, false, index};
    plot.appeal = 4;
    m.CheckDistrictMinAppeal(site, appeal);
    appeal.district = 1;
    m.CheckDistrictMinAppeal(site, appeal);
    game.defs.districts[1].replaced_by = {2};
    plot.appeal = 3;
    m.CheckDistrictMinAppeal(site, appeal);
    expect(f.awards.size() == 3, "missing and unrelated references, replacement below appeal");
    plot.appeal = 4;
    m.CheckDistrictMinAppeal(site, appeal);
    expect(f.awards.back() == 46, "replacement district qualifies at minimum appeal");

    f.congress.id = 1;
    f.world.barbarian_camp = 0;
    plot.pillaged = true;
    m.CheckNumImprovements(plot, 1, rule(12));
    PlotYield::Plot unowned;
    m.CheckNumImprovements(unowned, 1, rule(12, 0));
    expect(f.awards.size() == 4, "unowned and pillaged plots");
    plot.pillaged = false;
    m.CheckNumImprovements(plot, 99, rule(12));
    expect(f.awards.back() == 12, "improved tile count ignores construction type");

    auto both = rule(60, 99, 5);
    f.unit_roster.build_units[5] = 9;
    m.CheckUnitAndImprovement(1, both);
    both.improvement = 1;
    m.CheckUnitAndImprovement(-1, both);
    m.CheckUnitAndImprovement(1, both);
    expect(f.unit_roster.GetBuildUnit(5) == 9 && f.unit_roster.GetNumUnitsOfType(9) == 0 &&
           f.awards.size() == 5, "reference guards and live replacement count");
    f.add_unit(1, 9, 0);
    both.resource = 0;
    m.CheckUnitAndImprovement(1, both);
    plot.resource = 0;
    plot.owner = 2;
    m.CheckUnitAndImprovement(1, both);
    expect(f.awards.size() == 5, "resource and plot owner must match");
    plot.owner = 1;
    plot.pillaged = true;
    m.CheckUnitAndImprovement(1, both);
    expect(f.awards.back() == 60, "combined condition includes pillaged improvements");

    f.bind({rule(7), rule(12), appeal, air, both});
    const auto calls = f.random.GetCallCount();
    signals.city_built.Emit(&city, false);
    plot.pillaged = false;
    signals.improvement_constructed.Emit(game.p, {99, 2, -1, false});
    plot.district = &state;
    DistrictWork work{state, index};
    signals.district_constructed.Emit(&work, false);
    expect(f.awards == IDs{7, 12, -54, 60, 46, 54}, "live construction order and event owner selection");
    both.resource = -1;
    plot.resource = -1;
    f.bind({both});
    GameCore::Unit::Instance unit{1, 4, 1};
    signals.unit_created.Emit(&unit, nullptr);
    expect(f.awards == IDs{60} && f.random.GetCallCount() == calls, "unit signal, optional resource, no draws");
    f.world.game_signals = nullptr;
    f.bind({rule(12), air, both, appeal});
    plot.district = nullptr;
    m.signals.improvement_constructed.Emit(plot, 1);
    plot.district = &state;
    m.signals.district_constructed.Emit(site);
    expect(f.awards == IDs{12, -54, 60, 54, 46}, "local signals use the same plot and row order");
    m.Uninitialize();
}

void player_boosts() {
    Test::ConstructionFixture game;
    BoostFixture f;
    auto& m = f.manager;
    auto& signals = game.game.GetSignals();
    f.world.game_signals = &signals;
    f.world.religions = &game.religions;
    f.world.policies = &game.policies;
    const std::uint32_t tiers[]{0x11111111, 0xf0000000};
    f.world.government_tier_hashes = tiers;
    game.policies.governments.resize(1);
    auto& government = game.policies.governments.front();
    government.hash = 0x12345678;
    auto tier = rule(63);
    m.CheckGovernmentTier(&f.players[0], 0, tier);
    tier.government_tier_hash = tiers[1];
    m.CheckGovernmentTier(&f.players[0], 0, tier);
    government.tier = 3;
    m.CheckGovernmentTier(&f.players[0], 0, tier);
    government.tier = 0;
    m.CheckGovernmentTier(&f.players[0], 0, tier);
    government.tier = 1;
    m.CheckGovernmentTier(nullptr, 0, tier);
    m.CheckGovernmentTier(&f.players[0], -1, tier);
    m.CheckGovernmentTier(&f.players[0], 2, tier);
    expect(f.awards.empty(), "missing government, player, unresolved or wrong tier");
    m.CheckGovernmentTier(&f.players[0], government.hash, tier);
    expect(f.awards == IDs{63}, "government and tier hashes");

    auto& grant = game.grants.State(1);
    grant.statistics = &f.stats;
    grant.build_units = {1};
    game.config.slots[1].level = Initialization::major;
    game.processor.players[1].valid = true;
    const auto bound = game.grants.FindBoostPlayer(1);
    auto& roster = game.game.players[1];
    expect(bound && bound->roster == &roster && bound->major && bound->stats == &f.stats &&
           bound->unit_roster == &grant && bound->unit_roster->GetBuildUnit(0) == 1 &&
           bound->unit_roster->GetNumUnitsOfType(1) == 0, "starting grant player bindings");
    game.grants.State(Initialization::Initializer::scratch_id);
    expect(game.grants.FindBoostPlayer(Initialization::Initializer::scratch_id)->scratch,
           "starting grants preserve the scratch player exclusion");
    f.players[0].roster = bound->roster;
    roster.found_continents = {true, false, false};
    m.OnContinentDiscovered(1, 2, rule(34));
    expect(f.awards.size() == 1, "first continent");
    roster.found_continents[1] = true;
    m.OnContinentDiscovered(1, 2, rule(34));
    expect(f.awards.back() == 34, "discovery reads live flags independently of event continent");

    PlotYield::GreatPeople people{{{0, 1}, {1, 2}}};
    f.score.id = 1;
    f.score.great_people = &people;
    m.CheckGreatPersonCount({1, 9}, rule(55, 2));
    expect(f.awards.size() == 2, "foreign Great Person excluded");
    people.timeline.push_back({2, 1});
    m.CheckGreatPersonCount({1, 9}, rule(55, 2));
    expect(f.awards.back() == 55, "earned count spans classes");

    GameCore::Player::Religion owner{1};
    Simulation::Religion::ReligionStats stats{owner, game.religions};
    f.score.faith = &stats;
    game.religions.religions.Edit().push_back({3, 1, {5, 6}});
    GameCore::City::Religion* cities[]{&game.city.faith};
    game.religions.ever_alive_cities = cities;
    m.CheckNumCitiesFollowingYourReligion(4, rule(45, 0));
    m.CheckNumCitiesFollowingYourReligion(3, rule(45));
    expect(f.awards.size() == 3, "missing religion and no following cities");
    game.city.faith.majority = 3;
    m.CheckNumCitiesFollowingYourReligion(3, rule(45));
    expect(f.awards.back() == 45, "foreign city credits founder");

    f.bind({rule(34), rule(45), rule(55, 2), tier});
    signals.find_new_continent.Emit(1, 1);
    game.religions.city_changed_religion.Emit(&game.city.faith, 4, 3);
    GameCore::Unit::Instance unit{1, 9, 0};
    signals.great_person_created.Emit(&unit, 4, 2, 100);
    signals.government_enacted.Emit(1, 0);
    expect(f.awards == IDs{34, 45, 55, 63}, "live discovery, new majority, creation and government");
    m.Uninitialize();
}

void diplomatic_boosts() {
    BoostFixture f;
    auto& m = f.manager;
    f.players[0].major = false;
    m.OnDOW(1, 2, 0, rule(27));
    m.OnAllianceDeclared(1, 2, rule(44));
    f.players[0].major = true;
    f.players[1].major = false;
    m.OnAllianceDeclared(1, 2, rule(44));
    for (auto war : {0xfb189687u, 0x01f4de45u, 0x1d3fe969u, 0x4396d725u, 0x73b8c966u})
        m.OnDOW(1, 2, war, rule(53));
    m.OnDOW(1, 2, 0, rule(44));
    expect(f.awards.empty(), "major checks, unrelated kind and excluded war hashes");
    m.OnDOW(1, 2, 0, rule(27));
    m.OnDOW(1, 2, 0x1d3fe968, rule(53));
    f.players[1].major = true;
    m.OnAllianceDeclared(1, 2, rule(44));
    expect(f.awards == IDs{-27, 53, 44, -44}, "war target, initiator, then both major allies");

    GameCore::Game::DiplomaticRelations relations{4};
    GameCore::Player::Diplomacy players[4];
    for (int id = 0; id < 4; ++id) {
        players[id].player = id;
        relations.players[id] = &players[id];
        players[id].alliance_points.resize(4);
    }
    relations.level_two = 10;
    relations.level_three = 20;
    f.world.relations = &relations;
    f.world.alive_majors = f.players;
    players[1].alliance_points[2] = 20;
    players[1].alliance_points[3] = 9;
    relations.alliance_types.at(relations.index(1, 3)) = 1;
    f.lookups.clear();
    m.HaveAllianceLevelNum(-1, 2, rule(62, 2));
    m.HaveAllianceLevelNum(1, -1, rule(62, 2));
    expect(f.lookups.empty(), "missing alliance participant before either lookup");
    m.HaveAllianceLevelNum(1, 2, rule(62, 2));
    expect(f.awards.size() == 4, "inactive high level and active low level");
    players[1].alliance_points[3] = 10;
    m.HaveAllianceLevelNum(1, 2, rule(62, 2));
    expect(f.awards.back() == 62, "third-party active alliance qualifies independently");

    GameCore::Game::Signals live;
    f.world.game_signals = &live;
    f.bind({rule(27), rule(53), rule(44), rule(62, 2)});
    live.war_declared.Emit(1, 2, 0, true);
    m.signals.alliance_declared.Emit(1, 2);
    expect(f.awards == IDs{-27, 53, 44, -44, 62}, "declaration callbacks in row order");
    relations.alliance_types.at(relations.index(2, 3)) = 1;
    players[2].alliance_points[3] = 10;
    m.signals.alliance_level_changed.Emit(1, 2);
    expect(f.awards.back() == -62, "level event rescans both participants");
    m.Uninitialize();
    expect(live.war_declared.Empty() && m.signals.alliance_declared.Empty(), "detach live and local listeners");
}

void scenario_boosts() {
    Test::ConstructionFixture game;
    BoostFixture f;
    auto& m = f.manager;
    auto& signals = game.game.GetSignals();
    f.world.game = &game.game;
    f.world.game_signals = &signals;
    f.world.religions = &game.religions;
    game.game.allocation = {1};
    game.game.lists.alive = game.game.lists.ever_alive = {1};
    GameCore::Map::Player::Visibility::Manager visibility{game.game};
    visibility.Initialize(game.map.GetGridWidth(), game.map.GetGridHeight(), true, false);
    f.world.visibility = &visibility;
    auto sheep = rule(58, 3);
    sheep.resource = 2;
    int suzerains[]{1, 2, 1, -1};
    f.world.alive_suzerains = suzerains;
    f.c.definitions = {{40}, {40}};
    f.c.boosts = {{0, 50}, {1, 50}};
    f.c.InitializeNewGame(f.random);
    f.culture = GameCore::Player::Culture(f.c);
    const BoostRule crown_colony{.kind = 14, .civic = 0, .num_items = 15};
    const BoostRule federation{.kind = 14, .civic = 1, .num_items = 30};
    f.bind({crown_colony, federation, rule(26, 4), rule(56), rule(57, 45), sheep, rule(59, 3)});
    game.processor.turn = 44;
    m.CheckTurnNumber(1, rule(57, 45));
    expect(f.lookups.empty(), "turn threshold before player lookup");
    m.CheckNumPolicies(nullptr, rule(26, 0));
    m.CheckNumCityStatesSuzerain(nullptr, rule(59, 0));
    auto& treasury = f.unit_roster.treasury;
    GameCore::City::Gold city[]{{15 * 256 - 1}};
    expect(treasury.DoTaxForGold({.cities = city}) == 0, "calculate net income");
    m.CheckGoldProfit(1, crown_colony);
    expect(treasury.GetLastIncome() == 15 * 256 - 1 && !f.culture.boost_triggered[0],
           "fractional income below Crown Colony threshold");
    auto& policies = f.unit_roster.policies;
    policies.current = 0;
    policies.slots.resize(3);
    m.CheckNumPolicies(&f.players[0], rule(26, 4));
    m.CheckNumCityStatesSuzerain(&f.players[0], rule(59, 3));
    auto& view = visibility.EditVisibility(1);
    for (int i : {0, 16, 1}) visibility.SetRevealedResourceType(1, i, 2);
    for (int i : {0, 16, 2}) view.SetGroupRevealed(Visibility::own, i, true);
    m.CheckResourceRevealed(1, sheep);
    auto gold = rule(58, 0);
    gold.resource = 3;
    m.CheckResourceRevealed(1, gold);
    GameCore::City::Instance record{WorkerCityID{1, 12}, f.unit_roster.religion};
    GameCore::City::Religion* cities[]{&record.faith};
    game.religions.ever_alive_cities = cities;
    m.OnHaveMajorityReligion(1, rule(56));
    expect(f.awards.empty(), "income, slots, tributaries, revealed resource matches and majority gates");
    city[0].yield_q8 = 15 * 256;
    expect(treasury.DoTaxForGold({.cities = city}) == 0, "calculate net income");
    signals.player_treasury_changed.Emit(1, -900);
    expect(f.culture.progress_q8[0] == 20 * 256 && !f.culture.boost_triggered[1],
           "Crown Colony earns half its cost while Federation remains locked");
    policies.slots.resize(4);
    signals.government_enacted.Emit(1, -1);
    record.faith.majority = 3;
    game.religions.city_changed_religion.Emit(&record.faith, 0, -1);
    game.processor.turn = 45;
    view.SetGroupRevealed(Visibility::own, 1, true);
    signals.player_turn_start.Emit(1);
    suzerains[3] = 1;
    signals.gave_influence_token.Emit(1, 2, 0, 2, false);
    expect(f.awards == IDs{26, 56, 57, 58, 59}, "current state and activation definition order");
    signals.player_turn_start.Emit(1);
    expect(f.awards.size() == 5, "duplicate boosts suppressed");
    f.bind({rule(26, 4)});
    game.game.players[1].id = 1;
    signals.policy_enacted.Emit(&game.game.players[1], -1);
    expect(f.awards == IDs{26}, "enactment rechecks total slots");
    m.Uninitialize();
    f.lookups.clear();
    signals.policy_enacted.Emit(&game.game.players[1], 0);
    game.religions.city_changed_religion.Emit(&record.faith, 0, 3);
    signals.player_turn_start.Emit(1);
    signals.player_treasury_changed.Emit(1, 900);
    signals.gave_influence_token.Emit(1, 2, 1, 2, true);
    expect(f.lookups.empty(), "detach scenario listeners");
}

void event_boosts() {
    Test::ConstructionFixture game;
    auto& signals = game.game.GetSignals();
    auto& grants = game.grants;
    auto& techs = game.techs;
    techs.definitions.resize(53, {40});
    for (int id : {15, 23, 24, 40, 50, 51, 52}) techs.boosts.push_back({id, 50});
    techs.InitializeNewGame(game.gameplay);
    game.policies.policies = {{.type = 0}, {.type = 1}};
    game.policies.allows_any = {true, false};
    auto policy = rule(40);
    policy.government_slot_type = 1;
    const auto gold = rule(15, 20, 0);
    GameCore::Boost::Manager manager;
    BoostWorld world{techs, game.culture, {gold, rule(23, 3), rule(24, 3), policy, rule(50), rule(51)}};
    world.game_signals = &signals;
    world.policies = &game.policies;
    IDs lookups, awards;
    world.player = [&](int id) {
        lookups.push_back(id);
        return grants.FindBoostPlayer(id);
    };
    grants.boost_manager = &manager;
    for (int id : {1, 2}) {
        game.game.players[id].id = id;
        game.processor.players[id].valid = true;
        game.config.slots[id].level = Initialization::major;
        grants.State(id).research_effects.boost = [&, id](BoostReport report, int tech, int, int) {
            if (report == BoostReport::triggered) awards.push_back(id == 1 ? tech : -tech);
        };
    }
    auto& first = game.game.players[1];
    auto& second = game.game.players[2];
    auto& a = grants.State(1);
    auto& b = grants.State(2);
    manager.Subscribe(world);
    const auto draws = game.gameplay.GetCallCount();
    a.build_units = {1};
    auto& unit = a.units.emplace(4, GameCore::Unit::Instance{1, 0, 4}).first->second;
    a.treasury.SetGoldBalance(21 * 256);
    manager.CheckGoldAndUnit(1, gold);
    expect(awards.empty(), "original type does not satisfy a replaced unit requirement");
    a.units.emplace(5, GameCore::Unit::Instance{1, 1, 5});
    a.treasury.SetGoldBalance(21 * 256 - 1);
    signals.player_treasury_changed.Emit(1, 99);
    expect(awards.empty(), "whole balance must strictly exceed threshold");
    a.treasury.SetGoldBalance(21 * 256);
    signals.unit_created.Emit(&unit, nullptr);
    expect(awards == IDs{15}, "creation checks all units of the owner's replacement type");
    b.build_units = {0};
    b.units.emplace(4, GameCore::Unit::Instance{2, 0, 4});
    b.treasury.SetGoldBalance(21 * 256);
    signals.player_treasury_changed.Emit(2, -1);
    expect(awards == IDs{15, -15}, "treasury signal uses owner balance, ignoring event amount");

    PlayerPromotions promotions{game.gameplay, 5, {}, {}};
    bool ready = false, notify = false;
    auto xp = GameCore::Unit::Experience::Create(unit, promotions, ready, notify);
    grants.experience = [&](GameCore::Unit::Instance& subject) -> GameCore::Unit::Experience& {
        expect(&subject == &unit, "experience belongs to event unit");
        return xp;
    };
    auto& moving = a.movement.units[unit.id];
    moving.domain = 2;
    xp.SetLevelAndExperience(2, 0);
    manager.CheckUnitLevel(&unit, 99, rule(23, 3));
    xp.SetLevelAndExperience(3, 0);
    signals.unit_promoted.Emit(&unit, 3);
    moving.domain = 1;
    signals.unit_promotion_earned.Emit(&unit, 99);
    expect(awards.size() == 2, "level threshold, distinct promotion signal and air exclusion");
    moving.domain = 2;
    signals.unit_promotion_earned.Emit(&unit, 0);
    expect(awards.back() == 23 && !a.techs.boost_triggered[24], "land at level threshold");
    moving.domain = 0;
    signals.unit_promotion_earned.Emit(&unit, 0);
    expect(awards.back() == 24, "naval domain");

    const auto owner = grants.FindBoostPlayer(1);
    manager.OnPolicyEnacted(nullptr, 1, policy);
    manager.OnPolicyEnacted(&*owner, -1, policy);
    manager.OnPolicyEnacted(&*owner, 2, policy);
    manager.OnPolicyEnacted(&*owner, 1, rule(40));
    signals.policy_enacted.Emit(&first, 0);
    expect(!a.techs.boost_triggered[40], "missing policy, unresolved slot and wildcard mismatch");
    signals.policy_enacted.Emit(&first, 1);
    expect(awards.back() == 40, "policy definition slot matches");

    lookups.clear();
    signals.research_agreement_declared.Emit(&first, &second);
    game.config.slots[2].level = 0;
    manager.OnResearchAgreement(&first, &second, rule(50));
    manager.OnResearchAgreement(&second, &first, rule(50));
    expect(lookups == IDs{1, 2, 2, 1} && awards.back() == 40, "resolve both, then require two majors");
    game.config.slots[2].level = Initialization::major;
    signals.research_agreement_ended.Emit(&second, &first);
    signals.research_agreement_ended.Emit(&second, &first);
    manager.CheckNationalPark(1, {-1, -1}, rule(52));
    signals.park_constructed.Emit(2, {0, 0});
    expect(awards == IDs{15, -15, 23, 24, 40, -50, 50, 52, -51}, "agreement order, deduplication and park owner");
    for (int award : awards) {
        const auto& player = award > 0 ? a : b;
        expect(player.techs.progress_q8[std::abs(award)] == 20 * 256, "owner receives half the research cost");
    }
    manager.Uninitialize();
    expect(game.gameplay.GetCallCount() == draws && signals.unit_created.Empty() &&
           signals.player_treasury_changed.Empty() && signals.unit_promotion_earned.Empty() &&
           signals.policy_enacted.Empty() && signals.research_agreement_ended.Empty() &&
           signals.park_constructed.Empty(), "no gameplay draws and all six signals detached");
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
    expect(m.handles.size() == 72 && subscribed == std::vector<Binding>{
        {15, unit_created}, {15, gold_changed}, {23, unit_promoted}, {24, unit_promoted},
        {40, policy_enacted}, {50, research_agreement}},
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
    auto first = std::make_shared<GameEffects::RequirementSets::TestAll>();
    auto second = std::make_shared<GameEffects::RequirementSets::TestAll>();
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
    expect(first.use_count() == 3 && second.use_count() == 3, "manager and moved callback retain each set");
    f.first.boost = [&](BoostReport report, int id, int, int) {
        if (report == BoostReport::triggered) {
            expect(first.use_count() == 5, "SetState guard and dispatch copy retain the set during the award");
            f.awards.push_back(id);
        }
    };
    first->SetState(GameEffects::RequirementState::MetOnce, true);
    first->SetState(GameEffects::RequirementState::NeverMet, true);
    expect(f.awards.empty(), "ignore triggered and unmet states");
    second->SetState(GameEffects::RequirementState::AlwaysMet, true);
    expect(f.awards == IDs{-38} && m.requirements.size() == 2, "nonfront subscriber remains");
    m.RemoveRequirement(second.get());
    expect(m.requirements.size() == 2, "no search past front");
    m.requirements.push_back({});
    first->SetState(GameEffects::RequirementState::Met, true);
    expect(first.use_count() == 1 && second.use_count() == 3, "front callback and dispatch copy released");
    expect(f.awards == IDs{-38, 38} && m.requirements.size() == 1 &&
           m.requirements.front().set == second, "front removal and null compaction");
    m.RemoveRequirement(second.get());
    f.b.Reset(f.t);
    second->SetState(GameEffects::RequirementState::Met, true);
    expect(m.requirements.empty() && !f.b.boost_triggered[38], "removed listener stays detached");
    m.Reset();
    expect(m.requirements.size() == 2 && !f.b.boost_triggered[38], "no initial state poll");
    f.a.Reset(f.t);
    f.players[0].scratch = true;
    first->SetState(GameEffects::RequirementState::AlwaysMet, true);
    expect(!f.a.boost_triggered[38] && m.requirements.size() == 1, "live flags and removal after rejected award");
    m.Uninitialize();
    second->SetState(GameEffects::RequirementState::AlwaysMet, true);
    expect(second.use_count() == 1 && !f.b.boost_triggered[38], "uninitialize releases and detaches requirement");
}

void stock_progression(const GameCore::Game::Techs& techs, const GameCore::Game::Culture& civics) {
    GameCore::Player::Instance owner;
    GameCore::Player::Techs research{&owner};
    research.Initialize(techs, owner);
    GameCore::Player::Culture culture{civics};
    GameCore::Player::Treasury treasury{0};
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Simulation::Economic{100}, {}};
    Simulation::PlayerUpkeep upkeep{techs, research, treasury, civics, culture, influence, resources};
    owner.upkeep = &upkeep;
    upkeep.science.beliefs_q8 = 10 * 256;
    const auto lookup = [&](std::string_view name) {
        for (auto type : techs.GetActiveTechs())
            if (techs.definitions.at(static_cast<int>(type)).type_name == name) return type;
        throw std::runtime_error("missing stock technology");
    };
    const auto pottery = lookup("TECH_POTTERY");
    const auto writing = lookup("TECH_WRITING");
    const auto currency = lookup("TECH_CURRENCY");
    expect(research.EstimateTurnsTo(currency) == 20 && !research.CanResearch(techs, static_cast<int>(writing)),
           "stock Pottery, Writing, Currency path");
    research.queue = {static_cast<int>(pottery)};
    research.DoResearch(techs, 25 * 256);
    expect(research.EstimateTurnsTo(currency) == 17 && research.CanResearch(techs, static_cast<int>(writing)),
           "stock completion changes estimate and eligibility");
}

template<class Game>
void archived(Game& game, GameCore::Random& random) {
    for (const auto& row : game.definitions) {
        std::cout << row.hash << ' ' << row.era << ' ' << row.cost << ' ' << row.repeatable
                  << ' ' << row.hidden_until_prereq_complete << ' ' << row.random_prereqs
                  << ' ' << row.prerequisites.GetCount() << ' ' << row.random_costs.size();
        for (const auto* link : row.prerequisites) {
            if constexpr (std::is_same_v<Game, GameCore::Game::Techs>)
                std::cout << ' ' << link->GetPrereqTechReference()->GetCollectionIndex();
            else
                std::cout << ' ' << link->GetPrereqCivicReference()->GetCollectionIndex();
        }
        for (auto cost : row.random_costs) std::cout << ' ' << cost;
        std::cout << ' ' << row.GetDatabaseRowId() << ' ' << row.GetCollectionIndex()
                  << ' ' << row.IsBarbarianFree() << ' ' << row.IsEmbarkAll()
                  << ' ' << row.ui_tree_row.has_value() << ' ' << row.ui_tree_row.value_or(0);
        if constexpr (std::is_same_v<Game, GameCore::Game::Techs>) std::cout << ' ' << row.IsCritical();
        const auto text = [](const std::optional<std::string>& value) {
            if (!value) {
                std::cout << " -1";
                return;
            }
            std::cout << ' ' << value->size();
            for (unsigned char byte : *value) std::cout << ' ' << static_cast<unsigned>(byte);
        };
        text(row.type_name);
        text(row.era_type);
        text(row.name);
        text(row.advisor_type);
        text(row.description);
        text(row.embark_unit_type);
        std::cout << '\n';
    }
    game.InitializeNewGame(random);
    if constexpr (std::is_same_v<Game, GameCore::Game::Culture>) {
        game.ValidateCivics();
        game.InitializePostLoad();
    }
    std::cout << random.calls << ' ' << random.seed << '\n';
    for (const auto& node : game.nodes) {
        std::cout << static_cast<int>(node.GetType()) << ' ' << node.IsActive() << ' ' << node.GetCost().GetRaw();
        for (auto ref : node.GetPrereqs()) std::cout << ' ' << static_cast<int>(ref);
        std::cout << '\n';
    }
    const auto& active = [&]() -> const auto& {
        if constexpr (std::is_same_v<Game, GameCore::Game::Culture>) return game.GetActiveCivics();
        else return game.GetActiveTechs();
    }();
    expect(&active == &game.iteration, "stock graph active list identity");
    for (auto id : active) std::cout << static_cast<int>(id) << ' ';
    std::cout << '\n';
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 3 && std::string_view(argv[1]) == "--tech-stream") {
            GameCore::Game::Techs techs;
            GameCore::Game::Culture culture;
            LoadResearchCatalog(argv[2], techs, culture);
            Research::Stream::ReadTechs(std::cin, techs);
            expect(std::cin.peek() == EOF, "trailing technology data");
            Research::Stream::WriteTechs(std::cout, techs);
            return 0;
        }
        if (argc == 3 && (std::string_view(argv[1]) == "--archive" || std::string_view(argv[1]) == "--repository")) {
            std::cin.exceptions(std::ios::failbit | std::ios::badbit);
            GameCore::Random random;
            std::cin >> random.calls >> random.seed;
            GameCore::Game::Culture culture;
            GameCore::Game::Techs techs;
            // Keep the repository's referenced prerequisite rows alive through both graph builds.
            std::unique_ptr<GameCore::Definition::Repository> repo;
            if (std::string_view(argv[1]) == "--repository")
                repo = Test::stock_catalog(argv[2], techs, culture);
            else
                LoadResearchCatalog(argv[2], techs, culture);
            archived(culture, random);
            archived(techs, random);
            GameCore::Analysis::Manager analysis;
            analysis.Bind(techs, culture);
            const auto calls = random.calls;
            const auto seed = random.seed;
            analysis.InitializePostLoad();
            expect(calls == random.calls && seed == random.seed, "analysis preserves gameplay RNG");
            dump_analysis(analysis.GetTechnology().Graph());
            dump_analysis(analysis.GetCivic().Graph());
            stock_progression(techs, culture);
            return 0;
        }
        expect(argc == 1, "unexpected arguments");
        analysis_graphs();
        graph_stream();
        tech_component();
        validate_techs();
        culture_component();
        validate_civics();
        tech_owner();
        node_lifetime<GameCore::Game::TechNode, Tech>();
        node_lifetime<GameCore::Game::CivicNode, Civic>();
        ordered_groups<GameCore::Game::Techs>();
        ordered_groups<GameCore::Game::Culture>();
        nodes();
        fixed_graphs();
        player_reset();
        draws();
        random_graphs();
        boost_component();
        listeners();
        combat_boosts();
        unit_boosts();
        building_boosts();
        city_boosts();
        contact_boosts();
        resource_boosts();
        owner_boosts();
        map_boosts();
        player_boosts();
        diplomatic_boosts();
        scenario_boosts();
        event_boosts();
        registration();
        requirement_boosts();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2842390 Manager::PublishTelemetry
