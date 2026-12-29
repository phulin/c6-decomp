#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Units { class Instance; }

namespace GameCore::Rules::Units {

// XP2 declaration 0x2bf3f20
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bf3fa0
GameCore::Rules::Units::Instance & Get();

} // namespace GameCore::Rules::Units
