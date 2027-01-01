#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGovernor.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"

#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IPlayerGovernors.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a39a0
void IPlayerGovernors::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP1\Cache\Cache_Lua_IPlayerGovernors.cpp)", "Shared/XP1/Cache/Cache_Lua_IPlayerGovernors.cpp"),
            32, 51, 0) IPlayerGovernors());
    }
}

// Linux XP2 RVA 0x27a3a10
void IPlayerGovernors::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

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

// Linux XP2 RVA 0x27a3e90
int32 IPlayerGovernors::lHasGovernor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const bool result = instance->HasGovernor(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x27a3ef0
int32 IPlayerGovernors::lIsGovernorEstablished(lua_State * L) {
    bool established = false;
    GetInstance(L, 1, true);
    auto* instance = GameCore::Cache::Lua::IGovernor::GetInstance(L, 2, true);
    if (instance) established = instance->IsEstablished();
    lua_pushboolean(L, established);
    return 1;
}

// Linux XP2 RVA 0x27a3f40
int32 IPlayerGovernors::lGetAssignedGovernor(lua_State * L) {
    const GameCore::Cache::Governor::Instance * pkResult = nullptr;
    auto* instance = GetInstance(L, 1, true);
    auto* instance2 = GameCore::Cache::Lua::ICity::GetInstance(L, 2, true);
    if (instance2) pkResult = instance->GetAssignedGovernor(instance2);
    GameCore::Cache::Lua::IGovernor::Push(L, const_cast<GameCore::Cache::Governor::Instance *>(pkResult));
    return 1;
}

// Linux XP2 RVA 0x27a3fa0
int32 IPlayerGovernors::lGetAssignedCity(lua_State * L) {
    const GameCore::Cache::City::Instance * pkResult = nullptr;
    auto* instance = GetInstance(L, 1, true);
    auto* instance2 = GameCore::Cache::Lua::IGovernor::GetInstance(L, 2, true);
    if (instance2) pkResult = instance->GetAssignedCity(instance2);
    GameCore::Cache::Lua::ICity::Push(L, const_cast<GameCore::Cache::City::Instance *>(pkResult));
    return 1;
}

// Linux XP2 RVA 0x27a4060
int32 IPlayerGovernors::lGetGovernorList(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    eastl::vector<const Governor::Instance*> kGovernors;
    bool bResult = pkInstance->GetGovernorList(&kGovernors);
    lua_pushboolean(L, bResult);
    lua_createtable(L, kGovernors.size(), 0);
    int i = 1;
    for (auto itr = kGovernors.begin(); itr != kGovernors.end(); ++itr) {
        IGovernor::Push(L, const_cast<Governor::Instance*>(*itr));
        lua_rawseti(L, -2, i++);
    }
    return 2;
}

// Linux XP2 RVA 0x27a41a0
int32 IPlayerGovernors::lCanAssignGovernor(lua_State * L) {
    bool bCanAssign = false;
    auto* pkInstance = GetInstance(L, 1, true);

    const int t = lua_gettop(L);
    if (t >= 3) {
        bool bReturnResults = false;
        if (t >= 4) {
            if (lua_isboolean(L, 4)) {
                bReturnResults = lua_toboolean(L, 4);
            }
        }
        const uint eGovernorHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
        auto* pkCity = GameCore::Cache::Lua::ICity::GetInstance(L, 3, true);
        if (pkCity) {
            if (bReturnResults) {
                Data::TypedVariantMap kResults;
                bCanAssign = pkInstance->CanAssignGovernor(GameCore::HashID(eGovernorHash), pkCity, &kResults);
                lua_pushboolean(L, bCanAssign);
                GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, kResults, false);
                return 2;
            }

            bCanAssign = pkInstance->CanAssignGovernor(GameCore::HashID(eGovernorHash), pkCity, nullptr);
            lua_pushboolean(L, bCanAssign);
            return 1;
        }
    }

    lua_pushboolean(L, bCanAssign);
    return 1;
}

// Linux XP2 RVA 0x27a4140
int32 IPlayerGovernors::lGetTurnsToEstablish(lua_State * L) {
    int iTurnsToEstablish = -1;
    auto* pkInstance = GetInstance(L, 1, true);
    const uint eGovernorHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
    if (eGovernorHash != 0) {
        iTurnsToEstablish = pkInstance->GetTurnsToEstablish(GameCore::HashID(eGovernorHash));
    }
    lua_pushinteger(L, iTurnsToEstablish);
    return 1;
}

// Linux XP2 RVA 0x27a4000
int32 IPlayerGovernors::lGetGovernor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    GameCore::Cache::Lua::IGovernor::Push(L, const_cast<GameCore::Cache::Governor::Instance *>(instance->GetGovernor(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)))));
    return 1;
}

// Linux XP2 RVA 0x27a4300
int32 IPlayerGovernors::lCanPromoteGovernor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const bool result = instance->CanPromoteGovernor(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x27a4360
int32 IPlayerGovernors::lCanEarnPromotion(lua_State * L) {
    bool bCanEarn = false;
    auto* pkInstance = GetInstance(L, 1, true);
    const uint eGovernorHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
    const auto* pkGovernor = pkInstance->GetGovernor(GameCore::HashID(eGovernorHash));
    const uint ePromotionHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 3);
    if (pkGovernor) {
        bCanEarn = pkInstance->CanEarnPromotion(GameCore::HashID(eGovernorHash), GameCore::HashID(ePromotionHash));
    }
    lua_pushboolean(L, bCanEarn);
    return 1;
}

} // namespace GameCore::Cache::Lua
