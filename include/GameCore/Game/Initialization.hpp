#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/Configuration/Map/Instance.hpp"
#include "GameCore/AI/PlayerComponent.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Player/WMDs.hpp"
#include <memory>
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Player/Processor.hpp"

#include <EASTL/fixed_vector.h>
#include <EASTL/hash_map.h>
#include <array>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace GameCore::AI { class Targets; }
namespace GameCore::Player { struct Goody_Hut; }
namespace Simulation::Components { struct Game; }
namespace GameCore::Game { class VictoryManager; }
namespace GameCore::City::Commands { struct Manager; }
namespace GameCore::City::Operations { struct Manager; }
namespace GameCore::XP2::Unit::Commands { struct Manager; }
namespace Simulation::Messages { class Manager; }
namespace Simulation::UnitOperations { class Registry; struct Worlds; }
namespace GameCore::Map::Player::Visibility {

struct Manager;

struct Instance;

} // namespace GameCore::Map::Player::Visibility

namespace Simulation::CityTransfer { struct Roster; }
namespace Simulation::FoundCity { struct Player; }
namespace GameCore::AI { struct CityManager; }
namespace GameCore::Player { struct CulturalIdentity; }
namespace GameEffects::Objects { struct ModifierObject; }
namespace GameEffects { class ModifierSystem; }

namespace GameCore::Player {

struct Stats;

struct Trade;

struct Quests;

struct Scoring;

struct Diplomacy;

} // namespace GameCore::Player

namespace Simulation::Diplomacy { struct DiplomacyState; struct SessionSetup; }
namespace GameCore::Player {

struct Religion;

struct Influence;

class GreatPeoplePoints;

class Treasury;

struct Espionage;

} // namespace GameCore::Player

namespace GameCore::Boost { struct Manager; }

namespace GameCore::Game {

struct Techs;

struct Culture;

} // namespace GameCore::Game

namespace Simulation::Initialization {

using Id = std::int32_t;
using Hash = std::uint32_t;
inline constexpr Hash none = 0xffffffffu;
inline constexpr Hash major = 0x253718b0, barbarian = 0xd959ec24, free_cities = 0x04e6b0a0;
inline constexpr PlotCoord invalid{-9999, -9999};

}

namespace GameCore::Configuration::Game { struct Instance; }

namespace Simulation::Initialization {
struct Initializer;

struct SlotValues {
    Id status = 2;
    Hash civilization = 0, leader = 0, level = 0;
    Id team = -1;
    Hash handicap = none, era = 0;
    bool alive = false;
    PlotCoord position = invalid;

    // Unset names differ from empty strings in configuration lookups.
    std::optional<std::string> leader_name{}, civilization_name{}, leader_values{};
    std::string civilization_adjective{};
    Hash leader_pool = 0;
    bool hidden = false, human_required = false;

    std::string description, short_description, display_name, nickname, level_name;
    std::optional<std::string> agenda_name, starting_era_name;
    Hash agenda = 0, color = 0;
    PlotYield::PropertyMap variants{}; // Retain additional keys from the player record.
};

}

namespace GameCore::Configuration::Player {

struct Instance : Simulation::Initialization::SlotValues {
    Instance();
    Instance(Simulation::Initialization::Id status, Simulation::Initialization::Hash civilization = 0, Simulation::Initialization::Hash leader = 0, Simulation::Initialization::Hash level = 0,
         Simulation::Initialization::Id team = -1, Simulation::Initialization::Hash handicap = Simulation::Initialization::none, Simulation::Initialization::Hash era = 0, bool alive = false,
         Simulation::PlotCoord position = Simulation::Initialization::invalid);
    Instance(const Instance&) = default;
    Instance& operator=(const Instance&);
    static Instance& Initialize(GameCore::Configuration::Game::Instance& parent, Simulation::Initialization::Id id);
    [[nodiscard]] Simulation::Initialization::Id GetID() const noexcept;
    [[nodiscard]] const Simulation::Initialization::SlotValues& GetValues() const noexcept;
    [[nodiscard]] Simulation::Initialization::SlotValues& EditValues() noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetCivilizationTypeID() const noexcept;
    [[nodiscard]] const char* GetCivilizationTypeName(bool unresolved) const noexcept;
    [[nodiscard]] std::string_view GetCivilizationDescription() const noexcept;
    [[nodiscard]] std::string_view GetCivilizationShortDescription() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetCivilizationLevelTypeID() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetLeaderTypeID() const noexcept;
    [[nodiscard]] const char* GetLeaderTypeName(bool unresolved) const noexcept;
    [[nodiscard]] std::string_view GetLeaderName() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetLeaderRandomPoolID() const noexcept;
    [[nodiscard]] std::string_view GetNickName() const noexcept;
    [[nodiscard]] std::string_view GetSlotName() const noexcept;
    [[nodiscard]] std::string_view GetPlayerName(const GameCore::Configuration::Game::Instance&) const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetAgendaTypeID() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetHandicapTypeID() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetStartingEraTypeID() const;
    [[nodiscard]] Simulation::Initialization::Id GetSlotStatus() const noexcept;
    [[nodiscard]] bool IsHumanRequired() const noexcept;
    [[nodiscard]] Simulation::PlotCoord GetStartingPosition() const noexcept;
    void SetHidden(bool) noexcept;
    void SetAlive(bool) noexcept;
    void SetHumanRequired(bool) noexcept;
    void SetColor(Simulation::Initialization::Hash) noexcept;
    void SetStartingPosition(Simulation::PlotCoord) noexcept;
    void SetCivilizationDescription(const char*);
    void SetCivilizationShortDescription(const char*);
    void SetCivilizationAdjective(const char*);
    void SetCivilizationLevelTypeName(const char*);
    void SetAgendaTypeName(const char*);
    void SetLeaderName(const char*);
    bool SetLeaderDefaults(const GameCore::Configuration::Game::Instance&);

