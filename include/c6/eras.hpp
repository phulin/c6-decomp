#pragma once

#include "c6/civics.hpp"
#include "c6/great_people.hpp"
#include "c6/identity.hpp"
#include "c6/initialization.hpp"
#include "c6/score.hpp"
#include "c6/requirements.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Game::Eras::PlayerThresholds
public:
    // XP2 declaration 0x299e250
    ~PlayerThresholds();
    // XP2 declaration 0x29a0430
    GameCore::Game::Eras::PlayerThresholds & operator=(const GameCore::Game::Eras::PlayerThresholds &);
    // XP2 declaration 0x29a0550
    PlayerThresholds(const GameCore::Game::Eras::PlayerThresholds &);
    // XP2 declaration 0x29a0850
    PlayerThresholds(GameCore::Game::Eras::PlayerThresholds &&);
    // XP2 declaration 0x29a09a0
    GameCore::Game::Eras::PlayerThresholds & operator=(GameCore::Game::Eras::PlayerThresholds &&);
    // XP2 declaration 0x2994840
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct PlayerChoices {
    std::vector<Int> available, compliments, active;
    Int remaining;

    PlayerChoices();
    void Reset();

#if 0 // XP2 scaffold
// GameCore::Game::Eras::PlayerChoices
public:
    // XP2 declaration 0x299def0
    GameCore::Game::Eras::PlayerChoices & operator=(const GameCore::Game::Eras::PlayerChoices &);
    // XP2 declaration 0x299df30
    ~PlayerChoices();
    // XP2 declaration 0x299efc0  stock constructor
    PlayerChoices(const GameCore::Game::Eras::PlayerChoices &);
    // XP2 declaration 0x299f390  stock constructor
    PlayerChoices(GameCore::Game::Eras::PlayerChoices &&);
    // XP2 declaration 0x299f730
    GameCore::Game::Eras::PlayerChoices & operator=(GameCore::Game::Eras::PlayerChoices &&);
    // XP2 declaration 0x29945c0
    AutoVariableString toString() const;
#endif // XP2 scaffold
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
    void Initialize(EraSignals&);
    void SubscribeToSignals(EraSignals&);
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

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Eras
public:
    // XP2 declaration 0x299e4d0
    // XP2 declaration 0x299e700
    virtual ~GameEras();  // virtual slot 0
    // XP2 declaration 0x29948b0  stock game-access
    static const GameCore::Game::Eras & Get();
    // XP2 declaration 0x2994970
    static GameCore::Game::Eras * CreateComponent();
    // XP2 declaration 0x29949e0  stock constructor
    GameEras();
    // No separate body
    GameEras(const GameCore::Game::Eras &);
    // No separate body
    GameCore::Game::Eras & operator=(const GameCore::Game::Eras &);
    // XP2 declaration 0x29962c0
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x2996600
    const GameCore::Game::Instance * GetParent() const;
    // XP2 declaration 0x299aa40  stock game-access
    GameCore::Game::Instance * EditParent();
    // No separate body
    int GetNextEraCountdown() const;
private:
    // No separate body
    GameCore::EraTypes CalculateCurrentEra() const;
    // XP2 declaration 0x29962e0
    void UnsubscribeFromSignals();
    // XP2 declaration 0x2996140
    void InitializeLogging();
    // XP2 declaration 0x2997910
    void LogTopGlobalMoments(GameCore::EraTypes eEra, const GameCore::Game::History::MomentList & vMoments);
    // XP2 declaration 0x299a620
    void LogGoldenAgesAndDarkAges(GameCore::EraTypes eEra, const eastl::vector<bool, eastl::allocator> & vPreviousGoldenAges, const eastl::vector<bool, eastl::allocator> & vPreviousDarkAges);
    // XP2 declaration 0x299ab90
    void LogPrideMoment(int momentId, GameCore::MomentTypes momentType, GameCore::PlayerTypes player);
    // XP2 declaration 0x2998b70
    void SendQuestRecordedNotification(GameCore::PlayerTypes ePlayer, Localization::String szEra, c6::eras::GameEras::EraScoreTypes eScore);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerTechBoost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerTechBoost
public:
    // XP2 declaration 0x2436210
    virtual ~AdjustPlayerEraScorePerTechBoost();  // virtual slot 0
    // XP2 declaration 0x258cb90
    AdjustPlayerEraScorePerTechBoost();
    // XP2 declaration 0x23a7250
    static const char * GetTypeName();
    // XP2 declaration 0x23a7260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerCivicBoost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost
public:
    // XP2 declaration 0x2436070
    virtual ~AdjustPlayerEraScorePerCivicBoost();  // virtual slot 0
    // XP2 declaration 0x25885b0
    AdjustPlayerEraScorePerCivicBoost();
    // XP2 declaration 0x23a62e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a62f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerCurrentTech {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech
public:
    // XP2 declaration 0x2436110
    virtual ~AdjustPlayerEraScorePerCurrentTech();  // virtual slot 0
    // XP2 declaration 0x258a090
    AdjustPlayerEraScorePerCurrentTech();
    // XP2 declaration 0x23a68d0
    static const char * GetTypeName();
    // XP2 declaration 0x23a68e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerCurrentCivic {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic
public:
    // XP2 declaration 0x24360f0
    virtual ~AdjustPlayerEraScorePerCurrentCivic();  // virtual slot 0
    // XP2 declaration 0x2589b30
    AdjustPlayerEraScorePerCurrentCivic();
    // XP2 declaration 0x23a67a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a67b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerCityReligionConversion {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion
public:
    // XP2 declaration 0x2436050
    virtual ~AdjustPlayerEraScorePerCityReligionConversion();  // virtual slot 0
    // XP2 declaration 0x2588050
    AdjustPlayerEraScorePerCityReligionConversion();
    // XP2 declaration 0x23a61b0
    static const char * GetTypeName();
    // XP2 declaration 0x23a61c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerDistrictConstructed {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed
public:
    // XP2 declaration 0x2436130
    virtual ~AdjustPlayerEraScorePerDistrictConstructed();  // virtual slot 0
    // XP2 declaration 0x258a5f0
    AdjustPlayerEraScorePerDistrictConstructed();
    // XP2 declaration 0x23a6a00
    static const char * GetTypeName();
    // XP2 declaration 0x23a6a10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerCorpsKilled {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled
public:
    // XP2 declaration 0x24360b0
    virtual ~AdjustPlayerEraScorePerCorpsKilled();  // virtual slot 0
    // XP2 declaration 0x2589070
    AdjustPlayerEraScorePerCorpsKilled();
    // XP2 declaration 0x23a6540
    static const char * GetTypeName();
    // XP2 declaration 0x23a6550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerArmyKilled {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled
public:
    // XP2 declaration 0x2436010
    virtual ~AdjustPlayerEraScorePerArmyKilled();  // virtual slot 0
    // XP2 declaration 0x2587590
    AdjustPlayerEraScorePerArmyKilled();
    // XP2 declaration 0x23a5f50
    static const char * GetTypeName();
    // XP2 declaration 0x23a5f60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerTradeRouteCompleted {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted
public:
    // XP2 declaration 0x2436230
    virtual ~AdjustPlayerEraScorePerTradeRouteCompleted();  // virtual slot 0
    // XP2 declaration 0x258d0f0
    AdjustPlayerEraScorePerTradeRouteCompleted();
    // XP2 declaration 0x23a7380
    static const char * GetTypeName();
    // XP2 declaration 0x23a7390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerContinentDiscovered {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered
public:
    // XP2 declaration 0x2436090
    virtual ~AdjustPlayerEraScorePerContinentDiscovered();  // virtual slot 0
    // XP2 declaration 0x2588b10
    AdjustPlayerEraScorePerContinentDiscovered();
    // XP2 declaration 0x23a6410
    static const char * GetTypeName();
    // XP2 declaration 0x23a6420
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerNaturalWonderDiscovered {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered
public:
    // XP2 declaration 0x2436190
    virtual ~AdjustPlayerEraScorePerNaturalWonderDiscovered();  // virtual slot 0
    // XP2 declaration 0x258b610
    AdjustPlayerEraScorePerNaturalWonderDiscovered();
    // XP2 declaration 0x23a6d90
    static const char * GetTypeName();
    // XP2 declaration 0x23a6da0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled
public:
    // XP2 declaration 0x24361b0
    virtual ~AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled();  // virtual slot 0
    // XP2 declaration 0x258bb70
    AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled();
    // XP2 declaration 0x23a6ec0
    static const char * GetTypeName();
    // XP2 declaration 0x23a6ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerScienceBuildingConstructed {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed
public:
    // XP2 declaration 0x24361d0
    virtual ~AdjustPlayerEraScorePerScienceBuildingConstructed();  // virtual slot 0
    // XP2 declaration 0x258c0d0
    AdjustPlayerEraScorePerScienceBuildingConstructed();
    // XP2 declaration 0x23a6ff0
    static const char * GetTypeName();
    // XP2 declaration 0x23a7000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerCultureBuildingConstructed {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed
public:
    // XP2 declaration 0x24360d0
    virtual ~AdjustPlayerEraScorePerCultureBuildingConstructed();  // virtual slot 0
    // XP2 declaration 0x25895d0
    AdjustPlayerEraScorePerCultureBuildingConstructed();
    // XP2 declaration 0x23a6670
    static const char * GetTypeName();
    // XP2 declaration 0x23a6680
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerAerodromeBuildingConstructed {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed
public:
    // XP2 declaration 0x2435ff0
    virtual ~AdjustPlayerEraScorePerAerodromeBuildingConstructed();  // virtual slot 0
    // XP2 declaration 0x2587030
    AdjustPlayerEraScorePerAerodromeBuildingConstructed();
    // XP2 declaration 0x23a5e20
    static const char * GetTypeName();
    // XP2 declaration 0x23a5e30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerIndustrialBuildingConstructed {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed
public:
    // XP2 declaration 0x2436170
    virtual ~AdjustPlayerEraScorePerIndustrialBuildingConstructed();  // virtual slot 0
    // XP2 declaration 0x258b0b0
    AdjustPlayerEraScorePerIndustrialBuildingConstructed();
    // XP2 declaration 0x23a6c60
    static const char * GetTypeName();
    // XP2 declaration 0x23a6c70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerArtifactExtracted {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted
public:
    // XP2 declaration 0x2436030
    virtual ~AdjustPlayerEraScorePerArtifactExtracted();  // virtual slot 0
    // XP2 declaration 0x2587af0
    AdjustPlayerEraScorePerArtifactExtracted();
    // XP2 declaration 0x23a6080
    static const char * GetTypeName();
    // XP2 declaration 0x23a6090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerGreatPersonEarned {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned
public:
    // XP2 declaration 0x2436150
    virtual ~AdjustPlayerEraScorePerGreatPersonEarned();  // virtual slot 0
    // XP2 declaration 0x258ab50
    AdjustPlayerEraScorePerGreatPersonEarned();
    // XP2 declaration 0x23a6b30
    static const char * GetTypeName();
    // XP2 declaration 0x23a6b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR
public:
    // XP2 declaration 0x2437de0
    virtual ~AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR();  // virtual slot 0
    // XP2 declaration 0x25feab0
    AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR();
    // XP2 declaration 0x23d35e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d35f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerUnitPromotionEarned {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned
public:
    // XP2 declaration 0x2436250
    virtual ~AdjustPlayerEraScorePerUnitPromotionEarned();  // virtual slot 0
    // XP2 declaration 0x258d650
    AdjustPlayerEraScorePerUnitPromotionEarned();
    // XP2 declaration 0x23a74b0
    static const char * GetTypeName();
    // XP2 declaration 0x23a74c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerEraScorePerSpySuccessfulMission {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(GameEras&, Int player) const;
    bool Remove(GameEras&, Int player) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission
public:
    // XP2 declaration 0x24361f0
    virtual ~AdjustPlayerEraScorePerSpySuccessfulMission();  // virtual slot 0
    // XP2 declaration 0x258c630
    AdjustPlayerEraScorePerSpySuccessfulMission();
    // XP2 declaration 0x23a7120
    static const char * GetTypeName();
    // XP2 declaration 0x23a7130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerEras {
    GameEras& world;
    Int id; // -1 for a missing player parent
    std::uint64_t archive_id = UINT32_MAX;
    void Initialize(const initialization::Player&);
    void Uninitialize();

    void Reset();
    [[nodiscard]] Int GetEra() const;
    [[nodiscard]] Int GetGameEra() const;
    [[nodiscard]] bool HasGoldenAge() const;
    [[nodiscard]] bool HasDarkAge() const;
    [[nodiscard]] Int CalculateEra() const;
    void DoTurnActivate();

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Eras
public:
    // XP2 declaration 0x2aee4c0  stock constructor
    PlayerEras(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2aee600
    ~PlayerEras();
#endif // XP2 scaffold
};

} // namespace c6::eras
