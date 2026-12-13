#pragma once

#include "c6/civics.hpp"
#include "c6/great_people.hpp"
#include "c6/identity.hpp"
#include "c6/initialization.hpp"
#include "c6/score.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace c6::city_transfer { struct Player; }

namespace c6::eras {

using Int = std::int32_t;
using Hash = std::uint32_t;

[[nodiscard]] Int ClampToInt(std::int64_t value);
[[nodiscard]] Int ScaleByPercentageClamped(Int value, Int percent);

struct Scaling {
    Hash type;
    Int percent;
    std::vector<std::pair<Int, Int>> durations{}; // Standard value and scaled override
};

struct Speed {
    std::optional<Int> cost_percent = 100; // Missing game speed index uses 100%.
    std::vector<Scaling> scaling{};

    [[nodiscard]] Int GameSpeedScalingMultiplier(Int value, Hash type) const;
    [[nodiscard]] Int AdjustForGameSpeed(Int value, Hash type) const;
};

struct Rules {
    Speed speed{};
    Int golden = 28, dark = 14;
    Int per_city = 1, per_missing_amenity = 0;
    Int era_tech = 0, era_civic = 0, old_tech = 0, old_civic = 0;
    Int past_golden = 5, past_dark = -5;
    Int countdown = 10, base_choices = 1, maximum_choices = 3;
};

struct PlayerThresholds {
    Int golden, dark, baseline;
    std::vector<Int> shifts;

    explicit PlayerThresholds(const Rules& rules);
    void Reset(const Rules& rules);
    void SetBaseline(Int score, const Rules& rules);
    [[nodiscard]] Int GetBaseline() const;
    [[nodiscard]] Int GetGoldenAgeThreshold() const;
    [[nodiscard]] Int GetDarkAgeThreshold() const;
};

struct PlayerChoices {
    std::vector<Int> available, compliments, active;
    Int remaining;

    PlayerChoices();
    void Reset();
};

struct Duration {
    std::optional<Int> minimum{}, maximum{};
    Int threshold_shift = 0;
};

struct Commemoration {
    Int minimum = -1, maximum = -1;
};

struct Moment {
    Int type, actor;
};

struct Difficulty {
    Int human_loss_percent = 0, ai_loss_percent = 0; // 0x3d0dd1ee and 0x5f05e86a
};

struct CityView {
    const identity::CulturalIdentity& identity;
    const GrowthSources& growth;
};

struct Player {
    const research::PlayerTechs* techs = nullptr;
    const civics::PlayerCulture* culture = nullptr;
    Int government = -1;
    std::map<Int, CityView> cities{}; // IDs in initialization::Player::city_order
    identity::Player* loyalty = nullptr;
    ActivationEffects* transfers = nullptr;
    std::optional<Int> excess_score{}; // Player dynamic property 0xdee04aee
    city_transfer::Player* city_transfers = nullptr;
};

struct Effects {
    std::function<void(Int previous, Int next)> era_changed{};
    std::function<void(Int player, bool)> golden_changed{}, dark_changed{};
    std::function<void(Int commemoration, Int player)> commemorated{}, uncommemorated{};
    std::function<void(Int moment, Int type, Int player, Int actor)> complimented{};
    std::function<void(Int player, Int city)> city_lost{};
    std::function<void(Hash type, Int first, std::optional<Int> second)> report{};
    std::function<void(Int player, Hash type)> notify{};
};

struct GameEras {
    initialization::Initializer& game;
    great_people::GreatPeople& people;
    research::GameTechs& technologies;
    civics::GameCulture& civics;
    score::Eras& scores;
    Rules rules{};
    Effects effects{};
    bool enabled = true, ages_enabled = true, configuration_present = true;
    std::vector<Duration> durations{}; // XP1 and XP2 columns resolved by era index
    std::vector<Commemoration> commemorations{};
    std::map<Int, Moment> moments{};
    std::vector<Difficulty> difficulties{};
    const identity::Context* pressure = nullptr;
    std::array<Player, 64> players{};

