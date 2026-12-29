#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IInfluenceMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27976f0
void IInfluenceMap::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IInfluenceMap.cpp)", "Shared/Base/Cache/Cache_Lua_IInfluenceMap.cpp"),
            26, 51, 0) IInfluenceMap());
    }
}

// Linux XP2 RVA 0x2797770
void IInfluenceMap::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lFind, 0, "lFind", 0);
    lua_setfield(L, t, "Find");
}

// Linux XP2 RVA 0x27977b0
int32 IInfluenceMap::lFind(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->Find(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x2797760
void IInfluenceMap::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
