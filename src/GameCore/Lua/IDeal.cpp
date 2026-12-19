#include "GameCore/Lua/IDeal.hpp"

#include "GameCore/Lua/IDealItem.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"

namespace GameCore::Lua {

namespace {
struct DealSearch {
    int from, to;
    unsigned type, subtype, value;

    DealSearch(lua_State* L, Diplomacy::Deal::Instance& deal, bool byValue)
        : from(deal.GetPlayer1()), to(deal.GetPlayer2()) {
        const auto key = IDealItem::GetItemType(L, 2);
        type = static_cast<unsigned>(key);
        subtype = byValue || lua_gettop(L) >= 3 ? lua_tointeger(L, 3) : 0;
        value = byValue ? IDealItem::GetItemValueType(L, 4, key, subtype) : 0;
        const int index = byValue ? 5 : 4;
        if (lua_gettop(L) >= index) {
            from = lua_tointeger(L, index);
            to = lua_gettop(L) > index ? lua_tointeger(L, index + 1) : deal.GetOtherPlayer(from);
        }
    }
};

int pushDealItem(lua_State* L, Diplomacy::Deal::Item::Instance* item) {
    if (!item) return 0;
    IDealItem::Push(L, item);
    return 1;
}

template<class Match>
int pushDealItems(lua_State* L, const Simulation::Deals::Items& items, Match matches) {
    int count = 0;
    for (const auto& item : items)
        if (matches(*item)) ++count;
    if (!count) return 0;
    lua_createtable(L, count, 0);
    int index = 1;
    for (const auto& item : items) {
        if (!matches(*item)) continue;
        IDealItem::Push(L, item.get());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}
} // namespace

// Linux XP2 RVA 0x2ca81b0
void IDeal::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetPlayer1ID", lGetPlayer1ID);
    GameCore::Lua::detail::setMethod(L, t, "GetPlayer2ID", lGetPlayer2ID);
    GameCore::Lua::detail::setMethod(L, t, "GetOtherPlayerID", lGetOtherPlayerID);
    GameCore::Lua::detail::setMethod(L, t, "GetItemCount", lGetItemCount);
    GameCore::Lua::detail::setMethod(L, t, "ClearItemsByValue", lClearItemsByValue);
    GameCore::Lua::detail::setMethod(L, t, "ClearItemsByType", lClearItemsByType);
    GameCore::Lua::detail::setMethod(L, t, "IsValid", lIsValid);
    GameCore::Lua::detail::setMethod(L, t, "Validate", lValidate);
    GameCore::Lua::detail::setMethod(L, t, "AddItemOfType", lAddItemOfType);
    GameCore::Lua::detail::setMethod(L, t, "RemoveItem", lRemoveItem);
    GameCore::Lua::detail::setMethod(L, t, "RemoveItemByID", lRemoveItemByID);
    GameCore::Lua::detail::setMethod(L, t, "SetUnacceptableItem", lSetUnacceptableItem);
    GameCore::Lua::detail::setMethod(L, t, "SetUnacceptableItemByID", lSetUnacceptableItemByID);
    GameCore::Lua::detail::setMethod(L, t, "HasUnacceptableItems", lHasUnacceptableItems);
    GameCore::Lua::detail::setMethod(L, t, "IsDemand", lIsDemand);
    GameCore::Lua::detail::setMethod(L, t, "IsGift", lIsGift);
    GameCore::Lua::detail::setMethod(L, t, "FindItemsByValueType", lFindItemsByValueType);
    GameCore::Lua::detail::setMethod(L, t, "FindItemByValueType", lFindItemByValueType);
    GameCore::Lua::detail::setMethod(L, t, "FindItemsByType", lFindItemsByType);
    GameCore::Lua::detail::setMethod(L, t, "FindItemByType", lFindItemByType);
    GameCore::Lua::detail::setMethod(L, t, "FindItemByID", lFindItemByID);
    GameCore::Lua::detail::setMethod(L, t, "GetItemParent", lGetItemParent);
    GameCore::Lua::detail::setMethod(L, t, "Items", lItems);
}

// Linux XP2 RVA 0x2ca85b0
int32_t IDeal::lGetPlayer1ID(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetPlayer1());
    return 1;
}

