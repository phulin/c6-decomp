#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerResources.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb9f0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP2\Lua\XP2_Lua_IPlayerResources.cpp)", "Shared/XP2/Lua/XP2_Lua_IPlayerResources.cpp"),
            28, 51, 0) IPlayerResources());
    }
}

// Linux XP2 RVA 0x2ceba60
void IPlayerResources::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerResources::PushMethods(L, t);
    hks_pushnamedcclosure(L, lChangeResourceAmount, 0, "lChangeResourceAmount", 0);
    lua_setfield(L, t, "ChangeResourceAmount");
}

// Linux XP2 RVA 0x2cebaa0
int32 IPlayerResources::lChangeResourceAmount(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
#ifdef _MSC_VER
    const auto resource = static_cast<GameCore::ResourceTypes>(lua_tointeger(L, 2));
    instance->ChangeResourceAmount(resource, static_cast<GameCore::ResourceOwnershipTypes>(0), lua_tointeger(L, 3));
#else
    instance->ChangeResourceAmount(static_cast<GameCore::ResourceTypes>(lua_tointeger(L, 2)), static_cast<GameCore::ResourceOwnershipTypes>(0), lua_tointeger(L, 3));
#endif
    return 0;
}

} // namespace GameCore::Lua::XP2
