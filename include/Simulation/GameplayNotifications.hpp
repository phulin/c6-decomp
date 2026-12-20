#pragma once

#include "GameCore/Reporting/Notification.hpp"
#include "Serialization/SavedText.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::Reporting::Notification {
Simulation::Initialization::Initializer* ActiveGame();
Player::ComponentID Send(PlayerTypes, Type, const Simulation::SavedText&, const Simulation::SavedText&);
Player::ComponentID Send(PlayerTypes, Type, const Simulation::SavedText&, const Simulation::SavedText&,
                         const Value&, const Value&);
}
