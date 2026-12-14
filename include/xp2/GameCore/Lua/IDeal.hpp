#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IDeal : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance">> {
public:
    // XP2 declaration 0x2ca81b0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ca85b0
    // DWARF: static int32 lGetPlayer1ID(lua_State * L);
    static int32_t lGetPlayer1ID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca85e0
    // DWARF: static int32 lGetPlayer2ID(lua_State * L);
    static int32_t lGetPlayer2ID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca8610
    // DWARF: static int32 lGetOtherPlayerID(lua_State * L);
    static int32_t lGetOtherPlayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca8660
    // DWARF: static int32 lGetItemCount(lua_State * L);
    static int32_t lGetItemCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca8790
    // DWARF: static int32 lClearItemsByValue(lua_State * L);
    static int32_t lClearItemsByValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca8840
    // DWARF: static int32 lClearItemsByType(lua_State * L);
    static int32_t lClearItemsByType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca8960
    // DWARF: static int32 lIsValid(lua_State * L);
    static int32_t lIsValid(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca8a50
    // DWARF: static int32 lValidate(lua_State * L);
    static int32_t lValidate(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca8a90
    // DWARF: static int32 lAddItemOfType(lua_State * L);
    static int32_t lAddItemOfType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca8c60
    // DWARF: static int32 lRemoveItem(lua_State * L);
    static int32_t lRemoveItem(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca8ce0
    // DWARF: static int32 lFindItemsByValueType(lua_State * L);
    static int32_t lFindItemsByValueType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca8f00
    // DWARF: static int32 lFindItemByValueType(lua_State * L);
    static int32_t lFindItemByValueType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca9000
    // DWARF: static int32 lFindItemsByType(lua_State * L);
    static int32_t lFindItemsByType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca9200
    // DWARF: static int32 lFindItemByType(lua_State * L);
    static int32_t lFindItemByType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca92f0
    // DWARF: static int32 lFindItemByID(lua_State * L);
    static int32_t lFindItemByID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca9360
    // DWARF: static int32 lGetItemParent(lua_State * L);
    static int32_t lGetItemParent(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca93f0
    // DWARF: static int32 lItems(lua_State * L);
    static int32_t lItems(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca9440
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ca9450
    // DWARF: static int32 lItemsAux(lua_State * L);
    static int32_t lItemsAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca9560
    // DWARF: static int32 lRemoveItemByID(lua_State * L);
    static int32_t lRemoveItemByID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca9570
    // DWARF: static int32 lSetUnacceptableItem(lua_State * L);
    static int32_t lSetUnacceptableItem(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca9580
    // DWARF: static int32 lSetUnacceptableItemByID(lua_State * L);
    static int32_t lSetUnacceptableItemByID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca9590
    // DWARF: static int32 lHasUnacceptableItems(lua_State * L);
    static int32_t lHasUnacceptableItems(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca95a0
    // DWARF: static int32 lIsDemand(lua_State * L);
    static int32_t lIsDemand(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca95b0
    // DWARF: static int32 lIsGift(lua_State * L);
    static int32_t lIsGift(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca9bc0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
