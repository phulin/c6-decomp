#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Civilizations { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Civilizations {

// XP2 declaration 0x2bd8690
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd8710
GameCore::Rules::Civilizations::Instance & Get();

} // namespace GameCore::Rules::Civilizations
