#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "CivTech/Libs/Database/include/Database_Prototypes.h"

namespace GameCore {

class DatabaseLogger : public ::Database::IDatabaseLogger {
    static const unsigned int DatabaseFileHash = 219963701;
    const char * m_Context;
public:
    // XP2 declaration 0x2d328e0
    DatabaseLogger(const char * szContext);
    // XP2 declaration 0x2d32960
    // XP2 declaration 0x2d32970
    virtual ~DatabaseLogger();
    // XP2 declaration 0x2d32990
    virtual void Log(const char * szMessage, ::Database::LogTypes eType);
};

inline DatabaseLogger::~DatabaseLogger() = default;
}
