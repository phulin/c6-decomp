#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_INotificationInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_INotificationManager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd0680
Reporting::Notification::Manager* INotificationManager::GetInstance(lua_State*, int) {
    return nullptr;
}

// Linux XP2 RVA 0x2cd0690
void INotificationManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lFind, "Find");
    RegisterMethod(L, lFindEndTurnBlocking, "FindEndTurnBlocking");
    RegisterMethod(L, lFindType, "FindType");
    RegisterMethod(L, lDismiss, "Dismiss");
    RegisterMethod(L, lGetAllEndTurnBlocking, "GetAllEndTurnBlocking");
    RegisterMethod(L, lGetFirstEndTurnBlocking, "GetFirstEndTurnBlocking");
    RegisterMethod(L, lGetList, "GetList");
    RegisterMethod(L, lRestoreVisualState, "RestoreVisualState");
    RegisterMethod(L, lSendNotification, "SendNotification");
}

// Linux XP2 RVA 0x2cd0760
int32 INotificationManager::lFind(lua_State* L) {
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 1));
    const auto id = lua_tointeger(L, 2);
    auto* entry = Reporting::Notification::Manager::Edit().Find(Player::NotificationID(player, id));
    if (!entry) return 0;
    INotificationInstance::Push(L, entry);
    return 1;
}

// Linux XP2 RVA 0x2cd07e0
int32 INotificationManager::lFindEndTurnBlocking(lua_State* L) {
    const auto type = static_cast<EndTurnBlockingTypes>(lua_tointeger(L, 1));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    auto* entry = Reporting::Notification::Manager::Edit().FindEndTurnBlocking(type, player);
    if (!entry) return 0;
    INotificationInstance::Push(L, entry);
    return 1;
}

// Linux XP2 RVA 0x2cd0850
int32 INotificationManager::lFindType(lua_State* L) {
    const auto type = static_cast<Notifications::Types>(lua_tointeger(L, 1));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    auto* entry = Reporting::Notification::Manager::Edit().FindType(type, player);
    if (!entry) return 0;
    INotificationInstance::Push(L, entry);
    return 1;
}

// Linux XP2 RVA 0x2cd08c0
int32 INotificationManager::lDismiss(lua_State* L) {
    bool dismissed = false;
    const int count = lua_gettop(L);
    if (count == 1) {
        if (CheckScopedInstanceType(L, 1, INotificationInstance::GetTypeName())) {
            auto* entry = INotificationInstance::GetInstance(L, 1, true);
            if (entry) dismissed = Reporting::Notification::Manager::Edit().Dismiss(entry->GetID());
        }
    } else if (count >= 2) {
        const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 1));
        const auto id = lua_tointeger(L, 2);
        dismissed = Reporting::Notification::Manager::Edit().Dismiss(Player::NotificationID(player, id));
    }
    lua_pushboolean(L, dismissed);
    return 1;
}

// Linux XP2 RVA 0x2cd09b0
int32 INotificationManager::lGetAllEndTurnBlocking(lua_State* L) {
    using Reporting::Notification::Manager;
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 1));
    if (!Player::Manager::GetInstance().IsValid(player) || !Manager::Get().IsInitialized()) return 0;
    auto entries = Manager::Get().GetPlayerNotifications(player).GetList();
    entries.sort([](const Reporting::Notification::Instance* a, const Reporting::Notification::Instance* b) {
        return a->GetSeverity() > b->GetSeverity();
    });
    lua_createtable(L, entries.size(), 0);
    int index = 1;
    for (auto* entry : entries) {
        if (entry->GetEndTurnBlocking() != EndTurnBlockingTypes::NO_ENDTURN_BLOCKING) {
            lua_pushinteger(L, static_cast<int>(entry->GetEndTurnBlocking()));
            lua_rawseti(L, -2, index++);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x2cd0b20
int32 INotificationManager::lGetFirstEndTurnBlocking(lua_State* L) {
    const auto player = static_cast<PlayerTypes>(luaL_checkinteger(L, 1));
    lua_pushinteger(L, static_cast<int>(Reporting::Notification::Manager::Get().GetEndTurnBlocking(player)));
    return 1;
}

// Linux XP2 RVA 0x2cd0b60
int32 INotificationManager::lGetList(lua_State* L) {
    using Reporting::Notification::Manager;
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 1));
    if (!Player::Manager::GetInstance().IsValid(player) || !Manager::Get().IsInitialized()) return 0;
    const auto& entries = Manager::Get().GetPlayerNotifications(player).GetList();
    lua_createtable(L, entries.size(), 0);
    int index = 1;
    for (auto* entry : entries) {
        lua_pushinteger(L, entry->GetID().GetID());
        lua_rawseti(L, -2, index);
        ++index;
    }
    return 1;
}

// Linux XP2 RVA 0x2cd0c90
int32 INotificationManager::lRestoreVisualState(lua_State* L) {
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 1));
    Reporting::Notification::Manager::Edit().RestoreVisualState(player);
    return 0;
}

// Linux XP2 RVA 0x2cd0cc0
int32 INotificationManager::lSendNotification(lua_State* L) {
    using Reporting::Notification::Manager;
    if (lua_gettop(L) < 2) return 0;
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 1));
    if (!Player::Manager::GetInstance().IsValid(player)) return 0;
    const auto type = static_cast<Notifications::Types>(Utility::GetNumberOrHash(L, 2));
    if (lua_istable(L, 3)) {
        ::Data::TypedVariantMap parameters;
        Utility::TableToTypedVariantMap(L, 3, &parameters);
        auto* entry = Manager::Edit().Create(type, player, false, &parameters);
        if (entry) Manager::Edit().Send(player, entry);
    } else {
        auto* entry = Manager::Edit().Create(type, player, false, nullptr);
        if (entry) {
            const char* message = lua_tostring(L, 3);
            const char* summary = lua_tostring(L, 4);
            if (message) entry->SetMessage(Localization::String(message));
            if (summary) entry->SetSummary(Localization::String(summary));
            PlotCoord location(luaL_optinteger(L, 5, -9999), luaL_optinteger(L, 6, -9999));
            if (location.IsValid()) entry->SetLocation(location);
            Manager::Edit().Send(player, entry);
        }
    }
    return 0;
}

} // namespace GameCore::Lua
