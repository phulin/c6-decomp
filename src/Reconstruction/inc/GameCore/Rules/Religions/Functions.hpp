#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Religions { class Instance; }

namespace GameCore::Rules::Religions {

// XP2 declaration 0x2bf2130
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bf21b0
GameCore::Rules::Religions::Instance & Get();

} // namespace GameCore::Rules::Religions
