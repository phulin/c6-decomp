#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore {

// Native base: public Database::IDatabaseLogger
class DatabaseLogger {
public:
    // XP2 declaration 0x2d32960
    // XP2 declaration 0x2d32970
    virtual ~DatabaseLogger();
    // XP2 declaration 0x2d32990
    virtual void Log(const char * szMessage, Database::LogTypes eType);
private:
    xp2::Type<"const unsigned int"> DatabaseFileHash;
    const char * m_Context;  // 0x8
};

} // namespace xp2::GameCore
