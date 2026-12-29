#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
namespace GameCore::Rules::Placement {
inline void ExpelOptions::SetExpeller(Player::ComponentID id) { kExpeller = id; }
}
namespace GameCore::Rules::Placement {
inline void ExpelOptions::SetFailureAction(FailureAction action) { eOnFailureAction = action; }
}
