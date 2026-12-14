#include "GameCore/Lua/Utility/functions.hpp"

namespace GameCore::Lua::Utility {

// Linux XP2 RVA 0x2ce78b0
bool CallHook(Host& host, Interfaces::IScriptSystem1& scripts, const char* name,
              Interfaces::IScriptSystemArgs1* args, bool& value) {
    const bool held = host.GetEngineUtility().HasGameCoreLock();
    if (held) host.GetEngineUtility().ReleaseGameCoreLock();
    const bool called = scripts.CallHook(name, args, value);
    if (held) host.GetEngineUtility().GetGameCoreLock();
    return called;
}

} // namespace GameCore::Lua::Utility
