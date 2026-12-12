#pragma once

#include "c6/movement.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace c6::skip_turn {

inline constexpr std::uint32_t awake = 0x6b25012e;
inline constexpr std::uint32_t operation = 0x490cc8e1;
inline constexpr std::uint32_t hold = 0x047c048b;
inline constexpr std::uint32_t sleep = 0x024a74eb;
inline constexpr std::uint32_t intercept = 0x5ff1bbdf;
inline constexpr std::uint32_t skip_hash = 0x2c681908;
inline constexpr std::uint32_t move_to_hash = 0x580f2f68;

struct PathNode {
    std::int32_t data1_q8, data2, flags;
    std::int16_t x, y;
};

struct PathCache {
    std::vector<PathNode> path;
    PlotCoord location{-9999, -9999};

    void ClearPathCache();
};

// Only the fields read by replacement or initialized by a fresh Skip Turn.
// A prior Move To's parameters are never consulted by this cancellation path.
struct Node {
    std::int32_t runtime_id;
    std::int32_t push_turn;
    std::uint32_t previous_activity;
    std::int32_t previous_automation;
    std::int32_t directive = -1;
    std::uint32_t flags = 0;
    bool operator==(const Node&) const = default;
};

struct Operations {
    std::vector<Node> queue;
    std::int32_t timer = 0;
    std::int32_t automation = -1;
    std::int32_t fortify_turns = 0;
    std::int32_t espionage_operation = -1;
    bool needs_movement_completion = false;
};

// Resolved player, game, registry and placement queries for one unit.
struct Context {
    std::int32_t owner;
    movement::Id unit_id;
    std::int32_t local_player;
    std::int32_t automation_player;
    std::int32_t turn;
    std::int32_t skip_id;
    std::int32_t move_to_id;
    bool tactical_commands;
    bool turn_active;
    bool player_human;
    bool paused;
    bool disabled;
    bool has_plot;
    bool unit_human;
    std::uint32_t friendly_count;
    std::uint32_t plot_unit_limit;
};

enum class EventType : std::uint32_t {
    activity = 0xe23b112d,
    inserted = 0x15c35863,
    started = 0x3d4006f2,
    deactivated = 0xa60328c5,
    emptied = 0x383669f1,
};

struct Event {
    EventType type;
    std::uint32_t subtype = 0;
    std::optional<std::int32_t> first{};
    std::optional<std::int32_t> second{};
    bool operator==(const Event&) const = default;
};

struct Effects {
    virtual ~Effects() = default;
    // No result includes an absent script system and an unsuccessful CallTestAll.
    virtual std::optional<bool> CanStartOperation(std::int32_t owner, std::int32_t unit,
                                                  std::int32_t operation_id) = 0;
    virtual void Send(std::int32_t owner, movement::Id unit, Event event) = 0;
    virtual void ProcessPending() = 0;
    virtual void UpdateEndTurnBlockingState(std::int32_t owner) = 0;
};

// Local diagnostics. The native message returns void.
enum class Result { started, busy, rejected_retained, rejected_removed };

// Borrow a resolved actor and its formation's path cache (null without a formation).
// Keep the queue, links, identity and activity stable during callbacks.
struct Manager {
    movement::Unit& unit;
    Operations& operations;
    PathCache* cache;
    const Context& context;
    Effects& effects;

    [[nodiscard]] bool HandlerCanStart() const;
    [[nodiscard]] bool CanStart(bool visible_only = false, bool supplied_plot = false) const;
    // Execute a delivered, parameter-free replacement. No preliminary CanStart.
    Result Execute();
    // Retry a retained Skip Turn on a later activation.
    Result Activate();

private:
    void CheckQueue() const;
    void SetActivityType(std::uint32_t activity);
    void Deactivate();
    void PopFront();
    void Send(Event event);
};

}  // namespace c6::skip_turn
