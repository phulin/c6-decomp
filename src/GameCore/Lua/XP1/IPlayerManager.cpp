#include "GameCore/Lua/XP1/IPlayerManager.hpp"
#include "Platform/Memory.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Lua/XP1/IPlayerManager.cpp.h"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ceac90
void IPlayerManager::RegisterMembers(lua_State * L) {
    GameCore::Lua::IPlayerManager::RegisterMembers(L);
    RegisterMethod(L, lGetFreeCitiesPlayer, "GetFreeCitiesPlayer");
    RegisterMethod(L, lGetFreeCitiesPlayerID, "GetFreeCitiesPlayerID");
}

// Linux XP2 RVA 0x2ceac20
void IPlayerManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayerManager.cpp",
            24, 51, 0) IPlayerManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Lua::XP1