    void SetLeaderTypeName(const char*);
    void SetCivilizationTypeName(const char*);
    void SetSlotStatus(Simulation::Initialization::Id, GameCore::Configuration::Game::Instance* owner);
    void SetHandicapTypeID(Simulation::Initialization::Hash, const GameCore::Configuration::Game::Instance&);
    [[nodiscard]] bool IsHidden() const noexcept;
    void SetTeam(Simulation::Initialization::Id) noexcept;
    [[nodiscard]] std::string_view GetCivilizationAdjective() const;
    [[nodiscard]] Simulation::Initialization::Id GetTeam() const noexcept;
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

private:
    Simulation::Initialization::Id id_ = -1;

public:
    // XP2 declaration 0x28eae80
    void UnInitialize();
    const char * GetCivilizationLevelTypeName() const;
    // XP2 declaration 0x28ebf40
    const char * GetAgendaTypeName() const;
    void SetStartingEraTypeName(const char * pszTypeName);
    GameCore::PlayerColorTypes GetColor() const;
    const char * GetStartingEraTypeName(bool bReturnUnresolvedTypes) const;
    // XP2 declaration 0x28ec240
    bool IsAI() const;
    // XP2 declaration 0x28ec250
    bool IsClosed() const;
    // XP2 declaration 0x28ec260
    bool IsLocked() const;
    // XP2 declaration 0x28ec280
    void SetLocked(bool bState);
    // XP2 declaration 0x28ec310
    bool IsAlive() const;
    // XP2 declaration 0x28ec340
    bool IsBarbarian() const;
};

} // namespace GameCore::Configuration::Player

namespace GameCore::Definition {

struct StartEra {
    Simulation::Initialization::Hash type;
    Simulation::Initialization::Id year;
    Simulation::Initialization::Id district_production_rate = 0;
    bool obsolete_religion = false;
    std::string era_type{};
    bool ignore_goody_hut_turn = false;
    Simulation::Initialization::Id faith = 0;
    Simulation::Initialization::Id gold = 0;
    Simulation::Initialization::Id growth_rate = 0;
    Simulation::Initialization::Id production_rate = 0;
    Simulation::Initialization::Id starting_amenities_capital = 0;
    Simulation::Initialization::Id starting_amenities_other_cities = 0;
    Simulation::Initialization::Id starting_housing_capital = 1;
    Simulation::Initialization::Id starting_housing_other_cities = 1;
    Simulation::Initialization::Id starting_melee_strength_major = 0;
    Simulation::Initialization::Id starting_melee_strength_minor = 0;
    Simulation::Initialization::Id starting_population_capital = 1;
    Simulation::Initialization::Id starting_population_other_cities = 1;
    Simulation::Initialization::Id starting_ranged_strength_major = 0;
    Simulation::Initialization::Id starting_ranged_strength_minor = 0;
    Simulation::Initialization::Id tiles = 0;

    [[nodiscard]] Simulation::Initialization::Hash GetTypeHash() const;
    [[nodiscard]] const char* GetEraType() const;
    [[nodiscard]] Simulation::Initialization::Hash GetEraTypeHash() const;
    [[nodiscard]] Simulation::Initialization::Id GetFaith() const;
    [[nodiscard]] Simulation::Initialization::Id GetGold() const;
    [[nodiscard]] Simulation::Initialization::Id GetGrowthRate() const;
    [[nodiscard]] bool IsIgnoreGoodyHutTurn() const;
    [[nodiscard]] bool IsObsoleteReligion() const;
    [[nodiscard]] Simulation::Initialization::Id GetProductionRate() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingAmenitiesCapital() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingAmenitiesOtherCities() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingHousingCapital() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingHousingOtherCities() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingMeleeStrengthMajor() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingMeleeStrengthMinor() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingPopulationCapital() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingPopulationOtherCities() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingRangedStrengthMajor() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingRangedStrengthMinor() const;
    [[nodiscard]] Simulation::Initialization::Id GetTiles() const;
    [[nodiscard]] Simulation::Initialization::Id GetYear() const;
    [[nodiscard]] Simulation::Initialization::Id GetDistrictProductionRate() const;

public:
    void SetEraType(const char * eraType);
    // XP2 declaration 0x226edf0
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetDistrictProductionRate(std::int32_t value);
    void SetFaith(std::int32_t value);
    void SetIsFirstTurnCivicChange(bool value);
    void SetGold(std::int32_t value);
    void SetGrowthRate(std::int32_t value);
    void SetIsIgnoreGoodyHutTurn(bool value);
    void SetIsObsoleteReligion(bool value);
    void SetProductionRate(std::int32_t value);
    void SetStartingAmenitiesCapital(std::int32_t value);
    void SetStartingAmenitiesOtherCities(std::int32_t value);
    void SetStartingHousingCapital(std::int32_t value);
    void SetStartingHousingOtherCities(std::int32_t value);
    void SetStartingMeleeStrengthMajor(std::int32_t value);
    void SetStartingMeleeStrengthMinor(std::int32_t value);
    void SetStartingPopulationCapital(std::int32_t value);
    void SetStartingPopulationOtherCities(std::int32_t value);
    void SetStartingRangedStrengthMajor(std::int32_t value);
    void SetStartingRangedStrengthMinor(std::int32_t value);
    void SetTiles(std::int32_t value);
    void SetYear(std::int32_t value);
    // XP2 declaration 0x2280590
    // XP2 declaration 0x22805c0
    void Destruct();
    std::int32_t GetDatabaseRowId() const;
    void SetCollectionIndex(std::uint32_t value);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const GameCore::Definition::Era* era_reference{};
    void SetEraReference(const GameCore::Definition::Era * eraReference);

    std::int32_t database_row_id{};
    bool first_turn_civic_change{};
    std::uint32_t collection_index{};
};

} // namespace GameCore::Definition

