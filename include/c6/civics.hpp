#pragma once

#include "c6/research.hpp"

#include <cstdint>
#include <span>
#include <vector>

namespace c6::civics {

using CivicId = std::int32_t;
inline constexpr CivicId no_civic = -1;

struct Civic {
    std::int32_t cost;
    std::int32_t era = -1;
    bool repeatable = false;
    bool hidden_until_prereq_complete = false;
};

struct CivicNode {
    CivicId type;
    bool active = true;
    std::int32_t cost_q8 = -256;
    std::vector<CivicId> prerequisites{};
};

struct Era {
    std::int32_t chronology;
    std::vector<CivicId> civics{};
};

struct Requirement {
    research::TechId tech = research::no_tech;
    CivicId civic = no_civic;
};

struct Boost {
    CivicId civic;
    std::int32_t percent;
    // Resolved prerequisites of the referenced units, building, improvement and district.
    std::vector<Requirement> requirements{};
    research::TechId boosting_tech = research::no_tech;
    std::int32_t boost_kind = -1;
    std::int32_t num_items = 0;
};

struct GameCulture {
    explicit GameCulture(std::int32_t speed_percent = 100);

    std::vector<Civic> definitions;
    std::vector<CivicNode> nodes;
    std::vector<CivicId> iteration;
    std::vector<Boost> boosts;
    std::vector<Era> eras;
    std::int32_t current_era = -1;
    std::int32_t after_era_percent_change = 20;
    std::int32_t before_era_percent_change = -20;
    std::int32_t culture_per_citizen = 100;

    [[nodiscard]] const CivicNode* GetCivicNode(CivicId id) const;
    [[nodiscard]] bool HasCivic(CivicId id) const;
    [[nodiscard]] std::int32_t GetCivicCost(CivicId id, bool base_cost = false) const;
    [[nodiscard]] std::int32_t GetBoostValue(const Boost& boost) const;

private:
    Economic economic_;
};

enum class InsertMode { Replace, Front, Back };
enum class PlayerKind { Major, Barbarian, Other };

struct PlayerCulture {
    explicit PlayerCulture(const GameCulture& game);

    std::vector<bool> acquired;
    std::vector<bool> boost_triggered;
    std::vector<std::int32_t> progress_q8;
    std::vector<CivicId> queue;
    std::int32_t overflow_q8 = 0;
    std::int32_t culture_rate_change_q8 = 0;
    bool completed_this_turn = false;
    CivicId completed_civic = no_civic;
    bool government_change_considered = false;
    std::int32_t lifetime_culture_q8 = 0;
    std::int32_t staycationers = 0;
    std::int32_t total_tourists_from_my_civ = 0;  // Resolved for this update.
    std::int32_t modified_boost = 0;
    std::int32_t free_boosts_on_new_era = 0;
    std::int32_t repeated = 0;

    bool operator==(const PlayerCulture&) const = default;
    [[nodiscard]] std::int32_t GetStaycationers() const;
    [[nodiscard]] std::int32_t GetLifetimeCulture() const;
    [[nodiscard]] bool CivicCompletedThisTurn() const;
    [[nodiscard]] CivicId GetCivicCompletedThisTurn() const;
    [[nodiscard]] bool GovernmentChangeConsidered() const;

    [[nodiscard]] bool HasCivic(const GameCulture& game, CivicId id) const;
    [[nodiscard]] bool HasBoostBeenTriggered(const GameCulture& game, CivicId id) const;
    [[nodiscard]] std::int32_t GetCulturalProgress(const GameCulture& game, CivicId id) const;
    [[nodiscard]] std::int32_t GetCultureCost(const GameCulture& game, CivicId id) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameCulture& game, CivicId id, std::int32_t yield_q8) const;
    [[nodiscard]] std::int32_t EstimateTurnsTo(
        const GameCulture& game, CivicId id, std::int32_t yield_q8) const;
    [[nodiscard]] std::int32_t GetNumCivicsCompleted(const GameCulture& game, bool repeats) const;
    [[nodiscard]] std::int32_t GetPercentCompleteAllCivics(const GameCulture& game) const;
    [[nodiscard]] bool MoreCivics(const GameCulture& game) const;
    [[nodiscard]] bool CanProgress(const GameCulture& game, CivicId id) const;
    [[nodiscard]] bool IsCivicRevealed(const GameCulture& game, CivicId id) const;

    [[nodiscard]] CivicId GetProgressingCivic() const;
    [[nodiscard]] bool IsProgressingCivic(CivicId id) const;
    void SetProgressingCivic(const GameCulture& game, CivicId id, InsertMode mode);
    void SetProgressingCivic(std::vector<CivicId> incoming, InsertMode mode);

    // Progress setters report completion. Cross-player signals are separate.
    void SetCivic(const GameCulture& game, CivicId id, bool value);
    bool SetCulturalProgress(const GameCulture& game, CivicId id, std::int32_t value_q8);
    bool ChangeCulturalProgress(const GameCulture& game, CivicId id, std::int32_t delta_q8);
    bool ChangeCurrentCulturalProgress(const GameCulture& game, std::int32_t delta_q8);
    // Civic portion only. Supply the final yield and resolved age/anarchy transitions.
    void DoCulture(const GameCulture& game, std::int32_t yield_q8,
        bool anarchy_ended = false, bool dark_or_golden_age_started = false);
    void DoEndTurn();
    void OnPlayerCivicCulturevated(const GameCulture& game, CivicId id, PlayerKind source,
        PlayerKind recipient, std::span<const PlayerCulture> alive_majors);

    [[nodiscard]] bool CanTriggerBoost(const GameCulture& game, CivicId id,
        const research::GameTechs& techs, const research::PlayerTechs& player_techs,
        std::int32_t unique_districts_available) const;
    void TriggerBoost(const GameCulture& game, CivicId id);
    void ReverseBoost(const GameCulture& game, CivicId id);
    void GrantRandomBoostsByEra(const GameCulture& game, std::int32_t count,
        std::int32_t first, std::int32_t last, Random& gameplay);
    void GrantRandomBoostGoodyHut(const GameCulture& game, std::int32_t count, Random& gameplay);
    void GrantRandomCivics(const GameCulture& game, std::int32_t count, Random& gameplay);
    void SetNumFreeCivicBoostOnNewEra(const GameCulture& game, std::int32_t change,
        bool immediate, std::int32_t player_era, Random& gameplay);

private:
    void CheckStorage(const GameCulture& game) const;
};

}  // namespace c6::civics
