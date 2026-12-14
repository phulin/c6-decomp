#include "c6/research_init.hpp"
#include "c6/builder.hpp"
#include "c6/relations.hpp"
#include "c6/relics.hpp"
#include "c6/found_city.hpp"
#include "c6/player_events.hpp"
#include "c6/message_stream.hpp"
#include "c6/research_stream.hpp"
#include "c6/score.hpp"
#include "c6/starting_grants.hpp"
#include "c6/stats.hpp"
#include "c6/trade.hpp"

#include <algorithm>
#include <map>
#include <stdexcept>

namespace c6 {
namespace {

using Int = std::int32_t;
using research::WeightedPrereq;

Int Whole(Int cost) {
    return static_cast<Int>(static_cast<std::uint32_t>(cost) << 8);
}

// Shared body for the technology and civic specializations.
Int WeightedDraw(std::span<const WeightedPrereq> pool, Random& gameplay) {
    std::uint32_t sum = 0;
    for (const auto& entry : pool) sum += static_cast<std::uint32_t>(entry.weight);
    Int roll = gameplay.Get(static_cast<std::uint16_t>(sum));
    Int selected = 0;
    for (const auto& entry : pool) {
        selected = entry.type;
        roll = static_cast<Int>(std::int64_t{roll} - entry.weight);
        if (roll < 0) break;
    }
    return selected;
}

// The two builders use the same two passes, with different cost group limits.
// Resolved rows omit null random cost references and use -1 for null prereqs.
template<class Game, class Edit, class Draw>
void BuildGraph(Game& game, Random& gameplay, std::size_t limit, Edit edit, Draw draw) {
    std::map<Int, std::vector<Int>> groups;
    for (std::size_t index = 0; index < game.definitions.size(); ++index) {
        const auto& definition = game.definitions[index];
        if (!definition.present) continue;
        std::vector<Int> options;
        for (auto whole : definition.random_costs) {
            const auto cost = Whole(whole);
            const auto it = groups.find(cost);
            if (it == groups.end() || it->second.size() < limit) options.push_back(cost);
        }
        const auto cost = options.empty() ? Whole(definition.cost)
                                          : research::ChooseRandomCost(options, gameplay);
        const auto id = static_cast<Int>(index);
        game.nodes.push_back({id, true, cost});
        game.iteration.push_back(id);
        groups[cost].push_back(id);
    }

    const std::vector<Int>* previous = nullptr;
    for (const auto& [cost, ids] : groups) {
        std::vector<WeightedPrereq> pool;
        if (previous) {
            for (auto id : *previous) pool.push_back({id, 100});
        }
        previous = &ids;
        for (auto id : ids) {
            auto* node = (game.*edit)(id);
            const auto& definition = game.definitions[id];
            if (!node || !definition.present) continue;
            if (!definition.random_prereqs) {
                for (auto ref : definition.prerequisites) {
                    if (ref >= 0 && static_cast<std::size_t>(ref) < game.definitions.size()
                        && game.definitions[ref].present) node->AddPrereq(ref);
                }
                continue;
            }
            if (pool.empty()) continue;
            // Float to Q8 truncates before Ceil, including for ratios below 1/256.
            const float ratio = static_cast<float>(pool.size()) / static_cast<float>(ids.size());
            const auto q8 = static_cast<Int>(static_cast<std::int64_t>(ratio * 256.0f));
            if (q8 <= 0) continue;
            const auto bound = static_cast<std::uint16_t>((q8 >> 8) + ((q8 & 255) != 0));
            const auto count = std::min(pool.size(), std::size_t{gameplay.Get(bound)} + 1);
            for (std::size_t i = 0; i < count; ++i) {
                const auto prerequisite = draw(pool, gameplay);
                node->AddPrereq(prerequisite);
                // Retain even an already selected entry for the entire group.
                const auto selected = std::ranges::find(pool, prerequisite, &WeightedPrereq::type);
                if (selected != pool.end()) selected->weight = 1;
            }
        }
    }
}

} // namespace

namespace research {

// Linux XP2 RVA 0x297ad70
Int ChooseRandomCost(std::span<const Int> costs_q8, Random& gameplay) {
    if (costs_q8.empty()) throw std::invalid_argument("random cost pool is empty");
    return costs_q8[gameplay.Get(static_cast<std::uint16_t>(costs_q8.size()))];
}

// Linux XP2 RVA 0x2a2e740
TechId ChooseTechByWeight(std::span<const WeightedPrereq> pool, Random& gameplay) {
    return WeightedDraw(pool, gameplay);
}

// Linux XP2 RVA 0x297af80
civics::CivicId ChooseCivicByWeight(std::span<const WeightedPrereq> pool, Random& gameplay) {
    return WeightedDraw(pool, gameplay);
}

// Linux XP2 RVA 0x2a2c520
TechNode::TechNode() : type(no_tech) {}

// Linux XP2 RVA 0x2a2c550
TechNode::TechNode(TechId id, bool enabled, Int cost)
    : type(id), active(enabled), cost_q8(cost) {}

// Convenience for supplying an already populated graph.
TechNode::TechNode(TechId id, bool enabled, Int cost, std::vector<TechId> refs)
    : TechNode(id, enabled, cost) {
    prerequisites = std::move(refs);
}

// Linux XP2 RVA 0x2a2d730
bool detail::MatchesPrereq(TechId existing, TechId id) { return existing == id; }

// Linux XP2 RVA 0x2a2c580
void TechNode::AddPrereq(TechId id) {
    if (std::ranges::none_of(prerequisites, [id](TechId ref) { return detail::MatchesPrereq(ref, id); }))
        prerequisites.push_back(id);
}

// Linux XP2 RVA 0x2a2d760
bool detail::MatchesEditableTech(const TechNode& node, TechId id) { return node.GetType() == id; }

// Linux XP2 RVA 0x2a2d460
TechNode* GameTechs::EditTechNode(TechId id) {
    if (id == no_tech) return nullptr;
    if (static_cast<std::uint32_t>(id) < nodes.size() && nodes[id].GetType() == id) return &nodes[id];
    for (auto& node : nodes) if (detail::MatchesEditableTech(node, id)) return &node;
    return nullptr;
}

// Linux XP2 RVA 0x2a2d150
Int GameTechs::GetNumTechs() const {
    return static_cast<Int>(definitions.size());
}

// Linux XP2 RVA 0x2a2c260
void GameTechs::ClearTechs() {
    nodes.clear();
    iteration.clear();
}

// Linux XP2 RVA 0x2a2c3f0
const GameTechs* GameTechs::Get(const components::Game& game) {
    return dynamic_cast<const GameTechs*>(game.GetComponentByIndex(game.techs_index));
}

// Linux XP2 RVA 0x2a2c410
GameTechs* GameTechs::Edit(components::Game& game) {
    return dynamic_cast<GameTechs*>(game.EditComponentByIndex(game.techs_index));
}

// Linux XP2 RVA 0x2a2c430
void GameTechs::RegisterComponent(components::Game& game, const char* name, components::Factory create) {
    game.techs_index = game.RegisterComponent(name, std::move(create));
    game.techs_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x2a2c4b0
std::unique_ptr<GameTechs> GameTechs::CreateComponent(Random* gameplay, Int speed_percent) {
    auto component = std::make_unique<GameTechs>(speed_percent);
    component->gameplay_ = gameplay;
    return component;
}

// Linux XP2 RVA 0x2a2c8b0
void GameTechs::Initialize(Random* gameplay) {
    gameplay_ = gameplay;
    ClearTechs();
}

// Component adapters use the stream supplied by the factory.
void GameTechs::Initialize() { Initialize(gameplay_); }

void GameTechs::InitializeNewGame() {
    if (gameplay_) InitializeNewGame(*gameplay_);
    else ClearTechs();
}

// Linux XP2 RVA 0x2a2c8c0
void GameTechs::Uninitialize() { ClearTechs(); }

// Linux XP2 RVA 0x2a2d120
void GameTechs::InitializePostLoad() {
    if (iteration.empty() || nodes.empty()) InitializeNewGame();
}

// Linux XP2 RVA 0x2a2e040
bool detail::InvalidTechNode(const GameTechs& game, const TechNode& node) {
    return !game.FindTechnology(node.GetType());
}

// Linux XP2 RVA 0x2a2e100
bool detail::InvalidIterationTech(const GameTechs& game, TechId id) {
    return !game.FindTechnology(id);
}

// Linux XP2 RVA 0x2a2e1c0
bool detail::InvalidPrereq(const GameTechs& game, TechId id) {
    return !game.FindTechnology(id);
}

// Linux XP2 RVA 0x2a2c290
void GameTechs::ValidateTechs() {
    std::erase_if(nodes, [&](const TechNode& node) { return detail::InvalidTechNode(*this, node); });
    std::erase_if(iteration, [&](TechId id) { return detail::InvalidIterationTech(*this, id); });
    for (auto& node : nodes)
        std::erase_if(node.prerequisites, [&](TechId id) { return detail::InvalidPrereq(*this, id); });
}

namespace stream {
namespace {
using message_stream::Read;
using message_stream::Write;
constexpr Int current_version = 3;

void WriteList(std::ostream& out, const GameTechs& game, std::span<const TechId> list) {
    Write(out, static_cast<std::uint32_t>(list.size()));
    for (auto id : list) WriteTechnology(out, game, id);
}

void ReadList(std::istream& in, const GameTechs& game, std::vector<TechId>& list) {
    list.clear();
    std::uint32_t count;
    Read(in, count);
    for (std::uint32_t i = 0; i < count; ++i) ReadTechnology(in, game, list.emplace_back());
}
} // namespace

// Linux XP2 RVA 0x2016480
TechId HashToIndex(const GameTechs& game, std::uint32_t hash) {
    const auto* definition = game.FindTechnology(hash);
    return definition ? static_cast<TechId>(definition - game.definitions.data()) : no_tech;
}

// Linux XP2 RVA 0x20166e0
std::uint32_t IndexToHash(const GameTechs& game, TechId id) {
    const auto key = static_cast<std::uint32_t>(id);
    if (key < game.definitions.size()) {
        if (!game.definitions[key].present) throw std::invalid_argument("missing technology definition");
        return game.definitions[key].GetTypeHash();
    }
    return game.FindTechnology(key) ? key : UINT32_MAX;
}

// Linux XP2 RVA 0x200e200
void WriteIndexToHash(std::ostream& out, const GameTechs& game, TechId id) {
    Write(out, IndexToHash(game, id));
}

// Linux XP2 RVA 0x2d4eef0
std::ostream& WriteTechnology(std::ostream& out, const GameTechs& game, TechId id) {
    WriteIndexToHash(out, game, id);
    return out;
}

// Linux XP2 RVA 0x2d4ef20
std::istream& ReadTechnology(std::istream& in, const GameTechs& game, TechId& id) {
    std::uint32_t hash;
    Read(in, hash);
    id = HashToIndex(game, hash);
    return in;
}

// Linux XP2 RVA 0x2a2c0c0
std::ostream& WriteNode(std::ostream& out, const GameTechs& game, const TechNode& node) {
    Write(out, current_version);
    WriteTechnology(out, game, node.type);
    Write(out, node.active);
    Write(out, node.cost_q8);
    WriteList(out, game, node.prerequisites);
    return out;
}

// Linux XP2 RVA 0x2a2c120
std::istream& ReadNode(std::istream& in, const GameTechs& game, TechNode& node) {
    Int version;
    Read(in, version);
    ReadTechnology(in, game, node.type);
    if (version >= 2) Read(in, node.active);
    else node.active = true;
    if (version >= 3) Read(in, node.cost_q8);
    else node.cost_q8 = -256;
    ReadList(in, game, node.prerequisites);
    return in;
}

// Linux XP2 RVA 0x2a2e1e0
std::ostream& WriteNodes(std::ostream& out, const GameTechs& game) {
    Write(out, static_cast<std::uint32_t>(game.nodes.size()));
    for (const auto& node : game.nodes) WriteNode(out, game, node);
    return out;
}

// Linux XP2 RVA 0x2a2e240
std::istream& ReadNodes(std::istream& in, GameTechs& game) {
    game.nodes.clear();
    std::uint32_t count;
    Read(in, count);
    for (std::uint32_t i = 0; i < count; ++i) ReadNode(in, game, game.nodes.emplace_back());
    return in;
}

// Linux XP2 RVA 0x2a2c1b0
std::ostream& WriteTechs(std::ostream& out, const GameTechs& game) {
    Write(out, current_version);
    WriteNodes(out, game);
    WriteList(out, game, game.iteration);
    return out;
}

// Linux XP2 RVA 0x2a2c200
std::istream& ReadTechs(std::istream& in, GameTechs& game) {
    Int version;
    Read(in, version);
    game.ClearTechs();
    ReadNodes(in, game);
    ReadList(in, game, game.iteration);
    game.ValidateTechs();
    return in;
}

} // namespace stream

// Linux XP2 RVA 0x2a2d110
void GameTechs::Reset() {
    ClearTechs();
}

// Linux XP2 RVA 0x2a2c8e0
void GameTechs::BuildTechs(Random& gameplay, bool game_present) {
    ClearTechs();
    if (game_present) BuildGraph(*this, gameplay, 7, &GameTechs::EditTechNode, ChooseTechByWeight);
}

// Linux XP2 RVA 0x2a2c8d0
void GameTechs::InitializeNewGame(Random& gameplay, bool game_present) {
    BuildTechs(gameplay, game_present);
}

// Linux XP2 RVA 0x2b8a400
PlayerTechs::PlayerTechs(initialization::Player* parent) : parent_(parent) {}

// Linux XP2 RVA 0x2b8a8a0
void PlayerTechs::Initialize(const GameTechs& game, initialization::Player& player) {
    parent_ = &player;
    Reset(game);
    archive_id = player.IsParticipant()
        ? NotificationTarget{static_cast<std::int16_t>(GetPlayer().GetID()), 0x22, 0}.GetBits()
        : UINT32_MAX;
}

// Linux XP2 RVA 0x2b8a940
void PlayerTechs::Uninitialize() { archive_id = UINT32_MAX; }

// Linux XP2 RVA 0x2b8e280
const initialization::Player& PlayerTechs::GetPlayer() const {
    if (!parent_) throw std::logic_error("technology manager has no player");
    return *parent_;
}

// Linux XP2 RVA 0x2b8e6a0
initialization::Player& PlayerTechs::EditPlayer() {
    if (!parent_) throw std::logic_error("technology manager has no player");
    return *parent_;
}

// Linux XP2 RVA 0x2b8a280
void PlayerTechs::Reset(const GameTechs& game) {
    queue.clear();
    modified_boost = 0;
    overflow_q8 = 0;
    science_rate_change_q8 = 0;
    const auto count = game.GetNumTechs();
    acquired.assign(count, false);
    boost_triggered.assign(count, false);
    progress_q8.assign(count, 0);
    free_boosts_on_new_era = 0;
    repeated = 0;
    free_boost_wonder_era = 0;
}

} // namespace research

namespace civics {

// Linux XP2 RVA 0x2977450
void CivicNode::AddPrereq(CivicId id) {
    if (std::ranges::find(prerequisites, id) == prerequisites.end()) prerequisites.push_back(id);
}

// Linux XP2 RVA 0x29795b0
CivicNode* GameCulture::EditCivicNode(CivicId id) {
    return const_cast<CivicNode*>(GetCivicNode(id));
}

// Linux XP2 RVA 0x29783c0
Int GameCulture::GetNumCivics() const {
    return static_cast<Int>(definitions.size());
}

// Linux XP2 RVA 0x2977130
void GameCulture::ClearCivics() {
    nodes.clear();
    iteration.clear();
}

// Linux XP2 RVA 0x297a1d0
bool detail::InvalidCivicNode(const GameCulture& game, const CivicNode& node) {
    return !game.FindCivic(node.GetType());
}

// Linux XP2 RVA 0x297a290
bool detail::InvalidIterationCivic(const GameCulture& game, CivicId id) {
    return !game.FindCivic(id);
}

// Linux XP2 RVA 0x297a350
bool detail::InvalidCivicPrereq(const GameCulture& game, CivicId id) {
    return !game.FindCivic(id);
}

// Linux XP2 RVA 0x2977160
void GameCulture::ValidateCivics() {
    std::erase_if(nodes, [&](const CivicNode& node) { return detail::InvalidCivicNode(*this, node); });
    std::erase_if(iteration, [&](CivicId id) { return detail::InvalidIterationCivic(*this, id); });
    for (auto& node : nodes)
        std::erase_if(node.prerequisites, [&](CivicId id) { return detail::InvalidCivicPrereq(*this, id); });
}

// Component factories bind the shared game state and collection lookups before initialization.
// Linux XP2 RVA 0x29778d0
void GameCulture::Initialize() {
    if (!works || !slot_index || !object_index)
        throw std::logic_error("culture initialization requires Great Works and both type registries");
    works->works.clear();
    auto& slots = works->slots.emplace();
    slots.art = slot_index(0x699389cb);
    slots.artifact = slot_index(0x6868a539);
    slots.cathedral = slot_index(0x6db6854c);
    slots.music = slot_index(0x2f6c7bc9);
    slots.palace = slot_index(0xc8609506);
    slots.relic = slot_index(0x8abfc848);
    slots.writing = slot_index(0x00b22be8);
    slots.hero = slot_index(0xd8878949);
    slots.product = slot_index(0x3e60d2de);
    auto& objects = works->objects.emplace();
    objects.sculpture = object_index(0x05afb7a8);
    objects.portrait = object_index(0x14aa6b96);
    objects.landscape = object_index(0x1e0e0bf4);
    objects.religious = object_index(0xaca72322);
    objects.artifact = object_index(0xc90f3f41);
    objects.writing = object_index(0xb6bb2d49);
    objects.music = object_index(0xb487a51f);
    objects.relic = object_index(0x1154169e);
    objects.hero = object_index(0x579bef89);
    objects.product = object_index(0x8869d47f);
}

// Linux XP2 RVA 0x2977a60
void GameCulture::Uninitialize() {
    if (works) works->works.clear();
    ClearCivics();
}

// Adapter for the registered component's gameplay stream.
void GameCulture::InitializeNewGame() {
    if (works) InitializeNewGame(works->gameplay);
    else ClearCivics();
}

// Linux XP2 RVA 0x29782e0
void GameCulture::InitializePostLoad() {
    if (iteration.empty() || nodes.empty()) InitializeNewGame();
}

// Linux XP2 RVA 0x2977a90
void GameCulture::Reset() {
    ClearCivics();
}

// Linux XP2 RVA 0x2977ab0
void GameCulture::BuildCivics(Random& gameplay, bool game_present) {
    ClearCivics();
    if (game_present) BuildGraph(*this, gameplay, 6, &GameCulture::EditCivicNode,
                                 research::ChooseCivicByWeight);
}

// Linux XP2 RVA 0x2977aa0
void GameCulture::InitializeNewGame(Random& gameplay, bool game_present) {
    BuildCivics(gameplay, game_present);
}

} // namespace civics
} // namespace c6

namespace c6::research {

// Linux XP2 RVA 0x283ea60
void BoostManager::RegisterComponent(components::Game& game, const char* name, components::Factory create) {
    game.boost_index = game.RegisterComponent(name, std::move(create));
    game.boost_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x283ea20
const BoostManager* BoostManager::Get(const components::Game& game) {
    return dynamic_cast<const BoostManager*>(game.GetComponentByIndex(game.boost_index));
}

// Linux XP2 RVA 0x283ea40
BoostManager* BoostManager::Edit(components::Game& game) {
    return dynamic_cast<BoostManager*>(game.EditComponentByIndex(game.boost_index));
}

// Linux XP2 RVA 0x2849900
BoostManager::BoostManager() = default;

// Linux XP2 RVA 0x283eb70
const BoostWorld* BoostManager::GetParent() const { return parent; }

// Linux XP2 RVA 0x283eb80
BoostWorld* BoostManager::EditParent() { return parent; }

// Linux XP2 RVA 0x283eb90
void BoostManager::Initialize(BoostWorld* game) {
    if (!game) return;
    parent = game;
    handles.reserve(game->definitions.size() * 2);

    // Linux XP2 RVA 0x28417f0
    const auto keep = [this](BoostHandle handle) { handles.push_back(std::move(handle)); };
    auto& constructed = game->game_signals ? game->game_signals->building_constructed
                                           : signals.building_constructed;
    using enum BoostSignal;
    using Plot = plot_yield::Plot;
    auto* live = game->game_signals;
    auto& built = live ? live->city_built : signals.city_built;
    auto& wars = live ? live->war_declared : signals.war_declared;
    auto& discovery = live ? live->find_new_continent : signals.continent_discovered;
    auto& enacted = live ? live->government_enacted : signals.government_enacted;
    const auto improvement = [&](auto callback) {
        if (live && game->build) {
            keep(live->improvement_constructed.Subscribe(
                [game, callback](const Map::Plot* plot, const builder::Parameters& params) {
                    if (plot) callback(game->build->yields.plots.at(plot->index), params.type, plot->index);
                }));
        } else {
            keep(signals.improvement_constructed.Subscribe(
                [callback](const Plot& plot, Int type) { callback(plot, type, -1); }));
        }
    };
    const auto district = [&](auto callback) {
        if (live && game->build) {
            keep(live->district_constructed.Subscribe([game, callback](DistrictWork* work, bool) {
                if (work) callback(BoostDistrict{work->GetOwner(game->build->yields),
                                                 work->state.type, false, work->plot});
            }));
        } else keep(signals.district_constructed.Subscribe(callback));
    };
    for (const auto& row : game->definitions) {
        const auto external = [&](BoostSignal signal) {
            if (game->subscribe) keep(game->subscribe(signal, row));
        };
        switch (row.kind) {
        case 0:
            keep(signals.players_met.Subscribe(
                // Linux XP2 RVA 0x28480a0
                [this, row](const BoostPlayer& first, const BoostPlayer& second) {
                    OnCivsMet(first, second, row);
                }));
            break;
        case 1:
            keep(signals.unit_encountered.Subscribe(
                // Linux XP2 RVA 0x2846060
                [this, row](Int owner, Int type) { OnEncounterUnit(owner, type, row); }));
            break;
        case 2:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x2848fe0
                [this, row](const BoostUnit& unit) { OnUnitCreated(unit, row); }));
            break;
        case 3:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x2848840
                [this, row](const BoostUnit& unit) { CheckForTwoUnitTypes(unit, row); }));
            break;
        case 4:
            keep(constructed.Subscribe(
                // Linux XP2 RVA 0x2845990
                [this, row](found_city::Record* city, Int type, Int, bool) {
                    if (city) OnBuildingConstructed(*city, type, row);
                }));
            break;
        case 5:
            keep(signals.combat.Subscribe(
                // Linux XP2 RVA 0x2847dd0
                [this, row](const BoostCombat& result) { CheckKillWith(result, row); }));
            break;
        case 6:
            keep(signals.camp_destroyed.Subscribe(
                // Linux XP2 RVA 0x28457a0
                [this, row](Int type, const BoostUnit& unit) { OnCampDestroyed(type, unit, row); }));
            break;
        case 7:
            keep(built.Subscribe(
                // Linux XP2 RVA 0x2848e00
                [this, row](found_city::Record* city, bool copied) {
                    if (city) CheckCoastalCity(*city, copied, row);
                }));
            break;
        case 8:
            keep(signals.natural_wonder.Subscribe(
                // Linux XP2 RVA 0x2846170
                [this, row](Int owner) { TriggerFromPlayer(owner, row); }));
            break;
        case 9:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x2848930
                [this, row](const BoostUnit& unit) { OnUnitCreated(unit, row); }));
            break;
        case BoostRule::research_tech:
            keep(signals.technology.Subscribe(
                // Linux XP2 RVA 0x2848cf0
                [this, row](Int owner, TechId id) { OnResearchedTech(owner, id, row); }));
            break;
        case 11:
            keep(signals.improvement_constructed.Subscribe(
                // Linux XP2 RVA 0x2847b00
                [game, row](const Plot& plot, Int type) { game->improvement(plot, type, row); }));
            keep(signals.resource_revealed.Subscribe(
                // Linux XP2 RVA 0x2847bf0
                [this, row](const BoostPlayer& player, Int resource, const Plot& plot) {
                    PlayerResourceCheck(player, resource, plot, row);
                }));
            break;
        case 12:
            improvement(
                // Linux XP2 RVA 0x2848750
                [this, row](const Plot& plot, Int type, Int) { CheckNumImprovements(plot, type, row); });
            break;
        case 13:
            keep(signals.players_met.Subscribe(
                // Linux XP2 RVA 0x2848280
                [this, row](const BoostPlayer& first, const BoostPlayer& second) {
                    CheckPercentCivsMetAndDistrict(first, &second, row);
                }));
            keep(signals.district_constructed.Subscribe(
                // Linux XP2 RVA 0x2848370
                [this, row](const BoostDistrict& district) {
                    if (auto player = FindPlayer(district.owner))
                        CheckPercentCivsMetAndDistrict(*player, nullptr, row);
                }));
            break;
        case 14: external(gold_changed); break;
        case 15: external(unit_created); external(gold_changed); break;
        case 16:
            keep(constructed.Subscribe(
                // Linux XP2 RVA 0x2846ad0
                [this, row](found_city::Record* city, Int type, Int, bool) {
                    if (city) CheckNumBuildings(*city, type, row);
                }));
            break;
        case 17:
            keep(signals.pillaged.Subscribe(
                // Linux XP2 RVA 0x2848a20
                [this, row](const BoostUnit& unit) { TriggerFromUnit(unit, row); }));
            break;
        case 18:
            keep(signals.repaired.Subscribe(
                // Linux XP2 RVA 0x2848c00
                [this, row](const Plot& plot, Int) { TriggerFromPlot(plot, row); }));
            break;
        case 19:
            keep(signals.trade_route.Subscribe(
                // Linux XP2 RVA 0x2847fb0
                [this, row](WorkerCityID from, WorkerCityID to) { CheckNumTradeRoutes(from, to, row); }));
            break;
        case 20:
            keep(signals.district_constructed.Subscribe(
                // Linux XP2 RVA 0x2846e90
                [this, row](const BoostDistrict& district) { CheckNumDistricts(district, row); }));
            break;
        case 21:
            keep(signals.improvement_constructed.Subscribe(
                // Linux XP2 RVA 0x2847170
                [game, row](const Plot& plot, Int type) { game->improvement(plot, type, row); }));
            keep(signals.plot_acquired.Subscribe(
                // Linux XP2 RVA 0x2847260
                [game, row](const Plot& plot) { game->improvement(plot, plot.GetImprovementType(), row); }));
            keep(signals.repaired.Subscribe(
                // Linux XP2 RVA 0x2847370
                [game, row](const Plot& plot, Int type) { game->improvement(plot, type, row); }));
            break;
        case 22:
            keep(signals.district_constructed.Subscribe(
                // Linux XP2 RVA 0x2848570
                [this, row](const BoostDistrict& district) { CheckNumCities(district, row); }));
            break;
        case 23: case 24: external(unit_promoted); break;
        case 25:
            keep(signals.conquered_city.Subscribe(
                // Linux XP2 RVA 0x2845890
                [this, row](Int city_owner) { TriggerFromPlayer(city_owner, row); }));
            break;
        case 26: external(government_changed); external(policy_enacted); break;
        case 27:
            keep(wars.Subscribe(
                // Linux XP2 RVA 0x2848b10
                [this, row](Int a, Int b, std::uint32_t war, bool) { OnDOW(a, b, war, row); }));
            break;
        case 28:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x2847550
                [this, row](const BoostUnit& unit) { CheckNumLandUnits(unit, row); }));
            break;
        case 29:
            keep(signals.population_changed.Subscribe(
                // Linux XP2 RVA 0x2845f70
                [this, row](Int owner, const City& city, Int change) {
                    OnCityPopulationChanged(owner, city, change, row);
                }));
            break;
        case 30:
            keep(signals.population_changed.Subscribe(
                // Linux XP2 RVA 0x28456b0
                [this, row](Int owner, const City& city, Int change) {
                    OnCityPopulationChanged(owner, city, change, row);
                }));
            break;
        case 31:
            keep(constructed.Subscribe(
                // Linux XP2 RVA 0x2847a10
                [this, row](found_city::Record* city, Int type, Int, bool) {
                    if (city) CheckNumWonders(*city, type, row);
                }));
            break;
        case 32:
            keep(signals.pantheon.Subscribe(
                // Linux XP2 RVA 0x2845b90
                [this, row](Int owner) { TriggerFromPlayer(owner, row); }));
            break;
        case 33:
            keep(signals.district_constructed.Subscribe(
                // Linux XP2 RVA 0x2847910
                [this, row](const BoostDistrict& district) { CheckUniqueSpecialtyDistricts(district.owner, row); }));
            break;
        case 34:
            keep(discovery.Subscribe(
                // Linux XP2 RVA 0x2845d90
                [this, row](Int owner, Int continent) { OnContinentDiscovered(owner, continent, row); }));
            break;
        case 35:
            keep(signals.players_met.Subscribe(
                // Linux XP2 RVA 0x2848190
                [this, row](const BoostPlayer& first, const BoostPlayer& second) {
                    CheckNumCityStatesMet(first, &second, row);
                }));
            break;
        case 36:
            keep(signals.religion.Subscribe(
                // Linux XP2 RVA 0x2846260
                [this, row](Int owner) { TriggerFromPlayer(owner, row); }));
            break;
        case 37:
            keep(signals.combat.Subscribe(
                // Linux XP2 RVA 0x2848660
                [this, row](const BoostCombat& result) { CheckNumBarbKills(result, row); }));
            break;
        case 38:
            for (const auto& player : game->alive_majors) {
                if (row.requirement_set.empty() || !game->requirement_set) continue;
                auto set = game->requirement_set(player, row.requirement_set);
                if (!set) continue;
                auto unsubscribe = set->GetOnStateChanged().Subscribe(
                    // Linux XP2 RVA 0x28452b0
                    [this, row, &player, source = set.get()](const auto*, requirements::State,
                                                            requirements::State state) {
                        if (state == requirements::Met || state == requirements::AlwaysMet) {
                            TriggerBoost(row, &player);
                            RemoveRequirement(source);
                        }
                    });
                requirements.push_back({std::move(set), std::move(unsubscribe)});
            }
            break;
        case BoostRule::culturvate_civic:
            keep(signals.civic.Subscribe(
                // Linux XP2 RVA 0x2845c80
                [this, row](Int owner, civics::CivicId id) { OnCulturvatedCivic(owner, id, row); }));
            break;
        case 40: external(policy_enacted); break;
        case 41:
            keep(constructed.Subscribe(
                // Linux XP2 RVA 0x2846440
                [this, row](found_city::Record* city, Int type, Int, bool) {
                    if (city) CheckBuildingMountain(*city, type, row);
                }));
            break;
        case 42:
            keep(constructed.Subscribe(
                // Linux XP2 RVA 0x2846800
                [this, row](found_city::Record* city, Int type, Int, bool) {
                    if (city) CheckWonderPastEra(*city, type, row);
                }));
            break;
        case 43:
            keep(signals.artifact_extracted.Subscribe(
                // Linux XP2 RVA 0x28455c0
                [this, row](const BoostUnit& unit) { OnArtifactExtracted(unit, row); }));
            break;
        case 44:
            keep(signals.alliance_declared.Subscribe(
                // Linux XP2 RVA 0x2846350
                [this, row](Int a, Int b) { OnAllianceDeclared(a, b, row); }));
            break;
        case 45:
            if (game->religions) {
                keep(game->religions->city_changed_religion.Subscribe(
                    // Linux XP2 RVA 0x2846bc0
                    [this, row](const religion::CityReligion*, Int, Int current) {
                        CheckNumCitiesFollowingYourReligion(current, row);
                    }));
            } else keep(signals.city_changed_religion.Subscribe(
                [this, row](Int current) { CheckNumCitiesFollowingYourReligion(current, row); }));
            break;
        case 46:
            district(
                // Linux XP2 RVA 0x2846620
                [this, row](const BoostDistrict& site) { CheckDistrictMinAppeal(site, row); });
            break;
        case 47:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x2846cb0
                [this, row](const BoostUnit& unit) { CheckNumCorps(unit, row); }));
            keep(signals.corps_formed.Subscribe(
                // Linux XP2 RVA 0x2846da0
                [this, row](const BoostUnit& unit) { CheckNumCorps(unit, row); }));
            break;
        case 48: break;
        case 49:
            keep(signals.combat.Subscribe(
                // Linux XP2 RVA 0x2847ce0
                [this, row](const BoostCombat& result) { CheckKillSpecificUnit(result, row); }));
            break;
        case 50: external(research_agreement); break;
        case 51:
            keep(signals.national_park.Subscribe(
                // Linux XP2 RVA 0x2845aa0
                [this, row](Int owner) { TriggerFromPlayer(owner, row); }));
            break;
        case 52:
            keep(signals.building_themed.Subscribe(
                // Linux XP2 RVA 0x2847820
                [this, row](const found_city::Record& city, Int type) {
                    CheckNumThemedBuildings(city, type, row);
                }));
            break;
        case 53:
            keep(wars.Subscribe(
                // Linux XP2 RVA 0x2845e80
                [this, row](Int a, Int b, std::uint32_t war, bool) { OnDOW(a, b, war, row); }));
            break;
        case 54:
            improvement(
                // Linux XP2 RVA 0x28453d0
                [this, game, row](const Plot& plot, Int, Int index) {
                    if (index == -1 && game->build) {
                        const auto& plots = game->build->yields.plots;
                        const auto it = std::ranges::find_if(plots, [&](const Plot& p) { return &p == &plot; });
                        if (it != plots.end()) index = static_cast<Int>(it - plots.begin());
                    }
                    CheckAirbaseForeignContinent(index, row);
                });
            district(
                // Linux XP2 RVA 0x28454c0
                [this, row](const BoostDistrict& site) { CheckAirbaseForeignContinent(site.plot, row); });
            break;
        case 55:
            if (live) {
                keep(live->great_person_created.Subscribe(
                    // Linux XP2 RVA 0x2847460
                    [this, row](initialization::StartingUnit* unit, Int, Int, Int) {
                        if (unit) CheckGreatPersonCount({unit->GetOwner(), unit->type}, row);
                    }));
            } else keep(signals.great_person_created.Subscribe(
                [this, row](const BoostUnit& unit) { CheckGreatPersonCount(unit, row); }));
            break;
        case 56: external(city_religion_changed); break;
        case 57: case 58: external(player_activation); break;
        case 59: external(suzerain_changed); break;
        case 60:
            if (live) {
                keep(live->unit_created.Subscribe(
                    // Linux XP2 RVA 0x2849490
                    [this, row](initialization::StartingUnit* unit, const found_city::Record*) {
                        if (unit) CheckUnitAndImprovement(unit->GetOwner(), row);
                    }));
            } else keep(signals.unit_created.Subscribe(
                [this, row](const BoostUnit& unit) { CheckUnitAndImprovement(unit.owner, row); }));
            improvement(
                // Linux XP2 RVA 0x2849590
                [this, row](const Plot& plot, Int, Int) { CheckUnitAndImprovement(plot.GetOwner(), row); });
            break;
        case 61:
            keep(signals.unit_created.Subscribe(
                // Linux XP2 RVA 0x28468f0
                [this, row](const BoostUnit& unit) { CheckNumArmies(unit, row); }));
            keep(signals.army_formed.Subscribe(
                // Linux XP2 RVA 0x28469e0
                [this, row](const BoostUnit& unit) { CheckNumArmies(unit, row); }));
            break;
        case 62:
            keep(signals.alliance_declared.Subscribe(
                // Linux XP2 RVA 0x2849690
                [this, row](Int a, Int b) { HaveAllianceLevelNum(a, b, row); }));
            keep(signals.alliance_level_changed.Subscribe(
                // Linux XP2 RVA 0x28497b0
                [this, row](Int a, Int b) { HaveAllianceLevelNum(a, b, row); }));
            break;
        case 63:
            keep(enacted.Subscribe(
                // Linux XP2 RVA 0x28498d0
                [this, row](Int owner, Int government) {
                    const auto player = FindPlayer(owner);
                    CheckGovernmentTier(player ? &*player : nullptr, government, row);
                }));
            break;
        }
    }
}

