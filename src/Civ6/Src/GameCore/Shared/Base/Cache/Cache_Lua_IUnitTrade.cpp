#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitTrade.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b4900
void IUnitTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IUnitTrade.cpp"),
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
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetLastOriginTradeCityComponentID());
    return 1;
}

// Linux XP2 RVA 0x27b4a30
int32 IUnitTrade::lGetLastDestinationTradeCityComponentID(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetLastDestinationTradeCityComponentID());
    return 1;
}

// Linux XP2 RVA 0x27b4970
void IUnitTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
