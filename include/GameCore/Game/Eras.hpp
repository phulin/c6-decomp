#pragma once

#include "Localization/String.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <EASTL/vector.h>

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace Simulation::CityTransfer { struct Player; }
namespace GameCore::Game::History { struct Manager; }

namespace Simulation::Eras {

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

    public:
        // XP2 declaration 0x2994840
        // DWARF: AutoVariableString toString() const;
        AutoVariableString toString() const;
        // XP2 declaration 0x299e250
        void Destruct();
        // XP2 declaration 0x29a0430
        PlayerThresholds & Assign(const PlayerThresholds &);
        // XP2 declaration 0x29a0550
        static void Construct(const PlayerThresholds &);
        // XP2 declaration 0x29a0850
        static void Construct(PlayerThresholds &&);
        // XP2 declaration 0x29a09a0
        PlayerThresholds & Assign(PlayerThresholds &&);
    };

struct PlayerChoices {
    std::vector<Int> available, compliments, active;
    Int remaining;

    PlayerChoices();
    PlayerChoices(const PlayerChoices&);
    PlayerChoices(PlayerChoices&&) noexcept;
    PlayerChoices& operator=(const PlayerChoices&) = default;
    PlayerChoices& operator=(PlayerChoices&&) = default;
    void Reset();

    public:
        // XP2 declaration 0x29945c0
        // DWARF: AutoVariableString toString() const;
        AutoVariableString toString() const;
        // XP2 declaration 0x299def0
        PlayerChoices & Assign(const PlayerChoices &);
        // XP2 declaration 0x299df30
        void Destruct();
        // XP2 declaration 0x299f730
        PlayerChoices & Assign(PlayerChoices &&);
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
    const GameCore::City::CulturalIdentity& identity;
    const GrowthSources& growth;
};

struct Player {
    const GameCore::Player::Techs* techs = nullptr;
    const GameCore::Player::Culture* culture = nullptr;
    Int government = -1;
    std::map<Int, CityView> cities{}; // IDs in initialization::Player::city_order
    GameCore::Player::CulturalIdentity* loyalty = nullptr;
    ActivationEffects* transfers = nullptr;
    std::optional<Int> excess_score{}; // Player dynamic property 0xdee04aee
    CityTransfer::Player* city_transfers = nullptr;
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

struct ScoreDistrict {
    Int owner;
    bool pillaged = false, center = false, internal = false, specialty = true;
};

struct ScoreCombatant {
    Int owner = -1;
    bool dead = false, barbarian = false;
    Int formation = 0, domain = 2;
    bool giant_death_robot = false; // Both resolved definition hashes matched.
};

struct ScoreCombat {
    const ScoreCombatant* attacker = nullptr;
    const ScoreCombatant* defender = nullptr;
    Int attacking_district_owner = -1, defending_district_owner = -1;
};

struct ScoreBuilding {
    bool wonder = false;
    std::span<const std::optional<Int>> yield_changes{}; // Resolved yield indices in row order
    Int science = 3, work_collections = 0, district_domain = -1;
    Int civic_chronology = -1, tech_chronology = -1;
};

struct EraSignals {
    Requirements::Signal<Int> tech_boost, civic_boost, technology, civic;
    Requirements::Signal<const GameCore::Game::Religion&, const GameCore::City::Religion&, Int> religion_changed;
    Requirements::Signal<const ScoreDistrict*, bool> district;
    Requirements::Signal<const ScoreCombat&> combat;
    Requirements::Signal<Int, bool> trade_ended;
    Requirements::Signal<Int> continent, wonder;
    Requirements::Signal<Int, const ScoreBuilding&> building;
    std::array<Requirements::Signal<Int, const City*, bool>, 10> spy;
    Requirements::Signal<Int> artifact, great_person;
    Requirements::Signal<Int, Int, bool> promotion;
};

struct EraListeners {
    EraListeners() = default;
    EraListeners(const EraListeners&) = delete;
    EraListeners& operator=(const EraListeners&) = delete;
    std::vector<Requirements::Unsubscribe> handles;
    void Clear();
    ~EraListeners() { Clear(); }
};

}

