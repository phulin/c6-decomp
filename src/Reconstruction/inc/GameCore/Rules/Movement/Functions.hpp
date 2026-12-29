#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Movement { class Instance; }

namespace GameCore::Rules::Movement {

// XP2 declaration 0x2becde0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bece60
GameCore::Rules::Movement::Instance & Get();

} // namespace GameCore::Rules::Movement
