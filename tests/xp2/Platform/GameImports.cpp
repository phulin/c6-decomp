#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"

namespace Database {
class IDatabaseConnection1;
class IDatabaseLogger;
IDatabaseConnection1* CreateConnection(const char*, int, IDatabaseLogger*);
}

// Force the Windows loader to resolve the same C++ names as XP2 without
// needing an initialized Lua VM or opening a game database.
static int (*volatile setMetatable)(lua_State*, const HksObject*, const HksObject*) =
    &hks_obj_setmetatable;
static auto volatile createConnection = &Database::CreateConnection;

extern "C" __declspec(dllexport) bool CheckGameImports() {
    return setMetatable && createConnection && Localization::String::Empty.IsEmpty();
}