// Linux XP2 RVA 0x2ca85e0
int32_t IDeal::lGetPlayer2ID(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetPlayer2());
    return 1;
}

// Linux XP2 RVA 0x2ca8610
int32_t IDeal::lGetOtherPlayerID(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetOtherPlayer(lua_tointeger(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x2ca8660
int32_t IDeal::lGetItemCount(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    const int top = lua_gettop(L);
    int count = 0;
    if (top == 1) {
        count = deal->GetItemCount();
    } else if (top >= 3 && top <= 5) {
        const int from = lua_tointeger(L, 2);
        const int to = lua_tointeger(L, 3);
        const unsigned type = top >= 4 ? lua_tointeger(L, 4) : deal->any_type;
        const unsigned value = top == 5 ? lua_tointeger(L, 5) : UINT32_MAX;
        count = deal->GetItemCount(from, to, type, value);
    }
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2ca8790
int32_t IDeal::lClearItemsByValue(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    if (lua_gettop(L) == 6) {
        const int from = lua_tointeger(L, 2);
        const int to = lua_tointeger(L, 3);
        const unsigned type = lua_tointeger(L, 4);
        const unsigned subtype = lua_tointeger(L, 5);
        deal->ClearItemsByValue(from, to, type, subtype, lua_tointeger(L, 6));
    }
    return 0;
}

// Linux XP2 RVA 0x2ca8840
int32_t IDeal::lClearItemsByType(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    const int top = lua_gettop(L);
    if (top == 1) {
        deal->ClearItems();
    } else if (top >= 3 && top <= 5) {
        const int from = lua_tointeger(L, 2);
        const int to = lua_tointeger(L, 3);
        const unsigned type = top >= 4 ? lua_tointeger(L, 4) : deal->any_type;
        const unsigned subtype = top == 5 ? lua_tointeger(L, 5) : 0;
        deal->ClearItemsByType(from, to, type, subtype);
    }
    return 0;
}

// Linux XP2 RVA 0x2ca8960
int32_t IDeal::lIsValid(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    const bool details = lua_gettop(L) >= 2 && lua_toboolean(L, 2);
    std::optional<Data::TypedVariantMap> results;
    const int result = deal->IsValid(details ? &results.emplace() : nullptr);
    lua_pushboolean(L, result == 1);
    lua_pushinteger(L, result);
    if (!details) return 2;
    // ScriptSystem +0xb0 passes false for name lookup (Civ6 VA 0x32464a0).
    Utility::PushDataVariantMap(L, *results, false);
    return 3;
}

// Linux XP2 RVA 0x2ca8a50
int32_t IDeal::lValidate(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    lua_pushinteger(L, deal ? deal->Validate() : 0);
    return 1;
}

// Linux XP2 RVA 0x2ca8a90
int32_t IDeal::lAddItemOfType(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    int from = deal->GetPlayer1();
    int to = deal->GetPlayer2();
    const auto type = IDealItem::GetItemType(L, 2);
    if (lua_gettop(L) >= 3) {
        from = lua_tointeger(L, 3);
        to = lua_gettop(L) >= 4 ? lua_tointeger(L, 4) : deal->GetOtherPlayer(from);
    }
    auto item = Diplomacy::Deal::Manager::CreateDealItem(deal->context, static_cast<unsigned>(type));
    if (!item) return 0;
    if (lua_gettop(L) >= 5) item->SetSubType(lua_tointeger(L, 5));
    if (lua_gettop(L) >= 6) item->SetValueType({2, static_cast<unsigned>(lua_tointeger(L, 6))});
    item->SetFromPlayer(from);
    item->SetToPlayer(to);
    return pushDealItem(L, deal->AddItem(std::move(item)));
}

// Linux XP2 RVA 0x2ca8c60
int32_t IDeal::lRemoveItem(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    if (CheckScopedInstanceType(L, 2, IDealItem::GetTypeName())) {
        if (auto* item = IDealItem::GetInstance(L, 2)) deal->RemoveItemByPointer(item);
    } else {
        deal->RemoveItemIndex(lua_tointeger(L, 2));
    }
    return 0;
}

// Linux XP2 RVA 0x2ca8ce0
int32_t IDeal::lFindItemsByValueType(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    const DealSearch query(L, *deal, true);
    return pushDealItems(L, deal->EditItems(), [&](const auto& item) {
        return item.GetType() == query.type && (!query.subtype || item.GetSubType() == query.subtype) &&
               item.GetValueType().AsUnsigned() == query.value;
    });
}

// Linux XP2 RVA 0x2ca8f00
int32_t IDeal::lFindItemByValueType(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    const DealSearch query(L, *deal, true);
    return pushDealItem(L, deal->EditItemByValue(query.from, query.to, query.type, query.subtype, query.value));
}

// Linux XP2 RVA 0x2ca9000
int32_t IDeal::lFindItemsByType(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    const DealSearch query(L, *deal, false);
    return pushDealItems(L, deal->EditItems(), [&](const auto& item) {
        return item.GetType() == query.type && (!query.subtype || item.GetSubType() == query.subtype) &&
               item.GetFromPlayer() == query.from;
    });
}

// Linux XP2 RVA 0x2ca9200
int32_t IDeal::lFindItemByType(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    const DealSearch query(L, *deal, false);
    return pushDealItem(L, deal->EditItemByType(query.from, query.to, query.type, query.subtype));
}

// Linux XP2 RVA 0x2ca92f0
int32_t IDeal::lFindItemByID(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    (void)deal->GetPlayer1();
    (void)deal->GetPlayer2();
    return pushDealItem(L, deal->EditItemByID(lua_tointeger(L, 2)));
}

// Linux XP2 RVA 0x2ca9360
int32_t IDeal::lGetItemParent(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    auto* item = CheckScopedInstanceType(L, 2, IDealItem::GetTypeName())
        ? IDealItem::GetInstance(L, 2) : deal->EditItemByID(lua_tointeger(L, 2));
    return item ? pushDealItem(L, deal->EditItemParent(item)) : 0;
}

// Linux XP2 RVA 0x2ca93f0
int32_t IDeal::lItems(lua_State* L) {
    lua_createtable(L, 1, 0);
    lua_pushcclosure(L, lItemsAux, 1);
    lua_pushvalue(L, 1);
    return 2;
}

// Linux XP2 RVA 0x2ca9450
int32_t IDeal::lItemsAux(lua_State* L) {
    auto* deal = GetInstance(L, 1);
    lua_pushvalue(L, detail::globals - 1); // First Lua 5.1 upvalue.
    const int cursor = lua_gettop(L);
    lua_rawgeti(L, cursor, 1);
    const auto& items = deal->GetItems();
    const int index = lua_type(L, -1) > detail::nil ? lua_tointeger(L, -1) : 0;
    auto* item = index < static_cast<int>(items.size()) ? items.at(index).get() : nullptr;
    lua_settop(L, -2);
    lua_pushinteger(L, index + 1);
    lua_rawseti(L, cursor, 1);
    return pushDealItem(L, item);
}

// Linux XP2 RVA 0x2ca9560
int32_t IDeal::lRemoveItemByID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::RemoveItemByID);
}

// Linux XP2 RVA 0x2ca9570
int32_t IDeal::lSetUnacceptableItem(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::SetUnacceptableItem);
}

// Linux XP2 RVA 0x2ca9580
int32_t IDeal::lSetUnacceptableItemByID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::SetUnacceptableItemByID);
}

// Linux XP2 RVA 0x2ca9590
int32_t IDeal::lHasUnacceptableItems(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::HasUnacceptableItems);
}

// Linux XP2 RVA 0x2ca95a0
int32_t IDeal::lIsDemand(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::IsDemand);
}

// Linux XP2 RVA 0x2ca95b0
int32_t IDeal::lIsGift(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::IsGift);
}

// Linux XP2 RVA 0x2ca9440
void IDeal::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca9bc0
const char* IDeal::GetTypeName() { return "DiplomacyDeal"; }

} // namespace GameCore::Lua
