#include "GameCore/Lua/XP1/ICityManager.hpp"
#include "Platform/Memory.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Lua/XP1/ICityManager.cpp.h"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea100
void ICityManager::RegisterMembers(lua_State * L) {
    GameCore::Lua::ICityManager::RegisterMembers(L);
    RegisterMethod(L, lGetFreeCityAt, "GetFreeCityAt");
}

// Linux XP2 RVA 0x2cea090
void ICityManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_ICityManager.cpp",
            23, 51, 0) ICityManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Lua::XP1
