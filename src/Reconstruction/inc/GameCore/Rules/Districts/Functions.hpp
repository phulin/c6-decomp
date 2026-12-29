#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Districts { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Districts {

// XP2 declaration 0x2be2b90
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be2c10
GameCore::Rules::Districts::Instance & Get();

} // namespace GameCore::Rules::Districts
