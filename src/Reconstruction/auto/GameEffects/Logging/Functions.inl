#pragma once
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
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