    Int start_turn = -1, countdown = -1;
    bool player_eras_changed = false, thresholds_calculated = false;
    std::vector<bool> golden{}, dark{};
    std::vector<Int> credits{}, always_allowed{};
    std::vector<score::PlayerScores> older_scores{};
    std::vector<PlayerChoices> choices{};
    std::vector<PlayerThresholds> thresholds{}, previous_thresholds{};

    // Call once for a fresh game, after resolving speed and global parameters.
    void Reset();
    [[nodiscard]] Int GetFirstEra() const;
    [[nodiscard]] Int GetCurrentEra() const;
    void SetCurrentEra(Int era, Int turn);
    [[nodiscard]] Int GetCurrentEraStartTurn() const;
    [[nodiscard]] Int GetCurrentEraMinimumEndTurn() const;
    [[nodiscard]] Int GetCurrentEraMaximumEndTurn() const;
    [[nodiscard]] Int GetCurrentEraNumPlayersMoreAdvanced() const;
    [[nodiscard]] Int GetCurrentEraNumPlayersAsOrLessAdvanced() const;
    [[nodiscard]] bool IsReadyForTransition(Int turn) const;
    [[nodiscard]] bool HasGoldenAge(Int player) const;
    [[nodiscard]] bool HasDarkAge(Int player) const;
    [[nodiscard]] bool HasHeroicGoldenAge(Int player) const;
    void SetGoldenAge(Int player, bool value);
    void SetDarkAge(Int player, bool value);
    [[nodiscard]] Int GetPlayerGoldenAgeThreshold(Int player) const;
    [[nodiscard]] Int GetPlayerDarkAgeThreshold(Int player) const;
    [[nodiscard]] Int GetPlayerPreviousGoldenAgeThreshold(Int player) const;
    [[nodiscard]] Int GetPlayerPreviousDarkAgeThreshold(Int player) const;
    [[nodiscard]] static Int GetThresholdShiftFromGovernment(Int government);
    void RecalculateThresholdShifts(Int player, Int era);
    void GetPlayerCommemorateChoices(Int player, std::vector<Int>& result) const;
    void GetPlayerComplimentChoices(Int player, std::vector<Int>& result) const;
    void GetPlayerActiveCommemorations(Int player, std::vector<Int>& result) const;
    [[nodiscard]] Int GetPlayerNumAllowedCommemorations(Int player) const;
    [[nodiscard]] bool HasActiveCommemoration(Int player, Int choice) const;
    [[nodiscard]] bool IsPlayerAlwaysAllowedCommemorationQuest(Int player) const;
    void ChangePlayerAlwaysAllowedCommemorationQuestCount(Int player, Int delta);
    void ChangePlayerEraScorePerSpySuccessfulMission(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerSpySuccessfulMission(Int player) const;
    void OnSpySuccessfulMission(Int player, const City* city, bool detected);
    void Commemorate(Int player, Int choice);
    void UncommemorateAll(Int player);
    void ComplimentPrideMoment(Int player, Int moment);
    [[nodiscard]] bool LessPressure(Int player, Int first, Int second) const;
    void SortByPressure(Int player, std::span<Int> cities) const;
    void HandleDarkAgeCityLoss(Int player);
    void DoGoldenAgesAndDarkAges(Int previous, Int next);
    void DoTurn(Int turn);
};

struct AdjustPlayerEraScorePerSpySuccessfulMission {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;
};

struct PlayerEras {
    GameEras& world;
    Int id; // -1 for a missing player parent

    void Reset();
    [[nodiscard]] Int GetEra() const;
    [[nodiscard]] Int GetGameEra() const;
    [[nodiscard]] bool HasGoldenAge() const;
    [[nodiscard]] bool HasDarkAge() const;
    [[nodiscard]] Int CalculateEra() const;
    void DoTurnActivate();
};

} // namespace c6::eras