namespace Simulation::Initialization {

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

struct GameValues {
    Hash start_era = none;
    std::optional<Id> start_year, resolved_start_turn;
    Hash calendar = 0x32ea8797, speed = 0x138c84f1;
    Hash turn_limit = none;
    Id max_turns = 0;
    Hash handicap = none, sync_seed = 0;
    std::optional<Id> realism;
    Hash game_mode = 0x0c67cee3;
    bool world_builder = false, quick_movement = false;
    bool no_barbarians = false, no_free_cities = false;
    Id city_state_count = -1;
    std::optional<bool> no_duplicate_leaders{};
    Hash network_phase_type = none;
    std::optional<Hash> last_turn_phase_type{};
};

using PlayerSlots = std::array<GameCore::Configuration::Player::Instance, 64>;

// The typed views share the simulator's decoded fields. The fallback lives
// outside the ordinary player keys, just as in the native configuration.
struct ConfigurationRoot {
    PlayerSlots& players;
    PlotYield::PropertyMap values{};
    GameCore::Configuration::Map::Instance map{};
    GameValues* game = nullptr;
};

struct ConfigurationState : GameValues {
    PlayerSlots slots{};
    GameCore::Configuration::Player::Instance fallback{};
    std::vector<Id> participants{};
    Id month_count = 12, season_count = 4;
    std::vector<GameSpeed> game_speeds{StandardSpeed()};
    // Optional host override of the live calendar conversion.
    std::function<Id(Hash calendar, Id year, Id month, Hash speed, Hash era)> turn_from_date;
    // Optional pre-resolved turn limit input for hosts without full speed rows.
    std::vector<std::optional<Id>> speed_turns;
    std::vector<GameCore::Definition::StartEra> start_eras;
    std::vector<Era> eras;
    std::vector<RandomAgenda> random_agendas;
    std::map<Hash, Id> difficulties, civilizations, leaders;
    std::map<Hash, std::string> leader_display_names;
    std::map<std::string, std::string, std::less<>> historical_agendas;
    // The map values are excluded leader names. Absent pools are different from empty ones.
    std::map<Hash, std::vector<std::string>> leader_pools{};
    std::vector<std::string> exclude_city_states{};
    std::optional<std::vector<GameCore::Definition::TurnPhase>> phase_definitions{};
};

}

namespace GameCore::Configuration::Game {

struct Instance : Simulation::Initialization::ConfigurationState {
    Instance();
    ~Instance();
    Instance(const Instance&);
    Instance& operator=(const Instance&);
    Instance& operator=(const Simulation::PlotYield::PropertyMap&);
    void Initialize();
    void AllocateMap();
    void InitializeGameVariants();
    [[nodiscard]] Simulation::Initialization::ConfigurationRoot& EditRootValues() noexcept;
    [[nodiscard]] Simulation::Initialization::GameValues& EditGameValues() noexcept;
    [[nodiscard]] const std::vector<const GameCore::Configuration::Player::Instance*>& GetParticipants() const noexcept;
    [[nodiscard]] const Simulation::Initialization::GameValues& GetGameValues() const noexcept;
    [[nodiscard]] const Simulation::Initialization::PlayerSlots& GetPlayers() const noexcept;
    [[nodiscard]] Simulation::Initialization::PlayerSlots& EditPlayers() noexcept;
    [[nodiscard]] const GameCore::Configuration::Map::Instance& GetMapConfiguration() const noexcept;
    [[nodiscard]] GameCore::Configuration::Map::Instance& EditMapConfiguration() noexcept;
    [[nodiscard]] const std::vector<Simulation::Initialization::Id>& GetParticipantsIDs() const noexcept;
    [[nodiscard]] Simulation::Initialization::Id GetStoredStartYear() const noexcept;
    [[nodiscard]] Simulation::Initialization::Id GetStoredStartTurn() const noexcept;
    [[nodiscard]] bool HasStartYear() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetTurnLimitType() const noexcept;
    [[nodiscard]] Simulation::Initialization::Id GetMaxTurns() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetStartEra() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetSyncRandomSeed() const noexcept;
    [[nodiscard]] Simulation::Initialization::Id GetRealism() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetHandicapType() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetGameSpeedType() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetCalendarType() const noexcept;
    [[nodiscard]] bool IsQuickMovement() const noexcept;
    [[nodiscard]] bool IsSynchronousMultiplayer() const noexcept;
    [[nodiscard]] bool IsWorldBuilderEditor() const noexcept;
    [[nodiscard]] bool IsPlayByCloud() const noexcept;
    [[nodiscard]] bool IsTeamInUse(Simulation::Initialization::Id) const noexcept;
    void UpdateMissingTeams();
    [[nodiscard]] Simulation::Initialization::Hash GetParticipatingPlayerCount(bool majors_only) const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetHiddenPlayerCount() const noexcept;

    [[nodiscard]] const GameCore::Configuration::Player::Instance& GetPlayerConfiguration(Simulation::Initialization::Hash index) const noexcept;
    [[nodiscard]] GameCore::Configuration::Player::Instance& EditPlayerConfiguration(Simulation::Initialization::Hash index);
    void UpdatePlayerLists();
    [[nodiscard]] Simulation::Initialization::Id GetFirstAvailablePlayer() const noexcept;
    [[nodiscard]] Simulation::Initialization::Id GetFirstNotInUsePlayer() const noexcept;
    [[nodiscard]] Simulation::Initialization::Id FindMatchingPlayer(const GameCore::Configuration::Player::Instance&) const;

