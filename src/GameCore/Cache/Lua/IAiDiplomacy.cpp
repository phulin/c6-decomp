#include "GameCore/Cache/Lua/IAiDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IAiDiplomacy.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276e040
void IAiDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x276e7d0
const char * IAiDiplomacy::GetTypeName() { return "CacheAiDiplomacy"; }

// Linux XP2 RVA 0x276dfd0
void IAiDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiDiplomacy.cpp",
            20, 51, 0) IAiDiplomacy());
    }
}

// Linux XP2 RVA 0x276e050
void IAiDiplomacy::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetDiplomaticScore, 0, "lGetDiplomaticScore", 0);
    lua_setfield(L, t, "GetDiplomaticScore");
    hks_pushnamedcclosure(L, lGetDiplomaticStateIndex, 0, "lGetDiplomaticStateIndex", 0);
    lua_setfield(L, t, "GetDiplomaticStateIndex");
    hks_pushnamedcclosure(L, lGetThreatFrom, 0, "lGetThreatFrom", 0);
    lua_setfield(L, t, "GetThreatFrom");
    hks_pushnamedcclosure(L, lGetTrustFrom, 0, "lGetTrustFrom", 0);
    lua_setfield(L, t, "GetTrustFrom");
    hks_pushnamedcclosure(L, lGetThreatString, 0, "lGetThreatString", 0);
    lua_setfield(L, t, "GetThreatString");
    hks_pushnamedcclosure(L, lGetTrustString, 0, "lGetTrustString", 0);
    lua_setfield(L, t, "GetTrustString");
    hks_pushnamedcclosure(L, lGetDiplomaticModifiers, 0, "lGetDiplomaticModifiers", 0);
    lua_setfield(L, t, "GetDiplomaticModifiers");
    hks_pushnamedcclosure(L, lGetDealItemDesirability, 0, "lGetDealItemDesirability", 0);
    lua_setfield(L, t, "GetDealItemDesirability");
    hks_pushnamedcclosure(L, lGetDealItemDesirabilityString, 0, "lGetDealItemDesirabilityString", 0);
    lua_setfield(L, t, "GetDealItemDesirabilityString");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276e370
int32 IAiDiplomacy::lGetDiplomaticScore(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetDiplomaticScore);
}

// Linux XP2 RVA 0x276e380
int32 IAiDiplomacy::lGetDiplomaticStateIndex(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetDiplomaticStateIndex);
}

// Linux XP2 RVA 0x276e390
int32 IAiDiplomacy::lGetThreatFrom(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetThreatFrom);
}

// Linux XP2 RVA 0x276e3b0
int32 IAiDiplomacy::lGetThreatString(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetThreatString);
}

// Linux XP2 RVA 0x276e3a0
int32 IAiDiplomacy::lGetTrustFrom(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetTrustFrom);
}

// Linux XP2 RVA 0x276e3c0
int32 IAiDiplomacy::lGetTrustString(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::AI::Diplomatic::GetTrustString);
}

} // namespace GameCore::Cache::Lua
