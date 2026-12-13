#pragma once

#include "c6/geometry.hpp"

#include <array>
#include <cstdint>
#include <list>
#include <optional>
#include <span>

namespace c6 {

namespace policies {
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

struct UnitCounts {
    std::uint32_t total = 0;
    std::uint32_t movable = 0;
    std::uint32_t excluded = 0;
    std::uint32_t attention = 0;
    bool operator==(const UnitCounts&) const = default;
};

void GetUnitCounts(std::span<const UnitDecision> units, bool human, UnitCounts& counts);

struct CityDecision {
    std::uint32_t id;
    bool delayed_death;
    bool queue_empty;
    std::int32_t just_conquered_from = -1;
};

struct PolicyDecision {
    const policies::PlayerPolicies& state;
    const policies::Context& context;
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
    const PolicyDecision* policies = nullptr;

    [[nodiscard]] std::uint32_t CityCount() const;

    [[nodiscard]] std::int32_t CommandUnitCount() const;
};

struct NotificationTarget {
    std::int16_t owner = -1;
    std::int16_t type = -1;
    std::uint32_t id = UINT32_MAX;
    // Linux XP2 RVA 0x208e9e0
    [[nodiscard]] bool IsValid() const {
        return owner != -1 && id != UINT32_MAX;
    }
    // Linux XP2 RVA 0x2006720
    bool operator==(const NotificationTarget& rhs) const {
        return owner == rhs.owner && id == rhs.id && type == rhs.type;
    }
    // Linux XP2 RVA 0x1fe2480
    bool operator!=(const NotificationTarget& rhs) const {
        return owner != rhs.owner || id != rhs.id || type != rhs.type;
    }
    // Linux XP2 RVA 0x2166b20
    [[nodiscard]] std::int32_t GetType() const noexcept { return type; }
    // Linux XP2 RVA 0x1fe5c30
    [[nodiscard]] std::uint64_t GetBits() const noexcept {
        return (std::uint64_t{id} << 32) | (std::uint32_t{static_cast<std::uint16_t>(type)} << 16)
            | static_cast<std::uint16_t>(owner);
    }
};

enum class DecisionType : std::uint32_t {
    ChooseCityProduction = 0x40fb81ed,
    ChooseCivic = 0xe1d3d3ac,
    ChooseTech = 0x592df4c8,
    CommandUnits = 0xfe4d413d,
    ConsiderRazeCity = 0xdac0133b,
    FillCivicSlot = 0x6331a2b6,
};

struct Notification {
    std::uint32_t type = 0;
    std::uint32_t severity = 0;
    PlotCoord location{-1, -1};
    NotificationTarget target{};
    bool allow_duplicates = false;
    std::optional<std::int32_t> duplicate_key{};
    std::int32_t blocking = 0;
    std::int32_t added_turn = -1;
    std::int32_t expire_delta = 0;
    std::int32_t count = 1;
    std::int32_t locks = 0;
    bool dismissed = false;
    bool can_user_dismiss = true;
    bool check_expiry_on_add = false;
    bool auto_activate = false;
    bool force_offline_activation = false;
    bool bypass_severity = false;
    bool activated = false;
    std::uint32_t id = UINT32_MAX;

