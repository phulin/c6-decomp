#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerStats.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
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
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdc5a0
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IPlayerStats.cpp"),
            26, 51, 0) IPlayerStats());
    }
}

// Linux XP2 RVA 0x2cdc620
void IPlayerStats::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetNumCitiesFollowingReligion, 0, "lGetNumCitiesFollowingReligion", 0);
    lua_setfield(L, t, "GetNumCitiesFollowingReligion");
    hks_pushnamedcclosure(L, lGetNumMyCitiesFollowingSpecificReligion, 0, "lGetNumMyCitiesFollowingSpecificReligion", 0);
    lua_setfield(L, t, "GetNumMyCitiesFollowingSpecificReligion");
    hks_pushnamedcclosure(L, lGetNumFollowers, 0, "lGetNumFollowers", 0);
    lua_setfield(L, t, "GetNumFollowers");
    hks_pushnamedcclosure(L, lGetNumForeignCitiesFollowingReligion, 0, "lGetNumForeignCitiesFollowingReligion", 0);
    lua_setfield(L, t, "GetNumForeignCitiesFollowingReligion");
    hks_pushnamedcclosure(L, lGetNumForeignFollowers, 0, "lGetNumForeignFollowers", 0);
    lua_setfield(L, t, "GetNumForeignFollowers");
    hks_pushnamedcclosure(L, lGetNumBeliefsInReligion, 0, "lGetNumBeliefsInReligion", 0);
    lua_setfield(L, t, "GetNumBeliefsInReligion");
    hks_pushnamedcclosure(L, lGetNumDistrictsFollowingReligion, 0, "lGetNumDistrictsFollowingReligion", 0);
    lua_setfield(L, t, "GetNumDistrictsFollowingReligion");
    hks_pushnamedcclosure(L, lGetNumCitiesFollowingReligionWithWonder, 0, "lGetNumCitiesFollowingReligionWithWonder", 0);
    lua_setfield(L, t, "GetNumCitiesFollowingReligionWithWonder");
    hks_pushnamedcclosure(L, lUpdateMaxMeleeStrengthTrained, 0, "lUpdateMaxMeleeStrengthTrained", 0);
    lua_setfield(L, t, "UpdateMaxMeleeStrengthTrained");
    hks_pushnamedcclosure(L, lUpdateMaxRangedStrengthTrained, 0, "lUpdateMaxRangedStrengthTrained", 0);
    lua_setfield(L, t, "UpdateMaxRangedStrengthTrained");
    hks_pushnamedcclosure(L, lUpdateMaxBombardStrengthTrained, 0, "lUpdateMaxBombardStrengthTrained", 0);
    lua_setfield(L, t, "UpdateMaxBombardStrengthTrained");
}

// Linux XP2 RVA 0x2cdc820
int32 IPlayerStats::lGetNumCitiesFollowingReligion(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetNumCitiesFollowingReligion(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc860
int32 IPlayerStats::lGetNumFollowers(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetNumFollowers(true, false));
    return 1;
}

// Linux XP2 RVA 0x2cdc8a0
int32 IPlayerStats::lGetNumForeignCitiesFollowingReligion(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetNumForeignCitiesFollowingReligion(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc8e0
int32 IPlayerStats::lGetNumForeignFollowers(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetNumForeignFollowers(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc970
int32 IPlayerStats::lGetNumCitiesFollowingReligionWithWonder(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetNumCitiesFollowingReligionWithWonder(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc920
int32 IPlayerStats::lGetNumDistrictsFollowingReligion(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetNumDistrictsFollowingReligion(DistrictTypes(lua_tointeger(L, 2)), true));
    return 1;
}

// Linux XP2 RVA 0x2cdc610
void IPlayerStats::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