// Linux XP2 RVA 0x2842120
void BoostManager::Uninitialize() {
    if (parent && parent->game_present) {
        for (const auto& listener : requirements) {
            if (listener.set) listener.unsubscribe();
        }
        requirements.clear();
        for (const auto& unsubscribe : handles) {
            if (unsubscribe) unsubscribe();
        }
    } else {
        signals = {};
    }
    handles.clear();
}

// Linux XP2 RVA 0x2842200
void BoostManager::Reset() {
    auto* game = EditParent();
    Uninitialize();
    Initialize(game);
}

// Linux XP2 RVA 0x2842230
void BoostManager::RemoveRequirement(const requirements::SimpleRequirementSet* set) {
    // XP2 compares only the first entry before compacting null slots.
    if (set && !requirements.empty() && requirements.front().set.get() == set) {
        auto& first = requirements.front();
        first.unsubscribe();
        first.set.reset();
    }
    std::erase_if(requirements,
        // Linux XP2 RVA 0x28498f0
        [](const RequirementListener& listener) { return !listener.set; });
}

// Linux XP2 RVA 0x2842570
void BoostManager::TriggerBoost(const BoostRule& row, const BoostPlayer* player) const {
    if (!player || player->scratch || player->barbarian || !parent) return;
    if (row.technology != no_tech
        && !player->techs.HasBoostBeenTriggered(parent->techs, row.technology)
        && !player->techs.HasTech(parent->techs, row.technology)) {
        player->techs.TriggerBoost(parent->techs, row.technology, 0, player->effects);
    }
    if (row.civic != civics::no_civic
        && !player->culture.HasBoostBeenTriggered(parent->culture, row.civic)
        && !player->culture.HasCivic(parent->culture, row.civic)) {
        player->culture.TriggerBoost(parent->culture, row.civic);
    }
}

