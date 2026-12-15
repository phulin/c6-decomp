#pragma once

#include <cstdint>
#include <span>

namespace Simulation {

namespace Policies {
struct PlayerPolicies;
struct Context;
}

// Results of the unit and formation queries, in player unit iteration order.
struct UnitDecision {
    bool processed_turn = false;
    bool delayed_death = false;
    bool needs_attention = false;
    bool can_move = false;
    bool can_cycle_past = false;
    bool ready_to_move = false;
    bool automated = false;
    std::int32_t ai_type = -1;
    bool formation_moved = false;
};

// Linux XP2 RVA 0x27a9f20 (default member initialization)
struct UnitCounts {
    std::uint32_t total = 0;
    std::uint32_t movable = 0;
    std::uint32_t excluded = 0;
    std::uint32_t attention = 0;
    bool operator==(const UnitCounts&) const = default;
};

void GetUnitCounts(std::span<const UnitDecision> units, bool human, UnitCounts& counts);

struct CityCommandManager;
namespace CityCommandRequests { struct Definitions; }

struct DecisionSources;
struct UnitStart;
struct ActivationCity;

struct CityDecision {
    std::uint32_t id;
    bool delayed_death;
    bool queue_empty;
    std::int32_t just_conquered_from = -1;
    // Null when the center lookup finds no district.
    const CityCommandManager* center_commands = nullptr;
    const ActivationCity* activation = nullptr;
};

struct PolicyDecision {
    const Policies::PlayerPolicies& state;
    const Policies::Context& context;
};

// One player's current query inputs. Spans are borrowed for the call.
struct PlayerDecisions {
    std::int32_t player = -1;
    std::int32_t turn = 0;
    bool human = false;
    bool strategic_commands = false;
    bool tactical_commands = false;
    std::span<const UnitDecision> units{};
    std::span<const CityDecision> cities{};
    std::int32_t researching_tech = -1;
    bool more_to_research = false;
    bool can_research_current = false;
    std::int32_t progressing_civic = -1;
    bool more_civics = false;
    bool can_progress_current = false;
    bool previously_active_this_turn = false;
    const PolicyDecision* policies = nullptr;

    const CityCommandRequests::Definitions* command_definitions = nullptr;
    std::int32_t start_turn = 0;
    bool has_era = false, has_start_era = false;
    std::span<const bool> starting_government_changes{};
    const DecisionSources* sources = nullptr;
    const UnitStart* unit_start = nullptr; // Live activation roster for unit queries.

    [[nodiscard]] bool GetStartingGovernmentNotification() const;
    [[nodiscard]] std::uint32_t GetFirstRangedAttackCityID() const;
    [[nodiscard]] std::uint32_t CityCount() const;

    [[nodiscard]] UnitCounts CommandUnitCounts() const;
    [[nodiscard]] std::int32_t CommandUnitCount() const;
};

} // namespace Simulation
