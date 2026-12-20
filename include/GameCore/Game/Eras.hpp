#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/ParentPtr.hpp"
#include "Localization/String.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Game/Component/IInstance.hpp"

#include <EASTL/vector.h>

#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "Simulation/Requirements/Signal.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace Simulation { struct GrowthSources; struct ActivationEffects; }
namespace Simulation::Initialization { struct Initializer; struct ResearchComponents; }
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
    ~EraListeners();
};

}

namespace GameCore::Game {

struct Eras final : GameCore::Game::Component::IInstance {
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static Eras* Edit(Simulation::Components::Game&);
    void Initialize(GameCore::Game::IInstance*) override;
    enum class EraScoreTypes : int;
    enum class ThresholdShiftTypes : int;
    using EraScores = eastl::vector<int>;
    using CommemorateOptions = eastl::vector<CommemorationTypes>;
    using ComplimentOptions = eastl::vector<int>;
    using ActiveCommemorations = eastl::vector<CommemorationTypes>;
    using ThresholdShifts = eastl::vector<int>;

    // Linux XP2 RVA 0x299e170 (implicit destructor)
    // Linux XP2 RVA 0x299faa0 (implicit copy assignment)
    // Linux XP2 RVA 0x299fbe0 (implicit copy constructor)
    // Linux XP2 RVA 0x299ff10 (implicit move constructor)
    // Linux XP2 RVA 0x29a0090 (implicit move assignment)
    struct PlayerScores {
        PlayerScores();
        void Reset();
        [[nodiscard]] int GetTotalScore() const;
        String::Basic GetLogString() const;
        // XP2 declaration 0x29943c0
        AutoVariableString toString() const;

        EraScores vEraScores;  // 0x0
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

    // Linux XP2 RVA 0x299def0 (implicit copy assignment)
    // Linux XP2 RVA 0x299df30 (implicit destructor)
    // Linux XP2 RVA 0x299efc0 (implicit copy constructor)
    // Linux XP2 RVA 0x299f390 (implicit move constructor)
    // Linux XP2 RVA 0x299f730 (implicit move assignment)
    struct PlayerChoices {
        PlayerChoices();
        void Reset();
        // XP2 declaration 0x29945c0
        AutoVariableString toString() const;

        CommemorateOptions vCommemorateOptions;
        ComplimentOptions vComplimentOptions;
        ActiveCommemorations vActiveCommemorations;
        int iNumAllowedCommemorations;
    };

    // Linux XP2 RVA 0x299e250 (implicit destructor)
    // Linux XP2 RVA 0x29a0430 (implicit copy assignment)
    // Linux XP2 RVA 0x29a0550 (implicit copy constructor)
    // Linux XP2 RVA 0x29a0850 (implicit move constructor)
    // Linux XP2 RVA 0x29a09a0 (implicit move assignment)
    struct PlayerThresholds {
        explicit PlayerThresholds(const Simulation::Eras::Rules& rules);
        void Reset(const Simulation::Eras::Rules& rules);
        void SetBaseline(int score, const Simulation::Eras::Rules& rules);
        [[nodiscard]] int GetBaseline() const;
        [[nodiscard]] int GetGoldenAgeThreshold() const;
        [[nodiscard]] int GetDarkAgeThreshold() const;
        // XP2 declaration 0x2994840
        AutoVariableString toString() const;

        int iGoldenAgeBaseThreshold;
        int iDarkAgeBaseThreshold;
        int iBaseline;
        ThresholdShifts vThresholdShifts;
    };

    Simulation::Initialization::Initializer& game;
    GreatPeople& people;
    Techs* technologies = nullptr;
    Culture* civics = nullptr;
private:
    std::unique_ptr<Simulation::Score::Eras> owned_scores;
public:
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
    eastl::vector<PlayerScores> older_scores{};
    eastl::vector<PlayerChoices> choices{};
    eastl::vector<PlayerThresholds> thresholds{}, previous_thresholds{};

    Simulation::Eras::EraSignals events{};
    Simulation::Eras::EraListeners listeners{};

