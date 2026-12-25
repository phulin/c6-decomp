#include <sqlite3.h>

#include "Database/Database.hpp"

// The porting layer makes SQLite's file calls ignore case, as Windows does.
extern "C" void ASL_PatchSQLite3VFS(sqlite3_vfs* files);

bool ms_bDatabaseInitialized;

namespace Database {

// Linux Civ6 VA 0x395b07c
bool Initialize() { return Initialize(nullptr, nullptr); }

// Linux Civ6 VA 0x395b085
bool Initialize(IDatabaseMemoryAllocator* allocator, void (*release)(void*)) {
    MemoryManagement::Initialize(allocator, release);
    ms_bDatabaseInitialized = sqlite3_initialize() == SQLITE_OK;
    ASL_PatchSQLite3VFS(sqlite3_vfs_find(nullptr));
    return ms_bDatabaseInitialized;
}

// Linux Civ6 VA 0x395b0af
bool Shutdown() {
    SetDefaultLogger(nullptr);
    ms_bDatabaseInitialized = false;
    return sqlite3_shutdown() == SQLITE_OK;
}

// Linux Civ6 VA 0x395b0cd
IDatabaseConnection1* CreateConnection(const char* path, int flags, IDatabaseLogger* logger) {
    if (ms_bDatabaseInitialized) {
        sqlite3* database = nullptr;
        if (sqlite3_open_v2(path ? path : ":memory:", &database, flags, nullptr) == SQLITE_OK)
            return new Connection(database, logger);
        if (logger && database) logger->Log(sqlite3_errmsg(database), TYPE_MESSAGE);
        delete logger;
        sqlite3_close_v2(database);
    } else if (logger) {
        logger->Log("Database library has not been initialized.  See Database::Initialize().", TYPE_ERROR);
    }
    return nullptr;
}

} // namespace Database
