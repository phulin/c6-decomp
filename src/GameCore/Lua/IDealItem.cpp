#include "Data/TypedVariant.inl"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/IDealItem.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Lua/IDeal.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "au/GameCore/Lua/IDealItem.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2caa420
int32 IDealItem::lGetValueType(lua_State* L) {
    const auto* item = GetInstance(L, 1, true);
    Context::Globals::GetScriptSystem()->PushDataVariantValue(L, item->GetValueType());
    return 1;
}

// Linux XP2 RVA 0x2caa480
int32 IDealItem::lSetValueType(lua_State* L) {
    auto* item = GetInstance(L, 1, true);
    Data::TypedVariant value;
    Context::Globals::GetScriptSystem()->ToVariantValue(L, &value, item->EditParameters().GetManager(), 2);
    item->SetValueType(value);
    item->EditParameters().GetManager()->DestroyVariant(value);
    return 1;
}

// Linux XP2 RVA 0x2caa720
int32 IDealItem::lIsValid(lua_State* L) {
    auto* item = GetInstance(L, 1, true);
    const bool hasDeal = lua_gettop(L) >= 2 && CheckScopedInstanceType(L, 2, IDeal::GetTypeName());
    const int index = hasDeal ? 3 : 2;
    auto* deal = hasDeal ? IDeal::GetInstance(L, 2, true) : nullptr;
    const bool details = lua_gettop(L) >= index && lua_toboolean(L, index);
    if (details) {
        Data::TypedVariantMap results;
        const int result = static_cast<int>(item->IsValid(deal, &results));
        lua_pushboolean(L, result == 1);
        lua_pushinteger(L, result);
        Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, results, false);
        return 3;
    }
    const int result = static_cast<int>(item->IsValid(deal, nullptr));
    lua_pushboolean(L, result == 1);
    lua_pushinteger(L, result);
    return 2;
}

// Linux XP2 RVA 0x2caaab0
int32 IDealItem::lGetParameterValue(lua_State* L) {
    int32 result = 0;
    const auto* item = GetInstance(L, 1, true);
    if (item) {
        const auto& parameters = item->GetParameters();
        if (lua_gettop(L) >= 2) {
            const unsigned key = Utility::GetNumberOrHash(L, 2);
            const auto* value = parameters.FindVariant(key);
            if (value) {
                Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *value);
                result = 1;
            }
        }
    }
    return result;
}

// Linux XP2 RVA 0x2caab30
int32 IDealItem::lSetParameterValue(lua_State* L) {
    auto* item = GetInstance(L, 1, true);
    if (item) {
        auto& parameters = item->EditParameters();
        if (lua_gettop(L) < 3) return 0;
        const unsigned key = Utility::GetNumberOrHash(L, 2);
        if (!key) return 0;
        if (lua_isnil(L, 3)) {
            parameters.RemoveVariant(key);
        } else {
            auto* value = parameters.CreateVariant(key, Data::VariantValueType::dvt_None,
                                                   Data::VariantModifierType::dvt_NoModifiers);
            Context::Globals::GetScriptSystem()->ToVariantValue(
                L, value, parameters.GetManager(), 3);
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2caac00
void IDealItem::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2caac80
int32 IDealItem::lIsChild(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsChild);
}

// Linux XP2 RVA 0x2caad40
int32 IDealItem::lIsExpired(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsExpired);
}

// Linux XP2 RVA 0x2caad50
int32 IDealItem::lIsLocked(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsLocked);
}

// Linux XP2 RVA 0x2caad60
int32 IDealItem::lIsUnacceptable(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsUnacceptable);
}

// Linux XP2 RVA 0x2caad70
int32 IDealItem::lSetLocked(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetLocked);
}

