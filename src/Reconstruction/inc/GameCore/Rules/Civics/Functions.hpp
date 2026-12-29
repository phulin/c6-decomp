#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Civics { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Civics {

// XP2 declaration 0x2bd8500
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd8580
GameCore::Rules::Civics::Instance & Get();

} // namespace GameCore::Rules::Civics
