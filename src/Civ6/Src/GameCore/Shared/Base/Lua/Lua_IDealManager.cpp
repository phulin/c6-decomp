#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDeal.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealManager.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealItem.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cab020
void IDealManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetWorkingDeal, "GetWorkingDeal");
    RegisterMethod(L, lSendWorkingDeal, "SendWorkingDeal");
    RegisterMethod(L, lClearWorkingDeal, "ClearWorkingDeal");
    RegisterMethod(L, lEnactWorkingDeal, "EnactWorkingDeal");
    RegisterMethod(L, lAreWorkingDealsEqual, "AreWorkingDealsEqual");
    RegisterMethod(L, lCopyIncomingToOutgoingWorkingDeal, "CopyIncomingToOutgoingWorkingDeal");
    RegisterMethod(L, lHasPendingDeal, "HasPendingDeal");
    RegisterMethod(L, lGetPossibleDealItems, "GetPossibleDealItems");
    RegisterMethod(L, lGetPlayerDeals, "GetPlayerDeals");
}

// Linux XP2 RVA 0x2cab0f0
int32 IDealManager::lGetWorkingDeal(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto* playerInstance = GameCore::Lua::IPlayer::GetPlayerInstance(L, 2);
    auto* playerInstance2 = GameCore::Lua::IPlayer::GetPlayerInstance(L, 3);
    if (playerInstance) {
        if (playerInstance2) {
            auto* workingDeal = GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(static_cast<GameCore::Diplomacy::Deal::Direction>(value), playerInstance->GetID(), playerInstance2->GetID());
            if (workingDeal) {
                GameCore::Lua::IDeal::Push(L, workingDeal);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cab180
int32 IDealManager::lSendWorkingDeal(lua_State* L) {
    const auto eAction = static_cast<Diplomacy::Deal::ProposalAction>(lua_tointeger(L, 1));
    const Player::Instance* pkThisPlayer = IPlayer::GetPlayerInstance(L, 2);
    const Player::Instance* pkOtherPlayer = IPlayer::GetPlayerInstance(L, 3);
    if (pkThisPlayer && pkOtherPlayer) {
        const auto eResult = Diplomacy::Deal::Manager::SendWorkingDeal(eAction, pkThisPlayer->GetID(),
            pkOtherPlayer->GetID(), static_cast<Diplomacy::Deal::ProposalAction>(0), nullptr);
        lua_pushinteger(L, static_cast<int>(eResult));
    } else {
        lua_pushinteger(L, 0);
    }
    return 1;
}

// Linux XP2 RVA 0x2cab210
int32 IDealManager::lClearWorkingDeal(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto* playerInstance = GameCore::Lua::IPlayer::GetPlayerInstance(L, 2);
    auto* playerInstance2 = GameCore::Lua::IPlayer::GetPlayerInstance(L, 3);
    if (playerInstance) {
        if (playerInstance2) {
            auto* workingDeal = GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(static_cast<GameCore::Diplomacy::Deal::Direction>(value), playerInstance->GetID(), playerInstance2->GetID());
            if (workingDeal) {
                workingDeal->ClearItems();
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cab360
int32 IDealManager::lCopyIncomingToOutgoingWorkingDeal(lua_State * L) {
    auto* playerInstance = GameCore::Lua::IPlayer::GetPlayerInstance(L, 1);
    auto* playerInstance2 = GameCore::Lua::IPlayer::GetPlayerInstance(L, 2);
    if (playerInstance) {
        if (playerInstance2) {
            GameCore::Diplomacy::Deal::Manager::CopyIncomingToOutgoingWorkingDeal(playerInstance->GetID(), playerInstance2->GetID());
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cab2f0
int32 IDealManager::lAreWorkingDealsEqual(lua_State* L) {
    const Player::Instance* pkThisPlayer = IPlayer::GetPlayerInstance(L, 1);
    const Player::Instance* pkOtherPlayer = IPlayer::GetPlayerInstance(L, 2);
    if (pkThisPlayer && pkOtherPlayer) {
        lua_pushboolean(L, Diplomacy::Deal::Manager::AreWorkingDealsEqual(pkThisPlayer->GetID(), pkOtherPlayer->GetID()));
    } else {
        lua_pushboolean(L, false);
    }
    return 1;
}

// Linux XP2 RVA 0x2cab3c0
int32 IDealManager::lHasPendingDeal(lua_State* L) {
    const PlayerTypes eFromPlayer = static_cast<PlayerTypes>(lua_tointeger(L, 1));
    PlayerTypes eToPlayer = PlayerTypes::NO_PLAYER;
    if (lua_gettop(L) >= 2)
        eToPlayer = static_cast<PlayerTypes>(lua_tointeger(L, 2));

    lua_pushboolean(L, Diplomacy::Deal::Manager::HasPendingDeal(eFromPlayer, eToPlayer));
    return 1;
}

// Linux XP2 RVA 0x2cab280
int32 IDealManager::lEnactWorkingDeal(lua_State * L) {
    auto* playerInstance = GameCore::Lua::IPlayer::GetPlayerInstance(L, 1);
    auto* playerInstance2 = GameCore::Lua::IPlayer::GetPlayerInstance(L, 2);
    if (playerInstance && playerInstance2) {
        lua_pushinteger(L, static_cast<int>(GameCore::Diplomacy::Deal::Manager::EnactWorkingDeal(playerInstance->GetID(), playerInstance2->GetID(), nullptr)));
        return 1;
    }
    lua_pushinteger(L, 0);
    return 1;
}

// Linux XP2 RVA 0x2cab630
int32 IDealManager::lGetPlayerDeals(lua_State* L) {
    Diplomacy::Deal::ItemArray kItems;

    const Player::Instance* pkThisPlayer = IPlayer::GetPlayerInstance(L, 1);
    const Player::Instance* pkOtherPlayer = IPlayer::GetPlayerInstance(L, 2);
    if (pkThisPlayer && pkOtherPlayer) {
        const auto& kDeals = Diplomacy::Deal::Manager::GetPlayerDeals(pkThisPlayer->GetID());
        if (kDeals.size() > 0) {
            lua_createtable(L, kDeals.size(), 0);
            int i = 1;
            for (Diplomacy::Deal::Instance* pkDeal : kDeals) {
                if (pkOtherPlayer->GetID() == pkDeal->GetOtherPlayer(pkThisPlayer->GetID())) {
                    IDeal::Push(L, pkDeal);
                    lua_rawseti(L, -2, i++);
                }
            }
            return 1;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2cab420
int32 IDealManager::lGetPossibleDealItems(lua_State* L) {
    Diplomacy::Deal::ItemArray kItems;

    int iParamIndex = 1;
    const Player::Instance* pkThisPlayer = IPlayer::GetPlayerInstance(L, iParamIndex++);
    const Player::Instance* pkOtherPlayer = IPlayer::GetPlayerInstance(L, iParamIndex++);
    const auto eType = IDealItem::GetItemType(L, iParamIndex++);
    const Diplomacy::Deal::Instance* pkForDeal = nullptr;
    // The sub type and the deal may come in either order.
    uint uiSubType = 0;

    for (uint i = 0; i < 2; ++i) {
        if (lua_gettop(L) >= iParamIndex) {
            if (lua_istable(L, iParamIndex)) {
                pkForDeal = IDeal::GetInstance(L, iParamIndex, false);
            } else if (!lua_isnil(L, iParamIndex)) {
                uiSubType = lua_tointeger(L, iParamIndex);
            }
            ++iParamIndex;
        }
    }

    if (pkThisPlayer && pkOtherPlayer) {
        const PlayerTypes aiPlayer = pkThisPlayer->IsAI() != pkOtherPlayer->IsAI() ?
            (pkThisPlayer->IsAI() ? pkThisPlayer->GetID() : pkOtherPlayer->GetID()) : PlayerTypes::NO_PLAYER;
        Diplomacy::Deal::Manager::GetPossibleDealItems(pkForDeal, pkThisPlayer->GetID(), pkOtherPlayer->GetID(),
            eType, uiSubType, kItems);

        lua_createtable(L, kItems.size(), 0);
        int i = 1;
        for (auto& kItem : kItems) {
            lua_createtable(L, 0, 4);

            kItem->SetPossibleTableItems(L, aiPlayer);

            lua_rawseti(L, -2, i++);
        }
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua
