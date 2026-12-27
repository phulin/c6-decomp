#pragma once
#include "GameEffects/Logging/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Platform/String.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Context/Globals.hpp"
namespace GameEffects::Logging {
inline void LogWarning(const std::string& warning) {
#ifdef C6_HEADLESS
    std::fprintf(stderr, "GameEffects: %s\n", warning.c_str());
    return;
#endif
    if (GetLogPriority() < LogPriority::Detailed) return;
    if (auto* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0xc95e0bc4u))
        log->Message("[Turn: %i] Warning: %s", GetCurrentGameTurn(), warning.c_str());
}
}
