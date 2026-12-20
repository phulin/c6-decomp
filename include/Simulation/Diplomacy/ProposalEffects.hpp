#pragma once

#include "Simulation/Diplomacy/Types.hpp"

#include <functional>
#include <map>
#include <optional>
#include <vector>

namespace GameCore::Player { struct Congress; }
namespace GameCore::Diplomacy { struct Manager; }

namespace Simulation::Diplomacy {

struct ActionValue;
struct WarContext;

struct PromiseRule {
    Id type;
    Int cost, grievances_for_refusal, grievances_per_incursion = 0;
};

// The world holds the shared treaties, player treasuries, visibility and reports.
// Costs are resolved whole gold. Response and result callbacks are external.
struct ProposalEffects {
    WarContext& world;
    std::optional<Int> delegation_cost{}, embassy_cost{}, open_borders_cost{};
    std::function<Int(const Simulation::Diplomacy::ActionValue&, Int sender)> response{};
    std::function<void(const Simulation::Diplomacy::ActionValue&, Int other, Int result)> result{};
    std::function<bool(Int from, Id action, Int to)> valid_action{};
    std::map<Int, std::vector<std::optional<Int>>> alliance_actions{};

    std::optional<Int> grievances_for_denouncement{};
    std::function<void(Int from, Int to)> denounced{};
    std::vector<PromiseRule> promise_rules{};
    Int broken_promise_multiplier = 100;
    std::map<Int, GameCore::Player::Congress*> congress{};
    std::function<void(Int from, Int to, Id promise)> make_promise{};
    std::function<void(Int from, Int to, Id promise, bool refused)> log_promise{};

    bool ValidDelegation(const Simulation::Diplomacy::ActionValue&) const;
    bool ValidEmbassy() const;
    bool ValidFriend(const Simulation::Diplomacy::ActionValue&) const;
    bool ValidOpenBorders(const Simulation::Diplomacy::ActionValue&) const;
    bool ValidRenewal(const Simulation::Diplomacy::ActionValue&) const;
    bool ValidAllied() const;
    void SetDelegation(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&) const;
    void SetEmbassy(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&) const;
    void SetFriend(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&) const;
    void SetOpenBorders(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&) const;
    void Renew(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&) const;
    void SetAllied() const;
};

} // namespace Simulation::Diplomacy
