#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerGreatPeoplePoints.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerGreatPeoplePoints.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f580
void IPlayerGreatPeoplePoints::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP1\Cache\XP1_Cache_Lua_IPlayerGreatPeoplePoints.cpp)", "Shared/XP1/Cache/XP1_Cache_Lua_IPlayerGreatPeoplePoints.cpp"),
            19, 51, 0) IPlayerGreatPeoplePoints());
    }
}

// Linux XP2 RVA 0x280f5f0
void IPlayerGreatPeoplePoints::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerGreatPeoplePoints::PushMethods(L, t);
    hks_pushnamedcclosure(L, lIsNoPatronageWith, 0, "lIsNoPatronageWith", 0);
    lua_setfield(L, t, "IsNoPatronageWith");
}

} // namespace GameCore::Cache::Lua::XP1
