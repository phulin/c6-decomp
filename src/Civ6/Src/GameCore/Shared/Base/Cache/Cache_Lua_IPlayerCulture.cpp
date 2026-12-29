#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCulture.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCulture.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279f370
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerCulture.cpp"),
            34, 51, 0) IPlayerCulture());
    }
}

// Linux XP2 RVA 0x279f3f0
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCultureYield, 0, "lGetCultureYield", 0);
    lua_setfield(L, t, "GetCultureYield");
    hks_pushnamedcclosure(L, lGetCultureYieldToolTip, 0, "lGetCultureYieldToolTip", 0);
    lua_setfield(L, t, "GetCultureYieldToolTip");
    hks_pushnamedcclosure(L, lGetLifetimeCulture, 0, "lGetLifetimeCulture", 0);
    lua_setfield(L, t, "GetLifetimeCulture");
    hks_pushnamedcclosure(L, lGetStaycationers, 0, "lGetStaycationers", 0);
    lua_setfield(L, t, "GetStaycationers");
    hks_pushnamedcclosure(L, lGetTouristsTo, 0, "lGetTouristsTo", 0);
    lua_setfield(L, t, "GetTouristsTo");
    hks_pushnamedcclosure(L, lGetTouristsFrom, 0, "lGetTouristsFrom", 0);
    lua_setfield(L, t, "GetTouristsFrom");
    hks_pushnamedcclosure(L, lGetTouristsFromTooltip, 0, "lGetTouristsFromTooltip", 0);
    lua_setfield(L, t, "GetTouristsFromTooltip");
    hks_pushnamedcclosure(L, lGetCurrentGovernment, 0, "lGetCurrentGovernment", 0);
    lua_setfield(L, t, "GetCurrentGovernment");
    hks_pushnamedcclosure(L, lIsInAnarchy, 0, "lIsInAnarchy", 0);
    lua_setfield(L, t, "IsInAnarchy");
    hks_pushnamedcclosure(L, lGetNumPolicySlots, 0, "lGetNumPolicySlots", 0);
    lua_setfield(L, t, "GetNumPolicySlots");
    hks_pushnamedcclosure(L, lGetNumPolicySlotsOpen, 0, "lGetNumPolicySlotsOpen", 0);
    lua_setfield(L, t, "GetNumPolicySlotsOpen");
    hks_pushnamedcclosure(L, lGetNumPoliciesUnlocked, 0, "lGetNumPoliciesUnlocked", 0);
    lua_setfield(L, t, "GetNumPoliciesUnlocked");
    hks_pushnamedcclosure(L, lGetExtraTradeRouteTourismModifier, 0, "lGetExtraTradeRouteTourismModifier", 0);
    lua_setfield(L, t, "GetExtraTradeRouteTourismModifier");
    hks_pushnamedcclosure(L, lGetSlotType, 0, "lGetSlotType", 0);
    lua_setfield(L, t, "GetSlotType");
    hks_pushnamedcclosure(L, lGetSlotPolicy, 0, "lGetSlotPolicy", 0);
    lua_setfield(L, t, "GetSlotPolicy");
    hks_pushnamedcclosure(L, lIsPolicyUnlocked, 0, "lIsPolicyUnlocked", 0);
    lua_setfield(L, t, "IsPolicyUnlocked");
    hks_pushnamedcclosure(L, lIsPolicyObsolete, 0, "lIsPolicyObsolete", 0);
    lua_setfield(L, t, "IsPolicyObsolete");
    hks_pushnamedcclosure(L, lIsPolicyActive, 0, "lIsPolicyActive", 0);
    lua_setfield(L, t, "IsPolicyActive");
    hks_pushnamedcclosure(L, lRequestEnactPolicy, 0, "lRequestEnactPolicy", 0);
    lua_setfield(L, t, "RequestEnactPolicy");
    hks_pushnamedcclosure(L, lRequestPolicyChanges, 0, "lRequestPolicyChanges", 0);
    lua_setfield(L, t, "RequestPolicyChanges");
    hks_pushnamedcclosure(L, lRequestClearSlot, 0, "lRequestClearSlot", 0);
    lua_setfield(L, t, "RequestClearSlot");
    hks_pushnamedcclosure(L, lGetEnactPolicyCost, 0, "lGetEnactPolicyCost", 0);
    lua_setfield(L, t, "GetEnactPolicyCost");
    hks_pushnamedcclosure(L, lCanSlotPolicy, 0, "lCanSlotPolicy", 0);
    lua_setfield(L, t, "CanSlotPolicy");
    hks_pushnamedcclosure(L, lIsGovernmentUnlocked, 0, "lIsGovernmentUnlocked", 0);
    lua_setfield(L, t, "IsGovernmentUnlocked");
    hks_pushnamedcclosure(L, lGetAnarchyTurns, 0, "lGetAnarchyTurns", 0);
    lua_setfield(L, t, "GetAnarchyTurns");
    hks_pushnamedcclosure(L, lGetAnarchyEndTurn, 0, "lGetAnarchyEndTurn", 0);
    lua_setfield(L, t, "GetAnarchyEndTurn");
    hks_pushnamedcclosure(L, lCanChangeGovernment, 0, "lCanChangeGovernment", 0);
    lua_setfield(L, t, "CanChangeGovernment");
    hks_pushnamedcclosure(L, lCanChangeGovernmentAtAll, 0, "lCanChangeGovernmentAtAll", 0);
    lua_setfield(L, t, "CanChangeGovernmentAtAll");
    hks_pushnamedcclosure(L, lRequestChangeGovernment, 0, "lRequestChangeGovernment", 0);
    lua_setfield(L, t, "RequestChangeGovernment");
    hks_pushnamedcclosure(L, lGetProgressingCivic, 0, "lGetProgressingCivic", 0);
    lua_setfield(L, t, "GetProgressingCivic");
    hks_pushnamedcclosure(L, lGetTurnsLeft, 0, "lGetTurnsLeft", 0);
    lua_setfield(L, t, "GetTurnsLeft");
    hks_pushnamedcclosure(L, lGetTurnsToProgressCivic, 0, "lGetTurnsToProgressCivic", 0);
    lua_setfield(L, t, "GetTurnsToProgressCivic");
    hks_pushnamedcclosure(L, lHasCivic, 0, "lHasCivic", 0);
    lua_setfield(L, t, "HasCivic");
    hks_pushnamedcclosure(L, lGetCulturalProgress, 0, "lGetCulturalProgress", 0);
    lua_setfield(L, t, "GetCulturalProgress");
    hks_pushnamedcclosure(L, lGetCultureCost, 0, "lGetCultureCost", 0);
    lua_setfield(L, t, "GetCultureCost");
    hks_pushnamedcclosure(L, lGetCivicPath, 0, "lGetCivicPath", 0);
    lua_setfield(L, t, "GetCivicPath");
    hks_pushnamedcclosure(L, lGetCivicQueue, 0, "lGetCivicQueue", 0);
    lua_setfield(L, t, "GetCivicQueue");
    hks_pushnamedcclosure(L, lCanProgress, 0, "lCanProgress", 0);
    lua_setfield(L, t, "CanProgress");
    hks_pushnamedcclosure(L, lCanTriggerBoost, 0, "lCanTriggerBoost", 0);
    lua_setfield(L, t, "CanTriggerBoost");
    hks_pushnamedcclosure(L, lHasBoostBeenTriggered, 0, "lHasBoostBeenTriggered", 0);
    lua_setfield(L, t, "HasBoostBeenTriggered");
    hks_pushnamedcclosure(L, lCivicCompletedThisTurn, 0, "lCivicCompletedThisTurn", 0);
    lua_setfield(L, t, "CivicCompletedThisTurn");
    hks_pushnamedcclosure(L, lGetCivicCompletedThisTurn, 0, "lGetCivicCompletedThisTurn", 0);
    lua_setfield(L, t, "GetCivicCompletedThisTurn");
    hks_pushnamedcclosure(L, lCivicUnlocksGovernment, 0, "lCivicUnlocksGovernment", 0);
    lua_setfield(L, t, "CivicUnlocksGovernment");
    hks_pushnamedcclosure(L, lPolicyChangeMade, 0, "lPolicyChangeMade", 0);
    lua_setfield(L, t, "PolicyChangeMade");
    hks_pushnamedcclosure(L, lGovernmentChangeMade, 0, "lGovernmentChangeMade", 0);
    lua_setfield(L, t, "GovernmentChangeMade");
    hks_pushnamedcclosure(L, lGovernmentChangeConsidered, 0, "lGovernmentChangeConsidered", 0);
    lua_setfield(L, t, "GovernmentChangeConsidered");
    hks_pushnamedcclosure(L, lSetGovernmentChangeConsidered, 0, "lSetGovernmentChangeConsidered", 0);
    lua_setfield(L, t, "SetGovernmentChangeConsidered");
    hks_pushnamedcclosure(L, lGetCostToUnlockPolicies, 0, "lGetCostToUnlockPolicies", 0);
    lua_setfield(L, t, "GetCostToUnlockPolicies");
    hks_pushnamedcclosure(L, lGetFlatBonus, 0, "lGetFlatBonus", 0);
    lua_setfield(L, t, "GetFlatBonus");
    hks_pushnamedcclosure(L, lGetIncrementingBonus, 0, "lGetIncrementingBonus", 0);
    lua_setfield(L, t, "GetIncrementingBonus");
    hks_pushnamedcclosure(L, lGetIncrementingBonusInterval, 0, "lGetIncrementingBonusInterval", 0);
    lua_setfield(L, t, "GetIncrementingBonusInterval");
    hks_pushnamedcclosure(L, lGetIncrementingBonusIncrement, 0, "lGetIncrementingBonusIncrement", 0);
    lua_setfield(L, t, "GetIncrementingBonusIncrement");
    hks_pushnamedcclosure(L, lGetIncrementingBonusTurnsUntilNext, 0, "lGetIncrementingBonusTurnsUntilNext", 0);
    lua_setfield(L, t, "GetIncrementingBonusTurnsUntilNext");
    hks_pushnamedcclosure(L, lGetTouristsAt, 0, "lGetTouristsAt", 0);
    lua_setfield(L, t, "GetTouristsAt");
    hks_pushnamedcclosure(L, lGetTourismTooltipAt, 0, "lGetTourismTooltipAt", 0);
    lua_setfield(L, t, "GetTourismTooltipAt");
    hks_pushnamedcclosure(L, lGetTourismAt, 0, "lGetTourismAt", 0);
    lua_setfield(L, t, "GetTourismAt");
    hks_pushnamedcclosure(L, lIsDominantOver, 0, "lIsDominantOver", 0);
    lua_setfield(L, t, "IsDominantOver");
    hks_pushnamedcclosure(L, lGetAutoThemedBuilding, 0, "lGetAutoThemedBuilding", 0);
    lua_setfield(L, t, "GetAutoThemedBuilding");
    hks_pushnamedcclosure(L, lGetGreatWorksInCity, 0, "lGetGreatWorksInCity", 0);
    lua_setfield(L, t, "GetGreatWorksInCity");
    hks_pushnamedcclosure(L, lIsCivicRevealed, 0, "lIsCivicRevealed", 0);
    lua_setfield(L, t, "IsCivicRevealed");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a05f0
