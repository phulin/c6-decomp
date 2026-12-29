#include "Civ6/Src/GameCore/Shared/DatabaseLogger.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

namespace GameCore {

// Linux XP2 RVA 0x2d328e0
DatabaseLogger::DatabaseLogger(const char* szContext) {
    auto* logging = Context::Globals::GetLogging();
    logging->SetLogFileName(DatabaseFileHash, L"Database.log", 5, nullptr);
    logging->SetTypeEnabled(DatabaseFileHash, true);
    m_Context = szContext;
}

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

namespace GameCore {

DatabaseLogger::~DatabaseLogger() = default;

} // namespace GameCore
