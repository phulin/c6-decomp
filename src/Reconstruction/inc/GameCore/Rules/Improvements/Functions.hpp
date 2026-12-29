#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Improvements { class Instance; }

namespace GameCore::Rules::Improvements {

// XP2 declaration 0x2bea830
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bea8b0
GameCore::Rules::Improvements::Instance & Get();

} // namespace GameCore::Rules::Improvements
