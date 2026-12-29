#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Placement { class Instance; }

namespace GameCore::Rules::Placement {

// XP2 declaration 0x2bef060
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bef0e0
GameCore::Rules::Placement::Instance & Get();
// XP2 declaration 0x2889810
GameCore::Rules::Placement::Instance & GetInstance();

} // namespace GameCore::Rules::Placement
