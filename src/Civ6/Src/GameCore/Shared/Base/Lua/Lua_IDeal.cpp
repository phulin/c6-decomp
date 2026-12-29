#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDeal.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealItem.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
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
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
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

// Linux XP2 RVA 0x2ca81b0
void IDeal::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetPlayer1ID, 0, "lGetPlayer1ID", 0);
    lua_setfield(L, t, "GetPlayer1ID");
    hks_pushnamedcclosure(L, lGetPlayer2ID, 0, "lGetPlayer2ID", 0);
    lua_setfield(L, t, "GetPlayer2ID");
    hks_pushnamedcclosure(L, lGetOtherPlayerID, 0, "lGetOtherPlayerID", 0);
    lua_setfield(L, t, "GetOtherPlayerID");
    hks_pushnamedcclosure(L, lGetItemCount, 0, "lGetItemCount", 0);
    lua_setfield(L, t, "GetItemCount");
    hks_pushnamedcclosure(L, lClearItemsByValue, 0, "lClearItemsByValue", 0);
    lua_setfield(L, t, "ClearItemsByValue");
    hks_pushnamedcclosure(L, lClearItemsByType, 0, "lClearItemsByType", 0);
    lua_setfield(L, t, "ClearItemsByType");
    hks_pushnamedcclosure(L, lIsValid, 0, "lIsValid", 0);
    lua_setfield(L, t, "IsValid");
    hks_pushnamedcclosure(L, lValidate, 0, "lValidate", 0);
    lua_setfield(L, t, "Validate");
    hks_pushnamedcclosure(L, lAddItemOfType, 0, "lAddItemOfType", 0);
    lua_setfield(L, t, "AddItemOfType");
    hks_pushnamedcclosure(L, lRemoveItem, 0, "lRemoveItem", 0);
    lua_setfield(L, t, "RemoveItem");
    hks_pushnamedcclosure(L, lRemoveItemByID, 0, "lRemoveItemByID", 0);
    lua_setfield(L, t, "RemoveItemByID");
    hks_pushnamedcclosure(L, lSetUnacceptableItem, 0, "lSetUnacceptableItem", 0);
    lua_setfield(L, t, "SetUnacceptableItem");
    hks_pushnamedcclosure(L, lSetUnacceptableItemByID, 0, "lSetUnacceptableItemByID", 0);
    lua_setfield(L, t, "SetUnacceptableItemByID");
    hks_pushnamedcclosure(L, lHasUnacceptableItems, 0, "lHasUnacceptableItems", 0);
    lua_setfield(L, t, "HasUnacceptableItems");
    hks_pushnamedcclosure(L, lIsDemand, 0, "lIsDemand", 0);
    lua_setfield(L, t, "IsDemand");
    hks_pushnamedcclosure(L, lIsGift, 0, "lIsGift", 0);
    lua_setfield(L, t, "IsGift");
    hks_pushnamedcclosure(L, lFindItemsByValueType, 0, "lFindItemsByValueType", 0);
    lua_setfield(L, t, "FindItemsByValueType");
    hks_pushnamedcclosure(L, lFindItemByValueType, 0, "lFindItemByValueType", 0);
    lua_setfield(L, t, "FindItemByValueType");
    hks_pushnamedcclosure(L, lFindItemsByType, 0, "lFindItemsByType", 0);
    lua_setfield(L, t, "FindItemsByType");
    hks_pushnamedcclosure(L, lFindItemByType, 0, "lFindItemByType", 0);
    lua_setfield(L, t, "FindItemByType");
    hks_pushnamedcclosure(L, lFindItemByID, 0, "lFindItemByID", 0);
    lua_setfield(L, t, "FindItemByID");
    hks_pushnamedcclosure(L, lGetItemParent, 0, "lGetItemParent", 0);
    lua_setfield(L, t, "GetItemParent");
    hks_pushnamedcclosure(L, lItems, 0, "lItems", 0);
    lua_setfield(L, t, "Items");
}

// Linux XP2 RVA 0x2ca93f0
int32 IDeal::lItems(lua_State* L) {
    lua_createtable(L, 1, 0);
    hks_pushnamedcclosure(L, lItemsAux, 1, "IDeal::lItemsAux", 0);
    lua_pushvalue(L, 1);
    return 2;
}

// Linux XP2 RVA 0x2ca85b0
int32 IDeal::lGetPlayer1ID(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetPlayer1()));
    return 1;
}

