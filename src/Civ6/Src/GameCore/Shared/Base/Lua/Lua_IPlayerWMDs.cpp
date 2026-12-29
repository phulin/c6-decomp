#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerWMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf370
void IPlayerWMDs::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetWeaponCount, 0, "lGetWeaponCount", 0);
    lua_setfield(L, t, "GetWeaponCount");
    hks_pushnamedcclosure(L, lCanDeployWMD, 0, "lCanDeployWMD", 0);
    lua_setfield(L, t, "CanDeployWMD");
    hks_pushnamedcclosure(L, lChangeWeaponCount, 0, "lChangeWeaponCount", 0);
    lua_setfield(L, t, "ChangeWeaponCount");
}

// Linux XP2 RVA 0x2cdf450
int32 IPlayerWMDs::lCanDeployWMD(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    lua_pushinteger(L, instance->GetWeaponCount(static_cast<GameCore::WMDTypes>(numberOrHash)));
    lua_pushboolean(L, instance->CanDeployWMD(static_cast<GameCore::WMDTypes>(numberOrHash)));
    return 1;
}

// Linux XP2 RVA 0x2cdf400
int32 IPlayerWMDs::lGetWeaponCount(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetWeaponCount(static_cast<GameCore::WMDTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2cdf4b0
int32 IPlayerWMDs::lChangeWeaponCount(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->ChangeWeaponCount(static_cast<GameCore::WMDTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2)), lua_tointeger(L, 3));
    return 0;
}

// Linux XP2 RVA 0x2cdf500
void IPlayerWMDs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
