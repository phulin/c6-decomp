#include "GameCore/Cache/Lua/IWorldCongress.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Congress/Manager.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/XP2/IGame.hpp"
#include "Platform/Memory.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP2/IGame.cpp.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28126e0
void IGame::RegisterMembers(lua_State * L) {
    GameCore::Cache::Lua::XP1::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetWorldCongress, "GetWorldCongress");
}

// Linux XP2 RVA 0x2812670
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IGame.cpp",
            20, 51, 0) IGame());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2812700
int32 IGame::lGetWorldCongress(lua_State * L) {
    if (GetInstance(L, 0)) {
        GameCore::Cache::Lua::IWorldCongress::Push(L, &GameCore::Cache::Congress::Manager::Edit());
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua::XP2
