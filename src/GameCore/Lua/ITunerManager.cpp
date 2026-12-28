#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/ITunerManager.hpp"
#include "GameCore/Tuner/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/ITunerManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9d50
const char * ITunerManager::GetInstanceName() { return "DealManager"; }

// Linux XP2 RVA 0x2d3ec20
void ITunerManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lRequestUpdate, "RequestUpdate");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3ec40
int32 ITunerManager::lRequestUpdate(lua_State * L) {
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x2b5a0873, (lua_gettop(L) > 0 ? GameCore::Lua::Utility::GetNumberOrHash(L, 1) : 0)));
    return 0;
}

} // namespace GameCore::Lua