// Linux XP2 RVA 0x2ca9bd0
void IDealItem::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetType, 0, "lGetType", 0);
    lua_setfield(L, t, "GetType");
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetParentID, 0, "lGetParentID", 0);
    lua_setfield(L, t, "GetParentID");
    hks_pushnamedcclosure(L, lIsChild, 0, "lIsChild", 0);
    lua_setfield(L, t, "IsChild");
    hks_pushnamedcclosure(L, lGetSubType, 0, "lGetSubType", 0);
    lua_setfield(L, t, "GetSubType");
    hks_pushnamedcclosure(L, lSetSubType, 0, "lSetSubType", 0);
    lua_setfield(L, t, "SetSubType");
    hks_pushnamedcclosure(L, lGetSubTypeID, 0, "lGetSubTypeID", 0);
    lua_setfield(L, t, "GetSubTypeID");
    hks_pushnamedcclosure(L, lGetSubTypeNameID, 0, "lGetSubTypeNameID", 0);
    lua_setfield(L, t, "GetSubTypeNameID");
    hks_pushnamedcclosure(L, lGetValueType, 0, "lGetValueType", 0);
    lua_setfield(L, t, "GetValueType");
    hks_pushnamedcclosure(L, lSetValueType, 0, "lSetValueType", 0);
    lua_setfield(L, t, "SetValueType");
    hks_pushnamedcclosure(L, lGetValueTypeID, 0, "lGetValueTypeID", 0);
    lua_setfield(L, t, "GetValueTypeID");
    hks_pushnamedcclosure(L, lGetValueTypeNameID, 0, "lGetValueTypeNameID", 0);
    lua_setfield(L, t, "GetValueTypeNameID");
    hks_pushnamedcclosure(L, lGetValueCategory, 0, "lGetValueCategory", 0);
    lua_setfield(L, t, "GetValueCategory");
    hks_pushnamedcclosure(L, lGetEnactedTurn, 0, "lGetEnactedTurn", 0);
    lua_setfield(L, t, "GetEnactedTurn");
    hks_pushnamedcclosure(L, lGetEndTurn, 0, "lGetEndTurn", 0);
    lua_setfield(L, t, "GetEndTurn");
    hks_pushnamedcclosure(L, lGetDuration, 0, "lGetDuration", 0);
    lua_setfield(L, t, "GetDuration");
    hks_pushnamedcclosure(L, lSetDuration, 0, "lSetDuration", 0);
    lua_setfield(L, t, "SetDuration");
    hks_pushnamedcclosure(L, lGetAmount, 0, "lGetAmount", 0);
    lua_setfield(L, t, "GetAmount");
    hks_pushnamedcclosure(L, lSetAmount, 0, "lSetAmount", 0);
    lua_setfield(L, t, "SetAmount");
    hks_pushnamedcclosure(L, lGetMaxAmount, 0, "lGetMaxAmount", 0);
    lua_setfield(L, t, "GetMaxAmount");
    hks_pushnamedcclosure(L, lGetMinAmount, 0, "lGetMinAmount", 0);
    lua_setfield(L, t, "GetMinAmount");
    hks_pushnamedcclosure(L, lIsExpired, 0, "lIsExpired", 0);
    lua_setfield(L, t, "IsExpired");
    hks_pushnamedcclosure(L, lIsLocked, 0, "lIsLocked", 0);
    lua_setfield(L, t, "IsLocked");
    hks_pushnamedcclosure(L, lIsUnacceptable, 0, "lIsUnacceptable", 0);
    lua_setfield(L, t, "IsUnacceptable");
    hks_pushnamedcclosure(L, lSetLocked, 0, "lSetLocked", 0);
    lua_setfield(L, t, "SetLocked");
    hks_pushnamedcclosure(L, lIsValid, 0, "lIsValid", 0);
    lua_setfield(L, t, "IsValid");
    hks_pushnamedcclosure(L, lHasPossibleValues, 0, "lHasPossibleValues", 0);
    lua_setfield(L, t, "HasPossibleValues");
    hks_pushnamedcclosure(L, lHasPossibleAmounts, 0, "lHasPossibleAmounts", 0);
    lua_setfield(L, t, "HasPossibleAmounts");
    hks_pushnamedcclosure(L, lHasPossibleDurations, 0, "lHasPossibleDurations", 0);
    lua_setfield(L, t, "HasPossibleDurations");
    hks_pushnamedcclosure(L, lGetFromPlayerID, 0, "lGetFromPlayerID", 0);
    lua_setfield(L, t, "GetFromPlayerID");
    hks_pushnamedcclosure(L, lSetFromPlayerID, 0, "lSetFromPlayerID", 0);
    lua_setfield(L, t, "SetFromPlayerID");
    hks_pushnamedcclosure(L, lGetToPlayerID, 0, "lGetToPlayerID", 0);
    lua_setfield(L, t, "GetToPlayerID");
    hks_pushnamedcclosure(L, lSetToPlayerID, 0, "lSetToPlayerID", 0);
    lua_setfield(L, t, "SetToPlayerID");
    hks_pushnamedcclosure(L, lSetPlayerIDs, 0, "lSetPlayerIDs", 0);
    lua_setfield(L, t, "SetPlayerIDs");
    hks_pushnamedcclosure(L, lGetPlayerIDs, 0, "lGetPlayerIDs", 0);
    lua_setfield(L, t, "GetPlayerIDs");
    hks_pushnamedcclosure(L, lGetParameterValue, 0, "lGetParameterValue", 0);
    lua_setfield(L, t, "GetParameterValue");
    hks_pushnamedcclosure(L, lSetParameterValue, 0, "lSetParameterValue", 0);
    lua_setfield(L, t, "SetParameterValue");
}

