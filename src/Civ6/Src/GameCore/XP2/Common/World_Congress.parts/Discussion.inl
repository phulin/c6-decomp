#pragma once

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

namespace GameCore::Congress {

// Linux XP2 RVA 0x280cec0
inline GameCore::PlayerTypes Discussion::GetRequestingPlayer() const { return eProposingPlayer; }

// Linux XP2 RVA 0x2038dc0
inline GameCore::DiscussionTypes Discussion::GetDiscussionType() const { return eDiscussionPoint; }

} // namespace GameCore::Congress
