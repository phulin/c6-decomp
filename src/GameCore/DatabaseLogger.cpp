#include "GameCore/DatabaseLogger.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "au/GameCore/DatabaseLogger.cpp.h"

namespace GameCore {

// Linux XP2 RVA 0x2d328e0
DatabaseLogger::DatabaseLogger(const char* szContext) {
    auto* logging = Context::Globals::GetLogging();
    logging->SetLogFileName(DatabaseFileHash, L"Database.log", 5, nullptr);
    logging->SetTypeEnabled(DatabaseFileHash, true);
    m_Context = szContext;
}

// Linux XP2 RVA 0x2d32960
// Linux XP2 RVA 0x2d32970
DatabaseLogger::~DatabaseLogger() = default;

// Linux XP2 RVA 0x2d32990
void DatabaseLogger::Log(const char* szMessage, ::Database::LogTypes eType) {
    auto* file = Context::Globals::GetLogging()->GetLogFile(DatabaseFileHash);
    if (!file) return;
    switch (eType) {
    case ::Database::TYPE_WARNING:
        file->Message("[%s]%s: %s", m_Context, " Warning", szMessage);
        break;
    case ::Database::TYPE_ERROR:
        file->Message("[%s]%s: %s", m_Context, " ERROR", szMessage);
        break;
    case ::Database::TYPE_MESSAGE:
        file->Message("[%s]: %s", m_Context, szMessage);
        break;
    }
}

} // namespace GameCore
