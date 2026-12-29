#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerReligion.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerReligion.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a66c0
void IPlayerReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerReligion.cpp"),
            27, 51, 0) IPlayerReligion());
    }
}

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

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a69a0
int32 IPlayerReligion::lCanAfford(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->CanAfford(lua_tointeger(L, 2), GameCore::Cache::Lua::Utility::GetTypeHash(L, 3), static_cast<GameCore::MilitaryFormationTypes>((lua_isnumber(L, 4) != 0 ? lua_tointeger(L, 4) : 0))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a6960
int32 IPlayerReligion::lGetHolyCityID(lua_State * L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetHolyCityID());
    return 1;
}

} // namespace GameCore::Cache::Lua
