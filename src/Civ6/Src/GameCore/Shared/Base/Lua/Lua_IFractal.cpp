#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IFractal.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Fractal_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include <new>

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb1cd0
void IFractal::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x2cb1ce0
int IFractal::pRegister(lua_State* L) {
    lua_getglobal(L, "Fractal");
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 3);
        lua_pushvalue(L, -1);
        lua_setglobal(L, "Fractal");
    }
    hks_pushnamedcclosure(L, lCreate, 0, "lCreate", 0);
    lua_setfield(L, -2, "Create");
    hks_pushnamedcclosure(L, lCreateRifts, 0, "lCreateRifts", 0);
    lua_setfield(L, -2, "CreateRifts");
    return 0;
}

// Linux XP2 RVA 0x2cb2310
static bool HasFlag(lua_State* L, int idx, const char* flag) {
    lua_getfield(L, idx, flag);
    return !lua_isnil(L, -1);
}

// Linux XP2 RVA 0x2cb2040
static int GetFractalFlags(lua_State* L, int idx) {
    luaL_checktype(L, idx, detail::table);
    const int top = lua_gettop(L);
    int flags = 0;
    if (HasFlag(L, idx, "FRAC_WRAP_X")) flags |= 1;
    if (HasFlag(L, idx, "FRAC_WRAP_Y")) flags |= 2;
    if (HasFlag(L, idx, "FRAC_PERCENT")) flags |= 4;
    if (HasFlag(L, idx, "FRAC_POLAR")) flags |= 8;
    if (HasFlag(L, idx, "FRAC_CENTER_RIFT")) flags |= 16;
    if (HasFlag(L, idx, "FRAC_INVERT_HEIGHTS")) flags |= 32;
    lua_settop(L, top);
    return flags;
}

// Linux XP2 RVA 0x2cb1da0
int32 IFractal::lCreate(lua_State* L) {
    auto* value = CreateFractal(L);
    const int width = lua_tointeger(L, 1);
    const int height = lua_tointeger(L, 2);
    const int grain = lua_tointeger(L, 3);
    auto& random = Context::Globals::EditMap()->GetTerrainBuilder().GetRandom();
    const int flags = GetFractalFlags(L, 4);
    const int x = lua_isnil(L, 5) ? 7 : lua_tointeger(L, 5);
    const int y = lua_isnil(L, 6) ? 6 : lua_tointeger(L, 6);
    value->Initialize(width, height, grain, random, flags, nullptr, x, y);
    return 1;
}

// Linux XP2 RVA 0x2cb1ea0
int32 IFractal::lCreateRifts(lua_State* L) {
    auto* value = CreateFractal(L);
    const int width = lua_tointeger(L, 1);
    const int height = lua_tointeger(L, 2);
    const int grain = lua_tointeger(L, 3);
    auto& random = Context::Globals::EditMap()->GetTerrainBuilder().GetRandom();
    const int flags = GetFractalFlags(L, 4);
    auto* rifts = static_cast<Fractal::Instance*>(lua_touserdata(L, 5));
    const int x = luaL_optinteger(L, 6, 7);
    const int y = luaL_optinteger(L, 7, 6);
    value->Initialize(width, height, grain, random, flags, rifts, x, y);
    return 1;
}

// Linux XP2 RVA 0x2cb1f90
int32 IFractal::lBuildRidges(lua_State* L) {
    luaL_checktype(L, 1, 7);
    auto* fractal = static_cast<Fractal::Instance*>(lua_touserdata(L, 1));
    auto& random = Context::Globals::EditMap()->GetTerrainBuilder().GetRandom();
    const int count = lua_tointeger(L, 2);
    const int flags = GetFractalFlags(L, 3);
    const int ridgeWeight = lua_tointeger(L, 4);
    const int fractalWeight = lua_tointeger(L, 5);
    fractal->RidgeBuilder(random, count, flags, ridgeWeight, fractalWeight);
    return 0;
}

// Linux XP2 RVA 0x2cb22e0
int32 IFractal::lDestroy(lua_State* L) {
    luaL_checktype(L, 1, 7);
    static_cast<Fractal::Instance*>(lua_touserdata(L, 1))->~Instance();
    return 0;
}

// Linux XP2 RVA 0x2cb2240
int32 IFractal::lGetHeight(lua_State* L) {
    luaL_checktype(L, 1, 7);
    auto* fractal = static_cast<Fractal::Instance*>(lua_touserdata(L, 1));
    const int top = lua_gettop(L);
    if (top == 2) {
        lua_pushinteger(L, fractal->GetHeightFromPercent(lua_tointeger(L, 2)));
    } else if (top != 3) {
        luaL_error(L, "Invalid number of arguments.");
    } else {
        const int x = lua_tointeger(L, 2);
        const int y = lua_tointeger(L, 3);
        lua_pushinteger(L, fractal->GetHeight(x, y));
    }
    return 1;
}

// Linux XP2 RVA 0x2cb2130
GameCore::Fractal::Instance* IFractal::CreateFractal(lua_State* L) {
    using Fractal = GameCore::Fractal::Instance;
    auto* value = new (lua_newuserdata(L, sizeof(Fractal))) Fractal();
    lua_createtable(L, 0, 0);
    lua_createtable(L, 0, 0);
    lua_pushvalue(L, -3);
    hks_pushnamedcclosure(L, lGetHeight, 1, "lGetHeight", 0);
    lua_setfield(L, -2, "GetHeight");
    lua_pushvalue(L, -3);
    hks_pushnamedcclosure(L, lBuildRidges, 1, "lBuildRidges", 0);
    lua_setfield(L, -2, "BuildRidges");
    lua_setfield(L, -2, "__index");
    hks_pushnamedcclosure(L, lDestroy, 0, "lDestroy", 0);
    lua_setfield(L, -2, "__gc");
    lua_setmetatable(L, -2);
    return value;
}

} // namespace GameCore::Lua
