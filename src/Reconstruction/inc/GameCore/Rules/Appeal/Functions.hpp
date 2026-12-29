#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Appeal { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Appeal {

// XP2 declaration 0x2bd3460
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd34e0
GameCore::Rules::Appeal::Instance & Get();

} // namespace GameCore::Rules::Appeal
