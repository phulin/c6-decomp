#include "GameCore/YieldMonitor/Functions.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"
#include "au/GameCore/YieldMonitor/Functions.cpp.h"

namespace GameCore::YieldMonitor {

Instance g_GlobalInstance;

// Linux XP2 RVA 0x2c66930
const Instance& GetInstance() {
    return g_GlobalInstance;
}

// Linux XP2 RVA 0x2c66940
Instance& EditInstance() {
    return g_GlobalInstance;
}

} // namespace GameCore::YieldMonitor
