#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerReligion.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a66c0
void IPlayerReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IPlayerReligion.cpp)", "Shared/Base/Cache/Cache_Lua_IPlayerReligion.cpp"),
            27, 51, 0) IPlayerReligion());
    }
}

// Linux XP2 RVA 0x27a6730
void IPlayerReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a6740
void IPlayerReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetFaithYield, 0, "lGetFaithYield", 0);
    lua_setfield(L, t, "GetFaithYield");
    hks_pushnamedcclosure(L, lGetFaithYieldToolTip, 0, "lGetFaithYieldToolTip", 0);
    lua_setfield(L, t, "GetFaithYieldToolTip");
    hks_pushnamedcclosure(L, lGetFaithBalance, 0, "lGetFaithBalance", 0);
    lua_setfield(L, t, "GetFaithBalance");
    hks_pushnamedcclosure(L, lGetReligionTypeCreated, 0, "lGetReligionTypeCreated", 0);
    lua_setfield(L, t, "GetReligionTypeCreated");
    hks_pushnamedcclosure(L, lGetPantheon, 0, "lGetPantheon", 0);
    lua_setfield(L, t, "GetPantheon");
    hks_pushnamedcclosure(L, lCanCreatePantheon, 0, "lCanCreatePantheon", 0);
    lua_setfield(L, t, "CanCreatePantheon");
    hks_pushnamedcclosure(L, lHasReligiousFoundingUnit, 0, "lHasReligiousFoundingUnit", 0);
    lua_setfield(L, t, "HasReligiousFoundingUnit");
    hks_pushnamedcclosure(L, lHasLaunchedInquisition, 0, "lHasLaunchedInquisition", 0);
    lua_setfield(L, t, "HasLaunchedInquisition");
    hks_pushnamedcclosure(L, lGetReligionInMajorityOfCities, 0, "lGetReligionInMajorityOfCities", 0);
    lua_setfield(L, t, "GetReligionInMajorityOfCities");
    hks_pushnamedcclosure(L, lGetNumBeliefsEarned, 0, "lGetNumBeliefsEarned", 0);
    lua_setfield(L, t, "GetNumBeliefsEarned");
    hks_pushnamedcclosure(L, lGetHolyCityID, 0, "lGetHolyCityID", 0);
    lua_setfield(L, t, "GetHolyCityID");
    hks_pushnamedcclosure(L, lCanAfford, 0, "lCanAfford", 0);
    lua_setfield(L, t, "CanAfford");
}

// Linux XP2 RVA 0x27a6960
int32 IPlayerReligion::lGetHolyCityID(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    ::Lua::Details::Push(L, instance->GetHolyCityID());
    return 1;
}

// Linux XP2 RVA 0x27a69a0
int32 IPlayerReligion::lCanAfford(lua_State * L) {
    auto* pkInstance = GetInstance(L, 1, true);
    const uint uiCityID = lua_tointeger(L, 2);
    const uint eProductionHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 3);
    int eMilitaryFormation = 0;
    if (lua_isnumber(L, 4)) {
        eMilitaryFormation = lua_tointeger(L, 4);
    }
    lua_pushboolean(L, pkInstance->CanAfford(uiCityID, eProductionHash,
        static_cast<GameCore::MilitaryFormationTypes>(eMilitaryFormation)));
    return 1;
}

} // namespace GameCore::Cache::Lua
