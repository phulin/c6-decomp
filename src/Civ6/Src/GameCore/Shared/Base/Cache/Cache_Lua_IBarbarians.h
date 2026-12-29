#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Barbarian { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IBarbarians : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager> {
public:
    // XP2 declaration 0x276efe0
    static void Register(lua_State * L);
    // XP2 declaration 0x276f060
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x276f050
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x276ff30
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x276f590
    static int32 lGetTribeIndexAtLocation(lua_State * L);
    // XP2 declaration 0x276f5a0
    static int32 lGetTribeType(lua_State * L);
    // XP2 declaration 0x276f5b0
    static int32 lGetTribeNameType(lua_State * L);
    // XP2 declaration 0x276f310
    static int32 lGetTribeCampLocation(lua_State * L);
    // XP2 declaration 0x276f5c0
    static int32 lGetTribeConversionPointsRequired(lua_State * L);
    // XP2 declaration 0x276f5d0
    static int32 lGetTribeConversionPoints(lua_State * L);
    // XP2 declaration 0x276f5e0
    static int32 lGetTribeConversionPercent(lua_State * L);
    // XP2 declaration 0x276f370
    static int32 lGetTribeConversionDisabledHelp(lua_State * L);
    // XP2 declaration 0x276f5f0
    static int32 lGetTribeBribeTurnsRemaining(lua_State * L);
    // XP2 declaration 0x276f600
    static int32 lGetTribeInciteTargetPlayer(lua_State * L);
    // XP2 declaration 0x276f610
    static int32 lGetTribeInciteSourcePlayer(lua_State * L);
    // XP2 declaration 0x276f620
    static int32 lGetTribeInciteCost(lua_State * L);
    // XP2 declaration 0x276f400
    static int32 lGetTribeInciteTargets(lua_State * L);
    // XP2 declaration 0x276f500
    static int32 lGetTribeRansomUnit(lua_State * L);
    // XP2 declaration 0x276f630
    static int32 lIsClanExcludeUnitType(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"

namespace GameCore::Cache::Lua {
inline const char * IBarbarians::GetTypeName() { return "CacheBarbarians"; }
}
namespace GameCore::Cache::Lua {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void IBarbarians::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IBarbarians.cpp"),
            26, 51, 0) IBarbarians());
    }
}
}