    Eras(Simulation::Initialization::Initializer&, GreatPeople&, Techs&, Culture&, Simulation::Score::Eras&);
    Eras(Simulation::Initialization::Initializer&, GreatPeople&, Simulation::Initialization::ResearchComponents*);
    ~Eras() override;
    static std::unique_ptr<Eras> CreateComponent(Simulation::Initialization::Initializer&, GreatPeople&,
                                                  Simulation::Initialization::ResearchComponents*);
    [[nodiscard]] static Eras& Edit();
    [[nodiscard]] static const Eras* Get(const Simulation::Components::Game&);
    [[nodiscard]] Simulation::Components::Game* EditParent();
    [[nodiscard]] const Simulation::Components::Game* GetParent() const;
    void Initialize(Simulation::Eras::EraSignals&);
    void Uninitialize() override;
    void SubscribeToSignals(Simulation::Eras::EraSignals&);
    void UnsubscribeFromSignals();
    void Award(Simulation::Eras::Int player, Simulation::Eras::Int amount, Simulation::Eras::Int type);
    void OnCombatOccurred(const Simulation::Eras::ScoreCombat&);
    void OnBuildingConstructed(Simulation::Eras::Int player, const Simulation::Eras::ScoreBuilding&);
    void OnTeamVictorious();

    // Call once for a fresh game, after resolving speed and global parameters.
    void Reset();
    [[nodiscard]] Simulation::Eras::Int GetFirstEra() const;
    [[nodiscard]] GameCore::EraTypes GetCurrentEra() const;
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
    void GetPlayerCommemorateChoices(GameCore::PlayerTypes player, CommemorateOptions& result) const;
    void GetPlayerComplimentChoices(GameCore::PlayerTypes player, ComplimentOptions& result) const;
    void GetPlayerActiveCommemorations(GameCore::PlayerTypes player, ActiveCommemorations& result) const;
    [[nodiscard]] Simulation::Eras::Int GetPlayerNumAllowedCommemorations(Simulation::Eras::Int player) const;
    [[nodiscard]] bool HasActiveCommemoration(Simulation::Eras::Int player, Simulation::Eras::Int choice) const;
    [[nodiscard]] bool IsPlayerAlwaysAllowedCommemorationQuest(Simulation::Eras::Int player) const;
    void ChangePlayerAlwaysAllowedCommemorationQuestCount(Simulation::Eras::Int player, Simulation::Eras::Int delta);
    void ChangeModifier(Simulation::Eras::Int player, int PlayerScores::*member, Simulation::Eras::Int delta);
    [[nodiscard]] Simulation::Eras::Int Modifier(Simulation::Eras::Int player, int PlayerScores::*member) const;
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
    void DoTurn() override;

public:
    // XP2 declaration 0x2996140
    void InitializeLogging();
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
};

} // namespace GameCore::Game

namespace GameCore::Player {

struct Eras {
    GameCore::Game::Eras& world;
    Simulation::Eras::Int id; // -1 for a missing player parent
    std::uint64_t archive_id = UINT32_MAX;
    // Direct views borrow live era fields. Only Construct owns their lifetime.
    Eras(GameCore::Game::Eras&, Simulation::Eras::Int player);
    [[nodiscard]] static Eras Construct(GameCore::Game::Eras&, Simulation::Eras::Int player,
                                        Simulation::ArchiveSync* sync = nullptr);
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
    ~Eras();

private:
    Eras(GameCore::Game::Eras&, Simulation::Eras::Int, Simulation::ArchiveSync*);
    void BindFields();
    int detached_era = -1, detached_game_era = -1;
    std::optional<FAutoArchiveClassContainer<Eras>> m_syncArchive;
    ParentPtr<Instance> m_pkPlayer;
};

} // namespace GameCore::Player

namespace Simulation::Score {

struct Eras {
    eastl::vector<GameCore::Game::Eras::PlayerScores> current{}, previous{};
    std::vector<Int> extra_per_pride_moment{}, minimum_for_extra{};
    std::function<void(Int player, Int delta)> report{}; // 0x788b7534
    std::function<bool(Int player)> is_human{};
    std::function<void(Int player, Int score_type)> quest_recorded{};

    [[nodiscard]] Int GetPlayerCurrentScore(Int player) const;
    [[nodiscard]] Int GetPlayerPreviousScore(Int player) const;
    void ChangeEraScore(Int player, Int delta, Int score_type);
    void ChangeExtraScorePerPrideMoment(Int player, Int delta);
    [[nodiscard]] Int GetExtraScorePerPrideMoment(Int player) const;
    void SetMinScoreForExtraEraScore(Int player, Int minimum);
    [[nodiscard]] Int GetMinScoreForExtraEraScore(Int player) const;
};

} // namespace Simulation::Score
