#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGovernor.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IPlayerGovernors.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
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
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGovernor.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IPlayerGovernors.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a39a0
void IPlayerGovernors::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_CACHE("Cache_Lua_IPlayerGovernors.cpp"),
            32, 51, 0) IPlayerGovernors());
    }
}

// Linux XP2 RVA 0x27a3a20
void IPlayerGovernors::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetGovernorPoints, 0, "lGetGovernorPoints", 0);
    lua_setfield(L, t, "GetGovernorPoints");
    hks_pushnamedcclosure(L, lCanAppoint, 0, "lCanAppoint", 0);
    lua_setfield(L, t, "CanAppoint");
    hks_pushnamedcclosure(L, lCanAppointGovernor, 0, "lCanAppointGovernor", 0);
    lua_setfield(L, t, "CanAppointGovernor");
    hks_pushnamedcclosure(L, lCanEverAppointGovernor, 0, "lCanEverAppointGovernor", 0);
    lua_setfield(L, t, "CanEverAppointGovernor");
    hks_pushnamedcclosure(L, lCanPromote, 0, "lCanPromote", 0);
    lua_setfield(L, t, "CanPromote");
    hks_pushnamedcclosure(L, lGetGovernorPointsSpent, 0, "lGetGovernorPointsSpent", 0);
    lua_setfield(L, t, "GetGovernorPointsSpent");
    hks_pushnamedcclosure(L, lHasGovernor, 0, "lHasGovernor", 0);
    lua_setfield(L, t, "HasGovernor");
    hks_pushnamedcclosure(L, lIsGovernorEstablished, 0, "lIsGovernorEstablished", 0);
    lua_setfield(L, t, "IsGovernorEstablished");
    hks_pushnamedcclosure(L, lGetAssignedGovernor, 0, "lGetAssignedGovernor", 0);
    lua_setfield(L, t, "GetAssignedGovernor");
    hks_pushnamedcclosure(L, lGetAssignedCity, 0, "lGetAssignedCity", 0);
    lua_setfield(L, t, "GetAssignedCity");
    hks_pushnamedcclosure(L, lGetGovernor, 0, "lGetGovernor", 0);
    lua_setfield(L, t, "GetGovernor");
    hks_pushnamedcclosure(L, lGetGovernorList, 0, "lGetGovernorList", 0);
    lua_setfield(L, t, "GetGovernorList");
    hks_pushnamedcclosure(L, lGetTurnsToEstablish, 0, "lGetTurnsToEstablish", 0);
    lua_setfield(L, t, "GetTurnsToEstablish");
    hks_pushnamedcclosure(L, lGetBaseTurnsUntilEstablished, 0, "lGetBaseTurnsUntilEstablished", 0);
    lua_setfield(L, t, "GetBaseTurnsUntilEstablished");
    hks_pushnamedcclosure(L, lCanAssignGovernor, 0, "lCanAssignGovernor", 0);
    lua_setfield(L, t, "CanAssignGovernor");
    hks_pushnamedcclosure(L, lCanPromoteGovernor, 0, "lCanPromoteGovernor", 0);
    lua_setfield(L, t, "CanPromoteGovernor");
    hks_pushnamedcclosure(L, lCanEarnPromotion, 0, "lCanEarnPromotion", 0);
    lua_setfield(L, t, "CanEarnPromotion");
    hks_pushnamedcclosure(L, lHasTitleBeenConsidered, 0, "lHasTitleBeenConsidered", 0);
    lua_setfield(L, t, "HasTitleBeenConsidered");
    hks_pushnamedcclosure(L, lSetTitleConsidered, 0, "lSetTitleConsidered", 0);
    lua_setfield(L, t, "SetTitleConsidered");
    hks_pushnamedcclosure(L, lGetSecretSociety, 0, "lGetSecretSociety", 0);
    lua_setfield(L, t, "GetSecretSociety");
    hks_pushnamedcclosure(L, lIsAwareOfSecretSociety, 0, "lIsAwareOfSecretSociety", 0);
    lua_setfield(L, t, "IsAwareOfSecretSociety");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3e90
int32 IPlayerGovernors::lHasGovernor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const bool result = instance->HasGovernor(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushboolean(L, result);
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a4360
int32 IPlayerGovernors::lCanEarnPromotion(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
    lua_pushboolean(L, instance->GetGovernor(GameCore::HashID(typeHash)) && instance->CanEarnPromotion(GameCore::HashID(typeHash), GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 3))));
    return 1;
}

