#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerCulture.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd75d0
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IPlayerCulture.cpp"),
            27, 51, 0) IPlayerCulture());
    }
}

// Linux XP2 RVA 0x2cd7650
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCultureYield, 0, "lGetCultureYield", 0);
    lua_setfield(L, t, "GetCultureYield");
    hks_pushnamedcclosure(L, lChangeCurrentCulturalProgress, 0, "lChangeCurrentCulturalProgress", 0);
    lua_setfield(L, t, "ChangeCurrentCulturalProgress");
    hks_pushnamedcclosure(L, lSetCulturalProgress, 0, "lSetCulturalProgress", 0);
    lua_setfield(L, t, "SetCulturalProgress");
    hks_pushnamedcclosure(L, lGetCultureCost, 0, "lGetCultureCost", 0);
    lua_setfield(L, t, "GetCultureCost");
    hks_pushnamedcclosure(L, lHasCivic, 0, "lHasCivic", 0);
    lua_setfield(L, t, "HasCivic");
    hks_pushnamedcclosure(L, lHasBoostBeenTriggered, 0, "lHasBoostBeenTriggered", 0);
    lua_setfield(L, t, "HasBoostBeenTriggered");
    hks_pushnamedcclosure(L, lTriggerBoost, 0, "lTriggerBoost", 0);
    lua_setfield(L, t, "TriggerBoost");
    hks_pushnamedcclosure(L, lReverseBoost, 0, "lReverseBoost", 0);
    lua_setfield(L, t, "ReverseBoost");
    hks_pushnamedcclosure(L, lIsPolicyUnlocked, 0, "lIsPolicyUnlocked", 0);
    lua_setfield(L, t, "IsPolicyUnlocked");
    hks_pushnamedcclosure(L, lIsPolicyActive, 0, "lIsPolicyActive", 0);
    lua_setfield(L, t, "IsPolicyActive");
    hks_pushnamedcclosure(L, lGetSlotPolicy, 0, "lGetSlotPolicy", 0);
    lua_setfield(L, t, "GetSlotPolicy");
    hks_pushnamedcclosure(L, lClearPolicySlot, 0, "lClearPolicySlot", 0);
    lua_setfield(L, t, "ClearPolicySlot");
    hks_pushnamedcclosure(L, lIsGovernmentUnlocked, 0, "lIsGovernmentUnlocked", 0);
    lua_setfield(L, t, "IsGovernmentUnlocked");
    hks_pushnamedcclosure(L, lGetAnarchyTurns, 0, "lGetAnarchyTurns", 0);
    lua_setfield(L, t, "GetAnarchyTurns");
    hks_pushnamedcclosure(L, lIsPolicyObsolete, 0, "lIsPolicyObsolete", 0);
    lua_setfield(L, t, "IsPolicyObsolete");
    hks_pushnamedcclosure(L, lSetCivic, 0, "lSetCivic", 0);
    lua_setfield(L, t, "SetCivic");
    hks_pushnamedcclosure(L, lUnlockGovernment, 0, "lUnlockGovernment", 0);
    lua_setfield(L, t, "UnlockGovernment");
    hks_pushnamedcclosure(L, lUnlockPolicy, 0, "lUnlockPolicy", 0);
    lua_setfield(L, t, "UnlockPolicy");
    hks_pushnamedcclosure(L, lGetProgressingCivic, 0, "lGetProgressingCivic", 0);
    lua_setfield(L, t, "GetProgressingCivic");
    hks_pushnamedcclosure(L, lSetProgressingCivic, 0, "lSetProgressingCivic", 0);
    lua_setfield(L, t, "SetProgressingCivic");
    hks_pushnamedcclosure(L, lGetTurnsLeftOnCurrentCivic, 0, "lGetTurnsLeftOnCurrentCivic", 0);
    lua_setfield(L, t, "GetTurnsLeftOnCurrentCivic");
    hks_pushnamedcclosure(L, lSetCurrentGovernment, 0, "lSetCurrentGovernment", 0);
    lua_setfield(L, t, "SetCurrentGovernment");
    hks_pushnamedcclosure(L, lCivicCompletedThisTurn, 0, "lCivicCompletedThisTurn", 0);
    lua_setfield(L, t, "CivicCompletedThisTurn");
    hks_pushnamedcclosure(L, lGetCivicCompletedThisTurn, 0, "lGetCivicCompletedThisTurn", 0);
    lua_setfield(L, t, "GetCivicCompletedThisTurn");
    hks_pushnamedcclosure(L, lSetCivicCompletedThisTurn, 0, "lSetCivicCompletedThisTurn", 0);
    lua_setfield(L, t, "SetCivicCompletedThisTurn");
    hks_pushnamedcclosure(L, lGetNumPolicySlots, 0, "lGetNumPolicySlots", 0);
    lua_setfield(L, t, "GetNumPolicySlots");
    hks_pushnamedcclosure(L, lIsDominantOver, 0, "lIsDominantOver", 0);
    lua_setfield(L, t, "IsDominantOver");
    hks_pushnamedcclosure(L, lReset, 0, "lReset", 0);
    lua_setfield(L, t, "Reset");
}

// Linux XP2 RVA 0x2cd7b30
int32 IPlayerCulture::lSetProgressingCivic(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    if (lua_istable(L, 2)) {
        Utility::NumberOrHashArray kArray;
        Utility::GetNumberOrHashArray(L, 2, kArray);
        if (kArray.size()) {
            // XP2 passes its int-backed enum IDs straight to the queue constructor.
            Utilities::Queue<CivicTypes, 4> kQueue(
                reinterpret_cast<const CivicTypes*>(kArray.data()), kArray.size());
            Player::Culture::InsertMode eInsertMode = Player::Culture::EXCLUSIVE;
            if (lua_gettop(L) >= 3)
                eInsertMode = static_cast<Player::Culture::InsertMode>(lua_tointeger(L, 3));
            pkInstance->SetProgressingCivic(kQueue, eInsertMode);
        }
    } else {
        const auto eCivic = static_cast<GameCore::CivicTypes>(Utility::GetNumberOrHash(L, 2));
        Player::Culture::InsertMode eInsertMode = Player::Culture::EXCLUSIVE;
        if (lua_gettop(L) >= 3)
            eInsertMode = static_cast<Player::Culture::InsertMode>(lua_tointeger(L, 3));
        pkInstance->SetProgressingCivic(eCivic, eInsertMode);
    }
    lua_tointeger(L, 2);
    return 1;
}

// Linux XP2 RVA 0x2cd7640
void IPlayerCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