std::optional<BoostPlayer> BoostManager::FindPlayer(Int owner) const {
    if (!parent || !parent->player) return std::nullopt;
    return parent->player(owner);
}

bool BoostManager::SameUnit(Int first, Int second) const {
    return parent && parent->same_or_replacement
        ? parent->same_or_replacement(first, second) : first == second;
}

namespace {
bool MatchesBuilding(const found_city::Record& city, Int reference, Int type) {
    const auto* buildings = city.queue.effects.buildings;
    if (!buildings || !buildings->player) return false;
    const auto build = buildings->player->GetBuildBuilding(reference);
    return build != -1 && build == type;
}
} // namespace

// Linux XP2 RVA 0x2842da0
void BoostManager::CheckAirbaseForeignContinent(Int index, const BoostRule& row) const {
    if (!parent || !parent->build || index < 0) return;
    const auto& build = *parent->build;
    const auto& plot = build.yields.plots.at(index);
    const Int district = plot.GetDistrictType();
    Int owner = plot.GetOwner();
    if (district == -1) {
        owner = build.game.plots.at(index).GetImprovementOwner();
        if (plot.GetImprovementType() == -1 || owner == -1) return;
    }
    const auto player = FindPlayer(owner);
    if (!player) return;
    if (district != -1) {
        if (static_cast<unsigned>(district) >= parent->district_air_slots.size() ||
            parent->district_air_slots[district] <= 0 ||
            plot.IsCity(build.yields.defs)) return;
    } else if (build.definitions.at(plot.GetImprovementType()).air_slots <= 0) return;
    const auto cities = build.game.players.find(owner);
    if (cities == build.game.players.end()) return;
    const Int capital = cities->second.home_continent;
    if (district != -1 && capital == -1) return;
    if (capital != plot.GetContinentType()) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2842ed0
void BoostManager::CheckCoastalCity(const found_city::Record& city, bool copied, const BoostRule& row) const {
    if (copied || !parent || !parent->build) return;
    const auto player = FindPlayer(city.key.owner);
    const auto& cities = parent->build->game;
    const auto* plot = city.GetPlot(parent->build->yields.map);
    if (plot && cities.IsCoastalLand(*plot, -1)) TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2843160
void BoostManager::CheckGreatPersonCount(const BoostUnit& unit, const BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    if (player && player->stats && player->stats->score &&
        player->stats->score->GetNumGreatPeopleEarned() >= row.num_items) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843750
void BoostManager::CheckDistrictMinAppeal(const BoostDistrict& district, const BoostRule& row) const {
    if (row.district == -1 || !parent || !parent->build) return;
    const auto player = FindPlayer(district.owner);
    const auto& yields = parent->build->yields;
    if (!player || !yields.defs.AreSameOrReplacement(row.district, district.type)) return;
    const auto* plot = yields.map.GetPlot(district.plot);
    if (plot && yields.GetAppeal(*plot) >= row.num_items) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843940
void BoostManager::CheckNumImprovements(const plot_yield::Plot& plot, Int, const BoostRule& row) const {
    if (plot.GetOwner() == -1) return;
    const auto player = FindPlayer(plot.GetOwner());
    if (player && player->stats && parent->build &&
        player->stats->GetNumImprovedTiles(parent->build->yields, parent->barbarian_camp) >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x28440a0
void BoostManager::CheckNumCitiesFollowingYourReligion(Int type, const BoostRule& row) const {
    if (!parent || !parent->religions) return;
    const auto* religion = parent->religions->GetReligion(type);
    if (!religion) return;
    const auto player = FindPlayer(religion->founder);
    const auto* score = player && player->stats ? player->stats->score : nullptr;
    if (score && score->faith && score->faith->GetNumCitiesFollowingReligion(true) >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2844300
void BoostManager::CheckUnitAndImprovement(Int owner, const BoostRule& row) const {
    if (row.unit == -1 || row.improvement == -1 || owner == -1) return;
    const auto player = FindPlayer(owner);
    if (!player || !player->build_unit || !player->units_of_type || !parent->build) return;
    if (player->units_of_type(player->build_unit(row.unit)) <= 0) return;
    const auto& yields = parent->build->yields;
    for (Int x = 0; x < yields.map.GetGridWidth(); ++x) {
        for (Int y = 0; y < yields.map.GetGridHeight(); ++y) {
            const auto& plot = yields.plots.at(yields.map.GetPlot(x, y)->index);
            if (plot.GetOwner() == owner && plot.GetImprovementType() == row.improvement &&
                (row.resource == -1 || row.resource == plot.resource)) TriggerBoost(row, &*player);
        }
    }
}

// Linux XP2 RVA 0x2844690
void BoostManager::OnDOW(Int initiator, Int target, std::uint32_t war, const BoostRule& row) const {
    if (row.kind == 53) {
        switch (war) {
        case 0xfb189687: case 0x01f4de45: case 0x1d3fe969: case 0x4396d725: case 0x73b8c966:
            return;
        }
        TriggerFromPlayer(initiator, row);
    } else if (row.kind == 27) {
        const auto first = FindPlayer(initiator);
        if (first && first->major) TriggerFromPlayer(target, row);
    }
}

// Linux XP2 RVA 0x2844750
void BoostManager::OnAllianceDeclared(Int first, Int second, const BoostRule& row) const {
    const auto a = FindPlayer(first);
    const auto b = FindPlayer(second);
    if (!a || !b || !a->major || !b->major) return;
    TriggerBoost(row, &*a);
    TriggerBoost(row, &*b);
}

// Linux XP2 RVA 0x2844ec0
void BoostManager::OnContinentDiscovered(Int owner, Int, const BoostRule& row) const {
    const auto player = FindPlayer(owner);
    if (player && player->roster && player->roster->HasFoundAnyNewContinent()) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2844f00
void BoostManager::HaveAllianceLevelNum(Int first, Int second, const BoostRule& row) const {
    if (first == -1 || second == -1 || !parent || !parent->relations) return;
    const auto a = FindPlayer(first);
    const auto b = FindPlayer(second);
    const auto& relations = *parent->relations;
    const auto check = [&](Int owner, const std::optional<BoostPlayer>& player) {
        if (!player) return;
        for (const auto& other : parent->alive_majors) {
            const Int id = other.effects.player;
            const auto& diplomacy = relations.player(owner);
            if (diplomacy.GetAllianceLevelWithPlayer(id, relations) >= row.num_items &&
                diplomacy.HasAllied(id, relations)) TriggerBoost(row, &*player);
        }
    };
    check(first, a);
    check(second, b);
}

// Linux XP2 RVA 0x2845060
void BoostManager::CheckGovernmentTier(const BoostPlayer* player, Int government, const BoostRule& row) const {
    if (!player || government == -1 || !row.government_tier_hash || !parent || !parent->policies) return;
    const auto& rules = *parent->policies;
    const auto index = rules.GetGovernmentIndex(government);
    if (index == -1) return;
    const auto tier = rules.governments.at(index).tier;
    if (static_cast<unsigned>(tier) < parent->government_tier_hashes.size() &&
        parent->government_tier_hashes[tier] == *row.government_tier_hash) TriggerBoost(row, player);
}

// Linux XP2 RVA 0x2843570
void BoostManager::CheckNumBuildings(const found_city::Record& city, Int type, const BoostRule& row) const {
    if (row.building == -1) return;
    const auto player = FindPlayer(city.key.owner);
    if (!player || !MatchesBuilding(city, row.building, type)) return;
    if (player->stats && player->stats->GetNumBuildingsOfType(type) >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843620
void BoostManager::CheckBuildingMountain(const found_city::Record& city, Int type, const BoostRule& row) const {
    if (row.building == -1) return;
    const auto player = FindPlayer(city.key.owner);
    if (!player || !MatchesBuilding(city, row.building, type)) return;
    const auto definitions = city.queue.effects.buildings->definitions;
    const auto* districts = city.queue.effects.districts;
    if (!districts || std::size_t(row.building) >= definitions.size()) return;
    const auto prereq = definitions[row.building].rules.prerequisite_district;
    const auto* district = districts->GetDistrict(districts->player.GetBuildDistrict(prereq), false);
    if (!district) return;
    const auto& world = districts->world;
    const auto location = district->GetLocation(world.map);
    for (Int direction = 0; direction < 6; ++direction) {
        const auto* plot = world.map.GetAdjacentPlot(location, direction);
        if (plot && stats::IsMountain(world.plots.at(plot->index))) {
            TriggerBoost(row, &*player);
            return;
        }
    }
}

// Linux XP2 RVA 0x2843b50
void BoostManager::CheckNumThemedBuildings(const found_city::Record& city, Int, const BoostRule& row) const {
    const auto player = FindPlayer(city.key.owner);
    if (player && player->stats && player->stats->GetNumThemedBuildings() >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843c30
void BoostManager::CheckNumWonders(const found_city::Record& city, Int, const BoostRule& row) const {
    const auto player = FindPlayer(city.key.owner);
    if (player && player->stats && player->stats->score &&
        player->stats->score->GetNumWonders() >= row.num_items) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843c90
void BoostManager::CheckWonderPastEra(const found_city::Record& city, Int type, const BoostRule& row) const {
    const auto player = FindPlayer(city.key.owner);
    const auto* buildings = city.queue.effects.buildings;
    if (!player || !buildings || std::size_t(type) >= buildings->definitions.size()) return;
    const auto& building = buildings->definitions[type];
    Int chronology = 0;
    if (building.civic != civics::no_civic) {
        const auto era = parent->culture.definitions.at(building.civic).era;
        chronology = parent->culture.eras.at(era).chronology;
    }
    if (building.technology != no_tech) {
        const auto era = parent->techs.definitions.at(building.technology).era;
        chronology = std::max(chronology, parent->techs.eras.at(era).chronology);
    }
    if (chronology >= row.num_items && building.rules.wonder) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x28444b0
void BoostManager::OnBuildingConstructed(const found_city::Record& city, Int type, const BoostRule& row) const {
    if (row.building == -1) return;
    const auto owner = FindPlayer(city.key.owner);
    if (!owner || !MatchesBuilding(city, row.building, type)) return;
    const auto player = FindPlayer(city.key.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2842f40
void BoostManager::CheckForTwoUnitTypes(const BoostUnit& unit, const BoostRule& row) const {
    if (row.unit == -1 || row.unit2 == -1) return;
    const auto player = FindPlayer(unit.owner);
    if (!player) return;
    // Both replacement lookups run, but XP2 counts the original types.
    player->build_unit(row.unit);
    player->build_unit(row.unit2);
    const Int first = player->units_of_type(row.unit);
    const Int second = player->units_of_type(row.unit2);
    if (first > 0 && second > 0) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x28431c0
void BoostManager::CheckKillSpecificUnit(const BoostCombat& result, const BoostRule& row) const {
    if (row.unit == -1 || !result.attacker) return;
    const auto player = FindPlayer(result.attacker->owner);
    if (result.defender && result.defender->dead && SameUnit(result.defender->type, row.unit))
        TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2843280
void BoostManager::CheckKillWith(const BoostCombat& result, const BoostRule& row) const {
    if (row.unit == -1) return;
    if (result.attacker && SameUnit(result.attacker->type, row.unit)) {
        const auto player = FindPlayer(result.attacker->owner);
        if ((result.defender && result.defender->dead) ||
            (result.defending_district && result.defending_district->max_damage)) {
            TriggerBoost(row, player ? &*player : nullptr);
            return;
        }
    }
    if (result.defender && SameUnit(result.defender->type, row.unit)) {
        const auto player = FindPlayer(result.defender->owner);
        if (result.attacker && result.attacker->dead)
            TriggerBoost(row, player ? &*player : nullptr);
    }
}

// Linux XP2 RVA 0x28433f0
void BoostManager::CheckNumBarbKills(const BoostCombat& result, const BoostRule& row) const {
    const auto credit = [&](const BoostUnit* killed, const BoostUnit* killer,
                            const BoostDistrict* district) {
        if (!killed || !killed->dead || !killed->barbarian || (!killer && !district)) return;
        const auto player = FindPlayer(killer ? killer->owner : district->owner);
        if (!player || !player->stats) return;
        player->stats->ChangeBarbariansKilled(1);
        if (player->stats->GetBarbariansKilled() >= row.num_items) TriggerBoost(row, &*player);
    };
    credit(result.attacker, result.defender, result.defending_district);
    credit(result.defender, result.attacker, result.attacking_district);
}

// Linux XP2 RVA 0x2843810
void BoostManager::CheckNumCities(const BoostDistrict& district, const BoostRule& row) const {
    const auto player = FindPlayer(district.owner);
    if (player && player->stats && player->stats->score &&
        player->stats->score->GetNumCities() >= row.num_items) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843880
void BoostManager::CheckNumDistricts(const BoostDistrict& district, const BoostRule& row) const {
    if (row.district == -1) return;
    const auto player = FindPlayer(district.owner);
    if (!player || !player->stats || !player->stats->score) return;
    const auto& score = *player->stats->score;
    if (score.GetBuildDistrict(row.district) == district.type &&
        score.GetNumDistrictsOfType(district.type, false, true, true) >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x28439b0
void BoostManager::CheckNumLandUnits(const BoostUnit& unit, const BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    if (player && player->stats && player->stats->GetNumLandUnits() >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843a10
void BoostManager::CheckNumArmies(const BoostUnit& unit, const BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    if (!player || !player->stats) return;
    const auto army = static_cast<std::uint32_t>(player->stats->GetNumArmy());
    if (static_cast<Int>(army + player->stats->GetNumArmada()) >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843a90
void BoostManager::CheckNumCorps(const BoostUnit& unit, const BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    if (player && player->stats && player->stats->GetNumCorps() >= row.num_items)
        TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2843bb0
void BoostManager::CheckNumTradeRoutes(WorkerCityID from, WorkerCityID, const BoostRule& row) const {
    if (from.owner == -1 || !parent || !parent->trade ||
        parent->trade->CountOutgoingRoutes(from.owner) < row.num_items) return;
    const auto player = FindPlayer(from.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2843e10
void BoostManager::CheckPercentCivsMetAndDistrict(const BoostPlayer& first,
        const BoostPlayer* second, const BoostRule& row) const {
    const Int alive = parent ? static_cast<Int>(parent->alive_majors.size()) : 0;
    if (row.district == -1 || alive <= 0) return;
    const auto check = [&](const BoostPlayer& player) {
        const auto met = static_cast<std::uint32_t>(player.majors_met());
        if (static_cast<Int>(met * 100u) / alive >= row.num_items && player.districts(row.district))
            TriggerBoost(row, &player);
    };
    check(first);
    if (second) check(*second);
}

// Linux XP2 RVA 0x2843f20
void BoostManager::CheckNumCityStatesMet(const BoostPlayer& first, const BoostPlayer* second,
                                         const BoostRule& row) const {
    if (!second) return;
    if (first.minors_met() >= row.num_items) TriggerBoost(row, &first);
    if (second->minors_met() >= row.num_items) TriggerBoost(row, second);
}

// Linux XP2 RVA 0x2b823d0
Int BoostPlayer::GetNumUniqueDistrictsCompleted(bool specialty) const {
    const auto& score = *stats->score;
    Int total = 0;
    for (std::size_t i = 0; i < score.DistrictDefinitionCount(); ++i) {
        const auto type = static_cast<Int>(i);
        if (specialty && !score.IsSpecialtyDistrict(type)) continue;
        if (score.GetNumDistrictsOfType(type, false, false, true) > 0) ++total;
    }
    return total;
}

// Linux XP2 RVA 0x2844010
void BoostManager::CheckUniqueSpecialtyDistricts(Int owner, const BoostRule& row) const {
    const auto player = FindPlayer(owner);
    if (player && player->stats && player->stats->score &&
        player->GetNumUniqueDistrictsCompleted(true) >= row.num_items) TriggerBoost(row, &*player);
}

// Linux XP2 RVA 0x2844540
void BoostManager::OnCampDestroyed(Int type, const BoostUnit& unit, const BoostRule& row) const {
    if (!parent || type != parent->barbarian_camp) return;
    const auto player = FindPlayer(unit.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x28445a0
void BoostManager::OnCityPopulationChanged(Int owner, const City& city, Int, const BoostRule& row) const {
    const auto player = FindPlayer(owner);
    Int population = city.GetPopulation();
    if (row.kind == 29) {
        if (!player || !player->stats || !player->stats->score) return;
        population = player->stats->score->GetPopulation();
    }
    if (population >= row.num_items) TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844630
void BoostManager::OnCivsMet(const BoostPlayer& first, const BoostPlayer& second,
                              const BoostRule& row) const {
    if (!first.major || !second.major) return;
    TriggerBoost(row, &first);
    TriggerBoost(row, &second);
}

// Linux XP2 RVA 0x2844870
void BoostManager::OnEncounterUnit(Int owner, Int type, const BoostRule& row) const {
    if (row.unit == -1 || !SameUnit(row.unit, type)) return;
    const auto player = FindPlayer(owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844a40
void BoostManager::PlayerResourceCheck(const BoostPlayer& player, Int resource,
        const plot_yield::Plot& plot, const BoostRule& row) const {
    if (row.resource == -1 || row.improvement == -1 || row.kind != 11 ||
        plot.owner != player.effects.player || row.resource != resource) return;
    for (const Int valid : row.valid_improvements) {
        if (valid == plot.GetImprovementType() && !plot.IsImprovementPillaged())
            TriggerBoost(row, &player);
    }
}

// Linux XP2 RVA 0x2844b60
void BoostManager::OnResearchedTech(Int owner, TechId id, const BoostRule& row) const {
    if (row.boosting_tech == no_tech || row.boosting_tech != id) return;
    if (!parent || !parent->player) return;
    const auto player = parent->player(owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844bc0
void BoostManager::OnCulturvatedCivic(Int owner, civics::CivicId id, const BoostRule& row) const {
    if (row.boosting_civic == civics::no_civic || row.boosting_civic != id) return;
    if (!parent || !parent->player) return;
    const auto player = parent->player(owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844ca0
void BoostManager::TriggerFromPlayer(Int owner, const BoostRule& row) const {
    const auto player = FindPlayer(owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844cd0
void BoostManager::TriggerFromPlot(const plot_yield::Plot& plot, const BoostRule& row) const {
    if (plot.owner == -1) return;
    const auto player = FindPlayer(plot.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844d20
void BoostManager::TriggerFromUnit(const BoostUnit& unit, const BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844d50
void BoostManager::OnUnitCreated(const BoostUnit& unit, const BoostRule& row) const {
    if (row.unit == -1) return;
    const auto owner = FindPlayer(unit.owner);
    if (!owner) return;
    const Int build = owner->build_unit(row.unit);
    if (!SameUnit(row.unit, unit.type) || owner->units_of_type(build) < row.num_items) return;
    const auto player = FindPlayer(unit.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

// Linux XP2 RVA 0x2844e40
void BoostManager::OnArtifactExtracted(const BoostUnit& unit, const BoostRule& row) const {
    const auto player = FindPlayer(unit.owner);
    TriggerBoost(row, player ? &*player : nullptr);
}

void BoostManager::TechAcquired(Int owner, TechId id) const {
    signals.technology.Emit(owner, id);
}

void BoostManager::CivicAcquired(Int owner, civics::CivicId id) const {
    signals.civic.Emit(owner, id);
}

} // namespace c6::research

#if 0 // XP2 scaffold
// GameCore::Boost::Manager
// XP2 pending 0x2849d10
c6::research::BoostManager::~BoostManager() {
    /* XP2 assembly
    0x2849d10: push   rbx
    0x2849d11: mov    rbx,rdi
    0x2849d14: mov    rax,QWORD PTR [rip+0x12cbebd]        # 3b15bd8 <vtable for GameCore::Boost::Manager+0x5a188>
    0x2849d1b: add    rax,0x10
    0x2849d1f: mov    QWORD PTR [rbx],rax
    0x2849d22: lea    rdi,[rbx+0x30]
    0x2849d26: call   1f1d340 <std::__1::__vector_base<std::__1::tuple<GameCore::Message::Handle, std::__1::shared_ptr<GameEffects::IRequirementSet> >, std::__1::allocator<std::__1::tuple<GameCore::Message::Handle, std::__1::shared_ptr<GameEffects::IRequirementSet> > > >::~__vector_base()@plt>
    0x2849d2b: lea    rdi,[rbx+0x18]
    0x2849d2f: call   1e769b0 <Types::Vector<GameCore::Message::Handle, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2849d34: mov    rdi,rbx
    0x2849d37: pop    rbx
    0x2849d38: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2849d10";
}
// XP2 pending 0x2849d40
c6::research::BoostManager::~BoostManager() {
    /* XP2 assembly
    0x2849d40: push   rbx
    0x2849d41: mov    rbx,rdi
    0x2849d44: call   1efa320 <GameCore::Boost::Manager::~Manager()@plt>
    0x2849d49: mov    rdi,rbx
    0x2849d4c: pop    rbx
    0x2849d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2849d40";
}
// XP2 pending 0x283eae0
GameCore::Boost::Manager * c6::research::BoostManager::CreateComponent() {
    /* XP2 assembly
    0x283eae0: push   rbp
    0x283eae1: push   r14
    0x283eae3: push   rbx
    0x283eae4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x283eae9: mov    ebp,eax
    0x283eaeb: lea    rdx,[rip+0x6e10bf]        # 2f1fbb1 <typeinfo name for GameCore::Boost::Manager::Initialize(GameCore::Game::IInstance*)::$_74+0x41>
    0x283eaf2: mov    edi,0x48
    0x283eaf7: mov    ecx,0x49
    0x283eafc: mov    r8d,0x33
    0x283eb02: xor    r9d,r9d
    0x283eb05: mov    esi,ebp
    0x283eb07: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x283eb0c: mov    rbx,rax
    0x283eb0f: xorps  xmm0,xmm0
    0x283eb12: movups XMMWORD PTR [rbx+0x30],xmm0
    0x283eb16: movups XMMWORD PTR [rbx+0x20],xmm0
    0x283eb1a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x283eb1e: movups XMMWORD PTR [rbx],xmm0
    0x283eb21: mov    QWORD PTR [rbx+0x40],0x0
    0x283eb29: mov    rdi,rbx
    0x283eb2c: call   1e1b010 <GameCore::Boost::Manager::Manager()@plt>
    0x283eb31: mov    rax,rbx
    0x283eb34: pop    rbx
    0x283eb35: pop    r14
    0x283eb37: pop    rbp
    0x283eb38: ret
    0x283eb39: mov    r14,rax
    0x283eb3c: lea    rdx,[rip+0x6e106e]        # 2f1fbb1 <typeinfo name for GameCore::Boost::Manager::Initialize(GameCore::Game::IInstance*)::$_74+0x41>
    0x283eb43: mov    ecx,0x49
    0x283eb48: mov    r8d,0x33
    0x283eb4e: xor    r9d,r9d
    0x283eb51: mov    rdi,rbx
    0x283eb54: mov    esi,ebp
    0x283eb56: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x283eb5b: mov    rdi,r14
    0x283eb5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x283eae0";
}
// XP2 pending 0x2843050
void c6::research::BoostManager::CheckGoldAndUnit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost) {
    /* XP2 assembly
    0x2843050: push   rbp
    0x2843051: push   r15
    0x2843053: push   r14
    0x2843055: push   r12
    0x2843057: push   rbx
    0x2843058: sub    rsp,0x10
    0x284305c: mov    r15,rdx
    0x284305f: mov    r14,rdi
    0x2843062: mov    edi,esi
    0x2843064: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2843069: mov    r12,rax
    0x284306c: mov    rdi,QWORD PTR [r15]
    0x284306f: call   1f1ccd0 <GameCore::Definition::Boost::GetNumItems() const@plt>
    0x2843074: mov    ebp,eax
    0x2843076: mov    rdi,r12
    0x2843079: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x284307e: lea    rbx,[rsp+0x8]
    0x2843083: mov    rdi,rbx
    0x2843086: mov    rsi,rax
    0x2843089: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x284308e: mov    rdi,rbx
    0x2843091: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2843096: cmp    ebp,eax
    0x2843098: jge    28430e5
    0x284309a: mov    rdi,r12
    0x284309d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x28430a2: mov    rbx,rax
    0x28430a5: mov    rdi,QWORD PTR [r15]
    0x28430a8: call   1e965c0 <GameCore::Definition::Boost::GetUnit1Reference() const@plt>
    0x28430ad: mov    rdi,rax
    0x28430b0: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x28430b5: mov    rdi,rbx
    0x28430b8: mov    esi,eax
    0x28430ba: call   1e77590 <GameCore::Player::Units::GetBuildUnit(GameCore::UnitTypes) const@plt>
    0x28430bf: mov    ebx,eax
    0x28430c1: mov    rdi,r12
    0x28430c4: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x28430c9: mov    rdi,rax
    0x28430cc: mov    esi,ebx
    0x28430ce: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x28430d3: test   eax,eax
    0x28430d5: jle    28430e5
    0x28430d7: mov    rdi,r14
    0x28430da: mov    rsi,r15
    0x28430dd: mov    rdx,r12
    0x28430e0: call   1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    0x28430e5: add    rsp,0x10
    0x28430e9: pop    rbx
    0x28430ea: pop    r12
    0x28430ec: pop    r14
    0x28430ee: pop    r15
    0x28430f0: pop    rbp
    0x28430f1: ret
    */
    throw "TODO: reconstruct 0x2843050";
}
// XP2 pending 0x2843100
void c6::research::BoostManager::CheckGoldProfit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost) {
    /* XP2 assembly
    0x2843100: push   r15
    0x2843102: push   r14
    0x2843104: push   r12
    0x2843106: push   rbx
    0x2843107: push   rax
    0x2843108: mov    r15,rdx
    0x284310b: mov    r14,rdi
    0x284310e: mov    edi,esi
    0x2843110: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2843115: mov    r12,rax
    0x2843118: mov    rdi,r12
    0x284311b: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2843120: mov    rbx,rsp
    0x2843123: mov    rdi,rbx
    0x2843126: mov    rsi,rax
    0x2843129: call   1ecc5e0 <GameCore::Player::Treasury::GetLastIncome() const@plt>
    0x284312e: mov    rdi,rbx
    0x2843131: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2843136: mov    ebx,eax
    0x2843138: mov    rdi,QWORD PTR [r15]
    0x284313b: call   1f1ccd0 <GameCore::Definition::Boost::GetNumItems() const@plt>
    0x2843140: cmp    ebx,eax
    0x2843142: jl     2843152
    0x2843144: mov    rdi,r14
    0x2843147: mov    rsi,r15
    0x284314a: mov    rdx,r12
    0x284314d: call   1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    0x2843152: add    rsp,0x8
    0x2843156: pop    rbx
    0x2843157: pop    r12
    0x2843159: pop    r14
    0x284315b: pop    r15
    0x284315d: ret
    */
    throw "TODO: reconstruct 0x2843100";
}
// XP2 pending 0x2843af0
void c6::research::BoostManager::CheckNumPolicies(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost) {
    /* XP2 assembly
    0x2843af0: push   rbp
    0x2843af1: push   r15
    0x2843af3: push   r14
    0x2843af5: push   rbx
    0x2843af6: push   rax
    0x2843af7: mov    r14,rdx
    0x2843afa: mov    rbx,rsi
    0x2843afd: mov    r15,rdi
    0x2843b00: test   rbx,rbx
    0x2843b03: je     2843b23
    0x2843b05: mov    rdi,rbx
    0x2843b08: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2843b0d: mov    rdi,rax
    0x2843b10: call   1fb89b0 <GameCore::Player::Culture::GetNumPolicySlots() const@plt>
    0x2843b15: mov    ebp,eax
    0x2843b17: mov    rdi,QWORD PTR [r14]
    0x2843b1a: call   1f1ccd0 <GameCore::Definition::Boost::GetNumItems() const@plt>
    0x2843b1f: cmp    ebp,eax
    0x2843b21: jge    2843b2e
    0x2843b23: add    rsp,0x8
    0x2843b27: pop    rbx
    0x2843b28: pop    r14
    0x2843b2a: pop    r15
    0x2843b2c: pop    rbp
    0x2843b2d: ret
    0x2843b2e: mov    rdi,r15
    0x2843b31: mov    rsi,r14
    0x2843b34: mov    rdx,rbx
    0x2843b37: add    rsp,0x8
    0x2843b3b: pop    rbx
    0x2843b3c: pop    r14
    0x2843b3e: pop    r15
    0x2843b40: pop    rbp
    0x2843b41: jmp    1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x2843af0";
}
// XP2 pending 0x2843d60
void c6::research::BoostManager::CheckUnitLevel(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes promotion, const GameCore::Definition::BoostReference & kBoost) {
    /* XP2 assembly
    0x2843d60: push   rbp
    0x2843d61: push   r15
    0x2843d63: push   r14
    0x2843d65: push   r12
    0x2843d67: push   rbx
    0x2843d68: mov    r12,rcx
    0x2843d6b: mov    rbx,rsi
    0x2843d6e: mov    r14,rdi
    0x2843d71: mov    rdi,rbx
    0x2843d74: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2843d79: mov    edi,eax
    0x2843d7b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2843d80: mov    r15,rax
    0x2843d83: mov    rdi,rbx
    0x2843d86: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2843d8b: mov    rdi,rax
    0x2843d8e: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x2843d93: mov    ebp,eax
    0x2843d95: mov    rdi,QWORD PTR [r12]
    0x2843d99: call   1f1ccd0 <GameCore::Definition::Boost::GetNumItems() const@plt>
    0x2843d9e: cmp    ebp,eax
    0x2843da0: jl     2843dfd
    0x2843da2: mov    rdi,rbx
    0x2843da5: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2843daa: test   eax,eax
    0x2843dac: jne    2843dc4
    0x2843dae: mov    rdi,QWORD PTR [r12]
    0x2843db2: call   1e96500 <GameCore::Definition::Boost::GetBoostReference() const@plt>
    0x2843db7: mov    rdi,rax
    0x2843dba: call   1ed2af0 <GameCore::Definition::BoostName::GetBoostValue() const@plt>
    0x2843dbf: cmp    eax,0x18
    0x2843dc2: je     2843de7
    0x2843dc4: mov    rdi,rbx
    0x2843dc7: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2843dcc: cmp    eax,0x2
    0x2843dcf: jne    2843dfd
    0x2843dd1: mov    rdi,QWORD PTR [r12]
    0x2843dd5: call   1e96500 <GameCore::Definition::Boost::GetBoostReference() const@plt>
    0x2843dda: mov    rdi,rax
    0x2843ddd: call   1ed2af0 <GameCore::Definition::BoostName::GetBoostValue() const@plt>
    0x2843de2: cmp    eax,0x17
    0x2843de5: jne    2843dfd
    0x2843de7: mov    rdi,r14
    0x2843dea: mov    rsi,r12
    0x2843ded: mov    rdx,r15
    0x2843df0: pop    rbx
    0x2843df1: pop    r12
    0x2843df3: pop    r14
    0x2843df5: pop    r15
    0x2843df7: pop    rbp
    0x2843df8: jmp    1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    0x2843dfd: pop    rbx
    0x2843dfe: pop    r12
    0x2843e00: pop    r14
    0x2843e02: pop    r15
    0x2843e04: pop    rbp
    0x2843e05: ret
    */
    throw "TODO: reconstruct 0x2843d60";
}
// XP2 pending 0x2843fb0
void c6::research::BoostManager::CheckNumCityStatesSuzerain(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost) {
    /* XP2 assembly
    0x2843fb0: push   rbp
    0x2843fb1: push   r15
    0x2843fb3: push   r14
    0x2843fb5: push   rbx
    0x2843fb6: push   rax
    0x2843fb7: mov    r14,rdx
    0x2843fba: mov    rbx,rsi
    0x2843fbd: mov    r15,rdi
    0x2843fc0: test   rbx,rbx
    0x2843fc3: je     2843fe3
    0x2843fc5: mov    rdi,rbx
    0x2843fc8: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2843fcd: mov    rdi,rax
    0x2843fd0: call   1e017a0 <GameCore::Player::Influence::CountTributaries() const@plt>
    0x2843fd5: mov    ebp,eax
    0x2843fd7: mov    rdi,QWORD PTR [r14]
    0x2843fda: call   1f1ccd0 <GameCore::Definition::Boost::GetNumItems() const@plt>
    0x2843fdf: cmp    ebp,eax
    0x2843fe1: jge    2843fee
    0x2843fe3: add    rsp,0x8
    0x2843fe7: pop    rbx
    0x2843fe8: pop    r14
    0x2843fea: pop    r15
    0x2843fec: pop    rbp
    0x2843fed: ret
    0x2843fee: mov    rdi,r15
    0x2843ff1: mov    rsi,r14
    0x2843ff4: mov    rdx,rbx
    0x2843ff7: add    rsp,0x8
    0x2843ffb: pop    rbx
    0x2843ffc: pop    r14
    0x2843ffe: pop    r15
    0x2844000: pop    rbp
    0x2844001: jmp    1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x2843fb0";
}
// XP2 pending 0x2844070
void c6::research::BoostManager::CheckNationalPark(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord plotcoord, const GameCore::Definition::BoostReference & kBoost) {
    /* XP2 assembly
    0x2844070: push   r14
    0x2844072: push   rbx
    0x2844073: push   rax
    0x2844074: mov    r14,rcx
    0x2844077: mov    rbx,rdi
    0x284407a: mov    edi,esi
    0x284407c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2844081: mov    rdi,rbx
    0x2844084: mov    rsi,r14
    0x2844087: mov    rdx,rax
    0x284408a: add    rsp,0x8
    0x284408e: pop    rbx
    0x284408f: pop    r14
    0x2844091: jmp    1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x2844070";
}
// XP2 pending 0x2844120
void c6::research::BoostManager::CheckTurnNumber(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost) {
    /* XP2 assembly
    0x2844120: push   rbp
    0x2844121: push   r15
    0x2844123: push   r14
    0x2844125: push   rbx
    0x2844126: push   rax
    0x2844127: mov    r14,rdx
    0x284412a: mov    r15,rsi
    0x284412d: mov    rbx,rdi
    0x2844130: mov    rdi,QWORD PTR [r14]
    0x2844133: call   1f1ccd0 <GameCore::Definition::Boost::GetNumItems() const@plt>
    0x2844138: mov    ebp,eax
    0x284413a: mov    rdi,rbx
    0x284413d: call   1e8ea80 <GameCore::Boost::Manager::GetParent() const@plt>
    0x2844142: mov    rdi,rax
    0x2844145: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x284414a: cmp    eax,ebp
    0x284414c: jge    2844159
    0x284414e: add    rsp,0x8
    0x2844152: pop    rbx
    0x2844153: pop    r14
    0x2844155: pop    r15
    0x2844157: pop    rbp
    0x2844158: ret
    0x2844159: mov    rdi,r15
    0x284415c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2844161: mov    edi,eax
    0x2844163: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2844168: mov    rdi,rbx
    0x284416b: mov    rsi,r14
    0x284416e: mov    rdx,rax
    0x2844171: add    rsp,0x8
    0x2844175: pop    rbx
    0x2844176: pop    r14
    0x2844178: pop    r15
    0x284417a: pop    rbp
    0x284417b: jmp    1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x2844120";
}
// XP2 pending 0x2844180
void c6::research::BoostManager::CheckResourceRevealed(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost) {
    /* XP2 assembly
    0x2844180: push   rbp
    0x2844181: push   r15
    0x2844183: push   r14
    0x2844185: push   r13
    0x2844187: push   r12
    0x2844189: push   rbx
    0x284418a: sub    rsp,0x48
    0x284418e: mov    r14,rdx
    0x2844191: mov    rbp,rsi
    0x2844194: mov    QWORD PTR [rsp+0x20],rdi
    0x2844199: mov    rdi,rbp
    0x284419c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x28441a1: mov    edi,eax
    0x28441a3: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28441a8: mov    QWORD PTR [rsp+0x18],rax
    0x28441ad: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x28441b2: mov    rdi,rax
    0x28441b5: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x28441ba: mov    rbx,rax
    0x28441bd: mov    QWORD PTR [rsp+0x38],rbp
    0x28441c2: mov    rdi,rbp
    0x28441c5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x28441ca: mov    QWORD PTR [rsp+0x30],rbx
    0x28441cf: mov    rdi,rbx
    0x28441d2: mov    esi,eax
    0x28441d4: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x28441d9: mov    QWORD PTR [rsp+0x40],rax
    0x28441de: mov    rdi,QWORD PTR [r14]
    0x28441e1: call   1e73310 <GameCore::Definition::Boost::GetResourceReference() const@plt>
    0x28441e6: mov    rdi,rax
    0x28441e9: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x28441ee: mov    DWORD PTR [rsp+0x14],eax
    0x28441f2: mov    QWORD PTR [rsp+0x28],r14
    0x28441f7: mov    rdi,QWORD PTR [r14]
    0x28441fa: call   1f1ccd0 <GameCore::Definition::Boost::GetNumItems() const@plt>
    0x28441ff: mov    DWORD PTR [rsp+0x10],eax
    0x2844203: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2844208: mov    rdi,rax
    0x284420b: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2844210: mov    ebx,eax
    0x2844212: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2844217: mov    rdi,rax
    0x284421a: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x284421f: mov    r15d,eax
    0x2844222: mov    DWORD PTR [rsp+0xc],ebx
    0x2844226: test   ebx,ebx
    0x2844228: jle    28442c6
    0x284422e: xor    ebp,ebp
    0x2844230: xor    r12d,r12d
    0x2844233: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2844240: test   r15d,r15d
    0x2844243: jle    28442b7
    0x2844245: xor    r13d,r13d
    0x2844248: nop    DWORD PTR [rax+rax*1+0x0]
    0x2844250: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2844255: mov    rcx,QWORD PTR [rax]
    0x2844258: mov    rdi,rax
    0x284425b: mov    esi,r12d
    0x284425e: mov    edx,r13d
    0x2844261: call   QWORD PTR [rcx+0x68]
    0x2844264: mov    rbx,rax
    0x2844267: mov    rdi,QWORD PTR [rsp+0x40]
    0x284426c: mov    esi,r12d
    0x284426f: mov    edx,r13d
    0x2844272: call   1f18480 <GameCore::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    0x2844277: test   al,al
    0x2844279: je     28442ae
    0x284427b: mov    rdi,QWORD PTR [rsp+0x38]
    0x2844280: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2844285: mov    r14d,eax
    0x2844288: mov    rdi,rbx
    0x284428b: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2844290: mov    rdi,QWORD PTR [rsp+0x30]
    0x2844295: mov    esi,r14d
    0x2844298: mov    edx,eax
    0x284429a: call   1ea1080 <GameCore::Map::Player::Visibility::Manager::GetRevealedResourceType(GameCore::PlayerTypes, int) const@plt>
    0x284429f: cmp    eax,DWORD PTR [rsp+0x14]
    0x28442a3: jne    28442ae
    0x28442a5: add    ebp,0x1
    0x28442a8: cmp    ebp,DWORD PTR [rsp+0x10]
    0x28442ac: jge    28442d5
    0x28442ae: add    r13d,0x1
    0x28442b2: cmp    r13d,r15d
    0x28442b5: jl     2844250
    0x28442b7: add    r12d,0x1
    0x28442bb: cmp    r12d,DWORD PTR [rsp+0xc]
    0x28442c0: jl     2844240
    0x28442c6: add    rsp,0x48
    0x28442ca: pop    rbx
    0x28442cb: pop    r12
    0x28442cd: pop    r13
    0x28442cf: pop    r14
    0x28442d1: pop    r15
    0x28442d3: pop    rbp
    0x28442d4: ret
    0x28442d5: mov    rdi,QWORD PTR [rsp+0x20]
    0x28442da: mov    rsi,QWORD PTR [rsp+0x28]
    0x28442df: mov    rdx,QWORD PTR [rsp+0x18]
    0x28442e4: add    rsp,0x48
    0x28442e8: pop    rbx
    0x28442e9: pop    r12
    0x28442eb: pop    r13
    0x28442ed: pop    r14
    0x28442ef: pop    r15
    0x28442f1: pop    rbp
    0x28442f2: jmp    1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x2844180";
}
// XP2 pending 0x28447e0
void c6::research::BoostManager::OnResearchAgreement(const GameCore::Player::Instance * pPlayerOne, const GameCore::Player::Instance * pPlayerTwo, const GameCore::Definition::BoostReference & kBoost) {
    /* XP2 assembly
    0x28447e0: push   rbp
    0x28447e1: push   r15
    0x28447e3: push   r14
    0x28447e5: push   r13
    0x28447e7: push   r12
    0x28447e9: push   rbx
    0x28447ea: push   rax
    0x28447eb: mov    r14,rcx
    0x28447ee: mov    rbx,rdx
    0x28447f1: mov    rbp,rsi
    0x28447f4: mov    r15,rdi
    0x28447f7: mov    rdi,rbp
    0x28447fa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x28447ff: mov    edi,eax
    0x2844801: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2844806: mov    r12,rax
    0x2844809: mov    rdi,rbx
    0x284480c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2844811: mov    edi,eax
    0x2844813: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2844818: mov    r13,rax
    0x284481b: mov    rdi,rbp
    0x284481e: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2844823: test   al,al
    0x2844825: je     284485d
    0x2844827: mov    rdi,rbx
    0x284482a: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x284482f: test   al,al
    0x2844831: je     284485d
    0x2844833: mov    rdi,r15
    0x2844836: mov    rsi,r14
    0x2844839: mov    rdx,r12
    0x284483c: call   1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    0x2844841: mov    rdi,r15
    0x2844844: mov    rsi,r14
    0x2844847: mov    rdx,r13
    0x284484a: add    rsp,0x8
    0x284484e: pop    rbx
    0x284484f: pop    r12
    0x2844851: pop    r13
    0x2844853: pop    r14
    0x2844855: pop    r15
    0x2844857: pop    rbp
    0x2844858: jmp    1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    0x284485d: add    rsp,0x8
    0x2844861: pop    rbx
    0x2844862: pop    r12
    0x2844864: pop    r13
    0x2844866: pop    r14
    0x2844868: pop    r15
    0x284486a: pop    rbp
    0x284486b: ret
    */
    throw "TODO: reconstruct 0x28447e0";
}
// XP2 pending 0x2844c20
void c6::research::BoostManager::OnPolicyEnacted(GameCore::Player::Instance * pPlayer, GameCore::PolicyTypes policy, const GameCore::Definition::BoostReference & kBoost) {
    /* XP2 assembly
    0x2844c20: push   r15
    0x2844c22: push   r14
    0x2844c24: push   r13
    0x2844c26: push   r12
    0x2844c28: push   rbx
    0x2844c29: mov    r14,rcx
    0x2844c2c: mov    ebx,edx
    0x2844c2e: mov    r12,rsi
    0x2844c31: mov    r15,rdi
    0x2844c34: test   r12,r12
    0x2844c37: je     2844c7c
    0x2844c39: cmp    ebx,0xffffffff
    0x2844c3c: je     2844c7c
    0x2844c3e: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2844c43: mov    rdi,rax
    0x2844c46: mov    esi,ebx
    0x2844c48: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2844c4d: mov    rbx,rax
    0x2844c50: mov    rdi,QWORD PTR [r14]
    0x2844c53: call   1e5ec20 <GameCore::Definition::Boost::GetGovernmentSlotType() const@plt>
    0x2844c58: mov    r13,rax
    0x2844c5b: test   rbx,rbx
    0x2844c5e: je     2844c7c
    0x2844c60: test   r13,r13
    0x2844c63: je     2844c7c
    0x2844c65: mov    rdi,rbx
    0x2844c68: call   1f05cc0 <GameCore::Definition::Policy::GetGovernmentSlotType() const@plt>
    0x2844c6d: mov    rdi,r13
    0x2844c70: mov    rsi,rax
    0x2844c73: call   1fb52f0 <strcmp@plt>
    0x2844c78: test   eax,eax
    0x2844c7a: je     2844c86
    0x2844c7c: pop    rbx
    0x2844c7d: pop    r12
    0x2844c7f: pop    r13
    0x2844c81: pop    r14
    0x2844c83: pop    r15
    0x2844c85: ret
    0x2844c86: mov    rdi,r15
    0x2844c89: mov    rsi,r14
    0x2844c8c: mov    rdx,r12
    0x2844c8f: pop    rbx
    0x2844c90: pop    r12
    0x2844c92: pop    r13
    0x2844c94: pop    r14
    0x2844c96: pop    r15
    0x2844c98: jmp    1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x2844c20";
}
// XP2 pending 0x2844e70
void c6::research::BoostManager::OnHaveMajorityReligion(GameCore::City::Instance * city, GameCore::ReligionTypes eReligion, const GameCore::Definition::BoostReference & kBoost) {
    /* XP2 assembly
    0x2844e70: push   r15
    0x2844e72: push   r14
    0x2844e74: push   rbx
    0x2844e75: mov    r14,rcx
    0x2844e78: mov    r15,rdi
    0x2844e7b: mov    rdi,rsi
    0x2844e7e: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2844e83: mov    edi,eax
    0x2844e85: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2844e8a: mov    rbx,rax
    0x2844e8d: mov    rdi,rbx
    0x2844e90: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2844e95: mov    rdi,rax
    0x2844e98: call   1fb9168 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const@plt>
    0x2844e9d: cmp    eax,0xffffffff
    0x2844ea0: je     2844eb5
    0x2844ea2: mov    rdi,r15
    0x2844ea5: mov    rsi,r14
    0x2844ea8: mov    rdx,rbx
    0x2844eab: pop    rbx
    0x2844eac: pop    r14
    0x2844eae: pop    r15
    0x2844eb0: jmp    1f3e8d0 <GameCore::Boost::Manager::TriggerBoost(GameCore::Definition::Boost const* const&, GameCore::Player::Instance*)@plt>
    0x2844eb5: pop    rbx
    0x2844eb6: pop    r14
    0x2844eb8: pop    r15
    0x2844eba: ret
    */
    throw "TODO: reconstruct 0x2844e70";
}
// XP2 pending 0x2842390
void c6::research::BoostManager::PublishTelemetry(const GameCore::Player::Instance * player, const char * systemBoosted) {
    /* XP2 assembly
    0x2842390: push   rbp
    0x2842391: push   r15
    0x2842393: push   r14
    0x2842395: push   r12
    0x2842397: push   rbx
    0x2842398: sub    rsp,0x38f0
    0x284239f: mov    r14,rdx
    0x28423a2: mov    r12,rsi
    0x28423a5: lea    rbx,[rsp+0x8]
    0x28423aa: mov    esi,0x4
    0x28423af: mov    rdi,rbx
    0x28423b2: call   1e47800 <Telemetry::TagData::TagData(unsigned int)@plt>
    0x28423b7: lea    rsi,[rip+0x5f2f2a]        # 2e352e8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x2c8>
    0x28423be: mov    rdi,rbx
    0x28423c1: call   1e1db80 <Telemetry::TagData::SetTelemetryEventType(char const*)@plt>
    0x28423c6: lea    rsi,[rip+0x6dd859]        # 2f1fc26 <typeinfo name for GameCore::Boost::Manager::Initialize(GameCore::Game::IInstance*)::$_74+0xb6>
    0x28423cd: mov    rdi,rbx
    0x28423d0: call   1f3cf90 <Telemetry::TagData::SetTelemetryEventName(char const*)@plt>
    0x28423d5: call   1f11370 <Telemetry::GetSessionHash()@plt>
    0x28423da: lea    rsi,[rip+0x6ed7c0]        # 2f2fba1 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x281>
    0x28423e1: mov    rdi,rbx
    0x28423e4: mov    rdx,rax
    0x28423e7: call   1f586b0 <void Telemetry::TagData::Add<unsigned long>(char const*, unsigned long)@plt>
    0x28423ec: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x28423f1: mov    r15,rax
    0x28423f4: test   r15,r15
    0x28423f7: je     2842554
    0x28423fd: mov    rdi,r15
    0x2842400: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2842405: movsxd rdx,eax
    0x2842408: lea    rsi,[rip+0x5e80d2]        # 2e2a4e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c1>
    0x284240f: lea    rbx,[rsp+0x8]
    0x2842414: mov    rdi,rbx
    0x2842417: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x284241c: mov    rdi,r12
    0x284241f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2842424: movsxd rdx,eax
    0x2842427: lea    rsi,[rip+0x6cae5f]        # 2f0d28d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x43d>
    0x284242e: mov    rdi,rbx
    0x2842431: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x2842436: mov    rdi,r12
    0x2842439: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x284243e: lea    rcx,[rip+0x6ed8fe]        # 2f2fd43 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x423>
    0x2842445: lea    rdx,[rip+0x6ed8c8]        # 2f2fd14 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x3f4>
    0x284244c: test   al,al
    0x284244e: cmovne rdx,rcx
    0x2842452: lea    rsi,[rip+0x661ca4]        # 2ea40fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe9cd>
    0x2842459: mov    rdi,rbx
    0x284245c: call   1f5c620 <void Telemetry::TagData::Add<char const*>(char const*, char const*)@plt>
    0x2842461: mov    rdi,r12
    0x2842464: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x2842469: mov    rbx,rax
    0x284246c: xor    esi,esi
    0x284246e: mov    rdi,rbx
    0x2842471: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x2842476: test   rax,rax
    0x2842479: je     2842499
    0x284247b: xor    esi,esi
    0x284247d: mov    rdi,rbx
    0x2842480: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x2842485: lea    rsi,[rip+0x6dd7a5]        # 2f1fc31 <typeinfo name for GameCore::Boost::Manager::Initialize(GameCore::Game::IInstance*)::$_74+0xc1>
    0x284248c: lea    rdi,[rsp+0x8]
    0x2842491: mov    rdx,rax
    0x2842494: call   1f5c620 <void Telemetry::TagData::Add<char const*>(char const*, char const*)@plt>
    0x2842499: mov    rdi,rbx
    0x284249c: call   1fb89a8 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeName() const@plt>
    0x28424a1: test   rax,rax
    0x28424a4: je     28424c2
    0x28424a6: mov    rdi,rbx
    0x28424a9: call   1fb89a8 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeName() const@plt>
    0x28424ae: lea    rsi,[rip+0x659886]        # 2e9bd3b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x660b>
    0x28424b5: lea    rdi,[rsp+0x8]
    0x28424ba: mov    rdx,rax
    0x28424bd: call   1f5c620 <void Telemetry::TagData::Add<char const*>(char const*, char const*)@plt>
    0x28424c2: mov    rdi,r12
    0x28424c5: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x28424ca: movsxd rdx,eax
    0x28424cd: lea    rsi,[rip+0x720364]        # 2f62838 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x258>
    0x28424d4: lea    rbx,[rsp+0x8]
    0x28424d9: mov    rdi,rbx
    0x28424dc: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x28424e1: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x28424e6: mov    rdi,rax
    0x28424e9: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x28424ee: mov    edi,eax
    0x28424f0: call   1f07ef0 <GameCore::Types::GetIndex(GameCore::GameSpeedTypes)@plt>
    0x28424f5: mov    ebp,eax
    0x28424f7: call   1ef32a0 <GameCore::Definitions::GetGameSpeedDefinitions()@plt>
    0x28424fc: mov    rdi,rax
    0x28424ff: mov    esi,ebp
    0x2842501: call   1f139f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::At(unsigned int) const@plt>
    0x2842506: mov    rdi,rax
    0x2842509: call   1f7c7b0 <GameCore::Definition::GameSpeed::GetGameSpeedType() const@plt>
    0x284250e: lea    rsi,[rip+0x659a35]        # 2e9bf4a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x681a>
    0x2842515: mov    rdi,rbx
    0x2842518: mov    rdx,rax
    0x284251b: call   1f5c620 <void Telemetry::TagData::Add<char const*>(char const*, char const*)@plt>
    0x2842520: lea    rsi,[rip+0x5bf678]        # 2e01b9f <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x36f>
    0x2842527: mov    rdi,rbx
    0x284252a: mov    rdx,r14
    0x284252d: call   1f5c620 <void Telemetry::TagData::Add<char const*>(char const*, char const*)@plt>
    0x2842532: mov    rdi,r15
    0x2842535: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x284253a: movsxd rdx,eax
    0x284253d: lea    rsi,[rip+0x6b1156]        # 2ef369a <typeinfo name for GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u> >(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>))::{lambda(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)#1}+0xaa>
    0x2842544: mov    rdi,rbx
    0x2842547: call   1efc090 <void Telemetry::TagData::AddConfig<long>(char const*, long)@plt>
    0x284254c: mov    rdi,rbx
    0x284254f: call   1f75ba0 <Telemetry::PublishEvent(Telemetry::TagData&)@plt>
    0x2842554: add    rsp,0x38f0
    0x284255b: pop    rbx
    0x284255c: pop    r12
    0x284255e: pop    r14
    0x2842560: pop    r15
    0x2842562: pop    rbp
    0x2842563: ret
    */
    throw "TODO: reconstruct 0x2842390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement
// XP2 pending 0x297f860
GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x297f860: push   rbx
    0x297f861: mov    rbx,rdi
    0x297f864: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x297f869: mov    DWORD PTR [rbx+0x4],0x0
    0x297f870: pop    rbx
    0x297f871: ret
    */
    throw "TODO: reconstruct 0x297f860";
}
// XP2 pending 0x297f9f0
GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement & source) {
    /* XP2 assembly
    0x297f9f0: push   r14
    0x297f9f2: push   rbx
    0x297f9f3: push   rax
    0x297f9f4: mov    rbx,rsi
    0x297f9f7: mov    r14,rdi
    0x297f9fa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x297f9ff: mov    eax,DWORD PTR [rbx+0x4]
    0x297fa02: mov    DWORD PTR [r14+0x4],eax
    0x297fa06: add    rsp,0x8
    0x297fa0a: pop    rbx
    0x297fa0b: pop    r14
    0x297fa0d: ret
    */
    throw "TODO: reconstruct 0x297f9f0";
}
#endif // XP2 scaffold
