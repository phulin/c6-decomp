#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IDeal : public GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance> {
public:
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lGetPlayer1ID(lua_State * L);
    static int32_t lGetPlayer2ID(lua_State * L);
    static int32_t lGetOtherPlayerID(lua_State * L);
    static int32_t lGetItemCount(lua_State * L);
    static int32_t lClearItemsByValue(lua_State * L);
    static int32_t lClearItemsByType(lua_State * L);
    static int32_t lIsValid(lua_State * L);
    static int32_t lValidate(lua_State * L);
    static int32_t lAddItemOfType(lua_State * L);
    static int32_t lRemoveItem(lua_State * L);
    static int32_t lFindItemsByValueType(lua_State * L);
    static int32_t lFindItemByValueType(lua_State * L);
    static int32_t lFindItemsByType(lua_State * L);
    static int32_t lFindItemByType(lua_State * L);
    static int32_t lFindItemByID(lua_State * L);
    static int32_t lGetItemParent(lua_State * L);
    static int32_t lItems(lua_State * L);
public:
    // Linux XP2 RVA 0x2ca9440
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    static int32_t lItemsAux(lua_State * L);
    static int32_t lRemoveItemByID(lua_State * L);
    static int32_t lSetUnacceptableItem(lua_State * L);
    static int32_t lSetUnacceptableItemByID(lua_State * L);
    static int32_t lHasUnacceptableItems(lua_State * L);
    static int32_t lIsDemand(lua_State * L);
    static int32_t lIsGift(lua_State * L);
public:
    // Linux XP2 RVA 0x2ca9bc0
    static const char* GetTypeName() { return "DiplomacyDeal"; }
};

} // namespace GameCore::Lua
