#include "GameCore/Cache/Lua/IBarbarians.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Barbarian/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IBarbarians.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276f050
void IBarbarians::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x276ff30
const char * IBarbarians::GetTypeName() { return "CacheBarbarians"; }

// Linux XP2 RVA 0x276efe0
void IBarbarians::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IBarbarians.cpp",
            26, 51, 0) IBarbarians());
    }
}

// Linux XP2 RVA 0x276f060
void IBarbarians::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetTribeIndexAtLocation, 0, "lGetTribeIndexAtLocation", 0);
    lua_setfield(L, t, "GetTribeIndexAtLocation");
    hks_pushnamedcclosure(L, lGetTribeType, 0, "lGetTribeType", 0);
    lua_setfield(L, t, "GetTribeType");
    hks_pushnamedcclosure(L, lGetTribeNameType, 0, "lGetTribeNameType", 0);
    lua_setfield(L, t, "GetTribeNameType");
    hks_pushnamedcclosure(L, lGetTribeCampLocation, 0, "lGetTribeCampLocation", 0);
    lua_setfield(L, t, "GetTribeCampLocation");
    hks_pushnamedcclosure(L, lGetTribeConversionPointsRequired, 0, "lGetTribeConversionPointsRequired", 0);
    lua_setfield(L, t, "GetTribeConversionPointsRequired");
    hks_pushnamedcclosure(L, lGetTribeConversionPoints, 0, "lGetTribeConversionPoints", 0);
    lua_setfield(L, t, "GetTribeConversionPoints");
    hks_pushnamedcclosure(L, lGetTribeConversionPercent, 0, "lGetTribeConversionPercent", 0);
    lua_setfield(L, t, "GetTribeConversionPercent");
    hks_pushnamedcclosure(L, lGetTribeConversionDisabledHelp, 0, "lGetTribeConversionDisabledHelp", 0);
    lua_setfield(L, t, "GetTribeConversionDisabledHelp");
    hks_pushnamedcclosure(L, lGetTribeBribeTurnsRemaining, 0, "lGetTribeBribeTurnsRemaining", 0);
    lua_setfield(L, t, "GetTribeBribeTurnsRemaining");
    hks_pushnamedcclosure(L, lGetTribeInciteTargetPlayer, 0, "lGetTribeInciteTargetPlayer", 0);
    lua_setfield(L, t, "GetTribeInciteTargetPlayer");
    hks_pushnamedcclosure(L, lGetTribeInciteSourcePlayer, 0, "lGetTribeInciteSourcePlayer", 0);
    lua_setfield(L, t, "GetTribeInciteSourcePlayer");
    hks_pushnamedcclosure(L, lGetTribeInciteCost, 0, "lGetTribeInciteCost", 0);
    lua_setfield(L, t, "GetTribeInciteCost");
    hks_pushnamedcclosure(L, lGetTribeInciteTargets, 0, "lGetTribeInciteTargets", 0);
    lua_setfield(L, t, "GetTribeInciteTargets");
    hks_pushnamedcclosure(L, lGetTribeRansomUnit, 0, "lGetTribeRansomUnit", 0);
    lua_setfield(L, t, "GetTribeRansomUnit");
    hks_pushnamedcclosure(L, lIsClanExcludeUnitType, 0, "lIsClanExcludeUnitType", 0);
    lua_setfield(L, t, "IsClanExcludeUnitType");
}

} // namespace GameCore::Cache::Lua