// Linux XP2 RVA 0x2ca85e0
int32 IDeal::lGetPlayer2ID(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetPlayer2()));
    return 1;
}

// Linux XP2 RVA 0x2ca8a50
int32 IDeal::lValidate(lua_State* L) {
    auto* deal = GetInstance(L, 1, true);
    if (deal) {
        lua_pushinteger(L, int(deal->Validate()));
    } else {
        lua_pushinteger(L, 0);
    }
    return 1;
}

// Linux XP2 RVA 0x2ca8610
int32 IDeal::lGetOtherPlayerID(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, int(instance->GetOtherPlayer(PlayerTypes(lua_tointeger(L, 2)))));
    return 1;
}

// Linux XP2 RVA 0x2ca8660
int32 IDeal::lGetItemCount(lua_State* L) {
    auto* deal = GetInstance(L, 1, true);
    int count = 0;
    using Type = Diplomacy::Deal::Item::Types;
    switch (lua_gettop(L)) {
    case 1:
        count = deal->GetItemCount();
        break;
    case 3: {
        const auto from = PlayerTypes(lua_tointeger(L, 2));
        const auto to = PlayerTypes(lua_tointeger(L, 3));
        count = deal->GetItemCount(from, to, Type::ALL, UINT32_MAX);
        break;
    }
    case 4: {
        const auto from = PlayerTypes(lua_tointeger(L, 2));
        const auto to = PlayerTypes(lua_tointeger(L, 3));
        const auto type = Type(lua_tointeger(L, 4));
        count = deal->GetItemCount(from, to, type, UINT32_MAX);
        break;
    }
    case 5: {
        const auto from = PlayerTypes(lua_tointeger(L, 2));
        const auto to = PlayerTypes(lua_tointeger(L, 3));
        const auto type = Type(lua_tointeger(L, 4));
        const unsigned value = lua_tointeger(L, 5);
        count = deal->GetItemCount(from, to, type, value);
        break;
    }
    }
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2ca8840
int32 IDeal::lClearItemsByType(lua_State* L) {
    auto* deal = GetInstance(L, 1, true);
    using Type = Diplomacy::Deal::Item::Types;
    switch (lua_gettop(L)) {
    case 1:
        deal->ClearItems();
        break;
    case 3: {
        const auto from = PlayerTypes(lua_tointeger(L, 2));
        const auto to = PlayerTypes(lua_tointeger(L, 3));
        deal->ClearItemsByType(from, to, Type::ALL, 0);
        break;
    }
    case 4: {
        const auto from = PlayerTypes(lua_tointeger(L, 2));
        const auto to = PlayerTypes(lua_tointeger(L, 3));
        const auto type = Type(lua_tointeger(L, 4));
        deal->ClearItemsByType(from, to, type, 0);
        break;
    }
    case 5: {
        const auto from = PlayerTypes(lua_tointeger(L, 2));
        const auto to = PlayerTypes(lua_tointeger(L, 3));
        const auto type = Type(lua_tointeger(L, 4));
        const unsigned subtype = lua_tointeger(L, 5);
        deal->ClearItemsByType(from, to, type, subtype);
        break;
    }
    }
    return 0;
}

// Linux XP2 RVA 0x2ca92f0
int32 IDeal::lFindItemByID(lua_State* L) {
    auto* deal = GetInstance(L, 1, true);
    (void)deal->GetPlayer1();
    (void)deal->GetPlayer2();
    auto* item = deal->EditItemByID(lua_tointeger(L, 2));
    if (item) {
        IDealItem::Push(L, item);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca8790
int32 IDeal::lClearItemsByValue(lua_State* L) {
    auto* deal = GetInstance(L, 1, true);
    if (lua_gettop(L) == 6) {
        const auto from = PlayerTypes(lua_tointeger(L, 2));
        const auto to = PlayerTypes(lua_tointeger(L, 3));
        const auto type = Diplomacy::Deal::Item::Types(lua_tointeger(L, 4));
        const auto subtype = unsigned(lua_tointeger(L, 5));
        const auto value = unsigned(lua_tointeger(L, 6));
        deal->ClearItemsByValue(from, to, type, subtype, value);
    }
    return 0;
}

// Linux XP2 RVA 0x2ca8960
int32 IDeal::lIsValid(lua_State* L) {
    auto* deal = GetInstance(L, 1, true);
    if (lua_gettop(L) > 1 && lua_toboolean(L, 2)) {
        Data::TypedVariantMap results;
        const int result = int(deal->IsValid(&results));
        lua_pushboolean(L, result == 1);
        lua_pushinteger(L, result);
        Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, results, false);
        return 3;
    }
    const int result = int(deal->IsValid(nullptr));
    lua_pushboolean(L, result == 1);
    lua_pushinteger(L, result);
    return 2;
}

// Linux XP2 RVA 0x2ca8a90
int32 IDeal::lAddItemOfType(lua_State* L) {
    GameCore::PlayerTypes eFromPlayer = GetInstance(L, 1, true)->GetPlayer1();
    GameCore::PlayerTypes eToPlayer = GetInstance(L, 1, true)->GetPlayer2();
    const GameCore::Diplomacy::Deal::Item::Types eType = IDealItem::GetItemType(L, 2);
    if (lua_gettop(L) >= 3) {
        eFromPlayer = PlayerTypes(lua_tointeger(L, 3));
        if (lua_gettop(L) >= 4) eToPlayer = PlayerTypes(lua_tointeger(L, 4));
        else eToPlayer = GetInstance(L, 1, true)->GetOtherPlayer(eFromPlayer);
    }
    Diplomacy::Deal::ItemRef rItem = Diplomacy::Deal::Manager::CreateDealItem(eType);
    if (rItem) {
        if (lua_gettop(L) >= 5) {
            const int subtype = lua_tointeger(L, 5);
            rItem->SetSubType(subtype);
        }
        if (lua_gettop(L) >= 6) {
            const int valueType = lua_tointeger(L, 6);
            rItem->SetValueType(Data::TypedVariant(valueType));
        }
        rItem->SetFromPlayer(eFromPlayer);
        rItem->SetToPlayer(eToPlayer);
        GetInstance(L, 1, true)->AddItem(rItem.get());
        IDealItem::Push(L, rItem.release());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca8c60
int32 IDeal::lRemoveItem(lua_State* L) {
    auto* deal = GetInstance(L, 1, true);
    if (CheckScopedInstanceType(L, 2, IDealItem::GetTypeName())) {
        if (auto* item = IDealItem::GetInstance(L, 2, true)) deal->RemoveItem(item);
    } else {
        deal->RemoveItemIndex(lua_tointeger(L, 2));
    }
    return 0;
}

// Linux XP2 RVA 0x2ca8ce0
int32 IDeal::lFindItemsByValueType(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    auto eFromPlayer = pkInstance->GetPlayer1();
    auto eToPlayer = pkInstance->GetPlayer2();
    const auto eType = IDealItem::GetItemType(L, 2);
    const auto eSubType = unsigned(lua_tointeger(L, 3));
    const auto eValueType = IDealItem::GetItemValueType(L, 4, eType, eSubType);
    if (lua_gettop(L) >= 5) {
        eFromPlayer = PlayerTypes(lua_tointeger(L, 5));
        if (lua_gettop(L) >= 6) eToPlayer = PlayerTypes(lua_tointeger(L, 6));
        else eToPlayer = pkInstance->GetOtherPlayer(eFromPlayer);
    }

    auto& kItems = pkInstance->EditItems();
    int iCount = 0;
    for (auto& kItem : kItems) {
        if (kItem->GetType() == uint(eType) && (!eSubType || kItem->GetSubType() == eSubType))
            iCount += eValueType == unsigned(kItem->GetValueType());
    }
    if (iCount > 0) {
        lua_createtable(L, iCount, 0);
        int index = 1;
        for (auto& kItem : kItems) {
            if (kItem->GetType() == uint(eType) && (!eSubType || kItem->GetSubType() == eSubType) &&
                eValueType == unsigned(kItem->GetValueType())) {
                IDealItem::Push(L, kItem.get());
                lua_rawseti(L, -2, index);
                ++index;
            }
        }
        return 1;
    }
    (void)eToPlayer;
    return 0;
}

// Linux XP2 RVA 0x2ca8f00
int32 IDeal::lFindItemByValueType(lua_State* L) {
    auto* deal = GetInstance(L, 1, true);
    auto from = deal->GetPlayer1();
    auto to = deal->GetPlayer2();
    const auto type = IDealItem::GetItemType(L, 2);
    const auto subtype = unsigned(lua_tointeger(L, 3));
    const auto value = IDealItem::GetItemValueType(L, 4, type, subtype);
    if (lua_gettop(L) >= 5) {
        from = PlayerTypes(lua_tointeger(L, 5));
        if (lua_gettop(L) >= 6) to = PlayerTypes(lua_tointeger(L, 6));
        else to = deal->GetOtherPlayer(from);
    }
    auto* item = deal->EditItemByValue(from, to, type, subtype, value);
    if (item) {
        IDealItem::Push(L, item);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca9000
int32 IDeal::lFindItemsByType(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    auto eFromPlayer = pkInstance->GetPlayer1();
    auto eToPlayer = pkInstance->GetPlayer2();
    const auto eType = IDealItem::GetItemType(L, 2);
    unsigned eSubType = 0;
    if (lua_gettop(L) >= 3) eSubType = lua_tointeger(L, 3);
    if (lua_gettop(L) >= 4) {
        eFromPlayer = PlayerTypes(lua_tointeger(L, 4));
        if (lua_gettop(L) >= 5) eToPlayer = PlayerTypes(lua_tointeger(L, 5));
        else eToPlayer = pkInstance->GetOtherPlayer(eFromPlayer);
    }

    auto& kItems = pkInstance->EditItems();
    int iCount = 0;
    for (auto& kItem : kItems) {
        if (kItem->GetType() == uint(eType) && (!eSubType || kItem->GetSubType() == eSubType))
            if (kItem->GetFromPlayer() == eFromPlayer) ++iCount;
    }
    if (iCount > 0) {
        lua_createtable(L, iCount, 0);
        int index = 1;
        for (auto& kItem : kItems) {
            if (kItem->GetType() == uint(eType) && (!eSubType || kItem->GetSubType() == eSubType) &&
                kItem->GetFromPlayer() == eFromPlayer) {
                IDealItem::Push(L, kItem.get());
                lua_rawseti(L, -2, index);
                ++index;
            }
        }
        return 1;
    }
    (void)eToPlayer;
    return 0;
}

// Linux XP2 RVA 0x2ca9200
int32 IDeal::lFindItemByType(lua_State* L) {
    auto* deal = GetInstance(L, 1, true);
    auto from = deal->GetPlayer1();
    auto to = deal->GetPlayer2();
    const auto type = IDealItem::GetItemType(L, 2);
    unsigned subtype = 0;
    if (lua_gettop(L) >= 3) subtype = lua_tointeger(L, 3);
    if (lua_gettop(L) >= 4) {
        from = PlayerTypes(lua_tointeger(L, 4));
        if (lua_gettop(L) >= 5) to = PlayerTypes(lua_tointeger(L, 5));
        else to = deal->GetOtherPlayer(from);
    }
    auto* item = deal->EditItemByType(from, to, type, subtype);
    if (item) {
        IDealItem::Push(L, item);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca9360
int32 IDeal::lGetItemParent(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    Diplomacy::Deal::Item::Instance* pkParentItem = nullptr;
    if (CheckScopedInstanceType(L, 2, IDealItem::GetTypeName())) {
        auto* pkItem = IDealItem::GetInstance(L, 2, true);
        if (pkItem) pkParentItem = pkInstance->EditItemParent(pkItem);
    } else {
        auto* pkItem = pkInstance->EditItemByID(lua_tointeger(L, 2));
        if (pkItem) pkParentItem = pkInstance->EditItemParent(pkItem);
    }
    if (pkParentItem) {
        IDealItem::Push(L, pkParentItem);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca9450
int32 IDeal::lItemsAux(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    int it = 1;
    GameCore::Diplomacy::Deal::Item::Instance* pkItem = nullptr;
    lua_pushvalue(L, -10003); // lua_upvalueindex(1)
    const int cursor = lua_gettop(L);
    lua_rawgeti(L, cursor, 1);
    const auto& kItems = pkInstance->GetItems();
    if (lua_type(L, -1) <= 0) {
        if (kItems.size() > 0) pkItem = kItems.at(0).get();
    } else {
        it = lua_tointeger(L, -1);
        if (int(kItems.size()) > it) pkItem = kItems.at(it).get();
        ++it;
    }
    int t = 1;
    lua_pop(L, 1);
    lua_pushinteger(L, it);
    lua_rawseti(L, cursor, 1);
    if (pkItem) {
        IDealItem::Push(L, pkItem);
    } else t = 0;
    return t;
}

// Linux XP2 RVA 0x2ca9440
void IDeal::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
