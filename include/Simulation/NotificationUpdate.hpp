#pragma once

#include "Simulation/DecisionType.hpp"

#include <functional>
#include <optional>
#include <span>
#include <string>

namespace GameCore::Reporting::Notification { struct Instance; }

namespace Simulation {

struct PlayerDecisions;

class NotificationEffects {
public:
    virtual ~NotificationEffects() = default;
    // Request a session with the current local player. Only used by PlayerDefeated.
    virtual void RequestSession(std::int32_t from, std::uint32_t statement);
    virtual void Added(std::int32_t player, const GameCore::Reporting::Notification::Instance& record) = 0;
    virtual void Activated(std::int32_t player, const GameCore::Reporting::Notification::Instance& record, bool activation_flag) = 0;
    virtual void Dismissed(std::int32_t player, const GameCore::Reporting::Notification::Instance& record) = 0;
    virtual void LocalBlockingChanged(std::int32_t previous, std::int32_t current) = 0;
};

// Resolved notification definition. Preserve registration order for automatic updates.
struct AutoDecision {
    DecisionType kind;
    std::uint32_t severity;
    bool auto_activate;
    bool force_offline_activation = false;
    bool auto_notify = true;
    bool expires_this_turn = false, expires_next_turn = false;
    std::uint32_t group = 0xb6fa1284;
    std::optional<std::string> message{}, summary{};
};

struct NotificationUpdate {
    std::span<const AutoDecision> automatic{};
    bool configured_human = false;
    bool turn_active = false;
    bool network = false;
    bool play_by_cloud = false;
    std::int32_t local_player = -1;
    bool game_uninitializing = false;
    // Optional override of the manager's virtual Create call.
    std::function<std::optional<GameCore::Reporting::Notification::Instance>(const AutoDecision&, const PlayerDecisions&)> create{};
};

} // namespace Simulation
