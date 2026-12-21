#include "GameCore/Cache/Lua/XP1/IGameDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280e7d0
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IGameDiplomacy.cpp",
            19, 51, 0) IGameDiplomacy());
    }
}

// Linux XP2 RVA 0x280e840
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IGameDiplomacy::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetAllianceBenefitsString, 0, "lGetAllianceBenefitsString", 0);
    lua_setfield(L, t, "GetAllianceBenefitsString");
}

} // namespace GameCore::Cache::Lua::XP1