    // Apply the subclass overrides to a fresh, definition-initialized record.
    void InitializeDecision(DecisionType kind, const PlayerDecisions& player);
    [[nodiscard]] bool IsAutoActivate(bool network) const;
    [[nodiscard]] bool IsExpired(const PlayerDecisions& player) const;
    [[nodiscard]] bool IsValidForPhase(const PlayerDecisions& player) const;
    [[nodiscard]] bool IsNeeded(const PlayerDecisions& player) const;
    [[nodiscard]] bool IsDuplicate(const Notification& existing) const;
    [[nodiscard]] std::int32_t GetEndTurnBlocking(const PlayerDecisions& player) const;
    bool operator==(const Notification&) const = default;
};

struct FillCivicSlot {
    static void Initialize(Notification& record);
    [[nodiscard]] static bool IsExpired(const PlayerDecisions& player);
    [[nodiscard]] static bool IsValidForPhase(const PlayerDecisions& player);
};

class NotificationEffects {
public:
    virtual ~NotificationEffects() = default;
    virtual void Added(std::int32_t player, const Notification& record) = 0;
    virtual void Activated(std::int32_t player, const Notification& record, bool activation_flag) = 0;
    virtual void Dismissed(std::int32_t player, const Notification& record) = 0;
    virtual void LocalBlockingChanged(std::int32_t previous, std::int32_t current) = 0;
};

struct PlayerNotifications {
    std::uint32_t next_id = 0;
    std::list<Notification> records;

    [[nodiscard]] const Notification* Find(std::uint32_t id) const;
    [[nodiscard]] const Notification* FindType(std::uint32_t type) const;
    [[nodiscard]] const Notification* FindEndTurnBlocking(std::int32_t state,
                                                          const PlayerDecisions& player) const;
    [[nodiscard]] bool HasEndTurnBlocking(std::int32_t state, const PlayerDecisions& player) const;
    [[nodiscard]] std::int32_t GetEndTurnBlocking(const PlayerDecisions& player) const;
    [[nodiscard]] bool IsRedundant(const Notification& candidate, const PlayerDecisions& player) const;
    [[nodiscard]] Notification* FindAutoActivate(std::int32_t minimum_severity, bool network);
    [[nodiscard]] bool CanUserDismiss(std::uint32_t id) const;
    void Add(Notification record, const PlayerDecisions& player, NotificationEffects& effects);
    bool Activate(std::int32_t player, std::uint32_t id, bool activation_flag, NotificationEffects& effects);
    bool Dismiss(std::int32_t player, std::uint32_t id, NotificationEffects& effects);
    void DismissExpired(const PlayerDecisions& player, NotificationEffects& effects);
    void Cleanup();
    bool operator==(const PlayerNotifications&) const = default;
};

// Auto-notify definitions in registration order, after definition lookup.
struct AutoDecision {
    DecisionType kind;
    std::uint32_t severity;
    bool auto_activate;
    bool force_offline_activation = false;
};

struct NotificationUpdate {
    std::span<const AutoDecision> automatic{};
    bool configured_human = false;
    bool turn_active = false;
    bool network = false;
    bool play_by_cloud = false;
    std::int32_t local_player = -1;
};

struct NotificationManager {
    std::array<PlayerNotifications, 64> players{};

    [[nodiscard]] const Notification* Find(NotificationTarget target) const;
    bool Activate(NotificationTarget target, NotificationEffects& effects);
    bool Dismiss(NotificationTarget target, NotificationEffects& effects);
    [[nodiscard]] const Notification* FindType(std::uint32_t type, std::int32_t player) const;
    [[nodiscard]] const Notification* FindEndTurnBlocking(std::int32_t state,
                                                          const PlayerDecisions& player) const;
    [[nodiscard]] bool HasEndTurnBlocking(std::int32_t state, const PlayerDecisions& player) const;
    [[nodiscard]] std::int32_t GetEndTurnBlocking(const PlayerDecisions& player) const;

    void Update(const PlayerDecisions& player, const NotificationUpdate& update,
                NotificationEffects& effects);
    // Pass the scheduler's blocking_state by reference so the local event
    // observes the new state. Return it for TurnEffects::EndTurnBlockingState.
    static void SetEndTurnBlockingState(std::int32_t& state, std::int32_t next, bool local,
                                        NotificationEffects& effects);
    std::int32_t UpdateEndTurnBlockingState(std::int32_t& state, bool refresh,
                                            const PlayerDecisions& player,
                                            const NotificationUpdate& update,
                                            NotificationEffects& effects);
};

} // namespace c6
