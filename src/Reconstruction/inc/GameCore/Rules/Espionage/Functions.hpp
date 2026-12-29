#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Espionage { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Espionage {

// XP2 declaration 0x2be61f0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be6270
GameCore::Rules::Espionage::Instance & Get();

} // namespace GameCore::Rules::Espionage
