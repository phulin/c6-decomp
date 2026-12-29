#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Governments { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Governments {

// XP2 declaration 0x2bea6a0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bea720
GameCore::Rules::Governments::Instance & Get();

} // namespace GameCore::Rules::Governments
