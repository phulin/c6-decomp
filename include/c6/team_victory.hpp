#pragma once

#include "c6/score.hpp"
#include "c6/victory.hpp"

namespace c6::found_city { struct Record; }
namespace c6::city_transfer { struct World; }

namespace c6::victory {

struct TieBreaker {
    score::LineItem item;
    Id priority;
};

struct TeamWorld {
    const initialization::Initializer& game;
    const city_transfer::World& transfers;
    std::array<const score::Scoring*, 64> scoring{};
    std::span<const TieBreaker> tie_breakers{};
    requirements::Signal<Id> player_started{}, player_destroyed{};
    requirements::Signal<std::uint32_t> turn_started{}, turn_ended{};
    requirements::Signal<const found_city::Record*, bool> built{};
    requirements::Signal<const found_city::Record*> destroyed{};
    requirements::Signal<Id, const found_city::Record*> razed{};

    const score::Scoring& GetScoring(Id player) const;
    Id GetScore(Id player) const;
    const std::vector<Id>& GetWasEverAliveMajorIDs() const;
    bool HasEverBuiltACity(Id player) const;
    bool CountsForDomination(const found_city::Record&) const;
};

struct TeamScore {
    Id team;
    Id score_q8;
    bool operator==(const TeamScore&) const = default;
};

class TeamHasHighestScore final : public requirements::SimpleRequirement {
public:
    TeamHasHighestScore(TeamWorld& world, Id team, bool game_interface = true)
        : world_(world), team_(team), game_interface_(game_interface) {}
    ~TeamHasHighestScore() override;
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override;
    static void FilterByHighestScore(std::vector<TeamScore>& scores);
    static bool ContainsTeam(std::span<const TeamScore> scores, Id team);
    void OnGameTurnIncremented();
private:
    TeamWorld& world_;
    Id team_;
    bool game_interface_;
    std::array<Unsubscribe, 3> handles_{};
};

class TeamDominationVictory final : public requirements::SimpleRequirement {
public:
    TeamDominationVictory(TeamWorld& world, Id team) : world_(world), team_(team) {}
    ~TeamDominationVictory() override;
    bool GetProgress(Id& current, Id& total) const override;
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override;
    void OnCityBuiltOrDestroyed(const found_city::Record*);
    void OnCityRazed(Id player, const found_city::Record*);
    void OnPlayerRemoved(Id player);
private:
    TeamWorld& world_;
    Id team_;
    std::array<Unsubscribe, 4> handles_{};
};

} // namespace c6::victory
