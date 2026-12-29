#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_INotificationInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccf790
void INotificationInstance::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lAutoExpires, 0, "lAutoExpires", 0);
    lua_setfield(L, t, "AutoExpires");
    hks_pushnamedcclosure(L, lCanUserDismiss, 0, "lCanUserDismiss", 0);
    lua_setfield(L, t, "CanUserDismiss");
    hks_pushnamedcclosure(L, lGetAddedTurn, 0, "lGetAddedTurn", 0);
    lua_setfield(L, t, "GetAddedTurn");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
    hks_pushnamedcclosure(L, lGetEndTurnBlocking, 0, "lGetEndTurnBlocking", 0);
    lua_setfield(L, t, "GetEndTurnBlocking");
    hks_pushnamedcclosure(L, lGetExpireTurn, 0, "lGetExpireTurn", 0);
    lua_setfield(L, t, "GetExpireTurn");
    hks_pushnamedcclosure(L, lGetGroup, 0, "lGetGroup", 0);
    lua_setfield(L, t, "GetGroup");
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetLocation, 0, "lGetLocation", 0);
    lua_setfield(L, t, "GetLocation");
    hks_pushnamedcclosure(L, lGetMessage, 0, "lGetMessage", 0);
    lua_setfield(L, t, "GetMessage");
    hks_pushnamedcclosure(L, lGetPlayerID, 0, "lGetPlayerID", 0);
    lua_setfield(L, t, "GetPlayerID");
    hks_pushnamedcclosure(L, lGetSeverity, 0, "lGetSeverity", 0);
    lua_setfield(L, t, "GetSeverity");
    hks_pushnamedcclosure(L, lGetSummary, 0, "lGetSummary", 0);
    lua_setfield(L, t, "GetSummary");
    hks_pushnamedcclosure(L, lGetTarget, 0, "lGetTarget", 0);
    lua_setfield(L, t, "GetTarget");
    hks_pushnamedcclosure(L, lGetType, 0, "lGetType", 0);
    lua_setfield(L, t, "GetType");
    hks_pushnamedcclosure(L, lGetTypeName, 0, "lGetTypeName", 0);
    lua_setfield(L, t, "GetTypeName");
    hks_pushnamedcclosure(L, lIsAutoNotify, 0, "lIsAutoNotify", 0);
    lua_setfield(L, t, "IsAutoNotify");
    hks_pushnamedcclosure(L, lIsDismissed, 0, "lIsDismissed", 0);
    lua_setfield(L, t, "IsDismissed");
    hks_pushnamedcclosure(L, lIsExpired, 0, "lIsExpired", 0);
    lua_setfield(L, t, "IsExpired");
    hks_pushnamedcclosure(L, lIsLocationValid, 0, "lIsLocationValid", 0);
    lua_setfield(L, t, "IsLocationValid");
    hks_pushnamedcclosure(L, lIsNeeded, 0, "lIsNeeded", 0);
    lua_setfield(L, t, "IsNeeded");
    hks_pushnamedcclosure(L, lIsTargetValid, 0, "lIsTargetValid", 0);
    lua_setfield(L, t, "IsTargetValid");
    hks_pushnamedcclosure(L, lIsValidForPhase, 0, "lIsValidForPhase", 0);
    lua_setfield(L, t, "IsValidForPhase");
    hks_pushnamedcclosure(L, lIsVisibleInUI, 0, "lIsVisibleInUI", 0);
    lua_setfield(L, t, "IsVisibleInUI");
    hks_pushnamedcclosure(L, lIsIconDisplayable, 0, "lIsIconDisplayable", 0);
    lua_setfield(L, t, "IsIconDisplayable");
    hks_pushnamedcclosure(L, lActivate, 0, "lActivate", 0);
    lua_setfield(L, t, "Activate");
    hks_pushnamedcclosure(L, lGetValue, 0, "lGetValue", 0);
    lua_setfield(L, t, "GetValue");
    hks_pushnamedcclosure(L, lGetIconName, 0, "lGetIconName", 0);
    lua_setfield(L, t, "GetIconName");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccfcc0
