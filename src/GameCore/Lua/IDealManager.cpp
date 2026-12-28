#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Direction.hpp"
#include "GameCore/Diplomacy/Deal/ValidationResult.hpp"
#include "GameCore/Lua/IDeal.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Diplomacy/Deal/ProposalAction.hpp"
#include "GameCore/Lua/IDealManager.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IDealManager.cpp.h"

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

// Linux XP2 RVA 0x2ce9950
const char * IDealManager::GetInstanceName() { return "DealManager"; }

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