// Linux XP2 RVA 0x27a4140
int32 IPlayerGovernors::lGetTurnsToEstablish(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
    lua_pushinteger(L, (typeHash != 0 ? instance->GetTurnsToEstablish(GameCore::HashID(typeHash)) : -1));
    return 1;
}

// Linux XP2 RVA 0x27a3ef0
int32 IPlayerGovernors::lIsGovernorEstablished(lua_State * L) {
    GetInstance(L, 1, true);
    auto* instance = GameCore::Cache::Lua::IGovernor::GetInstance(L, 2, true);
    lua_pushboolean(L, instance ? instance->IsEstablished() : false);
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a41a0
int32 IPlayerGovernors::lCanAssignGovernor(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_gettop(L);
    if (value >= 3) {
        if (value != 3) {
            result = (lua_isboolean(L, 4) != 0 ? lua_toboolean(L, 4) : 0);
        } else {
            result = 0;
        }
        const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
        auto* instance2 = GameCore::Cache::Lua::ICity::GetInstance(L, 3, true);
        if (instance2) {
            if (result != 0) {
                Data::TypedVariantMap typedVariantMap;
                lua_pushboolean(L, instance->CanAssignGovernor(GameCore::HashID(typeHash), instance2, &typedVariantMap));
                auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
                scriptSystem->PushDataVariantMapOrNil(L, typedVariantMap, false);
                return 2;
            }
            lua_pushboolean(L, instance->CanAssignGovernor(GameCore::HashID(typeHash), instance2, nullptr));
            return 1;
        }
        lua_pushboolean(L, 0);
        return 1;
    }
    lua_pushboolean(L, 0);
    return 1;
}

// Linux XP2 RVA 0x27a3fa0
int32 IPlayerGovernors::lGetAssignedCity(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto* instance2 = GameCore::Cache::Lua::IGovernor::GetInstance(L, 2, true);
    GameCore::Cache::Lua::ICity::Push(L, const_cast<GameCore::Cache::City::Instance *>((instance2 ? instance->GetAssignedCity(instance2) : nullptr)));
    return 1;
}

// Linux XP2 RVA 0x27a3f40
int32 IPlayerGovernors::lGetAssignedGovernor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto* instance2 = GameCore::Cache::Lua::ICity::GetInstance(L, 2, true);
    GameCore::Cache::Lua::IGovernor::Push(L, const_cast<GameCore::Cache::Governor::Instance *>((instance2 ? instance->GetAssignedGovernor(instance2) : nullptr)));
    return 1;
}

// Linux XP2 RVA 0x27a4000
int32 IPlayerGovernors::lGetGovernor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Cache::Lua::IGovernor::Push(L, const_cast<GameCore::Cache::Governor::Instance *>(instance->GetGovernor(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3dd0
int32 IPlayerGovernors::lCanAppointGovernor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const bool result = instance->CanAppointGovernor(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x27a3e30
int32 IPlayerGovernors::lCanEverAppointGovernor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const bool result = instance->CanEverAppointGovernor(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x27a4300
int32 IPlayerGovernors::lCanPromoteGovernor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const bool result = instance->CanPromoteGovernor(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushboolean(L, result);
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a44a0
int32 IPlayerGovernors::lGetSecretSociety(lua_State * L) {
    return BasicLuaMethod<GameCore::HashID>(L, &GameCore::Cache::Player::Governors::GetSecretSociety);
}

// Linux XP2 RVA 0x27a44b0
int32 IPlayerGovernors::lIsAwareOfSecretSociety(lua_State * L) {
    return BasicLuaMethod<bool, GameCore::HashID>(L, &GameCore::Cache::Player::Governors::IsAwareOfSecretSociety);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a4060
int32 IPlayerGovernors::lGetGovernorList(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    eastl::vector<const GameCore::Cache::Governor::Instance*> governors;
    lua_pushboolean(L, instance->GetGovernorList(&governors));
    lua_createtable(L, governors.size(), 0);
    int i = 1;
    for (auto* governor : governors) {
        GameCore::Cache::Lua::IGovernor::Push(L, const_cast<GameCore::Cache::Governor::Instance*>(governor));
        lua_rawseti(L, -2, i++);
    }
    return 2;
}

} // namespace GameCore::Cache::Lua
