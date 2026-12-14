#pragma once

#include "c6/requirements/requirements.hpp"

#include <array>
#include <optional>
#include <span>

namespace c6::found_city { struct Record; }
namespace c6::initialization { struct Initializer; }
namespace c6::modifiers { class RequirementSystem; namespace events { struct Objects; } }
namespace c6::victory { struct TeamWorld; }
namespace c6::stats { struct Stats; }

namespace c6::requirements {

// All borrowed managers and pooled objects refer to the same game and outlive the leaves.
struct ScenarioBindings {
    modifiers::events::Objects& objects;
    victory::TeamWorld& world;
    bool Register(modifiers::RequirementSystem&, std::uint32_t, std::string_view);
    std::optional<int> Player(const Object&) const;
    std::optional<int> Team(const Object&) const;
    const std::vector<int>* TeamPlayers(const Object&) const;
    bool IsGame(const Object&) const;
    const stats::Stats& Stats(int) const;
    unsigned GetAICitiesCaptured(int player, bool never_human) const;
};

struct PlayerPoints {
    int player, points;
    bool operator==(const PlayerPoints&) const = default;
};
using PlayerStandings = std::vector<PlayerPoints>;
using PlayerMetric = int (*)(const ScenarioBindings&, int);

class ScenarioRequirement : public SimpleRequirement {
protected:
    explicit ScenarioRequirement(ScenarioBindings& data) : data_(data) {}
    ScenarioBindings& data_;
    static void Disconnect(std::span<Unsubscribe>);
    static void Accumulate(PlayerStandings&, const PlayerStandings&);
    static PlayerStandings Measure(const ScenarioBindings&, std::span<const int>, PlayerMetric);
    static void KeepLeaders(PlayerStandings&);
    static bool Includes(const PlayerStandings&, int);
    static int LowestId(const PlayerStandings&);
};

} // namespace c6::requirements
