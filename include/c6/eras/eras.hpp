#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

#include "c6/civics/civics.hpp"
#include "c6/great_people/great_people.hpp"
#include "c6/identity/identity.hpp"
#include "c6/initialization/initialization.hpp"
#include "c6/score/score.hpp"
#include "c6/requirements/requirements.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace c6::city_transfer { struct Player; }
namespace c6::history { struct Manager; }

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
    requirements::Signal<Int> tech_boost, civic_boost, technology, civic;
    requirements::Signal<const religion::GameReligion&, const religion::CityReligion&, Int> religion_changed;
    requirements::Signal<const ScoreDistrict*, bool> district;
    requirements::Signal<const ScoreCombat&> combat;
    requirements::Signal<Int, bool> trade_ended;
    requirements::Signal<Int> continent, wonder;
    requirements::Signal<Int, const ScoreBuilding&> building;
    std::array<requirements::Signal<Int, const City*, bool>, 10> spy;
    requirements::Signal<Int> artifact, great_person;
    requirements::Signal<Int, Int, bool> promotion;
};

struct EraListeners {
    EraListeners() = default;
    EraListeners(const EraListeners&) = delete;
    EraListeners& operator=(const EraListeners&) = delete;
    std::vector<requirements::Unsubscribe> handles;
    void Clear();
    ~EraListeners() { Clear(); }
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
    const history::Manager* live_history = nullptr;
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

