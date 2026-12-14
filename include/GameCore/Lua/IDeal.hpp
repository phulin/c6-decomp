#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IDeal : public GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance> {
public:
    // XP2 declaration 0x2ca81b0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ca85b0
    static int32_t lGetPlayer1ID(lua_State * L);
    // XP2 declaration 0x2ca85e0
    static int32_t lGetPlayer2ID(lua_State * L);
    // XP2 declaration 0x2ca8610
    static int32_t lGetOtherPlayerID(lua_State * L);
    // XP2 declaration 0x2ca8660
    static int32_t lGetItemCount(lua_State * L);
    // XP2 declaration 0x2ca8790
    static int32_t lClearItemsByValue(lua_State * L);
    // XP2 declaration 0x2ca8840
    static int32_t lClearItemsByType(lua_State * L);
    // XP2 declaration 0x2ca8960
    static int32_t lIsValid(lua_State * L);
    // XP2 declaration 0x2ca8a50
    static int32_t lValidate(lua_State * L);
    // XP2 declaration 0x2ca8a90
    static int32_t lAddItemOfType(lua_State * L);
    // XP2 declaration 0x2ca8c60
    static int32_t lRemoveItem(lua_State * L);
    // XP2 declaration 0x2ca8ce0
    static int32_t lFindItemsByValueType(lua_State * L);
    // XP2 declaration 0x2ca8f00
    static int32_t lFindItemByValueType(lua_State * L);
    // XP2 declaration 0x2ca9000
    static int32_t lFindItemsByType(lua_State * L);
    // XP2 declaration 0x2ca9200
    static int32_t lFindItemByType(lua_State * L);
    // XP2 declaration 0x2ca92f0
    static int32_t lFindItemByID(lua_State * L);
    // XP2 declaration 0x2ca9360
    static int32_t lGetItemParent(lua_State * L);
    // XP2 declaration 0x2ca93f0
    static int32_t lItems(lua_State * L);
public:
    // Linux XP2 RVA 0x2ca9440
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2ca9450
    static int32_t lItemsAux(lua_State * L);
    // XP2 declaration 0x2ca9560
    static int32_t lRemoveItemByID(lua_State * L);
    // XP2 declaration 0x2ca9570
    static int32_t lSetUnacceptableItem(lua_State * L);
    // XP2 declaration 0x2ca9580
    static int32_t lSetUnacceptableItemByID(lua_State * L);
    // XP2 declaration 0x2ca9590
    static int32_t lHasUnacceptableItems(lua_State * L);
    // XP2 declaration 0x2ca95a0
    static int32_t lIsDemand(lua_State * L);
    // XP2 declaration 0x2ca95b0
    static int32_t lIsGift(lua_State * L);
public:
    // Linux XP2 RVA 0x2ca9bc0
    static const char* GetTypeName() { return "DiplomacyDeal"; }
};

} // namespace GameCore::Lua
