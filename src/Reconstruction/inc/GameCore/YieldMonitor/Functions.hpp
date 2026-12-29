#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::YieldMonitor { class Instance; }

namespace GameCore::YieldMonitor {

// XP2 declaration 0x2c66940
GameCore::YieldMonitor::Instance & EditInstance();
// XP2 declaration 0x2c66930
const GameCore::YieldMonitor::Instance & GetInstance();

} // namespace GameCore::YieldMonitor
