#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Yields { class Instance; }

namespace GameCore::Rules::Yields {

// XP2 declaration 0x2bf5970
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bf59f0
GameCore::Rules::Yields::Instance & Get();

} // namespace GameCore::Rules::Yields
