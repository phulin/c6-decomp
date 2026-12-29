#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Era { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Era {

// XP2 declaration 0x2be6060
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be60e0
GameCore::Rules::Era::Instance & Get();

} // namespace GameCore::Rules::Era
