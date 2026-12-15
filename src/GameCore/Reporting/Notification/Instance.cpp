#include "GameCore/Reporting/Notification/Instance.hpp"
#include "Simulation/PlayerDecisions.hpp"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2dd00
void Instance::SetPlayerID(std::int32_t player) { owner = static_cast<std::int16_t>(player); }

// Linux XP2 RVA 0x2d2e410
void Instance::SetAddedTurn(const Simulation::PlayerDecisions& player) { added_turn = player.turn; }

// Linux XP2 RVA 0x2722dd0
bool Instance::IsDismissed() const { return dismissed; }

// Linux XP2 RVA 0x2cd05c0
std::uint32_t Instance::GetSeverity() const { return severity; }

// Linux XP2 RVA 0x2d313c0
bool Instance::HasBeenActivated() const { return activated; }

// Linux XP2 RVA 0x2ab70e0
bool Instance::IsLocked() const { return locks > 0; }

// Linux XP2 RVA 0x2722e10
GameCore::Player::ComponentID Instance::GetID() const { return {owner, component_type, id}; }

} // namespace GameCore::Reporting::Notification
