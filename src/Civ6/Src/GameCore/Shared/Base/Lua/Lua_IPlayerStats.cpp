#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerStats.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdc5a0
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Lua\Lua_IPlayerStats.cpp)", "Shared/Base/Lua/Lua_IPlayerStats.cpp"),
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
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetNumCitiesFollowingReligion(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc860
int32 IPlayerStats::lGetNumFollowers(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetNumFollowers(true, false));
    return 1;
}

// Linux XP2 RVA 0x2cdc8a0
int32 IPlayerStats::lGetNumForeignCitiesFollowingReligion(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetNumForeignCitiesFollowingReligion(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc8e0
int32 IPlayerStats::lGetNumForeignFollowers(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetNumForeignFollowers(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc970
int32 IPlayerStats::lGetNumCitiesFollowingReligionWithWonder(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetNumCitiesFollowingReligionWithWonder(true));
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