    [[nodiscard]] Simulation::Initialization::Hash GetLastTurnPhaseType() const noexcept;
    void SetLastTurnPhaseType(Simulation::Initialization::Hash type) noexcept;
    [[nodiscard]] bool IsNetworkMultiplayer() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetTurnPhaseType() const noexcept;
    [[nodiscard]] bool IsHotseat() const noexcept;
    [[nodiscard]] bool IsAnyMultiplayer() const noexcept;
    void SetStartEra(Simulation::Initialization::Hash type);
    void ValidateConfiguration();
    [[nodiscard]] Simulation::Initialization::Id GetStartYear() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartTurn() const;
    [[nodiscard]] Simulation::Initialization::Id CalculateMaxTurn() const noexcept;

private:
    std::optional<Simulation::Initialization::ConfigurationRoot> root_;
    std::vector<const GameCore::Configuration::Player::Instance*> participant_slots_;
    void bind_participants();

public:
    // XP2 declaration 0x28e45f0
    // DWARF: Instance(GameCore::Configuration::Game::Instance::MapType * pkVariants, bool bOwnsValues);
    static void Construct(::Data::TypedVariantMap * pkVariants, bool bOwnsValues);
    // XP2 declaration 0x28e4730
    // DWARF: GameCore::Configuration::Game::Instance::MapType * DisconnectValues();
    ::Data::TypedVariantMap * DisconnectValues();
    const char * GetRuleSet() const;
    void SetRuleSet(const char * pszRuleset);
    GameCore::TurnTimerTypes GetTurnTimerType() const;
    bool IsLAN() const;
    GameCore::Configuration::GameModeTypes GetGameMode() const;
    // XP2 declaration 0x28e4f50
    unsigned int GetAvailablePlayerCount() const;
    // XP2 declaration 0x28e5080
    unsigned int GetInUsePlayerCount() const;
    // XP2 declaration 0x28e50d0
    unsigned int GetHumanPlayerCount() const;
    // XP2 declaration 0x28e5120
    unsigned int GetAIPlayerCount() const;
    // XP2 declaration 0x28e51c0
    unsigned int GetObserverCount() const;
    // XP2 declaration 0x28e5210
    bool IsValidTeam(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x28e5270
    unsigned int GetTeamPlayerCount(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x28e52f0
    // DWARF: Localization::String GetTeamName(GameCore::TeamTypes eTeam) const;
    Localization::String GetTeamName(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x28e5650
    // DWARF: std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > > GetRequiredMods() const;
    std::vector<std::pair<const char *, const char *>> GetRequiredMods() const;
    // XP2 declaration 0x28e57e0
    // DWARF: std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > > GetEnabledMods() const;
    std::vector<std::pair<const char *, const char *>> GetEnabledMods() const;
    // DWARF: const GameCore::Configuration::Game::Instance::MapType & GetRootValues() const;
    const Simulation::Initialization::ConfigurationRoot& GetRootValues() const;
    [[nodiscard]] const Simulation::PlotYield::PropertyMap* GameVariants() const;
};

} // namespace GameCore::Configuration::Game

namespace GameCore::Configuration::Player {
std::istream& operator>>(std::istream&, Instance&);
}

namespace GameCore::Configuration::Game {
std::istream& operator>>(std::istream&, Instance&);
}

namespace Simulation::Initialization {

[[nodiscard]] GameCore::Configuration::Game::Instance& EditInstance(Initializer&) noexcept;
[[nodiscard]] const GameCore::Configuration::Game::Instance& GetInstance(const Initializer&) noexcept;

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

}

namespace GameCore::Player { struct Instance; }

namespace Simulation::Initialization {

enum class PlayerPart;

struct AgendaRules {
    struct Agenda {
        std::vector<Id> first_exclusions{}, second_exclusions{}, random_rows{};
    };
    struct Row {
        Id agenda;
        Id game_limit = -1;
        bool requires_religion = false;
    };
    struct Preference { Id random_row, chance; };
    std::vector<Agenda> agendas;
    std::vector<Row> random_rows;
    std::vector<std::vector<Id>> tags;
    std::map<Id, std::vector<Preference>> preferred_by_leader;
    std::function<Id(const GameCore::Player::Instance&, Id)> preference;
    bool ai_instanced = false, ai_initialized = false;
    std::function<void(PlayerPart, GameCore::Player::Instance&, Id)> notify;
    std::function<void(Hash, Id, Id)> report;
};

struct PlayerLifecycle {
    PlayerDefinitions definitions{};
    std::function<void(PlayerManagerKind, const PlayerParameters&)> initialize{};
    std::function<void(PlayerManagerKind, Id)> uninitialize{};
    std::function<void(PlayerSignal, Id, bool subscribe)> signal{};
    Diplomacy::DiplomacyState* diplomacy = nullptr;
    std::function<void(PlayerPostLoad, Id)> post_load{}; // External AI lifecycle only.
    // Borrowed managers are bound before the player is published and released
    // before the registered components. Reset keeps the same bindings.
    using ManagerCall = std::function<void(PlayerManagerKind, GameCore::Player::Instance&)>;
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

struct EventManager;
}

namespace GameCore::Game { struct Signals; }

namespace Simulation::Initialization {
std::shared_ptr<GameCore::Game::Signals> make_signals();

struct GrantPlayer;
struct Effects;

struct MinorCivBonuses {
    std::map<Hash, std::string> leader_bonus; // Leader_XP2 rows keyed by the base leader hash.
    std::map<std::string, Id> indices;
};

}

namespace GameCore::Player {

struct Instance : Simulation::Initialization::StartingValues {
    [[nodiscard]] bool IsAI(const GameCore::Configuration::Game::Instance&) const;
    bool initialized = false, ever_alive = false;
    Simulation::Initialization::Id difficulty = -1, era = -1;
    Simulation::Initialization::Id game_era = -1; // World era at the end of the last Player::Eras activation.
    std::vector<Simulation::Initialization::Id> city_order;
    // External starting objects. The host resolves Units::Find(UNIT_SETTLER).
    std::optional<Simulation::PlotCoord> capital, settler, first_unit;
    std::vector<bool> encountered_units{}, revealed_features{}, found_continents{};
    bool circumnavigated = false;

    bool scratch = false, observer = false, in_use = false;
    Simulation::Initialization::Id id = -1, score = 0, move_capital_district = -1, move_capital_project = -1;
    bool military_combat_adjacency = false;
    std::uint64_t archive_id = Simulation::Initialization::none;
    Simulation::Initialization::PlayerModifiers modifiers{};
    std::vector<Simulation::Initialization::Id> terrain_work_impassable, random_event_no_unit_damage, opposing_damage;
    std::vector<Simulation::Initialization::Id> agendas, agenda_visibility, allowed_projects, hut_replacements;
    int allowed_project_fallback = 0;
    std::vector<Simulation::Initialization::Id> allowed_improvements, avoided_events;
    ::Types::Vector<UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0>> foreign_continent_units;
    std::vector<Simulation::Initialization::Id> naval_districts;
    std::array<Simulation::Initialization::Id, 4> co2_reductions{};
    struct Chop { Simulation::Initialization::Id feature; bool ban; Simulation::Initialization::Id yield, amount; };
    struct Pillage { Simulation::Initialization::Id plunder, improvement, district, amount; };
    std::vector<Chop> chop_behaviors;
    std::vector<Pillage> additional_pillage;

    mutable std::shared_ptr<GameEffects::Objects::ModifierObject> modifier{};
    Simulation::PlotYield::PropertyMap properties{};
    // Optional archive view. The host owns the set and clears it between deltas.
    std::set<const Simulation::PlotYield::PropertyMap*>* dirty_properties = nullptr;
    // Borrow the same components used by activation. A missing binding returns
    // null, and read access never constructs a player or fills a manager slot.
    Simulation::CityTransfer::Roster* roster = nullptr;
    Districts* districts = nullptr;

    // When no activation roster exists yet, the host may attach upkeep directly.
    Simulation::PlayerUpkeep* upkeep = nullptr;
    std::unique_ptr<GameCore::Player::Signals> player_signals{};
    // Owned only outside the registered XP2 player AI array. Release before signals.
    std::unique_ptr<GameCore::AI::PlayerComponent> owned_governors_ai{};
    GameCore::AI::Control::Manager* ai_control = nullptr;
    GameCore::AI::Planning::Manager* unit_planning = nullptr;
    GameCore::AI::BehaviorTree::Manager* behavior_trees = nullptr;
    GameCore::AI::InfluenceMap* influence_map = nullptr;
    GameCore::AI::Diplomatic* m_pkDiplomaticAi = nullptr; // 0x668, borrowed from the roster world
    GameCore::AI::Homeland* m_pkHomelandAI = nullptr; // 0x680
    std::unique_ptr<WMDs> owned_wmds{};
    WMDs* m_pkWMDs = nullptr; // 0x760
    Heroes* m_pkHeroes = nullptr; // 0x770, borrowed from the game hero manager
    GameCore::AI::Military* military_ai = nullptr;
    GameCore::AI::Tactical* m_pkTacticalAI = nullptr;
    GameCore::AI::GrandStrategic* grand_strategic_ai = nullptr;
    GameCore::AI::CultureAi* culture_ai = nullptr;
    GameCore::AI::Research* research_ai = nullptr;
    [[nodiscard]] Simulation::PlayerUpkeep* active_upkeep() const;
    Simulation::Initialization::Initializer* game = nullptr;
    std::shared_ptr<Simulation::Initialization::EventManager> events{};
    [[nodiscard]] Simulation::Initialization::EventManager* EditEvents();
    void InitializeListeners(Simulation::Initialization::Effects&);
    void InitializePostLoad();
    void InitializeCivilization();
    [[nodiscard]] Simulation::Initialization::Id GetID() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetLevel(const GameCore::Configuration::Game::Instance&) const noexcept;
    [[nodiscard]] bool IsFreeCities(const GameCore::Configuration::Game::Instance&) const noexcept;
    [[nodiscard]] Simulation::Initialization::Id GetMinorCivBonus(const GameCore::Configuration::Game::Instance&, const Simulation::Initialization::MinorCivBonuses&) const;
    [[nodiscard]] bool HasCombatAdjacency() const noexcept;
    [[nodiscard]] bool HasFoundAnyNewContinent() const noexcept;
    [[nodiscard]] const std::vector<Simulation::Initialization::Id>& GetAgendas() const noexcept;
    [[nodiscard]] Simulation::Initialization::Id GetVisibilityForAgenda(Simulation::Initialization::Id agenda) const;
    [[nodiscard]] bool IsAgendaAllowed(Simulation::Initialization::Id agenda) const;
    bool AddAgenda(Simulation::Initialization::Id agenda, Simulation::Initialization::Id visibility);
    void InitializeAgenda(Simulation::Initialization::Id agenda);
    [[nodiscard]] const GameCore::Map::Player::Visibility::Instance& GetVisibility(const GameCore::Map::Player::Visibility::Manager&) const;
    [[nodiscard]] GameCore::Map::Player::Visibility::Instance& EditVisibility(GameCore::Map::Player::Visibility::Manager&);
    [[nodiscard]] const Simulation::PlotYield::PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] Simulation::PlotYield::PropertyMap& EditDynamicProperties();
    [[nodiscard]] std::shared_ptr<GameEffects::Objects::ModifierObject> GetModifierObject() const;
    void SetModifierObject(std::shared_ptr<GameEffects::Objects::ModifierObject>) const;

    GameCore::AI::Targets* external_targets = nullptr; // Borrowed from the external provider.
    [[nodiscard]] GameCore::AI::Targets* EditTargets();
    [[nodiscard]] Goody_Hut* EditGoodyHut();
    [[nodiscard]] const Goody_Hut* GetGoodyHut() const;
    [[nodiscard]] CulturalIdentity* EditCulturalIdentity();
    [[nodiscard]] const CulturalIdentity* GetCulturalIdentity() const;
    [[nodiscard]] GameCore::AI::CityManager* GetCityManager();
    [[nodiscard]] std::string_view GetCivilizationAdjective(const GameCore::Configuration::Game::Instance&) const;
    [[nodiscard]] const Simulation::FoundCity::Player* GetCities() const;
    [[nodiscard]] Simulation::FoundCity::Player* EditCities();
    [[nodiscard]] const Simulation::Initialization::GrantPlayer* GetUnits() const;
    [[nodiscard]] Simulation::Initialization::GrantPlayer* EditUnits();
    void ChangeIgnoreStrategicResourceLevied(int amount);
    [[nodiscard]] bool GetIgnoreStrategicResourceLevied() const;
    using Formations = GameCore::Player::Formations;
    [[nodiscard]] const Formations* GetFormations() const;
    [[nodiscard]] Formations* EditFormations();
    [[nodiscard]] const Districts* GetDistricts() const;
    [[nodiscard]] Districts* EditDistricts();
    [[nodiscard]] const Simulation::ImprovementCapture* GetImprovements() const;
    [[nodiscard]] Simulation::ImprovementCapture* EditImprovements();
    [[nodiscard]] TurnManager* EditTurnManager();
    [[nodiscard]] const Eras* GetEras() const;
    [[nodiscard]] Eras* EditEras();
    [[nodiscard]] Simulation::Initialization::Id GetEra() const;

    [[nodiscard]] const Trade* GetTrade() const;
    [[nodiscard]] Trade* EditTrade();
    [[nodiscard]] const Techs* GetTechs() const;
    [[nodiscard]] Techs* EditTechs();
    [[nodiscard]] const Resources* GetResources() const;
    [[nodiscard]] Resources* EditResources();
    [[nodiscard]] const Stats* GetStats() const;
    [[nodiscard]] Stats* EditStats();
    [[nodiscard]] const Culture* GetCulture() const;
    [[nodiscard]] Culture* EditCulture();
    [[nodiscard]] const Religion* GetReligion() const;
    [[nodiscard]] Religion* EditReligion();
    [[nodiscard]] const Diplomacy* GetDiplomacy() const;
    [[nodiscard]] Diplomacy* EditDiplomacy();
    [[nodiscard]] const Espionage* GetEspionage() const;
    [[nodiscard]] Espionage* EditEspionage();
    [[nodiscard]] const Treasury* GetTreasury() const;
    [[nodiscard]] Treasury* EditTreasury();
    [[nodiscard]] const Influence* GetInfluence() const;
    [[nodiscard]] Influence* EditInfluence();
    [[nodiscard]] const GreatPeoplePoints* GetGreatPeoplePoints() const;
    [[nodiscard]] GreatPeoplePoints* EditGreatPeoplePoints();
    [[nodiscard]] const Quests* GetQuests() const;
    [[nodiscard]] Quests* EditQuests();
    [[nodiscard]] Scoring* EditScoring();
    [[nodiscard]] Simulation::Initialization::Id GetFavor(const GameCore::Congress::Manager&) const;
    [[nodiscard]] Simulation::Initialization::Id GetYieldRate(Simulation::Initialization::Hash yield, const GameCore::AI::ValueManager&) const;
    void ChangeYieldRate(GameCore::YieldTypes type, int delta);

    [[nodiscard]] const Simulation::Initialization::StartingValues& GetStartingValues() const noexcept;
    [[nodiscard]] Simulation::Initialization::StartingValues& EditStartingValues() noexcept;
    [[nodiscard]] bool IsParticipant() const noexcept;
    [[nodiscard]] bool IsInitialized() const noexcept;
    [[nodiscard]] bool IsObserver() const noexcept;
    // Explicit lifetime of a slot in the fixed player table.
    void Construct(Simulation::Initialization::Initializer&, Simulation::Initialization::Id);
    void Destroy();
    bool Reset();
    void SharedClears(Simulation::PlayerTurn&);
    [[nodiscard]] Simulation::Initialization::Id GetCivilizationType(const GameCore::Configuration::Game::Instance&) const;
    [[nodiscard]] bool IsValid(const GameCore::Configuration::Game::Instance&) const;
    void ChangeTerrainWorkImpassable(Simulation::Initialization::Id amount, Simulation::Initialization::Id terrain);
    void ChangeCO2GenerationReduction(Simulation::Initialization::Id usage, Simulation::Initialization::Id amount);
    [[nodiscard]] bool GetAvoidedRandomEvents(RandomEventTypes type) const;
    void SetAvoidedRandomEvents(RandomEventTypes);
    void RemoveAvoidedRandomEvents(RandomEventTypes);
    void AddSpecialAllowedProject(ProjectTypes);
    void RemoveSpecialAllowedProject(ProjectTypes);
    [[nodiscard]] bool GetSpecialAllowedProject(ProjectTypes) const;
    [[nodiscard]] ::Types::Vector<UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0>>
        GetFoundForeignContinentCityAddUnitClasses() const;
    void SetFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes);
    void RemoveFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes);
    void SetDistrictAddNavalUnits(DistrictTypes);
    void RemoveDistrictAddNavalUnits(DistrictTypes);
    // Accept both raw event hashes and already resolved indices.
    using EventIndex = std::function<Simulation::Initialization::Id(Simulation::Initialization::Id)>;
    [[nodiscard]] bool GetRandomEventNoUnitDamage(Simulation::Initialization::Id event, const EventIndex& = {}) const;
    void ChangeRandomEventNoUnitDamage(Simulation::Initialization::Id amount, Simulation::Initialization::Id event, const EventIndex& = {});
    [[nodiscard]] Simulation::Initialization::Id GetRandomEventModifiedDamageOpposingPlayer(Simulation::Initialization::Id event, const EventIndex& = {}) const;
    void ChangeRandomEventModifiedDamageOpposingPlayer(Simulation::Initialization::Id amount, Simulation::Initialization::Id event, const EventIndex& = {});
    [[nodiscard]] bool WasEverAlive() const noexcept;
    [[nodiscard]] bool IsScratch() const noexcept;
    [[nodiscard]] bool HasEncountered(Simulation::Initialization::Id unit) const;
    void SetHasEncountered(Simulation::Initialization::Id unit, bool value);
    [[nodiscard]] bool HasFoundContinent(Simulation::Initialization::Id continent) const;
    void SetHasFoundContinent(Simulation::Initialization::Id continent, bool value);
    [[nodiscard]] bool GetRevealedFeature(Simulation::Initialization::Id feature) const;
    void SetRevealedFeature(Simulation::Initialization::Id feature, bool value);
    [[nodiscard]] bool HasCircumnavigatedWorld() const;
    void SetHasCircumnavigatedWorld(bool value);

public:
    GameCore::AI::GrandStrategic & GetGrandStrategicAI();
    GameCore::AI::Control::Manager & GetAiControlManager();
    GameCore::AI::BehaviorTree::Manager & GetBehaviorTreeManager();
    GameCore::AI::Military & GetMilitaryAI();
    const GameCore::AI::Targets & GetTargets() const;
    GameCore::AI::CultureAi & GetCultureAI();
    GameCore::AI::Research & GetResearchAI();
    GameCore::Player::Signals & GetSignals();
    const GameCore::AI::GrandStrategic & GetGrandStrategicAI() const;
    const GameCore::AI::Research & GetResearchAI() const;
    const GameCore::AI::CultureAi & GetCultureAI() const;
    const GameCore::AI::Military & GetMilitaryAI() const;
    GameCore::AI::Economic & GetEconomicAI();
    const GameCore::AI::Diplomatic & GetDiplomaticAI() const;
    const GameCore::AI::Control::Manager & GetAiControlManager() const;
    GameCore::AI::Planning::Manager & EditUnitPlanning();
    GameCore::AI::Diplomatic & GetDiplomaticAI();
    GameCore::AI::Homeland & GetHomelandAI();
    GameCore::AI::Tactical & GetTacticalAI();
    const GameCore::Player::WMDs & GetWMDs() const;
    // XP2 declaration 0x208ea90
    const GameCore::AI::Economic & GetEconomicAI() const;
    const GameCore::AI::BehaviorTree::Manager & GetBehaviorTreeManager() const;
    const GameCore::AI::InfluenceMap & GetInfluenceMap() const;
    GameCore::Player::WMDs & EditWMDs();
    GameCore::Player::Heroes & EditHeroes();
    const GameCore::Player::Heroes & GetHeroes() const;
    // XP2 declaration 0x27a30a0
    const GameCore::Player::NameManager & GetNameManager() const;
    // XP2 declaration 0x2974bb0
    GameCore::Player::NameManager & EditNameManager();
    // XP2 declaration 0x2b2f4a0
    void Destruct();
    void InitializeAiSystems();
    // XP2 declaration 0x2b312f0
    bool RestoreVisualState();
    // XP2 declaration 0x2b31410
    bool RestoreVisibility();
    // XP2 declaration 0x2b31a90
    const char * GetName() const;
    // XP2 declaration 0x2b31ab0
    const char * GetCivilizationDescription() const;
    GameCore::AI::Espionage & GetEspionageAI();
    const GameCore::AI::Espionage & GetEspionageAI() const;
    GameCore::AI::Religious & GetReligiousAI();
    const GameCore::AI::Religious & GetReligiousAI() const;
    GameCore::Player::PlayerID GetComponentID() const;
};

} // namespace GameCore::Player

namespace Simulation::Initialization {

struct Lists {
    std::vector<Id> alive, majors, minors, barbarians, free;
    std::vector<Id> ever_alive, ever_majors, ever_minors;
    GameCore::Player::TeamMap teams;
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
    std::function<std::optional<std::string>(std::string_view)> resolve;
    std::function<bool()> database_open;
    std::function<bool(std::string_view)> open;
    std::function<void(GameCore::Configuration::Game::Instance&)> read_players;
    std::function<void(GameCore::Configuration::Player::Instance& target, const GameCore::Configuration::Player::Instance& source)> copy_values;
    std::function<void(std::string_view path, Hash cause, Hash key)> report_open_error;
    std::function<void(std::string_view)> load_state;
};

struct RandomResolution {
    using Pool = std::vector<std::pair<std::string, std::string>>;
    std::function<Pool()> all_leaders;
    std::function<bool(Id, GameCore::Configuration::Game::Instance&, const Pool&)> resolve_leader;
    std::function<bool(GameCore::Configuration::Game::Instance&)> city_states;
};

// Positions in the host's ordered game component vector.
struct ResearchComponents {
    GameCore::Game::Culture& culture;
    GameCore::Game::Techs& techs;
    std::uint32_t culture_index, techs_index;
};

std::ostream& WritePlayerID(std::ostream&, Id);
std::istream& ReadPlayerID(std::istream&, Id&);

// The manager and its initializer view use the same stable slots. Standalone
// initializers also have storage before a component registry is attached.
struct PlayerStorage {
    using Table = std::array<Id, 65>;
    Initializer* view = nullptr;
    bool initialized = false;
    std::array<GameCore::Player::Instance, 64> players{};
    GameCore::Player::Instance scratch{};
    std::vector<Id> allocation;
    Lists lists;
    Table to_index{}, to_id{};
    PlotYield::PropertyMap defaults;
};

// A registry may outlive an external initializer. Revoke the view before
// releasing its storage and keep the addresses of the bound slots stable.
struct PlayerStorageView {
    std::shared_ptr<PlayerStorage> storage = std::make_shared<PlayerStorage>();
    explicit PlayerStorageView(Initializer* owner) { storage->view = owner; }
    PlayerStorageView(const PlayerStorageView&) = delete;
    PlayerStorageView& operator=(const PlayerStorageView&) = delete;
    ~PlayerStorageView() { storage->view = nullptr; }
};

struct Initializer {
    [[nodiscard]] static Id GetDistrictProductionRate(const GameCore::Configuration::Game::Instance&);
    GameCore::Configuration::Game::Instance& config;
    GameCore::Phase::Processor& processor;
    GameCore::Random& gameplay;
    GameCore::Random& map_random;
    Effects& effects;
    // The map generator supplies this before starts are assigned.
    const GameCore::Map::IInstance* map = nullptr;
    StartPositioner starts{};
    std::optional<MapParameters> parameters{};
    bool game_attached = true;
    bool generating = false, visibility_disabled = false;
    bool initialized = false, initializing = false;
    std::uint32_t game_state_locks = 0;
    Id max_turns = 0;
    Id& autoplay_resume_as = processor.autoplay.resume_as;
    PlayerStorageView player_view{this};
    bool& manager_initialized = player_view.storage->initialized;
    Id& local_observer = processor.local_observer;
    std::array<GameCore::Player::Instance, 64>& players = player_view.storage->players;
    // Lists traverse the first 64 allocation slots. Deallocation leaves a -1 hole.
    std::vector<Id>& allocation = player_view.storage->allocation;
    Lists& lists = player_view.storage->lists;
    GameCore::Map::Player::Visibility::Manager* visibility = nullptr;
    GameCore::Game::VictoryManager* victory = nullptr;
    GameCore::Game::Capabilities::Manager* capability_manager = nullptr;
    GameCore::Boost::Manager* boosts = nullptr;
    ResearchComponents* graphs = nullptr;
    GameCore::XP2::Unit::Commands::Manager* commands = nullptr;
    StartingGrants* grants = nullptr; // Optional live player and unit managers.
    // The host initializes these managers in the base component pass.
    GameCore::City::Commands::Manager* city_commands = nullptr;
    GameCore::City::Operations::Manager* city_operations = nullptr;
    UnitOperations::Registry* operations = nullptr;
    const UnitOperations::Worlds* operation_worlds = nullptr;
    Messages::Manager* messages = nullptr;
    Diplomacy::SessionSetup* diplomacy_setup = nullptr;
    MapFiles* map_files = nullptr;
    MapScripts* map_scripts = nullptr;
    Components::Game* components = nullptr;
    PlayerLifecycle player_lifecycle{};
    AgendaRules* agenda_rules = nullptr;
    GameCore::Map::Instance* map_instance = nullptr;
    bool uninitializing = false;
    PlotYield::PropertyMap properties{};
    GameEffects::ModifierSystem* game_effects = nullptr;
    std::shared_ptr<GameCore::Game::Signals> signals = make_signals();

