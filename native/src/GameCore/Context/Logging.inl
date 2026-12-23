#pragma once

#include "GameCore/Context/Globals.hpp"

namespace GameCore::Context {

// Linux XP2 RVA 0x1fe31d0
inline GameCore::Interfaces::ILoggingManager1 * Globals::GetLogging() {
    return ms_pkLoggingManager;
}

} // namespace GameCore::Context
