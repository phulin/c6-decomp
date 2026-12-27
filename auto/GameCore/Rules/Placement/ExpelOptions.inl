#pragma once
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
namespace GameCore::Rules::Placement {
inline void ExpelOptions::SetExpeller(Player::ComponentID id) { kExpeller = id; }
}
namespace GameCore::Rules::Placement {
inline void ExpelOptions::SetFailureAction(FailureAction action) { eOnFailureAction = action; }
}
