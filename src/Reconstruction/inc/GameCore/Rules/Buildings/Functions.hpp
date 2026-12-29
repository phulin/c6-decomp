#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Buildings { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Buildings {

// XP2 declaration 0x2bd3ec0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd3f40
GameCore::Rules::Buildings::Instance & Get();

} // namespace GameCore::Rules::Buildings
