#include "Civ6/Src/GameCore/Shared/Lua_IGameCapabilities.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/inc/GameCore/Game/Capabilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3e7f0
void IGameCapabilities::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lHasCapability, "HasCapability");
}

// Linux XP2 RVA 0x2d3e810
int32 IGameCapabilities::lHasCapability(lua_State* L) {
    bool result = false;
    if (lua_gettop(L) >= 1) {
        if (lua_isnumber(L, 1)) {
            const uint hash = lua_tointeger(L, 1);
            result = GetInstance(L, 1)->HasCapability(hash);
        } else if (lua_isstring(L, 1)) {
            const char* name = lua_tostring(L, 1);
            if (*name) result = GetInstance(L, 1)->HasCapability(name);
        }
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2d3e7e0
Game::Capabilities::Manager* IGameCapabilities::GetInstance(lua_State*, int) {
    return const_cast<Game::Capabilities::Manager*>(&Game::Capabilities::Get());
}

} // namespace GameCore::Lua
