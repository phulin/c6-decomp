#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerCities.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCities.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f070
void IPlayerCities::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP1\Cache\XP1_Cache_Lua_IPlayerCities.cpp)", "Shared/XP1/Cache/XP1_Cache_Lua_IPlayerCities.cpp"),
            20, 51, 0) IPlayerCities());
    }
}

// Linux XP2 RVA 0x280f0e0
void IPlayerCities::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerCities::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetNextRebelledCity, 0, "lGetNextRebelledCity", 0);
    lua_setfield(L, t, "GetNextRebelledCity");
}

// Linux XP2 RVA 0x280f120
int32 IPlayerCities::lGetNextRebelledCity(lua_State * L) {
    GameCore::Cache::Lua::ICity::Push(L, GetInstance(L, 1, true)->GetNextRebelledCity());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP1
