#include "GameCore/Lua/IDeal.hpp"
#include "GameCore/Diplomacy/Deal/Item/Types.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Lua/IDealItem.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca9440
void IDeal::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca9590
int32 IDeal::lHasUnacceptableItems(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::HasUnacceptableItems);
}

// Linux XP2 RVA 0x2ca95a0
int32 IDeal::lIsDemand(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::IsDemand);
}

// Linux XP2 RVA 0x2ca95b0
int32 IDeal::lIsGift(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::IsGift);
}

// Linux XP2 RVA 0x2ca9bc0
const char * IDeal::GetTypeName() { return "DiplomacyDeal"; }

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

// Linux XP2 RVA 0x2ca9560
int32 IDeal::lRemoveItemByID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::RemoveItemByID);
}

// Linux XP2 RVA 0x2ca9570
int32 IDeal::lSetUnacceptableItem(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::SetUnacceptableItem);
}

// Linux XP2 RVA 0x2ca9580
int32 IDeal::lSetUnacceptableItemByID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::SetUnacceptableItemByID);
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
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetOtherPlayer(PlayerTypes(lua_tointeger(L, 2)))));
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
    if (!item) return 0;
    IDealItem::Push(L, item);
    return 1;
}

} // namespace GameCore::Lua
