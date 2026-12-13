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
    throw "TODO: reconstruct 0x2849d10";
}
// XP2 pending 0x2849d40
c6::research::BoostManager::~BoostManager() {
    throw "TODO: reconstruct 0x2849d40";
}
// XP2 pending 0x283eae0
GameCore::Boost::Manager * c6::research::BoostManager::CreateComponent() {
    throw "TODO: reconstruct 0x283eae0";
}
// XP2 pending 0x2843050
void c6::research::BoostManager::CheckGoldAndUnit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost) {
    throw "TODO: reconstruct 0x2843050";
}
// XP2 pending 0x2843100
void c6::research::BoostManager::CheckGoldProfit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost) {
    throw "TODO: reconstruct 0x2843100";
}
// XP2 pending 0x2843af0
void c6::research::BoostManager::CheckNumPolicies(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost) {
    throw "TODO: reconstruct 0x2843af0";
}
// XP2 pending 0x2843d60
void c6::research::BoostManager::CheckUnitLevel(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes promotion, const GameCore::Definition::BoostReference & kBoost) {
    throw "TODO: reconstruct 0x2843d60";
}
// XP2 pending 0x2843fb0
void c6::research::BoostManager::CheckNumCityStatesSuzerain(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost) {
    throw "TODO: reconstruct 0x2843fb0";
}
// XP2 pending 0x2844070
void c6::research::BoostManager::CheckNationalPark(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord plotcoord, const GameCore::Definition::BoostReference & kBoost) {
    throw "TODO: reconstruct 0x2844070";
}
// XP2 pending 0x2844120
void c6::research::BoostManager::CheckTurnNumber(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost) {
    throw "TODO: reconstruct 0x2844120";
}
// XP2 pending 0x2844180
void c6::research::BoostManager::CheckResourceRevealed(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost) {
    throw "TODO: reconstruct 0x2844180";
}
// XP2 pending 0x28447e0
void c6::research::BoostManager::OnResearchAgreement(const GameCore::Player::Instance * pPlayerOne, const GameCore::Player::Instance * pPlayerTwo, const GameCore::Definition::BoostReference & kBoost) {
    throw "TODO: reconstruct 0x28447e0";
}
// XP2 pending 0x2844c20
void c6::research::BoostManager::OnPolicyEnacted(GameCore::Player::Instance * pPlayer, GameCore::PolicyTypes policy, const GameCore::Definition::BoostReference & kBoost) {
    throw "TODO: reconstruct 0x2844c20";
}
// XP2 pending 0x2844e70
void c6::research::BoostManager::OnHaveMajorityReligion(GameCore::City::Instance * city, GameCore::ReligionTypes eReligion, const GameCore::Definition::BoostReference & kBoost) {
    throw "TODO: reconstruct 0x2844e70";
}
// XP2 pending 0x2842390
void c6::research::BoostManager::PublishTelemetry(const GameCore::Player::Instance * player, const char * systemBoosted) {
    throw "TODO: reconstruct 0x2842390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement
// XP2 pending 0x297f860
GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement::WeightedElement() {
    throw "TODO: reconstruct 0x297f860";
}
// XP2 pending 0x297f9f0
GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement & source) {
    throw "TODO: reconstruct 0x297f9f0";
}
#endif // XP2 scaffold
