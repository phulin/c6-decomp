#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Reconstruction/inc/GameCore/Diplomacy/Deal/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDeal.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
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
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorMap.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDealList.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.hpp"
#include "Reconstruction/inc/GameCore/Diplomacy/Deal/_INTERNAL/Functions.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealManager.inl"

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

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cab2f0
int32 IDealManager::lAreWorkingDealsEqual(lua_State * L) {
    int result;
    auto* playerInstance = GameCore::Lua::IPlayer::GetPlayerInstance(L, 1);
    auto* playerInstance2 = GameCore::Lua::IPlayer::GetPlayerInstance(L, 2);
    if (playerInstance) {
        result = playerInstance2 && GameCore::Diplomacy::Deal::Manager::AreWorkingDealsEqual(playerInstance->GetID(), playerInstance2->GetID());
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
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

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cab280
int32 IDealManager::lEnactWorkingDeal(lua_State * L) {
    int result;
    auto* playerInstance = GameCore::Lua::IPlayer::GetPlayerInstance(L, 1);
    auto* playerInstance2 = GameCore::Lua::IPlayer::GetPlayerInstance(L, 2);
    if (playerInstance) {
        result = static_cast<int>((playerInstance2 ? GameCore::Diplomacy::Deal::Manager::EnactWorkingDeal(playerInstance->GetID(), playerInstance2->GetID(), nullptr) : static_cast<GameCore::Diplomacy::Deal::ValidationResult>(0)));
    } else {
        result = 0;
    }
    lua_pushinteger(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cab3c0
int32 IDealManager::lHasPendingDeal(lua_State * L) {
    lua_pushboolean(L, GameCore::Diplomacy::Deal::Manager::HasPendingDeal(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)), static_cast<GameCore::PlayerTypes>((lua_gettop(L) >= 2 ? lua_tointeger(L, 2) : -1))));
    return 1;
}

// Linux XP2 RVA 0x2cab180
int32 IDealManager::lSendWorkingDeal(lua_State * L) {
    int result;
    const auto value = lua_tointeger(L, 1);
    auto* playerInstance = GameCore::Lua::IPlayer::GetPlayerInstance(L, 2);
    auto* playerInstance2 = GameCore::Lua::IPlayer::GetPlayerInstance(L, 3);
    if (playerInstance) {
        result = static_cast<int>((playerInstance2 ? GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(static_cast<GameCore::Diplomacy::Deal::ProposalAction>(value), playerInstance->GetID(), playerInstance2->GetID(), static_cast<GameCore::Diplomacy::Deal::ProposalAction>(0), nullptr) : static_cast<GameCore::Diplomacy::Deal::ValidationResult>(0)));
    } else {
        result = 0;
    }
    lua_pushinteger(L, result);
    return 1;
}

} // namespace GameCore::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
namespace GameCore::Lua {

int32 IDealManager::lGetPlayerDeals(lua_State* L) {
    auto* player = IPlayer::GetPlayerInstance(L, 1);
    auto* other = IPlayer::GetPlayerInstance(L, 2);
    if (!player || !other) return 0;
    const auto& deals = Diplomacy::Deal::Manager::GetPlayerDeals(player->GetID());
    if (deals.empty()) return 0;
    lua_createtable(L, deals.size(), 0);
    int index = 1;
    for (auto* deal : deals) {
        if (other->GetID() == deal->GetOtherPlayer(player->GetID())) {
            IDeal::Push(L, deal);
            lua_rawseti(L, -2, index++);
        }
    }
    return 1;
}

} // namespace GameCore::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealItem.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
namespace GameCore::Lua {

int32 IDealManager::lGetPossibleDealItems(lua_State* L) {
    auto* player = IPlayer::GetPlayerInstance(L, 1);
    auto* other = IPlayer::GetPlayerInstance(L, 2);
    auto type = IDealItem::GetItemType(L, 3);
    uint subType = 0;
    const Diplomacy::Deal::Instance* deal = nullptr;
    for (int i = 4; i <= 5 && i <= lua_gettop(L); ++i) {
        if (lua_istable(L, i)) deal = IDeal::GetInstance(L, i, false);
        else if (!lua_isnil(L, i)) subType = lua_tointeger(L, i);
    }
    if (!player || !other) return 0;
    auto ai = PlayerTypes::NO_PLAYER;
    if (player->IsAI() != other->IsAI()) ai = player->IsAI() ? player->GetID() : other->GetID();
    Diplomacy::Deal::ItemArray items;
    Diplomacy::Deal::Manager::GetPossibleDealItems(deal, player->GetID(), other->GetID(), type, subType, items);
    lua_createtable(L, items.size(), 0);
    int index = 1;
    for (auto& item : items) {
        lua_createtable(L, 0, 4);
        item->SetPossibleTableItems(L, ai);
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

} // namespace GameCore::Lua
#endif