// Linux XP2 RVA 0x2caa860
int32 IDealItem::lHasPossibleValues(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->HasPossibleValues());
    return 1;
}

// Linux XP2 RVA 0x2caa8a0
int32 IDealItem::lHasPossibleAmounts(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->HasPossibleAmounts());
    return 1;
}

// Linux XP2 RVA 0x2caa8e0
int32 IDealItem::lHasPossibleDurations(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1, true)->HasPossibleDurations());
    return 1;
}

// Linux XP2 RVA 0x2caa950
int32 IDealItem::lSetFromPlayerID(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    instance->SetFromPlayer(PlayerTypes(lua_tointeger(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2caa9c0
int32 IDealItem::lSetToPlayerID(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    instance->SetToPlayer(PlayerTypes(lua_tointeger(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2caaa00
int32 IDealItem::lSetPlayerIDs(lua_State* L) {
    auto* item = GetInstance(L, 1, true);
    item->SetFromPlayer(PlayerTypes(lua_tointeger(L, 2)));
    item->SetToPlayer(PlayerTypes(lua_tointeger(L, 3)));
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2caac10
GameCore::Diplomacy::Deal::Item::Types IDealItem::GetItemType(lua_State * L, int indx) {
    return static_cast<Diplomacy::Deal::Item::Types>(Utility::GetNumberOrHash(L, indx));
}

// Linux XP2 RVA 0x2caac50
int32 IDealItem::lGetType(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetType);
}

// Linux XP2 RVA 0x2caac60
int32 IDealItem::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetID);
}

// Linux XP2 RVA 0x2caac70
int32 IDealItem::lGetParentID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetParentID);
}

// Linux XP2 RVA 0x2caac90
int32 IDealItem::lGetSubType(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetSubType);
}

// Linux XP2 RVA 0x2caaca0
int32 IDealItem::lSetSubType(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetSubType);
}

// Linux XP2 RVA 0x2caacb0
int32 IDealItem::lGetValueCategory(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetValueCategory);
}

// Linux XP2 RVA 0x2caacc0
int32 IDealItem::lGetEnactedTurn(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetEnactedTurn);
}

// Linux XP2 RVA 0x2caacd0
int32 IDealItem::lGetEndTurn(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetEndTurn);
}

// Linux XP2 RVA 0x2caace0
int32 IDealItem::lGetDuration(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetDuration);
}

// Linux XP2 RVA 0x2caacf0
int32 IDealItem::lSetDuration(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetDuration);
}

// Linux XP2 RVA 0x2caad00
int32 IDealItem::lGetAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetAmount);
}

// Linux XP2 RVA 0x2caad10
int32 IDealItem::lSetAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetAmount);
}

// Linux XP2 RVA 0x2caad20
int32 IDealItem::lGetMaxAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetMaxAmount);
}

// Linux XP2 RVA 0x2caad30
int32 IDealItem::lGetMinAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetMinAmount);
}

// Linux XP2 RVA 0x2caa920
int32 IDealItem::lGetFromPlayerID(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetFromPlayer()));
    return 1;
}

// Linux XP2 RVA 0x2caa990
int32 IDealItem::lGetToPlayerID(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetToPlayer()));
    return 1;
}

// Linux XP2 RVA 0x2caaa60
int32 IDealItem::lGetPlayerIDs(lua_State* L) {
    auto* item = GetInstance(L, 1, true);
    lua_pushinteger(L, int(item->GetFromPlayer()));
    lua_pushinteger(L, int(item->GetToPlayer()));
    return 2;
}

// Linux XP2 RVA 0x2caac20
uint IDealItem::GetItemValueType(lua_State* L, int index, Diplomacy::Deal::Item::Types type, uint subType) {
    return Diplomacy::Deal::Manager::GetItemValueType(type, subType, Utility::GetNumberOrHash(L, index));
}

} // namespace GameCore::Lua
