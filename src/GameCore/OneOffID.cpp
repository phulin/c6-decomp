#include "GameCore/OneOffID.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2973d80
OneOffID::OneOffID(unsigned int objectID)
    : ComponentID(PlayerTypes{-1}, objectID, GAME_ONEOFF_EVENT) {}

// Linux XP2 RVA 0x29740d0
OneOffID::OneOffID(const OneOffID&) = default;

// Linux XP2 RVA 0x29756e0
OneOffID::OneOffID(OneOffID&&) = default;

// Linux XP2 RVA 0x2975810
OneOffID& OneOffID::operator=(OneOffID&&) = default;

} // namespace GameCore
