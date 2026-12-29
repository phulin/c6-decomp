#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Players { class Instance; }

namespace GameCore::Rules::Players {

// XP2 declaration 0x2bf12f0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bf1370
GameCore::Rules::Players::Instance & Get();

} // namespace GameCore::Rules::Players
