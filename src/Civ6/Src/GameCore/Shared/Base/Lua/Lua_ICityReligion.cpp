#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityReligion.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca6330
const char * ICityReligion::GetTypeName() { return "CityReligion"; }

template City::Religion* ScopedInstance<ICityReligion, City::Religion>::GetInstance(lua_State*, int, bool);

// Linux XP2 RVA 0x2ca5f60
void ICityReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetMajorityReligion, 0, "lGetMajorityReligion", 0);
    lua_setfield(L, t, "GetMajorityReligion");
    hks_pushnamedcclosure(L, lGetActivePantheon, 0, "lGetActivePantheon", 0);
    lua_setfield(L, t, "GetActivePantheon");
    hks_pushnamedcclosure(L, lGetNumFollowers, 0, "lGetNumFollowers", 0);
    lua_setfield(L, t, "GetNumFollowers");
    hks_pushnamedcclosure(L, lAddOneFollower, 0, "lAddOneFollower", 0);
    lua_setfield(L, t, "AddOneFollower");
    hks_pushnamedcclosure(L, lSetAllCityToReligion, 0, "lSetAllCityToReligion", 0);
    lua_setfield(L, t, "SetAllCityToReligion");
    hks_pushnamedcclosure(L, lAddReligiousPressure, 0, "lAddReligiousPressure", 0);
    lua_setfield(L, t, "AddReligiousPressure");
    hks_pushnamedcclosure(L, lRemoveOtherReligions, 0, "lRemoveOtherReligions", 0);
    lua_setfield(L, t, "RemoveOtherReligions");
    hks_pushnamedcclosure(L, lRemovePressureOneReligion, 0, "lRemovePressureOneReligion", 0);
    lua_setfield(L, t, "RemovePressureOneReligion");
}

// Linux XP2 RVA 0x2ca60d0
int32 ICityReligion::lGetNumFollowers(lua_State* L) {
    auto* religion = GetInstance(L, 1, true);
    lua_pushinteger(L, religion->GetNumFollowers(ReligionTypes(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2ca6230
int32 ICityReligion::lRemoveOtherReligions(lua_State* L) {
    auto* religion = GetInstance(L, 1, true);
    const auto type = static_cast<ReligionTypes>(lua_tointeger(L, 2));
    const int percent = lua_tointeger(L, 3);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 4));
    religion->RemoveOtherReligions(type, percent, player);
    return 0;
}

// Linux XP2 RVA 0x2ca6120
int32 ICityReligion::lAddOneFollower(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    instance->AddOneFollower(ReligionTypes(lua_tointeger(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ca6160
int32 ICityReligion::lSetAllCityToReligion(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    instance->SetAllCityToReligion(ReligionTypes(lua_tointeger(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ca61a0
int32 ICityReligion::lAddReligiousPressure(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    const auto reason = City::ReligiousFollowerChangeReason(lua_tointeger(L, 2));
    const auto religion = ReligionTypes(lua_tointeger(L, 3));
    const int pressure = lua_tointeger(L, 4);
    const auto player = PlayerTypes(lua_tointeger(L, 5));
    city->AddReligiousPressure(reason, religion, FixedPointT<8>(pressure), player);
    return 0;
}

// Linux XP2 RVA 0x2ca62a0
int32 ICityReligion::lRemovePressureOneReligion(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    const auto religion = ReligionTypes(lua_tointeger(L, 2));
    const int pressure = lua_tointeger(L, 3);
    const auto player = PlayerTypes(lua_tointeger(L, 4));
    city->RemovePressureOneReligion(religion, FixedPointT<8>(pressure), player);
    return 0;
}

// Linux XP2 RVA 0x2ca6320
void ICityReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
