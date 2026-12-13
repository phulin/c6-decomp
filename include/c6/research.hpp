#pragma once

#include "c6/attribute.hpp"
#include "c6/estimates.hpp"
#include "c6/growth.hpp"
#include "c6/random.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace c6 { struct CityYields; }
namespace c6::civics { struct GameCulture; }
namespace c6::resource_reveal { struct Resources; }

namespace c6::research {

using TechId = std::int32_t;
inline constexpr TechId no_tech = -1;

struct Technology {
    std::int32_t cost;
    std::int32_t era = -1;
    bool repeatable = false;
    bool hidden_until_prereq_complete = false;
    // Definition references and matching random costs in collection order.
    std::vector<TechId> prerequisites{};
    bool random_prereqs = false;
    std::vector<std::int32_t> random_costs{};
    bool present = true;
    // Optional ordered Boosts row indices. A negative index is a null reference.
    // Without a collection, derive the references from matching rows.
    std::optional<std::vector<std::int32_t>> boost_refs{};
};

struct TechNode {
    TechId type;
    bool active = true;
    std::int32_t cost_q8 = -256;
    std::vector<TechId> prerequisites{};
    void AddPrereq(TechId id);
};

struct Era {
    std::int32_t chronology;
    std::vector<TechId> technologies{};
};

struct Boost {
    TechId technology;
    std::int32_t percent;
    // A second, resolved civic reference takes precedence over technology cost.
    std::int32_t civic = -1;
};

// The initialized graph can differ from the definition table and iteration order.
// Technology and era references are resolved collection indexes.
struct GameTechs {
    explicit GameTechs(std::int32_t speed_percent = 100);

    std::vector<Technology> definitions;
    std::vector<TechNode> nodes;
    std::vector<TechId> iteration;
    std::vector<Boost> boosts;
    const civics::GameCulture* culture = nullptr; // For mixed boost rows.
    std::vector<Era> eras;
    std::int32_t current_era = -1;
    std::int32_t after_era_percent_change = 20;
    std::int32_t before_era_percent_change = -20;

    void ClearTechs();
    void Reset();
    void InitializeNewGame(Random& gameplay, bool game_present = true);
    void BuildTechs(Random& gameplay, bool game_present = true);
    [[nodiscard]] std::int32_t GetNumTechs() const;
    [[nodiscard]] TechNode* EditTechNode(TechId id);
    [[nodiscard]] const TechNode* GetTechNode(TechId id) const;
    [[nodiscard]] std::span<const TechId> GetTechPrerequisites(TechId id) const;
    [[nodiscard]] bool HasTech(TechId id) const;
    [[nodiscard]] std::int32_t GetTechCost(TechId id, bool base_cost = false) const;
    [[nodiscard]] bool HasBoost(TechId id) const;
    [[nodiscard]] std::int32_t GetBoostValue(const Boost& boost) const;

private:
    Economic economic_;
};

namespace detail {
void RemoveByValue(std::vector<TechId>& queue, TechId id);
void Remove(std::vector<TechId>& queue, std::span<const TechId> other);

struct WeightedElement {
    TechId id;
    std::int32_t weight;
    bool operator==(const WeightedElement&) const = default;
};
using Pool = std::vector<WeightedElement>;
Pool::iterator Erase(Pool& pool, std::size_t index);
TechId RemoveAtRandom(Pool& pool, Random& gameplay);
}  // namespace detail

enum class InsertMode { Replace, Front, Back };
enum class PlayerKind { Major, Barbarian, Other };

using Utilities::ComputeTurnsLeft;

struct ScienceInputs {
    bool in_anarchy = false;
    std::span<const std::int32_t> cities_q8{};
    std::int32_t beliefs_q8 = 0;
    std::int32_t tokens_q8 = 0;
    std::int32_t tributaries_q8 = 0;
    std::int32_t delegations = 0; // Whole yield across delegations.
    std::int32_t embassies = 0;   // Whole yield across embassies.
    std::int32_t tributaries_percent_q8 = 0;
    std::int32_t great_people_percent_q8 = 0;
    std::int32_t alliances_percent_q8 = 0;
    // Live cities in owner order take precedence over the resolved Q8 array.
    std::span<const CityYields* const> cities{};
};

enum class Report : std::uint32_t {
    science_changed = 0xdca96e74,
    queue_changed = 0x4378a305,
    progress_changed = 0x48062f97,
    completed = 0xf621c5ac,
    completed_notification = 0x715a6581,
    choose_tech = 0x592df4c8
};

// Bound to this player. Subscribers run immediately and may change the queue.
using Observer = std::function<void(Report, TechId)>;

struct PlayerTechs;
struct ResearchEffects;
struct BoostManager;

// The player manager supplies alive majors in its own iteration order.
struct Major {
    PlayerTechs& techs;
    const ResearchEffects& effects;
};

enum class ResearchStep {
    player_acquired, ai_gain_tech, unit_costs, unit_tech_updates,
    district_costs, early_research_agreement, game_acquired, game_boosted
};

enum class BoostReport : std::uint32_t { triggered = 0xbf48fda8, notification = 0x223fbe46 };

struct ResearchEffects {
    Observer report{};
    std::int32_t player = -1;
    std::int32_t team = -1;
    std::span<const Major> alive_majors{};
    std::function<void(ResearchStep, TechId)> dispatch{};
    // Arguments after the type are technology, pre-trigger whole progress and source.
    std::function<void(BoostReport, TechId, std::int32_t, std::int32_t)> boost{};
    bool game_present = true;
    BoostManager* boost_manager = nullptr;
    resource_reveal::Resources* resources = nullptr;
};

struct PlayerTechs {
    explicit PlayerTechs(const GameTechs& game);
    void Reset(const GameTechs& game);

