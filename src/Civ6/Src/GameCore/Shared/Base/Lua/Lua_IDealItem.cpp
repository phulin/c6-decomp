#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealItem.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDeal.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDeal.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealItem.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"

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
    const bool hasDeal = lua_gettop(L) > 1 && CheckScopedInstanceType(L, 2, IDeal::GetTypeName());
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
    const auto* item = GetInstance(L, 1, true);
    if (item) {
        const auto& parameters = item->GetParameters();
        if (lua_gettop(L) >= 2) {
            const unsigned key = Utility::GetNumberOrHash(L, 2);
            const auto* value = parameters.FindVariant(key);
            if (value) {
                Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *value);
                return 1;
            }
        }
    }
    return 0;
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

#ifdef _MSC_VER
#include "Reconstruction/src/String/Buffer.inl"

namespace GameCore::Lua {

int32 IDealItem::lGetSubTypeID(lua_State* L) {
    auto item = GetInstance(L, 1, true);
    String::Buffer<256, String::ASCII> text;
    item->GetSubTypeID(text.GetBufferWriter(), text.GetBufferSize());
    if (!text.GetLength()) return 0;
    lua_pushstring(L, text.c_str());
    return 1;
}

int32 IDealItem::lGetSubTypeNameID(lua_State* L) {
    auto item = GetInstance(L, 1, true);
    String::Buffer<256, String::ASCII> text;
    item->GetSubTypeNameID(text.GetBufferWriter(), text.GetBufferSize());
    if (!text.GetLength()) return 0;
    lua_pushstring(L, text.c_str());
    return 1;
}

int32 IDealItem::lGetValueTypeID(lua_State* L) {
    auto item = GetInstance(L, 1, true);
    String::Buffer<256, String::ASCII> text;
    item->GetValueTypeID(text.GetBufferWriter(), text.GetBufferSize());
    if (!text.GetLength()) return 0;
    lua_pushstring(L, text.c_str());
    return 1;
}

int32 IDealItem::lGetValueTypeNameID(lua_State* L) {
    auto item = GetInstance(L, 1, true);
    String::Buffer<256, String::ASCII> text;
    item->GetValueTypeNameID(text.GetBufferWriter(), text.GetBufferSize());
    if (!text.GetLength()) return 0;
    lua_pushstring(L, text.c_str());
    return 1;
}

} // namespace GameCore::Lua
#endif