    EraListeners listeners{};
    [[nodiscard]] static GameEras Construct(initialization::Initializer&, great_people::GreatPeople&,
                                            research::GameTechs&, civics::GameCulture&, score::Eras&);
    [[nodiscard]] static const GameEras* Get(const components::Game&);
    [[nodiscard]] initialization::Initializer* EditParent();
    [[nodiscard]] const initialization::Initializer* GetParent() const;
    void Initialize(EraSignals&);
    void SubscribeToSignals(EraSignals&);
    void UnsubscribeFromSignals();
    void Award(Int player, Int amount, Int type);
    void OnCombatOccurred(const ScoreCombat&);
    void OnBuildingConstructed(Int player, const ScoreBuilding&);
    void OnTeamVictorious();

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
    void ChangeModifier(Int player, std::size_t slot, Int delta);
    [[nodiscard]] Int Modifier(Int player, std::size_t slot) const;
    void ChangePlayerEraScorePerTechBoost(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerTechBoost(Int player) const;
    void ChangePlayerEraScorePerCivicBoost(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerCivicBoost(Int player) const;
    void ChangePlayerEraScorePerCurrentTech(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerCurrentTech(Int player) const;
    void ChangePlayerEraScorePerCurrentCivic(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerCurrentCivic(Int player) const;
    void ChangePlayerEraScorePerCityReligionConversion(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerCityReligionConversion(Int player) const;
    void ChangePlayerEraScorePerDistrictConstructed(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerDistrictConstructed(Int player) const;
    void ChangePlayerEraScorePerCorpsKilled(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerCorpsKilled(Int player) const;
    void ChangePlayerEraScorePerArmyKilled(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerArmyKilled(Int player) const;
    void ChangePlayerEraScorePerTradeRouteCompleted(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerTradeRouteCompleted(Int player) const;
    void ChangePlayerEraScorePerContinentDiscovered(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerContinentDiscovered(Int player) const;
    void ChangePlayerEraScorePerNaturalWonderDiscovered(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerNaturalWonderDiscovered(Int player) const;
    void ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerNonBarbarianUnitSeaKilled(Int player) const;
    void ChangePlayerEraScorePerScienceBuildingConstructed(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerScienceBuildingConstructed(Int player) const;
    void ChangePlayerEraScorePerCultureBuildingConstructed(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerCultureBuildingConstructed(Int player) const;
    void ChangePlayerEraScorePerAerodromeBuildingConstructed(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerAerodromeBuildingConstructed(Int player) const;
    void ChangePlayerEraScorePerIndustrialBuildingConstructed(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerIndustrialBuildingConstructed(Int player) const;
    void ChangePlayerEraScorePerArtifactExtracted(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerArtifactExtracted(Int player) const;
    void ChangePlayerEraScorePerGreatPersonEarned(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerGreatPersonEarned(Int player) const;
    void ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerNonBarbarianUnitKilledByGDR(Int player) const;
    void ChangePlayerEraScorePerUnitPromotionEarned(Int player, Int delta);
    [[nodiscard]] Int GetPlayerEraScorePerUnitPromotionEarned(Int player) const;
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
    void SendQuestRecordedNotification(GameCore::PlayerTypes ePlayer, ::xp2::Type<"Localization::String"> szEra, ::xp2::Type<"GameCore::Game::Eras::EraScoreTypes"> eScore);
    // XP2 declaration 0x299a620
    // DWARF: void LogGoldenAgesAndDarkAges(GameCore::EraTypes eEra, const eastl::vector<bool, eastl::allocator> & vPreviousGoldenAges, const eastl::vector<bool, eastl::allocator> & vPreviousDarkAges);
    void LogGoldenAgesAndDarkAges(GameCore::EraTypes eEra, const ::xp2::Type<"eastl::vector<bool, eastl::allocator>"> & vPreviousGoldenAges, const ::xp2::Type<"eastl::vector<bool, eastl::allocator>"> & vPreviousDarkAges);
    // XP2 declaration 0x299ab90
    void LogPrideMoment(int momentId, GameCore::MomentTypes momentType, GameCore::PlayerTypes player);
    // XP2 declaration 0x299e4d0
    // XP2 declaration 0x299e700
    void Destruct();
};

struct AdjustPlayerEraScorePerTechBoost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a7250
    static const char * GetTypeName();
    // XP2 declaration 0x23a7260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436210
    void Destruct();
    // XP2 declaration 0x258cb90
    static void Construct();
};

struct AdjustPlayerEraScorePerCivicBoost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a62e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a62f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436070
    void Destruct();
    // XP2 declaration 0x25885b0
    static void Construct();
};

struct AdjustPlayerEraScorePerCurrentTech {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a68d0
    static const char * GetTypeName();
    // XP2 declaration 0x23a68e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436110
    void Destruct();
    // XP2 declaration 0x258a090
    static void Construct();
};

struct AdjustPlayerEraScorePerCurrentCivic {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a67a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a67b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24360f0
    void Destruct();
    // XP2 declaration 0x2589b30
    static void Construct();
};

struct AdjustPlayerEraScorePerCityReligionConversion {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a61b0
    static const char * GetTypeName();
    // XP2 declaration 0x23a61c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436050
    void Destruct();
    // XP2 declaration 0x2588050
    static void Construct();
};

struct AdjustPlayerEraScorePerDistrictConstructed {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a6a00
    static const char * GetTypeName();
    // XP2 declaration 0x23a6a10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436130
    void Destruct();
    // XP2 declaration 0x258a5f0
    static void Construct();
};

struct AdjustPlayerEraScorePerCorpsKilled {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a6540
    static const char * GetTypeName();
    // XP2 declaration 0x23a6550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24360b0
    void Destruct();
    // XP2 declaration 0x2589070
    static void Construct();
};

struct AdjustPlayerEraScorePerArmyKilled {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a5f50
    static const char * GetTypeName();
    // XP2 declaration 0x23a5f60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436010
    void Destruct();
    // XP2 declaration 0x2587590
    static void Construct();
};

struct AdjustPlayerEraScorePerTradeRouteCompleted {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a7380
    static const char * GetTypeName();
    // XP2 declaration 0x23a7390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436230
    void Destruct();
    // XP2 declaration 0x258d0f0
    static void Construct();
};

struct AdjustPlayerEraScorePerContinentDiscovered {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a6410
    static const char * GetTypeName();
    // XP2 declaration 0x23a6420
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436090
    void Destruct();
    // XP2 declaration 0x2588b10
    static void Construct();
};

struct AdjustPlayerEraScorePerNaturalWonderDiscovered {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a6d90
    static const char * GetTypeName();
    // XP2 declaration 0x23a6da0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436190
    void Destruct();
    // XP2 declaration 0x258b610
    static void Construct();
};

struct AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a6ec0
    static const char * GetTypeName();
    // XP2 declaration 0x23a6ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24361b0
    void Destruct();
    // XP2 declaration 0x258bb70
    static void Construct();
};

struct AdjustPlayerEraScorePerScienceBuildingConstructed {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a6ff0
    static const char * GetTypeName();
    // XP2 declaration 0x23a7000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24361d0
    void Destruct();
    // XP2 declaration 0x258c0d0
    static void Construct();
};

struct AdjustPlayerEraScorePerCultureBuildingConstructed {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a6670
    static const char * GetTypeName();
    // XP2 declaration 0x23a6680
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24360d0
    void Destruct();
    // XP2 declaration 0x25895d0
    static void Construct();
};

struct AdjustPlayerEraScorePerAerodromeBuildingConstructed {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a5e20
    static const char * GetTypeName();
    // XP2 declaration 0x23a5e30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435ff0
    void Destruct();
    // XP2 declaration 0x2587030
    static void Construct();
};

struct AdjustPlayerEraScorePerIndustrialBuildingConstructed {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a6c60
    static const char * GetTypeName();
    // XP2 declaration 0x23a6c70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436170
    void Destruct();
    // XP2 declaration 0x258b0b0
    static void Construct();
};

struct AdjustPlayerEraScorePerArtifactExtracted {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a6080
    static const char * GetTypeName();
    // XP2 declaration 0x23a6090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436030
    void Destruct();
    // XP2 declaration 0x2587af0
    static void Construct();
};

struct AdjustPlayerEraScorePerGreatPersonEarned {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a6b30
    static const char * GetTypeName();
    // XP2 declaration 0x23a6b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436150
    void Destruct();
    // XP2 declaration 0x258ab50
    static void Construct();
};

struct AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23d35e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d35f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437de0
    void Destruct();
    // XP2 declaration 0x25feab0
    static void Construct();
};

struct AdjustPlayerEraScorePerUnitPromotionEarned {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a74b0
    static const char * GetTypeName();
    // XP2 declaration 0x23a74c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436250
    void Destruct();
    // XP2 declaration 0x258d650
    static void Construct();
};

struct AdjustPlayerEraScorePerSpySuccessfulMission {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

public:
    // XP2 declaration 0x23a7120
    static const char * GetTypeName();
    // XP2 declaration 0x23a7130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24361f0
    void Destruct();
    // XP2 declaration 0x258c630
    static void Construct();
};

struct PlayerEras {
    GameEras& world;
    Int id; // -1 for a missing player parent
    std::uint64_t archive_id = UINT32_MAX;
    [[nodiscard]] static PlayerEras Construct(GameEras&, Int player);
    void Initialize(const initialization::Player&);
    void Uninitialize();

    void Reset();
    [[nodiscard]] Int GetEra() const;
    [[nodiscard]] Int GetGameEra() const;
    [[nodiscard]] bool HasGoldenAge() const;
    [[nodiscard]] bool HasDarkAge() const;
    [[nodiscard]] Int CalculateEra() const;
    void DoTurnActivate();

public:
    // XP2 declaration 0x2aee600
    void Destruct();
};

} // namespace c6::eras

namespace c6::eras {

class GameEras::PlayerScores {
public:
    // XP2 declaration 0x2994290
    String::Basic GetLogString() const;
    // XP2 declaration 0x29943c0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x299e170
    ~PlayerScores();
private:
    xp2::Type<"GameCore::Game::Eras::EraScores"> vEraScores;  // 0x0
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

} // namespace c6::eras