    std::vector<TechId> queue;
    std::int32_t overflow_q8 = 0;
    std::int32_t science_rate_change_q8 = 0;
    std::int32_t modified_boost = 0;
    std::vector<bool> acquired;
    std::vector<bool> boost_triggered;
    std::vector<std::int32_t> progress_q8;
    std::int32_t free_boosts_on_new_era = 0;
    std::int32_t repeated = 0;
    std::int32_t free_boost_wonder_era = 0;

    bool operator==(const PlayerTechs&) const = default;

    [[nodiscard]] std::int32_t GetScienceRateChange() const noexcept;
    void SetScienceRateChange(std::int32_t value_q8, const Observer& = {});
    void ChangeScienceRateChange(std::int32_t delta_q8, const Observer& = {});
    [[nodiscard]] GameAttribute CalculateScienceYield(const ScienceInputs&) const;
    [[nodiscard]] std::int32_t GetScienceYield(const ScienceInputs&) const;
    void NotifyIfTechChange(const Observer&) const;

    [[nodiscard]] bool HasTech(const GameTechs& game, TechId id) const;
    [[nodiscard]] bool HasBoostBeenTriggered(const GameTechs& game, TechId id) const;
    [[nodiscard]] std::int32_t GetResearchProgress(const GameTechs& game, TechId id) const;
    [[nodiscard]] std::int32_t GetResearchCost(const GameTechs& game, TechId id) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameTechs& game, TechId id, std::int32_t yield_q8) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameTechs& game, TechId id, const ScienceInputs& input) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameTechs& game, const ScienceInputs& input) const;
    [[nodiscard]] std::int32_t GetNumTechsResearched(bool include_repeats) const;
    [[nodiscard]] std::int32_t GetPercentCompleteAllTechs(const GameTechs& game) const;
    [[nodiscard]] bool IsRemainingTech(const GameTechs& game, TechId id) const;
    [[nodiscard]] bool MoreToResearch(const GameTechs& game) const;
    [[nodiscard]] bool IsTechRevealed(const GameTechs& game, TechId id) const;
    [[nodiscard]] bool CanResearch(const GameTechs& game, TechId id) const;
    [[nodiscard]] TechId GetResearchingTech() const;
    [[nodiscard]] bool IsResearchingTech(TechId id) const;

    // Low-level queue setters. Policy and command validation are separate.
    void SetResearchingTech(const GameTechs& game, TechId id, InsertMode mode, const Observer& = {});
    void SetResearchingTech(std::vector<TechId> incoming, InsertMode mode, const Observer& = {});

    // Progress methods return true on completion.
    void SetTech(const GameTechs& game, TechId id, bool value, const ResearchEffects& = {});
    bool SetResearchProgress(const GameTechs& game, TechId id, std::int32_t value_q8,
                             const ResearchEffects& = {});
    bool ChangeResearchProgress(const GameTechs& game, TechId id, std::int32_t delta_q8,
                                const ResearchEffects& = {});
    bool ChangeCurrentResearchProgress(const GameTechs& game, std::int32_t delta_q8,
                                       const ResearchEffects& = {});
    void DoResearch(const GameTechs& game, const ScienceInputs&, const ResearchEffects& = {});
    // For callers with a final science amount including all modifiers.
    void DoResearch(const GameTechs& game, std::int32_t yield_q8, const ResearchEffects& = {});
    [[nodiscard]] std::int32_t GetModifiedBoost() const;
    void ChangeModifiedBoost(std::int32_t change);
    void TriggerBoost(const GameTechs& game, TechId id, std::int32_t source = 0,
                      const ResearchEffects& = {});
    void ReverseBoost(const GameTechs& game, TechId id);
    void GrantAllBoostsByEra(const GameTechs& game, std::int32_t first, std::int32_t last,
        const ResearchEffects& = {});
    void GrantRandomBoostsByEra(const GameTechs& game, std::int32_t count,
        std::int32_t first, std::int32_t last, Random& gameplay, const ResearchEffects& = {});
    void GrantRandomBoostGoodyHut(const GameTechs& game, std::int32_t count, Random& gameplay,
        std::int32_t source = 1, const ResearchEffects& = {});
    void GrantRandomTechs(const GameTechs& game, std::int32_t count, Random& gameplay,
        const ResearchEffects& = {});
    void ChangeFreeTechBoostWonderEra(std::int32_t delta);
    void SetNumFreeTechBoostOnNewEra(const GameTechs& game, std::int32_t change,
        bool immediate, std::int32_t player_era, Random& gameplay, const ResearchEffects& = {});
    void OnPlayerTechResearched(const GameTechs& game, TechId id, PlayerKind source,
        PlayerKind recipient, std::span<const PlayerTechs> alive_majors);

private:
    [[nodiscard]] detail::Pool BoostCandidates(
        const GameTechs& game, std::int32_t first, std::int32_t last) const;
    void CheckStorage(const GameTechs& game) const;
};

}  // namespace c6::research
