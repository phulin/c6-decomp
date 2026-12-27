#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct PlayerIdentityPresence; }

namespace GameCore::City {

using PlayerIdentityPresenceList = eastl::vector<GameCore::City::PlayerIdentityPresence, eastl::allocator>;

} // namespace GameCore::City
