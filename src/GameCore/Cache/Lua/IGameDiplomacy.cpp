#include "GameCore/Cache/Lua/IGameDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Game/DiplomaticRelations.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGameDiplomacy.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b260
const char * IGameDiplomacy::GetTypeName() { return "CacheGameDiplomacy"; }

// Linux XP2 RVA 0x278ba60
void IGameDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x278b9f0
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameDiplomacy.cpp",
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

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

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

} // namespace GameCore::Cache::Lua
