#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityReligion.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Religion.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityReligion_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277ef60
void ICityReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_ICityReligion.cpp"),
            27, 51, 0) ICityReligion());
    }
}

// Linux XP2 RVA 0x277efe0
void ICityReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lGetMajorityReligion, 0, "lGetMajorityReligion", 0);
    lua_setfield(L, t, "GetMajorityReligion");
    hks_pushnamedcclosure(L, lGetActivePantheon, 0, "lGetActivePantheon", 0);
    lua_setfield(L, t, "GetActivePantheon");
    hks_pushnamedcclosure(L, lGetReligionsInCity, 0, "lGetReligionsInCity", 0);
    lua_setfield(L, t, "GetReligionsInCity");
    hks_pushnamedcclosure(L, lGetReligiousPressureSources, 0, "lGetReligiousPressureSources", 0);
    lua_setfield(L, t, "GetReligiousPressureSources");
    hks_pushnamedcclosure(L, lGetPressureFromCity, 0, "lGetPressureFromCity", 0);
    lua_setfield(L, t, "GetPressureFromCity");
    hks_pushnamedcclosure(L, lGetTotalPressureOnCity, 0, "lGetTotalPressureOnCity", 0);
    lua_setfield(L, t, "GetTotalPressureOnCity");
    hks_pushnamedcclosure(L, lGetNextReligion, 0, "lGetNextReligion", 0);
    lua_setfield(L, t, "GetNextReligion");
    hks_pushnamedcclosure(L, lGetTurnsToNextReligion, 0, "lGetTurnsToNextReligion", 0);
    lua_setfield(L, t, "GetTurnsToNextReligion");
}

// Linux XP2 RVA 0x277f180
int32 ICityReligion::lGetCity(lua_State* L) {
    ICity::Push(L, GetInstance(L, 1, true)->GetCity());
    return 1;
}

// Linux XP2 RVA 0x277f1b0
int32 ICityReligion::lGetReligionsInCity(lua_State* L) {
    auto* religion = GetInstance(L, 1, true);
    eastl::vector<CityReligion::Reflection::ReligionInCity1, eastl::allocator> religions;
    religion->GetReligionsInCity(religions);
    lua_createtable(L, religions.size(), 0);
    int index = 1;
    for (const auto& entry : religions) {
        lua_createtable(L, 0, 3);
        lua_pushinteger(L, static_cast<int>(entry.m_eReligion));
        lua_setfield(L, -2, "Religion");
        lua_pushinteger(L, entry.m_iFollowers);
        lua_setfield(L, -2, "Followers");
        lua_pushnumber(L, entry.m_xPressure.AsFloat());
        lua_setfield(L, -2, "Pressure");
        lua_rawseti(L, -2, index);
        ++index;
    }
    return 1;
}

// Linux XP2 RVA 0x277f300
int32 ICityReligion::lGetReligiousPressureSources(lua_State* L) {
    const auto& sources = GetInstance(L, 1, true)->GetReligiousPressureSources();
    lua_createtable(L, sources.size(), 0);
    int index = 1;
    for (const auto& source : sources) {
        lua_createtable(L, 0, 6);
        lua_pushinteger(L, static_cast<int>(source.kCityID.GetOwner()));
        lua_setfield(L, -2, "CityOwner");
        lua_pushinteger(L, source.kCityID.GetID());
        lua_setfield(L, -2, "CityID");
        lua_pushinteger(L, static_cast<int>(source.eReligionType));
        lua_setfield(L, -2, "ReligionType");
        lua_pushnumber(L, source.xReligiousPressureTotal.AsFloat());
        lua_setfield(L, -2, "ReligiousPressureTotal");
        lua_pushnumber(L, source.xReligiousPressureFromCity.AsFloat());
        lua_setfield(L, -2, "ReligiousPressureFromCity");
        lua_pushnumber(L, source.xReligiousPressureFromTrade.AsFloat());
        lua_setfield(L, -2, "ReligiousPressureFromTrade");
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x277efd0
void ICityReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