    [[nodiscard]] GameCore::Game::Signals& GetSignals();
    Hash IncrementGameStateLock();
    Hash DecrementGameStateLock();
    [[nodiscard]] bool IsInstanced() const;
    [[nodiscard]] bool IsUninitializing() const;
    [[nodiscard]] Id GetMaxGameTurns() const;
    [[nodiscard]] const PlotYield::PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] PlotYield::PropertyMap& EditDynamicProperties();
    [[nodiscard]] GameEffects::ModifierSystem* GetGameEffects();
    [[nodiscard]] const GameEffects::ModifierSystem* GetGameEffects() const;
    [[nodiscard]] GameCore::Map::Instance* GetMap();
    [[nodiscard]] const GameCore::Map::Instance* GetMap() const;
    [[nodiscard]] GameCore::Map::Instance* EditMap();
    [[nodiscard]] GameCore::Game::VictoryManager* GetVictoryManager();
    [[nodiscard]] const GameCore::Game::VictoryManager* GetVictoryManager() const;
    [[nodiscard]] GameCore::Game::VictoryManager* EditVictoryManager();
    // The live player manager and the game view share the initializer's roster.
    [[nodiscard]] Initializer& GetPlayerManager();
    [[nodiscard]] const Initializer& GetPlayerManager() const;
    [[nodiscard]] Initializer& EditPlayerManager();
    [[nodiscard]] GameCore::Player::Instance* GameGetPlayer(Id);
    [[nodiscard]] const GameCore::Player::Instance* GameGetPlayer(Id) const;
    [[nodiscard]] GameCore::Player::Instance* EditPlayer(Id);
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

