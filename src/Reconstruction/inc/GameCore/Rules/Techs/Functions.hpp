#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Techs { class Instance; }

namespace GameCore::Rules::Techs {

// XP2 declaration 0x2bf22c0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bf2340
GameCore::Rules::Techs::Instance & Get();

} // namespace GameCore::Rules::Techs
