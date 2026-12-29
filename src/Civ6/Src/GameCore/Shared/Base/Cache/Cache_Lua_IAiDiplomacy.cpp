#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiDiplomacy.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_Diplomatic.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiDiplomacy.inl"

namespace GameCore::Cache::Lua {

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

// Linux XP2 RVA 0x276e330
int32 IAiDiplomacy::lGetDealItemDesirability(lua_State * L) {
    return 0;
}

// Linux XP2 RVA 0x276e340
int32 IAiDiplomacy::lGetDealItemDesirabilityString(lua_State * L) {
    return 0;
}

// Linux XP2 RVA 0x276e040
void IAiDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
