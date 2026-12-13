#pragma once

#include "c6/geometry.hpp"
#include "c6/plot_yield.hpp"
#include "c6/turn.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace c6::components { struct Game; }
namespace c6::victory { class VictoryManager; }
namespace c6 { struct CityCommandRegistry; struct CityOperationManager; }
namespace c6::unit_commands { struct Manager; }
namespace c6::messages { class Manager; }
namespace c6::unit_operations { class Registry; struct Worlds; }
namespace c6::visibility { struct Manager; struct Instance; }
namespace c6::city_transfer { struct Roster; }
namespace c6::found_city { struct Player; }
namespace c6::ai_cities { struct CityManager; }
namespace c6::identity { struct Player; }
namespace c6::modifiers { struct ModifierObject; class ModifierSystem; }
namespace c6::stats { struct Stats; }
namespace c6::trade { struct Player; }
namespace c6::quests { struct PlayerQuests; }
namespace c6::score { struct Scoring; }
namespace c6::diplomacy { struct PlayerDiplomacy; struct DiplomacyState; struct SessionSetup; }
namespace c6::religion { struct PlayerReligion; }
namespace c6::influence { struct PlayerInfluence; }
namespace c6::great_people { class GreatPeoplePoints; }
namespace c6 { class Treasury; struct PlayerEspionage; }
namespace c6::research { struct BoostManager; struct GameTechs; }
namespace c6::civics { struct GameCulture; }

namespace c6::initialization {

using Id = std::int32_t;
using Hash = std::uint32_t;
inline constexpr Hash none = 0xffffffffu;
inline constexpr Hash major = 0x253718b0, barbarian = 0xd959ec24, free_cities = 0x04e6b0a0;
inline constexpr PlotCoord invalid{-9999, -9999};

struct Configuration;

struct Slot {
    Id status = 2;
    Hash civilization = none, leader = none, level = none;
    Id team = -1;
    Hash handicap = none, era = none;
    bool alive = false;
    PlotCoord position = invalid;

    // Unset names differ from empty strings in configuration lookups.
    std::optional<std::string> leader_name{}, civilization_name{}, leader_values{};
    std::string civilization_adjective{};
    Hash leader_pool = 0;
    bool hidden = false, human_required = false;

