#pragma once

#include "GameCore/Configuration/Map/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/StartEra.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "Localization/String.hpp"

#include <array>
#include <functional>
#include <iosfwd>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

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

std::istream& operator>>(std::istream&, Instance&);

} // namespace GameCore::Configuration::Game
