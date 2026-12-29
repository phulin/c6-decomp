#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Diplomacy { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Diplomacy {

// XP2 declaration 0x2be25f0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be2670
GameCore::Rules::Diplomacy::Instance & Get();

} // namespace GameCore::Rules::Diplomacy
