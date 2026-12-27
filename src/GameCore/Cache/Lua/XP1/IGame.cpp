#include "GameCore/Cache/Lua/XP1/IGame.hpp"
#include "Platform/Memory.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP1/IGame.cpp.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280df60
void IGame::RegisterMembers(lua_State * L) {
    GameCore::Cache::Lua::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetHistoryManager, "GetHistoryManager");
    RegisterMethod(L, lGetEras, "GetEras");
    RegisterMethod(L, lGetEmergencyManager, "GetEmergencyManager");
}

// Linux XP2 RVA 0x280def0
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGame.cpp",
            22, 51, 0) IGame());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua::XP1
