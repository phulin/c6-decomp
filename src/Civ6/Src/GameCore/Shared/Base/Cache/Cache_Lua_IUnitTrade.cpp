#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitTrade.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4900
void IUnitTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IUnitTrade.cpp)", "Shared/Base/Cache/Cache_Lua_IUnitTrade.cpp"),
            26, 51, 0) IUnitTrade());
    }
}

// Linux XP2 RVA 0x27b4980
void IUnitTrade::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetLastOriginTradeCityComponentID, 0, "lGetLastOriginTradeCityComponentID", 0);
    lua_setfield(L, t, "GetLastOriginTradeCityComponentID");
    hks_pushnamedcclosure(L, lGetLastDestinationTradeCityComponentID, 0, "lGetLastDestinationTradeCityComponentID", 0);
    lua_setfield(L, t, "GetLastDestinationTradeCityComponentID");
}

// Linux XP2 RVA 0x27b49f0
int32 IUnitTrade::lGetLastOriginTradeCityComponentID(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    ::Lua::Details::Push(L, instance->GetLastOriginTradeCityComponentID());
    return 1;
}

// Linux XP2 RVA 0x27b4a30
int32 IUnitTrade::lGetLastDestinationTradeCityComponentID(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    ::Lua::Details::Push(L, instance->GetLastDestinationTradeCityComponentID());
    return 1;
}

// Linux XP2 RVA 0x27b4970
void IUnitTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