int32 IPlayerCulture::lCanChangeGovernmentAtAll(lua_State * L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->CanChangeGovernmentAtAll());
    return 1;
}

// Linux XP2 RVA 0x27a0680
int32 IPlayerCulture::lGetProgressingCivic(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetProgressingCivic());
    return 1;
}

// Linux XP2 RVA 0x27a06b0
int32 IPlayerCulture::lGetTurnsLeft(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTurnsLeft());
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a0590
int32 IPlayerCulture::lCanChangeGovernment(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->CanChangeGovernment(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a04c0
int32 IPlayerCulture::lCanSlotPolicy(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
    lua_pushboolean(L, instance->CanSlotPolicy(GameCore::HashID(typeHash), lua_tointeger(L, 3)));
    return 1;
}

// Linux XP2 RVA 0x27a0460
int32 IPlayerCulture::lGetEnactPolicyCost(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetEnactPolicyCost(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x279ff60
int32 IPlayerCulture::lGetSlotPolicy(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, static_cast<int>(instance->GetSlotPolicy(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x279ff10
int32 IPlayerCulture::lGetSlotType(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, static_cast<int>(instance->GetSlotType(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a0980
int32 IPlayerCulture::lGetTourismTooltipAt(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    Localization::String string;
    string = instance->GetTourismTooltipAt(value);
    lua_pushstring(L, string.toUTF8());
    return 1;
}

// Linux XP2 RVA 0x279fe50
int32 IPlayerCulture::lGetTouristsFromTooltip(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    Localization::String string;
    string = instance->GetTouristsFromTooltip(static_cast<GameCore::PlayerTypes>(value));
    lua_pushstring(L, string.toUTF8());
    return 1;
}

// Linux XP2 RVA 0x27a06e0
int32 IPlayerCulture::lGetTurnsToProgressCivic(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetTurnsLeft(static_cast<GameCore::CivicTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a0530
int32 IPlayerCulture::lIsGovernmentUnlocked(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsGovernmentUnlocked(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a0010
int32 IPlayerCulture::lIsPolicyObsolete(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsPolicyObsolete(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x279ffb0
int32 IPlayerCulture::lIsPolicyUnlocked(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsPolicyUnlocked(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a0620
int32 IPlayerCulture::lRequestChangeGovernment(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->RequestChangeGovernment(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27a0410
int32 IPlayerCulture::lRequestClearSlot(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->RequestClearSlot(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x27a00d0
int32 IPlayerCulture::lRequestEnactPolicy(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto typeHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 2);
    lua_pushboolean(L, instance->RequestEnactPolicy(GameCore::HashID(typeHash), lua_tointeger(L, 3)));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a08b0
int32 IPlayerCulture::lGetCivicQueue(lua_State * L) {
    eastl::vector<GameCore::CivicTypes, eastl::allocator> vector(GetInstance(L, 1, true)->GetResearchQueue());
    lua_createtable(L, vector.size(), 0);
    int i2 = 1;
    for (auto& value : vector) {
        lua_pushinteger(L, static_cast<int>(value));
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a0070
int32 IPlayerCulture::lIsPolicyActive(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsPolicyActive(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a0e70
int32 IPlayerCulture::lIsCivicRevealed(lua_State * L) {
    return BasicLuaMethod<bool, GameCore::CivicTypes>(L, &GameCore::Cache::Player::Culture::IsCivicRevealed);
}

// Linux XP2 RVA 0x27a0e50
int32 IPlayerCulture::lIsDominantOver(lua_State * L) {
    return BasicLuaMethod<bool, GameCore::PlayerTypes>(L, &GameCore::Cache::Player::Culture::IsDominantOver);
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Civic.h"
namespace GameCore::Cache::Lua {

int32 IPlayerCulture::lGetCivicPath(lua_State* L) {
    auto* player = GetInstance(L, 1, true);
    if (lua_gettop(L) < 2) return 0;
    const auto target = static_cast<CivicTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2));
    eastl::vector<CivicTypes, eastl::allocator> path;
    GameCore::Context::Globals::GetGame()->GetAnalysisManager().GetCivic().FindFullCulturePath(target, path);
    for (auto it = path.begin(); it != path.end();) {
        if (player->HasCivic(*it)) it = path.erase(it);
        else ++it;
    }
    if (path.empty()) return 0;
    lua_createtable(L, path.size(), 0);
    int next = 1;
    for (auto entry : path) {
        lua_pushinteger(L, static_cast<int>(entry));
        lua_rawseti(L, -2, next++);
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
namespace GameCore::Cache::Lua {

int32 IPlayerCulture::lGetGreatWorksInCity(lua_State* L) {
    auto* culture = GetInstance(L, 1, true);
    const auto city = static_cast<uint>(lua_tointeger(L, 2));
    GameCore::Player::Culture::GreatWorkList indices;
    culture->GetGreatWorksInCity(city, indices);
    if (!indices.size()) return 0;
    const auto& works = GameCore::Game::Culture::Get().GetGreatWorks();
    lua_createtable(L, indices.size(), 0);
    int next = 1;
    for (auto index : indices) {
        const uint i = static_cast<uint>(index);
        if (i >= works.size()) continue;
        const int type = static_cast<int>(works[i].m_eType);
        if (type == -1 || !Definitions::GetGreatWorkDefinitions().Find(type)) continue;
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, i);
        lua_setfield(L, -2, "GreatWorksIndex");
        lua_pushinteger(L, type);
        lua_setfield(L, -2, "GreatWorksType");
        lua_rawseti(L, -2, next++);
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
namespace GameCore::Cache::Lua {

int32 IPlayerCulture::lRequestPolicyChanges(lua_State* L) {
    auto* culture = GetInstance(L, 1, true);
    GameCore::PlayerCulture::Reflection::SlotArray clear;
    GameCore::PlayerCulture::Reflection::SlotValueArray add;
    if (lua_istable(L, 2)) {
        lua_pushnil(L);
        while (lua_next(L, 2)) {
            clear.push_back(lua_tointeger(L, -1));
            lua_pop(L, 1);
        }
    }
    if (lua_istable(L, 3)) {
        lua_pushnil(L);
        while (lua_next(L, 3)) {
            int slot = lua_tointeger(L, -2);
            add.push_back(GameCore::PlayerCulture::Reflection::SlotValuePair(HashID(lua_tointeger(L, -1)), slot));
            lua_pop(L, 1);
        }
    }
    lua_pushboolean(L, culture->RequestPolicyChanges(clear, add));
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