    void SetLeaderTypeName(const char*);
    void SetCivilizationTypeName(const char*);
    void SetSlotStatus(Id, Configuration* owner);
    void SetHandicapTypeID(Hash, const Configuration&);
    [[nodiscard]] bool IsHidden() const noexcept;
    void SetTeam(Id) noexcept;
    [[nodiscard]] std::string_view GetCivilizationAdjective() const;
    [[nodiscard]] Id GetTeam() const noexcept;
    void SetAsAI() noexcept;
    void SetAsHuman() noexcept;
    [[nodiscard]] bool IsParticipant() const noexcept;
    [[nodiscard]] bool IsPossibleParticipant() const noexcept;
    [[nodiscard]] bool IsAvailable() const noexcept;
    [[nodiscard]] bool IsInUse() const noexcept;
    [[nodiscard]] bool IsObserver() const noexcept;
    [[nodiscard]] bool IsMinor() const noexcept;
    [[nodiscard]] bool IsHuman() const noexcept;
    [[nodiscard]] bool IsMajor() const noexcept;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Configuration::Player::Instance
public:
    // XP2 declaration 0x28ead70  stock configuration
    Slot();
    // XP2 declaration 0x28ead90  stock configuration
    void Initialize(GameCore::Configuration::Game::Instance * pkParentManager, GameCore::PlayerTypes eID, Data::TypedVariantMap & kParent);
    // XP2 declaration 0x28eae80
    void UnInitialize();
    // XP2 declaration 0x263d860  stock configuration
    GameCore::PlayerTypes GetID() const;
    // XP2 declaration 0x28eb040  stock configuration
    GameCore::CivilizationTypes GetCivilizationTypeID() const;
    // XP2 declaration 0x28eb070  stock configuration
    const char * GetCivilizationTypeName(bool bReturnUnresolvedTypes) const;
    // XP2 declaration 0x28eb1d0  stock configuration
    const char * GetCivilizationDescription() const;
    // XP2 declaration 0x28eb220  stock configuration
    const char * GetCivilizationShortDescription() const;
    // XP2 declaration 0x28eb2c0  stock configuration
    GameCore::CivilizationLevelTypes GetCivilizationLevelTypeID() const;
    // XP2 declaration 0x28eb2f0
    const char * GetCivilizationLevelTypeName() const;
    // XP2 declaration 0x28eb710  stock configuration
    GameCore::LeaderTypes GetLeaderTypeID() const;
    // XP2 declaration 0x28eb740  stock configuration
    const char * GetLeaderTypeName(bool bReturnUnresolvedTypes) const;
    // XP2 declaration 0x28ebc70  stock configuration
    const char * GetLeaderName() const;
    // XP2 declaration 0x28ebcb0  stock configuration
    GameCore::LeaderRandomPoolTypes GetLeaderRandomPoolID() const;
    // XP2 declaration 0x28ebd50  stock configuration
    const char * GetNickName() const;
    // XP2 declaration 0x28ebe00  stock configuration
    const char * GetSlotName() const;
    // XP2 declaration 0x28ebec0  stock configuration
    const char * GetPlayerName() const;
    // XP2 declaration 0x28ebf10  stock configuration
    GameCore::AgendaTypes GetAgendaTypeID() const;
    // XP2 declaration 0x28ebf40
    const char * GetAgendaTypeName() const;
    // XP2 declaration 0x28ebff0  stock configuration
    GameCore::HandicapTypes GetHandicapTypeID() const;
    // XP2 declaration 0x28ec020
    GameCore::PlayerColorTypes GetColor() const;
    // XP2 declaration 0x28eb9d0  stock configuration
    void SetColor(GameCore::PlayerColorTypes eColor);
    // XP2 declaration 0x28ec050  stock configuration
    GameCore::EraTypes GetStartingEraTypeID() const;
    // XP2 declaration 0x28ec0b0
    const char * GetStartingEraTypeName(bool bReturnUnresolvedTypes) const;
    // XP2 declaration 0x28ebe70  stock configuration
    GameCore::SlotStatus GetSlotStatus() const;
    // XP2 declaration 0x28ebea0  stock configuration
    bool IsHumanRequired() const;
    // XP2 declaration 0x28ec130  stock configuration
    GameCore::PlotCoord GetStartingPosition() const;
    // XP2 declaration 0x28ec240
    bool IsAI() const;
    // XP2 declaration 0x28ec250
    bool IsClosed() const;
    // XP2 declaration 0x28ec260
    bool IsLocked() const;
    // XP2 declaration 0x28ec280
    void SetLocked(bool bState);
    // XP2 declaration 0x28ec2d0  stock configuration
    void SetHidden(bool bState);
    // XP2 declaration 0x28ec2f0  stock configuration
    void SetAlive(bool bIsAlive);
    // XP2 declaration 0x28ec310
    bool IsAlive() const;
    // XP2 declaration 0x28ec340
    bool IsBarbarian() const;
    // XP2 declaration 0x29fbd40  stock configuration
    const Data::TypedVariantMap & GetValues() const;
    // XP2 declaration 0x29fbd30  stock configuration
    Data::TypedVariantMap & EditValues();
    // XP2 declaration 0x28ec110  stock configuration
    void SetHumanRequired(bool newHuman);
    // XP2 declaration 0x28eb200  stock configuration
    void SetCivilizationDescription(const char * pszText);
    // XP2 declaration 0x28eb250  stock configuration
    void SetCivilizationShortDescription(const char * pszText);
    // XP2 declaration 0x28eb2a0  stock configuration
    void SetCivilizationAdjective(const char * pszText);
    // XP2 declaration 0x28eb310  stock configuration
    void SetCivilizationLevelTypeName(const char * pszTypeName);
    // XP2 declaration 0x28eb9f0  stock configuration
    void SetAgendaTypeName(const char * pszTypeName);
    // XP2 declaration 0x28ebf60
    void SetStartingEraTypeName(const char * pszTypeName);
    // XP2 declaration 0x28ebc50  stock configuration
    void SetLeaderName(const char * leaderName);
    // XP2 declaration 0x28ebae0  stock configuration
    bool SetLeaderDefaults();
    // XP2 declaration 0x28ec170  stock configuration
    void SetStartingPosition(GameCore::PlotCoord kLocation);
#endif // XP2 scaffold
};

struct StartEra {
    Hash type;
    Id year;
    Id district_production_rate = 0;
    [[nodiscard]] Id GetDistrictProductionRate() const;

#if 0 // XP2 scaffold
// GameCore::Definition::StartEra
public:
    // XP2 declaration 0x226edf0
    StartEra();
    // XP2 declaration 0x2280590
    // XP2 declaration 0x22805c0
    virtual ~StartEra();  // virtual slot 0
    // No separate body
    StartEra(const GameCore::Definition::StartEra &);
    // No separate body
    StartEra(GameCore::Definition::StartEra &&);
    // No separate body
    GameCore::Definition::StartEra & operator=(const GameCore::Definition::StartEra &);
    // No separate body
    GameCore::Definition::StartEra & operator=(GameCore::Definition::StartEra &&);
    // XP2 declaration 0x2291af0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226ee30
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23065f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2306b20  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e570
    const char * GetTypeName() const;
    // XP2 declaration 0x226ee40
    void SetDistrictProductionRate(int32 districtProductionRate);
    // XP2 declaration 0x2965070  stock definition
    const char * GetEraType() const;
    // XP2 declaration 0x28e5c80  stock definition
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x22180c0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2b2c2d0  stock definition
    int32 GetFaith() const;
    // XP2 declaration 0x226ee50
    void SetFaith(int32 faith);
    // No separate body
    bool IsFirstTurnCivicChange() const;
    // XP2 declaration 0x226ee60
    void SetIsFirstTurnCivicChange(bool firstTurnCivicChange);
    // XP2 declaration 0x2b2c2c0  stock definition
    int32 GetGold() const;
    // XP2 declaration 0x226ee70
    void SetGold(int32 gold);
    // XP2 declaration 0x2b2c610  stock definition
    int32 GetGrowthRate() const;
    // XP2 declaration 0x226ee80
    void SetGrowthRate(int32 growthRate);
    // XP2 declaration 0x2b2c600  stock definition
    bool IsIgnoreGoodyHutTurn() const;
    // XP2 declaration 0x226ee90
    void SetIsIgnoreGoodyHutTurn(bool ignoreGoodyHutTurn);
    // XP2 declaration 0x29d4480  stock definition
    bool IsObsoleteReligion() const;
    // XP2 declaration 0x226eea0
    void SetIsObsoleteReligion(bool obsoleteReligion);
    // XP2 declaration 0x2b2c620  stock definition
    int32 GetProductionRate() const;
    // XP2 declaration 0x226eeb0
    void SetProductionRate(int32 productionRate);
    // XP2 declaration 0x2b2c5d0  stock definition
    int32 GetStartingAmenitiesCapital() const;
    // XP2 declaration 0x226eec0
    void SetStartingAmenitiesCapital(int32 startingAmenitiesCapital);
    // XP2 declaration 0x2b2c5e0  stock definition
    int32 GetStartingAmenitiesOtherCities() const;
    // XP2 declaration 0x226eed0
    void SetStartingAmenitiesOtherCities(int32 startingAmenitiesOtherCities);
    // XP2 declaration 0x2b2c5b0  stock definition
    int32 GetStartingHousingCapital() const;
    // XP2 declaration 0x226eee0
    void SetStartingHousingCapital(int32 startingHousingCapital);
    // XP2 declaration 0x2b2c5c0  stock definition
    int32 GetStartingHousingOtherCities() const;
    // XP2 declaration 0x226eef0
    void SetStartingHousingOtherCities(int32 startingHousingOtherCities);
    // XP2 declaration 0x2b2c390  stock definition
    int32 GetStartingMeleeStrengthMajor() const;
    // XP2 declaration 0x226ef00
    void SetStartingMeleeStrengthMajor(int32 startingMeleeStrengthMajor);
    // XP2 declaration 0x2b2c450  stock definition
    int32 GetStartingMeleeStrengthMinor() const;
    // XP2 declaration 0x226ef10
    void SetStartingMeleeStrengthMinor(int32 startingMeleeStrengthMinor);
    // XP2 declaration 0x2b2c590  stock definition
    int32 GetStartingPopulationCapital() const;
    // XP2 declaration 0x226ef20
    void SetStartingPopulationCapital(int32 startingPopulationCapital);
    // XP2 declaration 0x2b2c5a0  stock definition
    int32 GetStartingPopulationOtherCities() const;
    // XP2 declaration 0x226ef30
    void SetStartingPopulationOtherCities(int32 startingPopulationOtherCities);
    // XP2 declaration 0x2b2c3a0  stock definition
    int32 GetStartingRangedStrengthMajor() const;
    // XP2 declaration 0x226ef40
    void SetStartingRangedStrengthMajor(int32 startingRangedStrengthMajor);
    // XP2 declaration 0x2b2c460  stock definition
    int32 GetStartingRangedStrengthMinor() const;
    // XP2 declaration 0x226ef50
    void SetStartingRangedStrengthMinor(int32 startingRangedStrengthMinor);
    // XP2 declaration 0x2b2c5f0  stock definition
    int32 GetTiles() const;
    // XP2 declaration 0x226ef60
    void SetTiles(int32 tiles);
    // XP2 declaration 0x2965080  stock definition
    int32 GetYear() const;
    // XP2 declaration 0x226ef70
    void SetYear(int32 year);
    // No separate body
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x23210e0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x231e540
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct Era {
    Hash type;
    Id chronology;
};

struct RandomAgenda {
    Id era;
    Id count;
    std::vector<Id> tags;
    Id visibility;
};

struct GameSpeedTurn {
    Id turns, months;
};

struct GameSpeed {
    Hash type;
    std::vector<GameSpeedTurn> increments;
};

GameSpeed StandardSpeed();

struct Configuration {
    Hash start_era = none;
    std::optional<Id> start_year;
    Hash calendar = 0x32ea8797, speed = 0x138c84f1;
    Id month_count = 12, season_count = 4;
    std::vector<GameSpeed> game_speeds{StandardSpeed()};
    // Optional host override of the live calendar conversion.
    std::function<Id(Hash calendar, Id year, Id month, Hash speed, Hash era)> turn_from_date;
    Hash turn_limit = none;
    Id max_turns = 0;
    // Optional pre-resolved turn limit input for hosts without full speed rows.
    std::vector<std::optional<Id>> speed_turns;
    Hash handicap = none;
    std::vector<StartEra> start_eras;
    std::vector<Era> eras;
    std::vector<RandomAgenda> random_agendas;
    std::map<Hash, Id> difficulties, civilizations, leaders;
    std::uint32_t sync_seed = 0, map_seed = 0;
    Hash map_size = none;
    Hash game_mode = 0x0c67cee3;
    bool world_builder = false;
    bool map_world_builder = false, map_wrap = true;
    std::array<Slot, 64> slots{};
    // Configuration caches differ from the live player manager's lists.
    std::vector<Id> participants{};
    Id city_state_count = -1;
    std::optional<Id> resolved_start_turn{};
    std::optional<bool> no_duplicate_leaders{};
    // The map values are excluded leader names. Absent pools are different from empty ones.
    std::map<Hash, std::vector<std::string>> leader_pools{};
    std::vector<std::string> exclude_city_states{};

