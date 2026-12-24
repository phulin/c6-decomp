#include "GameCore/Lua/IPlayerCulture.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Utilities/Queue.inl"
#include "GameCore/Player/Culture.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd7640
void IPlayerCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd7de0
int32 IPlayerCulture::lCivicCompletedThisTurn(lua_State * L) {
    return BasicLuaMethod(L, &Player::Culture::CivicCompletedThisTurn);
}

// Linux XP2 RVA 0x2cd75d0
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerCulture.cpp",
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

// Linux XP2 RVA 0x2cd7ca0
int32 IPlayerCulture::lChangeCurrentCulturalProgress(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::ChangeCurrentCulturalProgress);
}

// Linux XP2 RVA 0x2cd7cc0
int32 IPlayerCulture::lGetCultureCost(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::GetCultureCost);
}

// Linux XP2 RVA 0x2cd7cd0
int32 IPlayerCulture::lHasCivic(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::HasCivic);
}

// Linux XP2 RVA 0x2cd7ce0
int32 IPlayerCulture::lHasBoostBeenTriggered(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::HasBoostBeenTriggered);
}

// Linux XP2 RVA 0x2cd7cf0
int32 IPlayerCulture::lTriggerBoost(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::TriggerBoost);
}

// Linux XP2 RVA 0x2cd7d00
int32 IPlayerCulture::lReverseBoost(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::ReverseBoost);
}

// Linux XP2 RVA 0x2cd7d80
int32 IPlayerCulture::lSetCivic(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::SetCivic);
}

// Linux XP2 RVA 0x2cd7e20
int32 IPlayerCulture::lIsDominantOver(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Player::Culture::IsDominantOver);
}

// Linux XP2 RVA 0x2cd7c90
int32 IPlayerCulture::lGetCultureYield(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetCultureYield);
}

// Linux XP2 RVA 0x2cd7cb0
int32 IPlayerCulture::lSetCulturalProgress(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::SetCulturalProgress);
}

// Linux XP2 RVA 0x2cd7d10
int32 IPlayerCulture::lIsPolicyUnlocked(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::IsPolicyUnlocked);
}

// Linux XP2 RVA 0x2cd7d20
int32 IPlayerCulture::lIsPolicyActive(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::IsPolicyActive);
}

// Linux XP2 RVA 0x2cd7d30
int32 IPlayerCulture::lGetSlotPolicy(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetSlotPolicy);
}

// Linux XP2 RVA 0x2cd7d40
int32 IPlayerCulture::lClearPolicySlot(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::ClearPolicySlot);
}

// Linux XP2 RVA 0x2cd7d50
int32 IPlayerCulture::lIsGovernmentUnlocked(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::IsGovernmentUnlocked);
}

// Linux XP2 RVA 0x2cd7d60
int32 IPlayerCulture::lGetAnarchyTurns(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetAnarchyTurns);
}

// Linux XP2 RVA 0x2cd7d70
int32 IPlayerCulture::lIsPolicyObsolete(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::IsPolicyObsolete);
}

// Linux XP2 RVA 0x2cd7d90
int32 IPlayerCulture::lUnlockGovernment(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::UnlockGovernment);
}

// Linux XP2 RVA 0x2cd7da0
int32 IPlayerCulture::lUnlockPolicy(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::UnlockPolicy);
}

// Linux XP2 RVA 0x2cd7db0
int32 IPlayerCulture::lGetProgressingCivic(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetProgressingCivic);
}

// Linux XP2 RVA 0x2cd7b30
int32 IPlayerCulture::lSetProgressingCivic(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    if (lua_istable(L, 2)) {
        Utility::NumberOrHashArray kArray;
        Utility::GetNumberOrHashArray(L, 2, kArray);
        if (kArray.size()) {
            // XP2 passes the integer buffer to the enum queue. Convert each ID
            // before insertion so the queue only reads objects of its own type.
            const auto* ids = kArray.data();
            auto count = kArray.size();
            Utilities::Queue<CivicTypes, 4> kQueue;
            do {
                kQueue.PushBack(static_cast<CivicTypes>(*ids++));
            } while (--count);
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

// Linux XP2 RVA 0x2cd7dc0
int32 IPlayerCulture::lGetTurnsLeftOnCurrentCivic(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetTurnsLeftOnCurrentCivic);
}

// Linux XP2 RVA 0x2cd7dd0
int32 IPlayerCulture::lSetCurrentGovernment(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::SetCurrentGovernment);
}

// Linux XP2 RVA 0x2cd7df0
int32 IPlayerCulture::lGetCivicCompletedThisTurn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetCivicCompletedThisTurn);
}

// Linux XP2 RVA 0x2cd7e00
int32 IPlayerCulture::lSetCivicCompletedThisTurn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::SetCivicCompletedThisTurn);
}

// Linux XP2 RVA 0x2cd7e10
int32 IPlayerCulture::lGetNumPolicySlots(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetNumPolicySlots);
}

// Linux XP2 RVA 0x2cd7e30
int32 IPlayerCulture::lReset(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::Reset);
}

} // namespace GameCore::Lua