    static void InitializeSyncRandomSeed(GameCore::Random* stream, Id seed) noexcept;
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
    PlayerTable& player_to_index = player_view.storage->to_index;
    PlayerTable& player_to_id = player_view.storage->to_id;
    [[nodiscard]] const Id* GetPlayerToIndex() const noexcept;
    [[nodiscard]] const Id* GetPlayerToID() const noexcept;
    GameCore::Player::Instance& scratch_player = player_view.storage->scratch;
    PlayerTurn scratch_turn{};
    [[nodiscard]] PlayerTurn& turn_state(Id id);
    [[nodiscard]] const PlayerTurn& turn_state(Id id) const;
    [[nodiscard]] const GameCore::Configuration::Player::Instance& GetConfiguration(Id id) const noexcept;
    [[nodiscard]] Id GetTeam(Id id) const noexcept;
    [[nodiscard]] GameCore::Player::Instance* GetPlayer(Id id);
    [[nodiscard]] const GameCore::Player::Instance* GetPlayer(Id id) const;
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
    [[nodiscard]] const GameCore::Player::TeamMap& GetTeamPlayersMap() const noexcept;
    GameCore::Player::Instance* GetScratchPlayer(bool refresh);
    void ReleaseScratchPlayer();
    void DeallocateInstance(Id id, GameCore::Player::Instance* instance);
    void UninitializePlayer(Id id);
    void UninitializePlayerManager();
    bool InitializePlayerManager();
    // The manager stream contains the allocation prefix and delegates the player bodies.
    using PlayerWriter = std::function<void(std::ostream&, const GameCore::Player::Instance&)>;
    using PlayerReader = std::function<void(std::istream&, GameCore::Player::Instance&)>;
    std::ostream& WritePlayerManager(std::ostream&, const PlayerWriter&) const;
    std::istream& ReadPlayerManager(std::istream&, const PlayerReader&);
    Hash standalone_player_count = 0;
    Hash& PlayerCount();
    [[nodiscard]] const Hash& PlayerCount() const;
    [[nodiscard]] GameCore::Player::Instance* ManagerEditPlayer(Id);
    [[nodiscard]] GameCore::Player::Instance* EditValidPlayer(Id);
    [[nodiscard]] Id GetFirstTurnActiveHuman() const;
    void InitializeAliveState(Id id, bool alive);
    bool InitializePlayerInstance(Id id, Id difficulty);
    bool InitializePlayerInstance(const PlayerParameters&);
    void UninitializePlayerInstance(Id id);
    GameCore::Player::Instance* AllocateInstance(Id id);
    GameCore::Player::Instance* ManagerInitializePlayer(Id id, Id difficulty);
    GameCore::Player::Instance* ManagerInitializePlayer(const PlayerParameters&);
    [[nodiscard]] bool IsPlayerManagerInitialized() const noexcept;
    [[nodiscard]] bool IsBarbarian(Id id) const;
    [[nodiscard]] bool IsFreeCities(Id id) const;
    [[nodiscard]] bool IsMajor(Id id) const;
    [[nodiscard]] bool IsMinor(Id id) const;
    [[nodiscard]] bool IsHuman(Id id) const;
    void ClearLists();
    void InitializeLists();
    GameCore::Player::List& EditTeamPlayers(GameCore::TeamTypes team);
    [[nodiscard]] const GameCore::Player::List* GetTeamPlayers(GameCore::TeamTypes team) const;
    [[nodiscard]] GameCore::TeamTypes GetListTeamID(const GameCore::Player::List* members) const;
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
    void InitializePlayerRandomAgendas(Id count, const std::vector<Id>& tags, Id visibility, Id player);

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
};

} // namespace Simulation::Initialization