namespace GameCore::Game {

struct Eras {
    enum class EraScoreTypes : int;
    enum class ThresholdShiftTypes : int;
    using EraScores = eastl::vector<int>;

    Simulation::Initialization::Initializer& game;
    GreatPeople& people;
    Techs& technologies;
    Culture& civics;
    Simulation::Score::Eras& scores;
    Simulation::Eras::Rules rules{};
    Simulation::Eras::Effects effects{};
    bool enabled = true, ages_enabled = true, configuration_present = true;
    std::vector<Simulation::Eras::Duration> durations{}; // XP1 and XP2 columns resolved by era index
    std::vector<Simulation::Eras::Commemoration> commemorations{};
    std::map<Simulation::Eras::Int, Simulation::Eras::Moment> moments{};
    const GameCore::Game::History::Manager* live_history = nullptr;
    std::vector<Simulation::Eras::Difficulty> difficulties{};
    const Simulation::Identity::Context* pressure = nullptr;
    std::array<Simulation::Eras::Player, 64> players{};

    Simulation::Eras::Int start_turn = -1, countdown = -1;
    bool player_eras_changed = false, thresholds_calculated = false;
    std::vector<bool> golden{}, dark{};
    std::vector<Simulation::Eras::Int> credits{}, always_allowed{};
    std::vector<Simulation::Score::PlayerScores> older_scores{};
    std::vector<Simulation::Eras::PlayerChoices> choices{};
    std::vector<Simulation::Eras::PlayerThresholds> thresholds{}, previous_thresholds{};

    Simulation::Eras::EraListeners listeners{};
    [[nodiscard]] static Eras Construct(Simulation::Initialization::Initializer&, GreatPeople&,
                                            Techs&, Culture&, Simulation::Score::Eras&);
    [[nodiscard]] static const Eras* Get(const Simulation::Components::Game&);
    [[nodiscard]] Simulation::Initialization::Initializer* EditParent();
    [[nodiscard]] const Simulation::Initialization::Initializer* GetParent() const;
    void Initialize(Simulation::Eras::EraSignals&);
    void SubscribeToSignals(Simulation::Eras::EraSignals&);
    void UnsubscribeFromSignals();
    void Award(Simulation::Eras::Int player, Simulation::Eras::Int amount, Simulation::Eras::Int type);
    void OnCombatOccurred(const Simulation::Eras::ScoreCombat&);
    void OnBuildingConstructed(Simulation::Eras::Int player, const Simulation::Eras::ScoreBuilding&);
    void OnTeamVictorious();

