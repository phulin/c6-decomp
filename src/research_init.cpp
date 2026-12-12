#include "c6/research_init.hpp"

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

// Linux XP2 RVA 0x2a2c580
void TechNode::AddPrereq(TechId id) {
    if (std::ranges::find(prerequisites, id) == prerequisites.end()) prerequisites.push_back(id);
}

// Linux XP2 RVA 0x2a2d460
TechNode* GameTechs::EditTechNode(TechId id) {
    return const_cast<TechNode*>(GetTechNode(id));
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

// Partial. Only research and civic acquisition subscriptions are modeled.
// Linux XP2 RVA 0x283eb90
void BoostManager::Initialize(BoostWorld* game) {
    if (!game) return;
    parent = game;
    for (const auto& row : game->definitions) {
        if (row.kind == BoostRule::research_tech) tech_listeners_.push_back(row);
        if (row.kind == BoostRule::culturvate_civic) civic_listeners_.push_back(row);
    }
}

// Linux XP2 RVA 0x2842120
void BoostManager::Uninitialize() {
    if (parent && parent->game_present) {
        for (const auto& unsubscribe : requirements) {
            if (unsubscribe) unsubscribe();
        }
        requirements.clear();
        for (const auto& unsubscribe : handles) {
            if (unsubscribe) unsubscribe();
        }
    }
    handles.clear();
    tech_listeners_.clear();
    civic_listeners_.clear();
}

// Linux XP2 RVA 0x2842200
void BoostManager::Reset() {
    auto* game = parent;
    Uninitialize();
    Initialize(game);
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

// Local dispatch of the acquisition subset of the global signals.
void BoostManager::TechAcquired(Int owner, TechId id) const {
    for (const auto& row : tech_listeners_) OnResearchedTech(owner, id, row);
}

void BoostManager::CivicAcquired(Int owner, civics::CivicId id) const {
    for (const auto& row : civic_listeners_) OnCulturvatedCivic(owner, id, row);
}

} // namespace c6::research
