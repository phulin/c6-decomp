#pragma once

#include "Simulation/Diplomacy/Fields.hpp"

#include <map>

namespace GameCore::Reporting::Notification { struct PlayerNotifications; }

namespace Simulation::Diplomacy {

// Resolved payload of a diplomacy notification, keyed by its per-player id.
// The owning notification list remains the one used for end-turn decisions.
struct Notice {
    Int other;
    Id action;
    Int proposal = 0;
    bool requires_response = true, expired = false; // Non-deal override and resolved expiry.

    [[nodiscard]] bool RequiresResponse() const;
};

struct Participant {
    bool ai = false, alive = true, major = true, active = false;
    GameCore::Reporting::Notification::PlayerNotifications* notifications = nullptr;
    std::map<Id, Notice> notices{};
    std::map<Id, Fields> notice_statements{};

    [[nodiscard]] Int GetControlType() const;
};

} // namespace Simulation::Diplomacy
