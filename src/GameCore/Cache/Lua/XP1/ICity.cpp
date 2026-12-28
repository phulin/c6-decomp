#include "auto/GameCore/Cache/Player/Manager.inl"
#include "auto/GameCore/Cache/City/Instance.inl"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/Lua/IGovernor.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/ICityCulturalIdentity.hpp"
#include "GameCore/Cache/Player/Governors.hpp"
#include "GameCore/Cache/Lua/XP1/ICity.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP1/ICity.cpp.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280d800
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_ICity.cpp",
            38, 51, 0) ICity());
    }
}

// Linux XP2 RVA 0x280d870
void ICity::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::ICity::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetCulturalIdentity, 0, "lGetCulturalIdentity", 0);
    lua_setfield(L, t, "GetCulturalIdentity");
    hks_pushnamedcclosure(L, lGetLoyaltyAdvice, 0, "lGetLoyaltyAdvice", 0);
    lua_setfield(L, t, "GetLoyaltyAdvice");
    hks_pushnamedcclosure(L, lGetAssignedGovernor, 0, "lGetAssignedGovernor", 0);
    lua_setfield(L, t, "GetAssignedGovernor");
    hks_pushnamedcclosure(L, lGetAllAssignedGovernors, 0, "lGetAllAssignedGovernors", 0);
    lua_setfield(L, t, "GetAllAssignedGovernors");
}

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280d940
int32 ICity::lGetCulturalIdentity(lua_State * L) {
    GameCore::Cache::Lua::ICityCulturalIdentity::Push(L, &GetInstance(L, 1, true)->EditCulturalIdentity());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP1
