#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameDiplomacy.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Diplomacy.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b9f0
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IGameDiplomacy.cpp)", "Shared/Base/Cache/Cache_Lua_IGameDiplomacy.cpp"),
            25, 51, 0) IGameDiplomacy());
    }
}

// Linux XP2 RVA 0x278ba70
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetMinPeaceDuration, 0, "lGetMinPeaceDuration", 0);
    lua_setfield(L, t, "GetMinPeaceDuration");
    hks_pushnamedcclosure(L, lGetDenounceTimeLimit, 0, "lGetDenounceTimeLimit", 0);
    lua_setfield(L, t, "GetDenounceTimeLimit");
}

// Linux XP2 RVA 0x278bb10
int32 IGameDiplomacy::lGetDenounceTimeLimit(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetDenounceTimeLimit());
    return 1;
}

// Linux XP2 RVA 0x278bae0
int32 IGameDiplomacy::lGetMinPeaceDuration(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetMinPeaceDuration());
    return 1;
}

// Linux XP2 RVA 0x278ba60
void IGameDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