int32 INotificationInstance::lGetLocation(lua_State * L) {
    auto& location = GetInstance(L, 1, true)->GetLocation();
    lua_pushinteger(L, location.x);
    lua_pushinteger(L, location.y);
    return 2;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccfd90
int32 INotificationInstance::lGetTarget(lua_State * L) {
    auto& target = GetInstance(L, 1, true)->GetTarget();
    if (target.IsValid()) {
        lua_pushinteger(L, static_cast<int>(target.GetPlayer()));
        lua_pushinteger(L, target.GetID());
        lua_pushinteger(L, static_cast<int>(target.GetType()));
        return 3;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccfe10
int32 INotificationInstance::lGetTypeName(lua_State * L) {
    auto& notificationDefinitions = GameCore::Definitions::GetNotificationDefinitions();
    auto* value = notificationDefinitions.Find(static_cast<unsigned int>(GetInstance(L, 1, true)->GetType()));
    if (value) {
        lua_pushstring(L, value->GetTypeName());
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccfc70
int32 INotificationInstance::lGetID(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetID().GetID());
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccfe70
int32 INotificationInstance::lActivate(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        instance->Activate((lua_gettop(L) >= 2 ? lua_toboolean(L, 2) : 0));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccfd10
int32 INotificationInstance::lGetMessage(lua_State * L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetMessageA().toUTF8());
    return 1;
}

// Linux XP2 RVA 0x2ccfd50
int32 INotificationInstance::lGetSummary(lua_State * L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetSummary().toUTF8());
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd00d0
int32 INotificationInstance::lAutoExpires(lua_State * L) {
    return BasicLuaMethod<bool>(L, &GameCore::Reporting::Notification::Instance::AutoExpires);
}

// Linux XP2 RVA 0x2cd00e0
int32 INotificationInstance::lCanUserDismiss(lua_State * L) {
    return BasicLuaMethod<bool>(L, &GameCore::Reporting::Notification::Instance::CanUserDismiss);
}

// Linux XP2 RVA 0x2cd0110
int32 INotificationInstance::lGetEndTurnBlocking(lua_State * L) {
    return BasicLuaMethod<GameCore::EndTurnBlockingTypes>(L, &GameCore::Reporting::Notification::Instance::GetEndTurnBlocking);
}

// Linux XP2 RVA 0x2cd0190
int32 INotificationInstance::lIsExpired(lua_State * L) {
    return BasicLuaMethod<bool>(L, &GameCore::Reporting::Notification::Instance::IsExpired);
}

// Linux XP2 RVA 0x2cd01b0
int32 INotificationInstance::lIsNeeded(lua_State * L) {
    return BasicLuaMethod<bool>(L, &GameCore::Reporting::Notification::Instance::IsNeeded);
}

// Linux XP2 RVA 0x2cd01d0
int32 INotificationInstance::lIsValidForPhase(lua_State * L) {
    return BasicLuaMethod<bool>(L, &GameCore::Reporting::Notification::Instance::IsValidForPhase);
}

} // namespace GameCore::Lua

#ifdef _MSC_VER
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
namespace GameCore::Lua {

int32 INotificationInstance::lGetIconName(lua_State* L) {
    auto* notification = GetInstance(L, 1, true);
    if (!notification) return 0;
    const auto* def = Definitions::GetNotificationDefinitions().Find(static_cast<uint>(notification->GetType()));
    const char* icon = def ? def->GetIcon() : nullptr;
    if (!icon) {
        const auto* value = notification->GetParameters().FindVariant(0x3a59791a);
        if (value) icon = static_cast<const char*>(*value);
    }
    if (icon) {
        lua_pushstring(L, icon);
        return 1;
    }
    if (!def) return 0;
    ::String::Buffer<512, ::String::ASCII> fallback;
    fallback.Format("ICON_%s", def->GetTypeName());
    lua_pushstring(L, fallback.c_str());
    return 1;
}

int32 INotificationInstance::lGetValue(lua_State* L) {
    auto* notification = GetInstance(L, 1, true);
    if (!notification) return 0;
    uint key;
    if (lua_isnumber(L, 2)) key = lua_tointeger(L, 2);
    else if (lua_isstring(L, 2)) {
        const auto* name = lua_tostring(L, 2);
        if (!*name) return 0;
        key = Utilities::MakeHash(name);
    } else return 0;
    const auto* value = notification->GetParameters().FindVariant(key);
    if (!value) return 0;
    Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *value);
    return 1;
}

} // namespace GameCore::Lua
#endif