    // Call once for a fresh game, after resolving speed and global parameters.
    void Reset();
    [[nodiscard]] Simulation::Eras::Int GetFirstEra() const;
    [[nodiscard]] Simulation::Eras::Int GetCurrentEra() const;
    void SetCurrentEra(Simulation::Eras::Int era, Simulation::Eras::Int turn);
    [[nodiscard]] Simulation::Eras::Int GetCurrentEraStartTurn() const;
    [[nodiscard]] Simulation::Eras::Int GetCurrentEraMinimumEndTurn() const;
    [[nodiscard]] Simulation::Eras::Int GetCurrentEraMaximumEndTurn() const;
    [[nodiscard]] Simulation::Eras::Int GetCurrentEraNumPlayersMoreAdvanced() const;
    [[nodiscard]] Simulation::Eras::Int GetCurrentEraNumPlayersAsOrLessAdvanced() const;
    [[nodiscard]] bool IsReadyForTransition(Simulation::Eras::Int turn) const;
    [[nodiscard]] bool HasGoldenAge(Simulation::Eras::Int player) const;
    [[nodiscard]] bool HasDarkAge(Simulation::Eras::Int player) const;
    [[nodiscard]] bool HasHeroicGoldenAge(Simulation::Eras::Int player) const;
    void SetGoldenAge(Simulation::Eras::Int player, bool value);
    void SetDarkAge(Simulation::Eras::Int player, bool value);
    [[nodiscard]] Simulation::Eras::Int GetPlayerGoldenAgeThreshold(Simulation::Eras::Int player) const;
    [[nodiscard]] Simulation::Eras::Int GetPlayerDarkAgeThreshold(Simulation::Eras::Int player) const;
    [[nodiscard]] Simulation::Eras::Int GetPlayerPreviousGoldenAgeThreshold(Simulation::Eras::Int player) const;
    [[nodiscard]] Simulation::Eras::Int GetPlayerPreviousDarkAgeThreshold(Simulation::Eras::Int player) const;
    [[nodiscard]] static Simulation::Eras::Int GetThresholdShiftFromGovernment(Simulation::Eras::Int government);
    void RecalculateThresholdShifts(Simulation::Eras::Int player, Simulation::Eras::Int era);
    void GetPlayerCommemorateChoices(Simulation::Eras::Int player, std::vector<Simulation::Eras::Int>& result) const;
    void GetPlayerComplimentChoices(Simulation::Eras::Int player, std::vector<Simulation::Eras::Int>& result) const;
    void GetPlayerActiveCommemorations(Simulation::Eras::Int player, std::vector<Simulation::Eras::Int>& result) const;
    [[nodiscard]] Simulation::Eras::Int GetPlayerNumAllowedCommemorations(Simulation::Eras::Int player) const;
    [[nodiscard]] bool HasActiveCommemoration(Simulation::Eras::Int player, Simulation::Eras::Int choice) const;
    [[nodiscard]] bool IsPlayerAlwaysAllowedCommemorationQuest(Simulation::Eras::Int player) const;
    void ChangePlayerAlwaysAllowedCommemorationQuestCount(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    void ChangeModifier(Simulation::Eras::Int player, std::size_t slot, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int Modifier(Simulation::Eras::Int player, std::size_t slot) const;
    void ChangePlayerEraScorePerTechBoost(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerTechBoost(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerCivicBoost(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerCivicBoost(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerCurrentTech(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerCurrentTech(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerCurrentCivic(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerCurrentCivic(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerCityReligionConversion(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerCityReligionConversion(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerDistrictConstructed(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerDistrictConstructed(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerCorpsKilled(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerCorpsKilled(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerArmyKilled(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerArmyKilled(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerTradeRouteCompleted(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerTradeRouteCompleted(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerContinentDiscovered(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerContinentDiscovered(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerNaturalWonderDiscovered(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerNaturalWonderDiscovered(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerNonBarbarianUnitSeaKilled(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerScienceBuildingConstructed(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerScienceBuildingConstructed(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerCultureBuildingConstructed(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerCultureBuildingConstructed(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerAerodromeBuildingConstructed(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerAerodromeBuildingConstructed(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerIndustrialBuildingConstructed(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerIndustrialBuildingConstructed(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerArtifactExtracted(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerArtifactExtracted(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerGreatPersonEarned(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerGreatPersonEarned(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerNonBarbarianUnitKilledByGDR(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerUnitPromotionEarned(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerUnitPromotionEarned(Simulation::Eras::Int player) const;
    void ChangePlayerEraScorePerSpySuccessfulMission(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int GetPlayerEraScorePerSpySuccessfulMission(Simulation::Eras::Int player) const;
    void OnSpySuccessfulMission(Simulation::Eras::Int player, const Simulation::City* city, bool detected);
    void Commemorate(Simulation::Eras::Int player, Simulation::Eras::Int choice);
    void UncommemorateAll(Simulation::Eras::Int player);
    void ComplimentPrideMoment(Simulation::Eras::Int player, Simulation::Eras::Int moment);
    [[nodiscard]] bool LessPressure(Simulation::Eras::Int player, Simulation::Eras::Int first, Simulation::Eras::Int second) const;
    void SortByPressure(Simulation::Eras::Int player, std::span<Simulation::Eras::Int> cities) const;
    void HandleDarkAgeCityLoss(Simulation::Eras::Int player);
    void DoGoldenAgesAndDarkAges(Simulation::Eras::Int previous, Simulation::Eras::Int next);
    void DoTurn(Simulation::Eras::Int turn);

public:
    class PlayerScores;
    // XP2 declaration 0x2994970
    static GameCore::Game::Eras * CreateComponent();
    // XP2 declaration 0x2996140
    void InitializeLogging();
    // XP2 declaration 0x29962c0
    void Uninitialize();
    // XP2 declaration 0x2997910
    void LogTopGlobalMoments(GameCore::EraTypes eEra, const GameCore::Game::History::MomentList & vMoments);
    // XP2 declaration 0x2998b70
    // DWARF: void SendQuestRecordedNotification(GameCore::PlayerTypes ePlayer, Localization::String szEra, GameCore::Game::Eras::EraScoreTypes eScore);
    void SendQuestRecordedNotification(GameCore::PlayerTypes ePlayer, Localization::String szEra, GameCore::Game::Eras::EraScoreTypes eScore);
    // XP2 declaration 0x299a620
    // DWARF: void LogGoldenAgesAndDarkAges(GameCore::EraTypes eEra, const eastl::vector<bool, eastl::allocator> & vPreviousGoldenAges, const eastl::vector<bool, eastl::allocator> & vPreviousDarkAges);
    void LogGoldenAgesAndDarkAges(GameCore::EraTypes eEra, const eastl::vector<bool> & vPreviousGoldenAges, const eastl::vector<bool> & vPreviousDarkAges);
    // XP2 declaration 0x299ab90
    void LogPrideMoment(int momentId, GameCore::MomentTypes momentType, GameCore::PlayerTypes player);
    // XP2 declaration 0x299e4d0
    // XP2 declaration 0x299e700
    void Destruct();
};

} // namespace GameCore::Game

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436210
struct AdjustPlayerEraScorePerTechBoost {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258cb90
    static void Construct();
};

// Linux XP2 RVA 0x2436070
struct AdjustPlayerEraScorePerCivicBoost {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25885b0
    static void Construct();
};

// Linux XP2 RVA 0x2436110
struct AdjustPlayerEraScorePerCurrentTech {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258a090
    static void Construct();
};

// Linux XP2 RVA 0x24360f0
struct AdjustPlayerEraScorePerCurrentCivic {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2589b30
    static void Construct();
};

// Linux XP2 RVA 0x2436050
struct AdjustPlayerEraScorePerCityReligionConversion {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2588050
    static void Construct();
};

// Linux XP2 RVA 0x2436130
struct AdjustPlayerEraScorePerDistrictConstructed {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258a5f0
    static void Construct();
};

// Linux XP2 RVA 0x24360b0
struct AdjustPlayerEraScorePerCorpsKilled {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2589070
    static void Construct();
};

// Linux XP2 RVA 0x2436010
struct AdjustPlayerEraScorePerArmyKilled {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2587590
    static void Construct();
};

// Linux XP2 RVA 0x2436230
struct AdjustPlayerEraScorePerTradeRouteCompleted {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258d0f0
    static void Construct();
};

// Linux XP2 RVA 0x2436090
struct AdjustPlayerEraScorePerContinentDiscovered {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2588b10
    static void Construct();
};

// Linux XP2 RVA 0x2436190
struct AdjustPlayerEraScorePerNaturalWonderDiscovered {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258b610
    static void Construct();
};

// Linux XP2 RVA 0x24361b0
struct AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258bb70
    static void Construct();
};

// Linux XP2 RVA 0x24361d0
struct AdjustPlayerEraScorePerScienceBuildingConstructed {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258c0d0
    static void Construct();
};

// Linux XP2 RVA 0x24360d0
struct AdjustPlayerEraScorePerCultureBuildingConstructed {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25895d0
    static void Construct();
};

// Linux XP2 RVA 0x2435ff0
struct AdjustPlayerEraScorePerAerodromeBuildingConstructed {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2587030
    static void Construct();
};

// Linux XP2 RVA 0x2436170
struct AdjustPlayerEraScorePerIndustrialBuildingConstructed {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258b0b0
    static void Construct();
};

// Linux XP2 RVA 0x2436030
struct AdjustPlayerEraScorePerArtifactExtracted {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2587af0
    static void Construct();
};

// Linux XP2 RVA 0x2436150
struct AdjustPlayerEraScorePerGreatPersonEarned {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258ab50
    static void Construct();
};

// Linux XP2 RVA 0x2437de0
struct AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25feab0
    static void Construct();
};

// Linux XP2 RVA 0x2436250
struct AdjustPlayerEraScorePerUnitPromotionEarned {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258d650
    static void Construct();
};

// Linux XP2 RVA 0x24361f0
struct AdjustPlayerEraScorePerSpySuccessfulMission {
    Simulation::Eras::Int amount = 0;
    bool Initialize(Simulation::Eras::Int amount_q8 = 0);
    bool Apply(GameCore::Game::Eras&, Simulation::Eras::Int player) const;
    bool Remove(GameCore::Game::Eras&, Simulation::Eras::Int player) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258c630
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameCore::Player {

struct Eras {
    GameCore::Game::Eras& world;
    Simulation::Eras::Int id; // -1 for a missing player parent
    std::uint64_t archive_id = UINT32_MAX;
    [[nodiscard]] static Eras Construct(GameCore::Game::Eras&, Simulation::Eras::Int player);
    void Initialize(const Instance&);
    void Uninitialize();

    void Reset();
    [[nodiscard]] Simulation::Eras::Int GetEra() const;
    [[nodiscard]] Simulation::Eras::Int GetGameEra() const;
    [[nodiscard]] bool HasGoldenAge() const;
    [[nodiscard]] bool HasDarkAge() const;
    [[nodiscard]] Simulation::Eras::Int CalculateEra() const;
    void DoTurnActivate();

public:
    // XP2 declaration 0x2aee600
    void Destruct();
};

} // namespace GameCore::Player

namespace GameCore::Game {

class Eras::PlayerScores {
public:
    // XP2 declaration 0x2994290
    String::Basic GetLogString() const;
    // XP2 declaration 0x29943c0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x299e170
    ~PlayerScores();
private:
    GameCore::Game::Eras::EraScores vEraScores;  // 0x0
    int iEraScorePerTechBoost;  // 0x20
    int iEraScorePerCivicBoost;  // 0x24
    int iEraScorePerCurrentTech;  // 0x28
    int iEraScorePerCurrentCivic;  // 0x2c
    int iEraScorePerCityReligionConversion;  // 0x30
    int iEraScorePerDistrictConstructed;  // 0x34
    int iEraScorePerNonBarbarianUnitKilled;  // 0x38
    int iEraScorePerCorpsKilled;  // 0x3c
    int iEraScorePerArmyKilled;  // 0x40
    int iEraScorePerTradeRouteCompleted;  // 0x44
    int iEraScorePerContinentDiscovered;  // 0x48
    int iEraScorePerNaturalWonderDiscovered;  // 0x4c
    int iEraScorePerNonBarbarianUnitSeaKilled;  // 0x50
    int iEraScorePerScienceBuildingConstructed;  // 0x54
    int iEraScorePerCultureBuildingConstructed;  // 0x58
    int iEraScorePerAerodromeBuildingConstructed;  // 0x5c
    int iEraScorePerIndustrialBuildingConstructed;  // 0x60
    int iEraScorePerSpySuccessfulMission;  // 0x64
    int iEraScorePerArtifactExtracted;  // 0x68
    int iEraScorePerGreatPersonEarned;  // 0x6c
    int iEraScorePerNonBarbarianUnitKilledByGDR;  // 0x70
    int iEraScorePerUnitPromotionEarned;  // 0x74
};

} // namespace GameCore::Game
