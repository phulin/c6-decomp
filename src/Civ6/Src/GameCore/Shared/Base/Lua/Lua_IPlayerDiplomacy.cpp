#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerDiplomacy.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd8870
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Lua\Lua_IPlayerDiplomacy.cpp)", "Shared/Base/Lua/Lua_IPlayerDiplomacy.cpp"),
            28, 51, 0) IPlayerDiplomacy());
    }
}

// Linux XP2 RVA 0x2cd88e0
void IPlayerDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd88f0
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsAtWarWith, 0, "lIsAtWarWith", 0);
    lua_setfield(L, t, "IsAtWarWith");
    hks_pushnamedcclosure(L, lIsAtWarWithHumans, 0, "lIsAtWarWithHumans", 0);
    lua_setfield(L, t, "IsAtWarWithHumans");
    hks_pushnamedcclosure(L, lCanDeclareWarOn, 0, "lCanDeclareWarOn", 0);
    lua_setfield(L, t, "CanDeclareWarOn");
    hks_pushnamedcclosure(L, lDeclareWarOn, 0, "lDeclareWarOn", 0);
    lua_setfield(L, t, "DeclareWarOn");
    hks_pushnamedcclosure(L, lCanMakePeaceWith, 0, "lCanMakePeaceWith", 0);
    lua_setfield(L, t, "CanMakePeaceWith");
    hks_pushnamedcclosure(L, lMakePeaceWith, 0, "lMakePeaceWith", 0);
    lua_setfield(L, t, "MakePeaceWith");
    hks_pushnamedcclosure(L, lHasMet, 0, "lHasMet", 0);
    lua_setfield(L, t, "HasMet");
    hks_pushnamedcclosure(L, lGetMetTurn, 0, "lGetMetTurn", 0);
    lua_setfield(L, t, "GetMetTurn");
    hks_pushnamedcclosure(L, lSetHasMet, 0, "lSetHasMet", 0);
    lua_setfield(L, t, "SetHasMet");
    hks_pushnamedcclosure(L, lHasAllied, 0, "lHasAllied", 0);
    lua_setfield(L, t, "HasAllied");
    hks_pushnamedcclosure(L, lSetHasAllied, 0, "lSetHasAllied", 0);
    lua_setfield(L, t, "SetHasAllied");
    hks_pushnamedcclosure(L, lHasDeclaredFriendship, 0, "lHasDeclaredFriendship", 0);
    lua_setfield(L, t, "HasDeclaredFriendship");
    hks_pushnamedcclosure(L, lSetHasDeclaredFriendship, 0, "lSetHasDeclaredFriendship", 0);
    lua_setfield(L, t, "SetHasDeclaredFriendship");
    hks_pushnamedcclosure(L, lSetPermanentAlliance, 0, "lSetPermanentAlliance", 0);
    lua_setfield(L, t, "SetPermanentAlliance");
    hks_pushnamedcclosure(L, lGetVisibilityOn, 0, "lGetVisibilityOn", 0);
    lua_setfield(L, t, "GetVisibilityOn");
    hks_pushnamedcclosure(L, lSetVisibilityOn, 0, "lSetVisibilityOn", 0);
    lua_setfield(L, t, "SetVisibilityOn");
    hks_pushnamedcclosure(L, lIsVisibilitySourceActive, 0, "lIsVisibilitySourceActive", 0);
    lua_setfield(L, t, "IsVisibilitySourceActive");
    hks_pushnamedcclosure(L, lRecheckVisibilityOnAll, 0, "lRecheckVisibilityOnAll", 0);
    lua_setfield(L, t, "RecheckVisibilityOnAll");
    hks_pushnamedcclosure(L, lRecheckVisibilityOn, 0, "lRecheckVisibilityOn", 0);
    lua_setfield(L, t, "RecheckVisibilityOn");
    hks_pushnamedcclosure(L, lNeverMakePeaceWith, 0, "lNeverMakePeaceWith", 0);
    lua_setfield(L, t, "NeverMakePeaceWith");
    hks_pushnamedcclosure(L, lSendKudoTo, 0, "lSendKudoTo", 0);
    lua_setfield(L, t, "SendKudoTo");
    hks_pushnamedcclosure(L, lSendWarningTo, 0, "lSendWarningTo", 0);
    lua_setfield(L, t, "SendWarningTo");
    hks_pushnamedcclosure(L, lHasDelegationAt, 0, "lHasDelegationAt", 0);
    lua_setfield(L, t, "HasDelegationAt");
    hks_pushnamedcclosure(L, lSetHasDelegationAt, 0, "lSetHasDelegationAt", 0);
    lua_setfield(L, t, "SetHasDelegationAt");
    hks_pushnamedcclosure(L, lHasEmbassyAt, 0, "lHasEmbassyAt", 0);
    lua_setfield(L, t, "HasEmbassyAt");
    hks_pushnamedcclosure(L, lSetHasEmbassyAt, 0, "lSetHasEmbassyAt", 0);
    lua_setfield(L, t, "SetHasEmbassyAt");
}

// Linux XP2 RVA 0x2cd8d80
int32 IPlayerDiplomacy::lCanDeclareWarOn(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);

    PlayerTypes targetPlayer = PlayerTypes::NO_PLAYER;
    if (lua_isnumber(L, 2)) {
        targetPlayer = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    }

    WarTypes warType = static_cast<WarTypes>(1133958949);
    if (lua_isnumber(L, 3)) {
        warType = static_cast<WarTypes>(lua_tointeger(L, 3));
    }

    bool assumeDenounce = false;
    if (lua_isboolean(L, 4)) {
        assumeDenounce = lua_toboolean(L, 4);
    }

    int denounceTurns = -1;
    if (lua_isnumber(L, 5)) {
        denounceTurns = lua_tointeger(L, 5);
    }

    bool retVal = pkInstance->CanDeclareWarOn(targetPlayer, warType, assumeDenounce, denounceTurns != 0, -1, nullptr);
    lua_pushboolean(L, retVal);
    return 1;
}

// Linux XP2 RVA 0x2cd8e80
int32 IPlayerDiplomacy::lCanMakePeaceWith(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    PlayerTypes other = PlayerTypes::NO_PLAYER;
    if (lua_isnumber(L, 2)) other = PlayerTypes(lua_tointeger(L, 2));
    bool ignore = false;
    if (lua_isboolean(L, 3)) ignore = lua_toboolean(L, 3) != 0;
    const bool result = instance->CanMakePeaceWith(other, ignore, nullptr);
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cd8f10
int32 IPlayerDiplomacy::lSetHasMet(lua_State* L) {
    auto* self = GetInstance(L, 1, true);
    const auto other = PlayerTypes(lua_tointeger(L, 2));
    if (!self->HasMet(other))
        Player::Manager::GetInstance().Meet(self->GetPlayer().GetID(), other, nullptr, {});
    else
        self->SetHasMet(other);
    return 1;
    // XP2 leaves the existing stack top as the result.
}

} // namespace GameCore::Lua
