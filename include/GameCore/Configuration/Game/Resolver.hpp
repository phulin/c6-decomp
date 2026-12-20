#pragma once

#include "GameCore/Game/Initialization.hpp"
#include <set>
#include <tuple>

namespace Simulation::Utility {
void ShuffleArray(std::uint32_t* values, std::int32_t count, GameCore::Random&);
}

namespace Simulation::Initialization {

inline constexpr Hash random_pool1 = 0xaa26c9a0, random_pool2 = 0x332f981a;

struct LeaderRules {
    struct Leader {
        std::string name;
        bool is_barbarian = false;
    };
    struct Civilization {
        std::string name;
        Hash level;
        bool allowed = true;
        std::string description{}, short_description{}, adjective{}, level_name{};
    };
    struct MapStarts {
        std::vector<Hash> cleared{};
        std::vector<std::pair<Hash, std::string>> leaders{}, civilizations{};
    };
    // Leaders and links in database row order. Civilizations in collection order.
    std::vector<Leader> leaders;
    std::vector<Civilization> civilizations;
    RandomResolution::Pool civilization_leaders; // (leader, civilization)
    RandomResolution::Pool duplicate_leaders, duplicate_civilizations;
    bool links_available = true;

    // Deserialized players filtered by city-state level and start rows for the current map.
    bool targeted_map = false;
    std::vector<std::string> map_city_states;
    MapStarts serialized_starts, configuration_starts, gameplay_starts;
};

struct LeaderSetup {
    using Pool = RandomResolution::Pool;
    using Indices = std::vector<std::uint32_t>;
    Initializer& game;
    const LeaderRules& rules;

    [[nodiscard]] RandomResolution Resolution() const;
    void GetAllPossibleLeaders(Pool&) const;
    [[nodiscard]] static std::string LeaderValue(const std::string&);
    bool GetPossibleValuesForPlayer(const GameCore::Configuration::Player::Instance&, Pool&) const;
    [[nodiscard]] bool LeaderInUse(const std::string&) const;
    [[nodiscard]] bool CivilizationInUse(const std::string&) const;
    [[nodiscard]] static std::string CandidateCivilization(const Pool&, std::uint32_t);
    [[nodiscard]] bool CandidateLeaderInUse(const Pool::value_type&) const;
    [[nodiscard]] static std::string CandidateLeader(const Pool::value_type&);
    [[nodiscard]] static bool ExcludedCityState(const std::set<std::uint32_t>&, std::uint32_t);
    using LeaderPair = std::tuple<std::string, std::string>;
    [[nodiscard]] static std::string FormatLeader(const LeaderPair&);
    [[nodiscard]] static std::string FormatCustomLeader(const LeaderPair&);
    void PickRandomLeader(const Pool&, std::uint32_t&) const;
    bool PickRandomLeader_DistinctCivilization(const Pool&, std::uint32_t&) const;
    bool PickRandomLeader_DistinctLeader(const Pool&, std::uint32_t&) const;
    bool ResolveRandomLeaderForPlayerFromCustomPool(Id, const Pool&, Hash) const;
    bool ResolveRandomLeaderForPlayer(Id, const Pool&) const;
    bool ResolveRandomLeader(Id) const;

    bool SetCivilizationDefaults(GameCore::Configuration::Player::Instance&) const;
    void GetPossibleCityStates(Indices&) const;
    static void ShuffleArray(Indices&, GameCore::Random&);
    void GetShuffledAvailableCityStates(Indices&) const;
    void AddCityStates(std::uint32_t count) const;
    bool RandomCityStates() const;
    bool CITY_STATE_COUNT() const;
    bool NO_BARBARIANS() const;
    bool FREE_CITIES() const;
    bool ResolveDependentValues() const;

private:
    Pool candidates(const GameCore::Configuration::Player::Instance&, const Pool&) const;
    void select(GameCore::Configuration::Player::Instance&, const Pool&, std::uint32_t) const;
    void assign_city_state(GameCore::Configuration::Player::Instance&, const LeaderRules::Civilization&, Id status, bool reset_team) const;
};

} // namespace Simulation::Initialization
