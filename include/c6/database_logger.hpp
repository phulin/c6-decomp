#pragma once

#if 0 // XP2 scaffold
// GameCore::DatabaseLogger
namespace GameCore {
class DatabaseLogger : public Database::IDatabaseLogger {
public:
    // XP2 declaration 0x2d328e0
    DatabaseLogger(const char * szContext);
    // XP2 declaration 0x2d32960
    // XP2 declaration 0x2d32970
    virtual ~DatabaseLogger();  // virtual slot 0
    // XP2 declaration 0x2d32990
    virtual void Log(const char * szMessage, Database::LogTypes eType);  // virtual slot 2
private:
    static const unsigned int DatabaseFileHash = 219963701;
    const char * m_Context;  // offset 0x8
};
}
#endif // XP2 scaffold