    [[nodiscard]] bool IsWorldBuilderEditor() const noexcept;
    [[nodiscard]] bool IsPlayByCloud() const noexcept;
    [[nodiscard]] bool IsTeamInUse(Id) const noexcept;
    void UpdateMissingTeams();
    [[nodiscard]] Hash GetParticipatingPlayerCount(bool majors_only) const noexcept;
    [[nodiscard]] Hash GetHiddenPlayerCount() const noexcept;

    Slot fallback{}; // Shared configuration for indices outside the 64 ordinary slots.
    [[nodiscard]] const Slot& GetPlayerConfiguration(Hash index) const noexcept;
    [[nodiscard]] Slot& EditPlayerConfiguration(Hash index);
    void UpdatePlayerLists();
    [[nodiscard]] Id GetFirstAvailablePlayer() const noexcept;
    [[nodiscard]] Id GetFirstNotInUsePlayer() const noexcept;
    [[nodiscard]] Id FindMatchingPlayer(const Slot&) const;

    Hash network_phase_type = none;
    std::optional<Hash> last_turn_phase_type{};
    [[nodiscard]] Hash GetLastTurnPhaseType() const noexcept;
    void SetLastTurnPhaseType(Hash type) noexcept;
    std::optional<std::vector<TurnPhase>> phase_definitions{};
    [[nodiscard]] bool IsNetworkMultiplayer() const noexcept;
    [[nodiscard]] Hash GetTurnPhaseType() const noexcept;
    [[nodiscard]] bool IsHotseat() const noexcept;
    [[nodiscard]] bool IsAnyMultiplayer() const noexcept;
    void SetStartEra(Hash type);
    void ValidateConfiguration();
    [[nodiscard]] Id GetStartYear() const;
    [[nodiscard]] Id GetStartTurn() const;
    [[nodiscard]] Id CalculateMaxTurn() const noexcept;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Configuration::Game::Instance
public:
    // XP2 declaration 0x28e4460  stock configuration
    Configuration();
    // XP2 declaration 0x28e45f0
    Configuration(c6::initialization::Configuration::MapType * pkVariants, bool bOwnsValues);
    // XP2 declaration 0x28e46d0  stock configuration
    ~Configuration();
    // XP2 declaration 0x28e4750
    const char * GetRuleSet() const;
    // XP2 declaration 0x28e4770
    void SetRuleSet(const char * pszRuleset);
    // XP2 declaration 0x28e47b0  stock configuration
    int GetStartTurn() const;
    // XP2 declaration 0x28e47d0  stock configuration
    int GetStartYear() const;
    // XP2 declaration 0x28e47f0  stock configuration
    bool HasStartYear() const;
    // XP2 declaration 0x28e4810  stock configuration
    GameCore::TurnLimitTypes GetTurnLimitType() const;
    // XP2 declaration 0x28e4830  stock configuration
    int GetMaxTurns() const;
    // XP2 declaration 0x28e49a0  stock configuration
    GameCore::EraTypes GetStartEra() const;
    // XP2 declaration 0x28e4a20  stock configuration
    uint32 GetSyncRandomSeed() const;
    // XP2 declaration 0x28e4e30  stock configuration
    GameCore::RealismSettingTypes GetRealism() const;
    // XP2 declaration 0x28e4cb0  stock configuration
    GameCore::HandicapTypes GetHandicapType() const;
    // XP2 declaration 0x28e4850
    GameCore::TurnTimerTypes GetTurnTimerType() const;
    // XP2 declaration 0x28e4960  stock configuration
    GameCore::GameSpeedTypes GetGameSpeedType() const;
    // XP2 declaration 0x28e4980  stock configuration
    GameCore::CalendarTypes GetCalendarType() const;
    // XP2 declaration 0x28e4cd0  stock configuration
    bool IsQuickMovement() const;
    // XP2 declaration 0x28e4d50  stock configuration
    bool IsSynchronousMultiplayer() const;
    // XP2 declaration 0x28e4d20
    bool IsLAN() const;
    // XP2 declaration 0x28e4e60
    GameCore::Configuration::GameModeTypes GetGameMode() const;
    // XP2 declaration 0x2c7e600
    const c6::initialization::Configuration::MapType & GetRootValues() const;
    // XP2 declaration 0x263d8a0  stock configuration
    c6::initialization::Configuration::MapType & EditRootValues();
    // XP2 declaration 0x28e8990  stock configuration
    const c6::initialization::Configuration::MapType & GetGameValues() const;
    // XP2 declaration 0x29fbd50
    c6::initialization::Configuration::MapType & EditGameValues();
    // XP2 declaration 0x263da90  stock configuration
    const GameCore::Configuration::Game::PlayerInstanceList & GetPlayers() const;
    // XP2 declaration 0x28e8a80  stock configuration
    const GameCore::Configuration::Map::Instance & GetMapConfiguration() const;
    // XP2 declaration 0x28e4f50
    uint GetAvailablePlayerCount() const;
    // XP2 declaration 0x28e5080
    uint GetInUsePlayerCount() const;
    // XP2 declaration 0x28e50d0
    uint GetHumanPlayerCount() const;
    // XP2 declaration 0x28e5120
    uint GetAIPlayerCount() const;
    // XP2 declaration 0x28e51c0
    uint GetObserverCount() const;
    // XP2 declaration 0x2003e70  stock configuration
    const GameCore::Configuration::Game::PlayerIDList & GetParticipantsIDs() const;
    // XP2 declaration 0x2792270
    const GameCore::Configuration::Game::PlayerList & GetParticipants() const;
    // XP2 declaration 0x28e5210
    bool IsValidTeam(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x28e5270
    uint GetTeamPlayerCount(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x28e52f0
    Localization::String GetTeamName(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x263d830  stock configuration
    GameCore::Configuration::Game::PlayerInstanceList & EditPlayers();
    // XP2 declaration 0x28eabf0  stock configuration
    GameCore::Configuration::Map::Instance & EditMapConfiguration();
    // XP2 declaration 0x28e5350
    GameCore::Configuration::Game::Instance & operator=(const Data::TypedVariantMap & rhs);
    // XP2 declaration 0x28e4730
    c6::initialization::Configuration::MapType * DisconnectValues();
    // XP2 declaration 0x28e5650
    std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > > GetRequiredMods() const;
    // XP2 declaration 0x28e57e0
    std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > > GetEnabledMods() const;
protected:
    // XP2 declaration 0x28e4540  stock configuration
    void Initialize();
    // XP2 declaration 0x28e54d0  stock configuration
    void InitializeGameVariants();
    // XP2 declaration 0x28e5390  stock configuration
    void AllocateMap();
#endif // XP2 scaffold
};

struct MapParameters {
    Id width, height, top_latitude, bottom_latitude;
    bool wrap_x, wrap_y;
    Hash size;

    MapParameters(Id width, Id height, Id top, Id bottom, bool wrap_x, bool wrap_y, Hash size);
};

struct PlayerParameters {
    Id id, difficulty;
    bool alive, scratch, observer, candidate, serialization;
    PlayerParameters();
};

struct PlayerDefinitions {
    Hash units = 0, features = 0, continents = 0, terrain = 0, random_events = 0;
    Hash random_agendas = 0, historical_agendas = 0, projects = 0, improvements = 0;
};

enum class PlayerManagerKind {
    resources, stats, techs, treasury, eras, turns, events, bonuses, espionage, culture,
    diplomacy, religion, districts, cities, names, units, formations, goody_hut, trade,
    great_people_points, influence, quests, wmds, heroes, improvements, governors,
    cultural_identity, congress, ai_governors, scoring
};

enum class PlayerSignal {
    city_destroyed, city_liberated, city_loyalty_changed, player_defeated, levy_military,
    golden_age_changed, city_founded_new_continent, district_constructed, great_person_created
};

enum class PlayerPostLoad {
    targets, behavior_trees, culture, diplomatic, economic, grand_strategic, religious, research, control
};

struct Player;

struct PlayerLifecycle {
    PlayerDefinitions definitions{};
    std::function<void(PlayerManagerKind, const PlayerParameters&)> initialize{};
    std::function<void(PlayerManagerKind, Id)> uninitialize{};
    std::function<void(PlayerSignal, Id, bool subscribe)> signal{};
    diplomacy::DiplomacyState* diplomacy = nullptr;
    std::function<void(PlayerPostLoad, Id)> post_load{}; // External AI lifecycle only.
    // Borrowed managers are bound before the player is published and released
    // before the registered components. Reset keeps the same bindings.
    using ManagerCall = std::function<void(PlayerManagerKind, Player&)>;
    ManagerCall construct{}, destroy{}, reset{};
};

struct StartingValues {
    PlotCoord location;
    StartingValues();
    void Initialize();
    void Uninitialize();
    [[nodiscard]] PlotCoord GetLocation() const noexcept;
};

struct PlayerModifiers {
    Id tiles = 0, pillage_district = 0, pillage_improvement = 0;
    Id district_percent = 0, project_percent = 0, wonder_percent = 0;
    std::array<Id, 3> scenario_scores{};
    Id levy_tokens = 0, golden_age_routes = 0, foreign_continent_routes = 0;
    Id ignore_strategic_resource_levied = 0, healing_from_dispersal = 0;
};

struct Initializer;
struct EventManager;
struct GameSignals;
std::shared_ptr<GameSignals> make_signals();

struct GrantPlayer;
struct Effects;

struct MinorCivBonuses {
    std::map<Hash, std::string> leader_bonus; // Leader_XP2 rows keyed by the base leader hash.
    std::map<std::string, Id> indices;
};

struct Player : StartingValues {
    bool initialized = false, ever_alive = false;
    Id difficulty = -1, era = -1;
    Id game_era = -1; // World era at the end of the last Player::Eras activation.
    std::vector<Id> city_order;
    // External starting objects. The host resolves Units::Find(UNIT_SETTLER).
    std::optional<PlotCoord> capital, settler, first_unit;
    std::vector<bool> encountered_units{}, revealed_features{}, found_continents{};
    bool circumnavigated = false;

    bool scratch = false, observer = false, in_use = false, has_signals = false;
    Id id = -1, score = 0, move_capital_district = -1, move_capital_project = -1;
    bool military_combat_adjacency = false;
    std::uint64_t archive_id = none;
    PlayerModifiers modifiers{};
    std::vector<Id> terrain_work_impassable, random_event_no_unit_damage, opposing_damage;
    std::vector<Id> agendas, agenda_visibility, allowed_projects, hut_replacements;
    std::vector<Id> allowed_improvements, avoided_events, foreign_continent_units, naval_districts;
    std::array<Id, 4> co2_reductions{};
    struct Chop { Id feature; bool ban; Id yield, amount; };
    struct Pillage { Id plunder, improvement, district, amount; };
    std::vector<Chop> chop_behaviors;
    std::vector<Pillage> additional_pillage;

    mutable std::shared_ptr<modifiers::ModifierObject> modifier{};
    plot_yield::PropertyMap properties{};
    // Optional archive view. The host owns the set and clears it between deltas.
    std::set<const plot_yield::PropertyMap*>* dirty_properties = nullptr;
    // Borrow the same components used by activation. A missing binding returns
    // null, and read access never constructs a player or fills a manager slot.
    city_transfer::Roster* roster = nullptr;
    PlayerDistrictProduction* districts = nullptr;

    // When no activation roster exists yet, the host may attach upkeep directly.
    PlayerUpkeep* upkeep = nullptr;
    [[nodiscard]] PlayerUpkeep* active_upkeep() const;
    Initializer* game = nullptr;
    std::shared_ptr<EventManager> events{};
    [[nodiscard]] EventManager* EditEvents();
    void InitializeListeners(Effects&);
    void InitializePostLoad();
    void InitializeCivilization();
    [[nodiscard]] Id GetID() const noexcept;
    [[nodiscard]] Hash GetLevel(const Configuration&) const noexcept;
    [[nodiscard]] bool IsFreeCities(const Configuration&) const noexcept;
    [[nodiscard]] Id GetMinorCivBonus(const Configuration&, const MinorCivBonuses&) const;
    [[nodiscard]] bool HasCombatAdjacency() const noexcept;
    [[nodiscard]] bool HasFoundAnyNewContinent() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAgendas() const noexcept;
    [[nodiscard]] Id GetVisibilityForAgenda(Id agenda) const;
    [[nodiscard]] const visibility::Instance& GetVisibility(const visibility::Manager&) const;
    [[nodiscard]] visibility::Instance& EditVisibility(visibility::Manager&);
    [[nodiscard]] const plot_yield::PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] plot_yield::PropertyMap& EditDynamicProperties();
    [[nodiscard]] std::shared_ptr<modifiers::ModifierObject> GetModifierObject() const;
    void SetModifierObject(std::shared_ptr<modifiers::ModifierObject>) const;

    [[nodiscard]] const identity::Player* GetCulturalIdentity() const;
    [[nodiscard]] ai_cities::CityManager* GetCityManager();
    [[nodiscard]] std::string_view GetCivilizationAdjective(const Configuration&) const;
    [[nodiscard]] const found_city::Player* GetCities() const;
    [[nodiscard]] found_city::Player* EditCities();
    [[nodiscard]] const GrantPlayer* GetUnits() const;
    [[nodiscard]] GrantPlayer* EditUnits();
    using Formations = movement::Formations;
    [[nodiscard]] const Formations* GetFormations() const;
    [[nodiscard]] Formations* EditFormations();
    [[nodiscard]] const PlayerDistrictProduction* GetDistricts() const;
    [[nodiscard]] PlayerDistrictProduction* EditDistricts();
    [[nodiscard]] const ImprovementCapture* GetImprovements() const;
    [[nodiscard]] ImprovementCapture* EditImprovements();
    [[nodiscard]] PlayerTurnManager* EditTurnManager();
    [[nodiscard]] const eras::PlayerEras* GetEras() const;
    [[nodiscard]] eras::PlayerEras* EditEras();
    [[nodiscard]] Id GetEra() const;

    [[nodiscard]] const trade::Player* GetTrade() const;
    [[nodiscard]] trade::Player* EditTrade();
    [[nodiscard]] const research::PlayerTechs* GetTechs() const;
    [[nodiscard]] research::PlayerTechs* EditTechs();
    [[nodiscard]] const PlayerResources* GetResources() const;
    [[nodiscard]] PlayerResources* EditResources();
    [[nodiscard]] const stats::Stats* GetStats() const;
    [[nodiscard]] stats::Stats* EditStats();
    [[nodiscard]] const civics::PlayerCulture* GetCulture() const;
    [[nodiscard]] civics::PlayerCulture* EditCulture();
    [[nodiscard]] const religion::PlayerReligion* GetReligion() const;
    [[nodiscard]] religion::PlayerReligion* EditReligion();
    [[nodiscard]] const diplomacy::PlayerDiplomacy* GetDiplomacy() const;
    [[nodiscard]] diplomacy::PlayerDiplomacy* EditDiplomacy();
    [[nodiscard]] const PlayerEspionage* GetEspionage() const;
    [[nodiscard]] PlayerEspionage* EditEspionage();
    [[nodiscard]] const Treasury* GetTreasury() const;
    [[nodiscard]] Treasury* EditTreasury();
    [[nodiscard]] const influence::PlayerInfluence* GetInfluence() const;
    [[nodiscard]] influence::PlayerInfluence* EditInfluence();
    [[nodiscard]] const great_people::GreatPeoplePoints* GetGreatPeoplePoints() const;
    [[nodiscard]] great_people::GreatPeoplePoints* EditGreatPeoplePoints();
    [[nodiscard]] const quests::PlayerQuests* GetQuests() const;
    [[nodiscard]] quests::PlayerQuests* EditQuests();
    [[nodiscard]] score::Scoring* EditScoring();
    [[nodiscard]] Id GetFavor(const congress::Manager&) const;
    [[nodiscard]] Id GetYieldRate(Hash yield, const plot_yield::Definitions&) const;
    void ChangeYieldRate(Id yield, Id delta, const plot_yield::YieldTypes&);

    [[nodiscard]] const StartingValues& GetStartingValues() const noexcept;
    [[nodiscard]] StartingValues& EditStartingValues() noexcept;
    [[nodiscard]] bool IsParticipant() const noexcept;
    [[nodiscard]] bool IsInitialized() const noexcept;
    [[nodiscard]] bool IsObserver() const noexcept;
    // Explicit lifetime of a slot in the fixed player table.
    void Construct(Initializer&, Id);
    void Destroy();
    bool Reset();
    void SharedClears(PlayerTurn&);
    [[nodiscard]] Id GetCivilizationType(const Configuration&) const;
    [[nodiscard]] bool IsValid(const Configuration&) const;
    void ChangeTerrainWorkImpassable(Id amount, Id terrain);
    void ChangeCO2GenerationReduction(Id usage, Id amount);
    [[nodiscard]] bool GetAvoidedRandomEvents(Id type) const;
    void SetAvoidedRandomEvents(Id type);
    void RemoveAvoidedRandomEvents(Id type);
    // Accept both raw event hashes and already resolved indices.
    using EventIndex = std::function<Id(Id)>;
    [[nodiscard]] bool GetRandomEventNoUnitDamage(Id event, const EventIndex& = {}) const;
    void ChangeRandomEventNoUnitDamage(Id amount, Id event, const EventIndex& = {});
    [[nodiscard]] Id GetRandomEventModifiedDamageOpposingPlayer(Id event, const EventIndex& = {}) const;
    void ChangeRandomEventModifiedDamageOpposingPlayer(Id amount, Id event, const EventIndex& = {});
    [[nodiscard]] bool WasEverAlive() const noexcept;
    [[nodiscard]] bool IsScratch() const noexcept;
    [[nodiscard]] bool HasEncountered(Id unit) const;
    void SetHasEncountered(Id unit, bool value);
    [[nodiscard]] bool HasFoundContinent(Id continent) const;
    void SetHasFoundContinent(Id continent, bool value);
    [[nodiscard]] bool GetRevealedFeature(Id feature) const;
    void SetRevealedFeature(Id feature, bool value);
    [[nodiscard]] bool HasCircumnavigatedWorld() const;
    void SetHasCircumnavigatedWorld(bool value);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Instance
public:
    // No separate body
    Player(const GameCore::Player::Instance &);
    // No separate body
    Player(GameCore::Player::Instance &&);
    // XP2 declaration 0x2b2f4a0
    virtual ~Player();  // virtual slot 0
    // XP2 declaration 0x2cd3630
    GameCore::Player::PlayerID GetComponentID() const;
    // XP2 declaration 0x2b31a90
    const char * GetName() const;
    // XP2 declaration 0x2b31ab0
    const char * GetCivilizationDescription() const;
    // XP2 declaration 0x2b31550  stock other-body
    bool IsAI() const;
    // No separate body
    bool IsInUse() const;
    // XP2 declaration 0x2b31780  stock conditional
    bool IsAgendaAllowed(GameCore::AgendaTypes agenda) const;
    // XP2 declaration 0x2b318a0  stock conditional
    bool AddAgenda(GameCore::AgendaTypes agenda, GameCore::DiplomaticVisibilityTypes visibility);
    // XP2 declaration 0x2974bb0
    GameCore::Player::NameManager & EditNameManager();
    // XP2 declaration 0x27a30a0
    const GameCore::Player::NameManager & GetNameManager() const;
    // XP2 declaration 0x263d320  stock game-access
    GameCore::Player::Goody_Hut & EditGoodyHut();
    // XP2 declaration 0x2b502f0
    const GameCore::Player::Goody_Hut & GetGoodyHut() const;
    // XP2 declaration 0x2428ac0  stock game-access
    GameCore::Player::CulturalIdentity & EditCulturalIdentity();
    // XP2 declaration 0x2421ef0
    GameCore::Player::WMDs & EditWMDs();
    // XP2 declaration 0x208ea40
    const GameCore::Player::WMDs & GetWMDs() const;
    // XP2 declaration 0x24245b0
    GameCore::Player::Heroes & EditHeroes();
    // XP2 declaration 0x265a690
    const GameCore::Player::Heroes & GetHeroes() const;
    // XP2 declaration 0x1fd02a0
    GameCore::Player::Signals & GetSignals();
    // No separate body
    GameCore::Player::EventManager & GetEvents();
    // XP2 declaration 0x2b312f0
    bool RestoreVisualState();
    // XP2 declaration 0x2b31410
    bool RestoreVisibility();
    // No separate body
    Types::Vector<GameCore::RandomEventTypes, Types::LinearAlloc::Default<1, 0> > GetAvoidedRandomEvents() const;
    // No separate body
    int GetModifiedLevyTokens() const;
    // No separate body
    int GetGoldenAgeAddTradeRoute() const;
    // No separate body
    int GetFoundForeignContinentCityTradeRoute() const;
    // XP2 declaration 0x1fceb10
    GameCore::AI::CultureAi & GetCultureAI();
    // XP2 declaration 0x2020280
    GameCore::AI::Diplomatic & GetDiplomaticAI();
    // XP2 declaration 0x1fe50a0
    GameCore::AI::Economic & GetEconomicAI();
    // XP2 declaration 0x2b32ae0
    GameCore::AI::Espionage & GetEspionageAI();
    // XP2 declaration 0x1fcc8d0
    GameCore::AI::GrandStrategic & GetGrandStrategicAI();
    // XP2 declaration 0x20204a0
    GameCore::AI::Homeland & GetHomelandAI();
    // XP2 declaration 0x1fcce80
    GameCore::AI::Military & GetMilitaryAI();
    // XP2 declaration 0x2b32b60
    GameCore::AI::Religious & GetReligiousAI();
    // XP2 declaration 0x1fcebf0
    GameCore::AI::Research & GetResearchAI();
    // XP2 declaration 0x2020570
    GameCore::AI::Tactical & GetTacticalAI();
    // XP2 declaration 0x1fccde0
    GameCore::AI::BehaviorTree::Manager & GetBehaviorTreeManager();
    // XP2 declaration 0x1fcca90
    GameCore::AI::Control::Manager & GetAiControlManager();
    // XP2 declaration 0x2020310
    GameCore::AI::Targets & EditTargets();
    // XP2 declaration 0x2020230
    GameCore::AI::Planning::Manager & EditUnitPlanning();
    // XP2 declaration 0x1fe58f0
    const GameCore::AI::Control::Manager & GetAiControlManager() const;
    // XP2 declaration 0x20f31f0
    const GameCore::AI::BehaviorTree::Manager & GetBehaviorTreeManager() const;
    // XP2 declaration 0x1fe2580
    const GameCore::AI::CultureAi & GetCultureAI() const;
    // XP2 declaration 0x1fe5110
    const GameCore::AI::Diplomatic & GetDiplomaticAI() const;
    // XP2 declaration 0x208ea90
    const GameCore::AI::Economic & GetEconomicAI() const;
    // XP2 declaration 0x2b32b20
    const GameCore::AI::Espionage & GetEspionageAI() const;
    // XP2 declaration 0x1fe23c0
    const GameCore::AI::GrandStrategic & GetGrandStrategicAI() const;
    // No separate body
    const GameCore::AI::Homeland & GetHomelandAI() const;
    // XP2 declaration 0x1fe2640
    const GameCore::AI::Military & GetMilitaryAI() const;
    // XP2 declaration 0x2b32ba0
    const GameCore::AI::Religious & GetReligiousAI() const;
    // XP2 declaration 0x1fe2560
    const GameCore::AI::Research & GetResearchAI() const;
    // XP2 declaration 0x21269d0
    const GameCore::AI::InfluenceMap & GetInfluenceMap() const;
    // XP2 declaration 0x1fcd150
    const GameCore::AI::Targets & GetTargets() const;
    // No separate body
    const GameCore::AI::Planning::Manager & GetUnitPlanning() const;
protected:
    // XP2 declaration 0x2b30cd0
    void InitializeAiSystems();
    // XP2 declaration 0x2b30de0  stock conditional
    void InitializeAgenda(GameCore::AgendaTypes agenda);
#endif // XP2 scaffold
};

struct Lists {
    std::vector<Id> alive, majors, minors, barbarians, free;
    std::vector<Id> ever_alive, ever_majors, ever_minors;
    std::map<Id, std::vector<Id>> teams;
};

enum class StartType : Id { empty, player, leader, civilization, random_major, random_minor };
struct StartPosInfo {
    StartType type;
    Id index = -1;
    bool operator==(const StartPosInfo&) const noexcept;
};

struct StartPositioner {
    std::map<Id, StartPosInfo> positions;
    std::set<Id> starting_plots;
    [[nodiscard]] Id GetStartPosition(StartPosInfo info) const;
    [[nodiscard]] Id GetStartPositionCount(StartPosInfo info) const;
    [[nodiscard]] Id GetStartPositionByIndex(Id index, StartPosInfo info) const;
};

// Each step calls a missing manager or signal synchronously. Arguments are
// player IDs unless noted. No callback may invalidate the current traversal.
enum class Step {
    create_signals, create_game_effects, global_parameters, capabilities, rules,
    subscribe_map_initialized, formation_movement, trade_movement, uninitialize_global_ai,
    initialize_global_ai, initialize_map_manager, turn_phase_data, messages, diplomacy,
    deals, operations, combat, victory_manager, game_summary, subscribe_lua, initialize_component, register_xp2_commands,
    reset_boosts, game_component, analysis, ai_analyzers,
    create_player_components, alive_configuration, player_instance_managers,
    visibility_player, player_report, listeners, player_era_signal, game_era_signal,
    city_era_report, player_era_report, player_ai,
    barbarian_player, free_cities_player, wait_ai_jobs, player_signal,
    global_ai_systems, ai_post_load, war, historical_agenda,
    create_generator, map_init_data, initialize_map, map_generated, destroy_generator,
    plot_start_state, position_configuration, previous_techs, previous_civics,
    starting_state, ai_start_positions, permanent_alliance, recheck_visibility,
    load_gameplay_scripts, global_defeats, player_victory, new_game_lua, new_game_signal,
    close_world_builder_map, resolve_player_remapping, read_required_configuration, read_game_state,
    uninitialize_player, player_removed
};

enum class Script { missing, lua, world_builder_map, other };
enum class Error { generate_map, initialize_players };

struct Effects {
    virtual ~Effects() = default;
    // game_component takes a component index. Era and agenda steps take
    // player and new index, except game_era_signal (player, previous era)
    // and city_era_report (player, city). plot_start_state takes plot and flag.
    virtual void Run(Step, Id first = -1, Id second = -1) = 0;
    virtual bool AIActive() const = 0;
    virtual std::uint32_t ComponentCount() const = 0;
    virtual Id EngineLocalPlayer() const = 0;
    virtual Id HistoricalAgenda(Id player) const = 0;
    virtual void SelectRandomAgendas(const RandomAgenda&, Id player) = 0;
    virtual Script ResolveScriptPath() = 0;
    virtual bool GenerateRandomMap() = 0;
    virtual bool AssignStartingPositions() = 0;
    virtual void ReportError(Error, Hash code) = 0;
};

struct StartingGrants;
struct MapScripts;

// Engine path and serialization services. The caller owns any open database.
// The close_world_builder_map step closes it even on failed initialization.
struct MapFiles {
    std::optional<std::string> script;
    std::function<std::optional<std::string>(std::string_view)> resolve;
    std::function<bool()> database_open;
    std::function<bool(std::string_view)> open;
    std::function<void(Configuration&)> read_players;
    std::function<void(Slot& target, const Slot& source)> copy_values;
    std::function<void(std::string_view path, Hash cause, Hash key)> report_open_error;
    std::function<void(std::string_view)> load_state;
};

struct RandomResolution {
    using Pool = std::vector<std::pair<std::string, std::string>>;
    std::function<Pool()> all_leaders;
    std::function<bool(Id, Configuration&, const Pool&)> resolve_leader;
    std::function<bool(Configuration&)> city_states;
};

// Positions in the host's ordered game component vector.
struct ResearchComponents {
    civics::GameCulture& culture;
    research::GameTechs& techs;
    std::uint32_t culture_index, techs_index;
};

std::ostream& WritePlayerID(std::ostream&, Id);
std::istream& ReadPlayerID(std::istream&, Id&);

struct Initializer {
    [[nodiscard]] static Id GetDistrictProductionRate(const Configuration&);
    Configuration& config;
    Processor& processor;
    Random& gameplay;
    Random& map_random;
    Effects& effects;
    // The map generator supplies this before starts are assigned.
    const Map* map = nullptr;
    StartPositioner starts{};
    std::optional<MapParameters> parameters{};
    bool game_attached = true;
    bool generating = false, visibility_disabled = false;
    bool initialized = false, initializing = false;
    std::uint32_t game_state_locks = 0;
    Id max_turns = 0;
    Id& autoplay_resume_as = processor.autoplay.resume_as;
    bool manager_initialized = false;
    Id& local_observer = processor.local_observer;
    std::array<Player, 64> players{};
    // Lists traverse the first 64 allocation slots. Deallocation leaves a -1 hole.
    std::vector<Id> allocation{};
    Lists lists{};
    visibility::Manager* visibility = nullptr;
    victory::VictoryManager* victory = nullptr;
    capabilities::Manager* capability_manager = nullptr;
    research::BoostManager* boosts = nullptr;
    ResearchComponents* graphs = nullptr;
    unit_commands::Manager* commands = nullptr;
    StartingGrants* grants = nullptr; // Optional live player and unit managers.
    // The host initializes these managers in the base component pass.
    CityCommandRegistry* city_commands = nullptr;
    CityOperationManager* city_operations = nullptr;
    unit_operations::Registry* operations = nullptr;
    const unit_operations::Worlds* operation_worlds = nullptr;
    messages::Manager* messages = nullptr;
    diplomacy::SessionSetup* diplomacy_setup = nullptr;
    MapFiles* map_files = nullptr;
    MapScripts* map_scripts = nullptr;
    components::Game* components = nullptr;
    PlayerLifecycle player_lifecycle{};
    map::Instance* map_instance = nullptr;
    bool uninitializing = false;
    plot_yield::PropertyMap properties{};
    modifiers::ModifierSystem* game_effects = nullptr;
    std::shared_ptr<GameSignals> signals = make_signals();

    [[nodiscard]] GameSignals& GetSignals();
    Hash IncrementGameStateLock();
    Hash DecrementGameStateLock();
    [[nodiscard]] bool IsInstanced() const;
    [[nodiscard]] bool IsUninitializing() const;
    [[nodiscard]] Id GetMaxGameTurns() const;
    [[nodiscard]] const plot_yield::PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] plot_yield::PropertyMap& EditDynamicProperties();
    [[nodiscard]] modifiers::ModifierSystem* GetGameEffects();
    [[nodiscard]] const modifiers::ModifierSystem* GetGameEffects() const;
    [[nodiscard]] map::Instance* GetMap();
    [[nodiscard]] const map::Instance* GetMap() const;
    [[nodiscard]] map::Instance* EditMap();
    [[nodiscard]] victory::VictoryManager* GetVictoryManager();
    [[nodiscard]] const victory::VictoryManager* GetVictoryManager() const;
    [[nodiscard]] victory::VictoryManager* EditVictoryManager();
    // The live player manager and the game view share the initializer's roster.
    [[nodiscard]] Initializer& GetPlayerManager();
    [[nodiscard]] const Initializer& GetPlayerManager() const;
    [[nodiscard]] Initializer& EditPlayerManager();
    [[nodiscard]] Player* GameGetPlayer(Id);
    [[nodiscard]] const Player* GameGetPlayer(Id) const;
    [[nodiscard]] Player* EditPlayer(Id);
    [[nodiscard]] Id GetLocalPlayer() const;
    [[nodiscard]] Id GetLocalObserver() const;
    [[nodiscard]] bool ObserverCanSeePlayer(Id) const;
    [[nodiscard]] Hash GetNumPlayersAlive() const;

    [[nodiscard]] bool ResolveScriptPath(std::string& path) const;
    bool OpenWorldBuilderMap();
    void CloseWorldBuilderMap();
    bool ResolveScriptedValues();
    bool ResolveRandomLeaders(const RandomResolution&);
    bool ResolveRandomValues(const RandomResolution&);

    static void InitializeSyncRandomSeed(Random* stream, Id seed) noexcept;
    [[nodiscard]] Hash GetRandomSeed() const noexcept;
    void SetRandomSeed(Hash seed) noexcept;
    std::uint16_t GetRandNum(std::uint16_t bound) noexcept;
    void SetCurrentGameTurn(Id turn) noexcept;
    [[nodiscard]] Id GetCurrentGameTurn() const noexcept;
    [[nodiscard]] Id GetGameStartTurn() const;
    [[nodiscard]] Id GetGameEndTurn() const;

    void InitializePlayerProcessor();
    void InitializePhaseProcessor();
    void InitializeAutoplay();
    void PostInitialize(bool loaded, const AutoplayEffects& hooks = {});
    void ContextPostInitialize(bool loaded, const AutoplayEffects& hooks);
    void GamePostInitialize(bool loaded, AutoplayEffects hooks);
    void InitializeProcessor();
    void InitializeBaseComponents();
    void InitializeComponents();
    [[nodiscard]] bool IsInitialized() const noexcept;
    bool InitializeGame();
    void InitializeGameInstance();

    // ID 64 participates in manager lookup but has no turn in the processor.
    static constexpr Id scratch_id = 64;
    using PlayerTable = std::array<Id, scratch_id + 1>;
    PlayerTable player_to_index{}, player_to_id{};
    [[nodiscard]] const Id* GetPlayerToIndex() const noexcept;
    [[nodiscard]] const Id* GetPlayerToID() const noexcept;
    Player scratch_player{};
    PlayerTurn scratch_turn{};
    [[nodiscard]] PlayerTurn& turn_state(Id id);
    [[nodiscard]] const PlayerTurn& turn_state(Id id) const;
    [[nodiscard]] const Slot& GetConfiguration(Id id) const noexcept;
    [[nodiscard]] Id GetTeam(Id id) const noexcept;
    [[nodiscard]] Player* GetPlayer(Id id);
    [[nodiscard]] const Player* GetPlayer(Id id) const;
    [[nodiscard]] const std::vector<Id>& GetAlive() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAliveMajors() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAliveMinors() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAliveFreeCities() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAliveBarbarians() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAliveIDs() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAliveMajorIDs() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAliveMinorIDs() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAliveBarbarianIDs() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetAliveFreeCityIDs() const noexcept;
    [[nodiscard]] Hash GetAliveMajorsCount() const noexcept;
    [[nodiscard]] Hash GetAliveMinorsCount() const noexcept;
    [[nodiscard]] Hash GetAliveBarbariansCount() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetWasEverAlive() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetWasEverAliveMajors() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetWasEverAliveMinors() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetWasEverAliveIDs() const noexcept;
    [[nodiscard]] const std::vector<Id>& GetWasEverAliveMajorIDs() const noexcept;
    [[nodiscard]] Hash GetWasEverAliveCount() const noexcept;
    [[nodiscard]] Hash GetWasEverAliveMajorsCount() const noexcept;
    [[nodiscard]] Hash GetWasEverAliveMinorsCount() const noexcept;
    [[nodiscard]] const std::map<Id, std::vector<Id>>& GetTeamPlayersMap() const noexcept;
    Player* GetScratchPlayer(bool refresh);
    void ReleaseScratchPlayer();
    void DeallocateInstance(Id id, Player* instance);
    void UninitializePlayer(Id id);
    void UninitializePlayerManager();
    bool InitializePlayerManager();
    // The manager stream contains the allocation prefix and delegates the player bodies.
    using PlayerWriter = std::function<void(std::ostream&, const Player&)>;
    using PlayerReader = std::function<void(std::istream&, Player&)>;
    std::ostream& WritePlayerManager(std::ostream&, const PlayerWriter&) const;
    std::istream& ReadPlayerManager(std::istream&, const PlayerReader&);
    Hash standalone_player_count = 0;
    Hash& PlayerCount();
    [[nodiscard]] const Hash& PlayerCount() const;
    [[nodiscard]] Player* ManagerEditPlayer(Id);
    [[nodiscard]] Player* EditValidPlayer(Id);
    [[nodiscard]] Id GetFirstTurnActiveHuman() const;
    void InitializeAliveState(Id id, bool alive);
    bool InitializePlayerInstance(Id id, Id difficulty);
    bool InitializePlayerInstance(const PlayerParameters&);
    void UninitializePlayerInstance(Id id);
    Player* AllocateInstance(Id id);
    Player* ManagerInitializePlayer(Id id, Id difficulty);
    Player* ManagerInitializePlayer(const PlayerParameters&);
    [[nodiscard]] bool IsPlayerManagerInitialized() const noexcept;
    [[nodiscard]] bool IsBarbarian(Id id) const;
    [[nodiscard]] bool IsFreeCities(Id id) const;
    [[nodiscard]] bool IsMajor(Id id) const;
    [[nodiscard]] bool IsMinor(Id id) const;
    [[nodiscard]] bool IsHuman(Id id) const;
    void ClearLists();
    void InitializeLists();
    std::vector<Id>& EditTeamPlayers(Id team);
    [[nodiscard]] const std::vector<Id>* GetTeamPlayers(Id team) const;
    [[nodiscard]] Id GetListTeamID(const std::vector<Id>* members) const;
    void SetLocalPlayer(Id id);
    void InitializeLocalPlayer();
    void SetEra(Id id, Hash era);
    void SetStartingEra(Id id, Hash era);
    void InitializePlayer(Id id);
    void InitializePlayers();
    void InitializeAISystems();
    void InitializePlayerHistoricalAgendas();
    void InitializePlayerRandomAgendasForEra(Id era);
    void InitializePlayerRandomAgendas();

    void SetPlotStartPositionState(Id plot, bool starting);
    void SetPlayerStartPositionConfig(Id id, Id plot);
    void ClearPlayerStartPositionConfig(Id id);
    void ClearStartPosition(Id plot);
    void SetStartPosition(Id plot, StartPosInfo info);
    void SetLocation(Id id, PlotCoord location);
    void PlaceOnSameTeam(Id first, Id second);
    void InitializeTeams();
    bool InitializePlayersFromStartPositions(bool allow_assignment);

    void InitializeVictoryConditions();
    bool DisableVisibilityUpdateMessages(bool disabled) noexcept;
    [[nodiscard]] bool IsGenerating() const noexcept;
    bool InitializeNewGame();

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Initializer
public:
    // XP2 declaration 0x29f7180  stock conditional
    static void InitializePlayerRandomAgendas(int numNewAgendas, const GameCore::Definition::AgendaTagReferenceCollection & tags, GameCore::DiplomaticVisibilityTypes visibility, GameCore::PlayerTypes player);
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Manager
public:
    // No separate body
    const GameCore::Player::IndexList & GetPlayerToIndexList() const;
    // No separate body
    const GameCore::Player::IDList & GetPlayerToIDList() const;
    // XP2 declaration 0x2b52e00
    const char * GetCivilizationName(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2667930
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x2667940
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b52d80
    void InitializeLocalObserver(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52b80
    void SetAsObserver(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52f60
    const GameCore::Player::PropertyValue & GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52f80
    const GameCore::Player::PropertyValue & GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fa0
    const GameCore::Player::PropertyValue & GetDefaultProperty(GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fc0
    const GameCore::Player::PropertyValue & GetDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52ec0
    const GameCore::Player::PropertyValue * FindProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52f20
    const GameCore::Player::PropertyValue * FindDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fe0
    c6::initialization::Initializer::PropertyMap & EditDefaultProperties();
#endif // XP2 scaffold
};

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Map::StartPosInfo::(anonymous union in Start_Positioner.h:72)
namespace GameCore::Map {
union StartPosInfo::(anonymous union in Start_Positioner.h:72) {
public:
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::LeaderTypes m_eLeader;  // offset 0x0
    GameCore::CivilizationTypes m_eCiv;  // offset 0x0
};
}
#endif // XP2 scaffold
