#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IDeal : public GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance> {
public:
    // XP2 declaration 0x2ca81b0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ca9440
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca9bc0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca85b0
    static int32 lGetPlayer1ID(lua_State * L);
    // XP2 declaration 0x2ca85e0
    static int32 lGetPlayer2ID(lua_State * L);
    // XP2 declaration 0x2ca8610
    static int32 lGetOtherPlayerID(lua_State * L);
    // XP2 declaration 0x2ca8660
    static int32 lGetItemCount(lua_State * L);
    // XP2 declaration 0x2ca8840
    static int32 lClearItemsByType(lua_State * L);
    // XP2 declaration 0x2ca8790
    static int32 lClearItemsByValue(lua_State * L);
    // XP2 declaration 0x2ca8960
    static int32 lIsValid(lua_State * L);
    // XP2 declaration 0x2ca8a50
    static int32 lValidate(lua_State * L);
    // XP2 declaration 0x2ca8a90
    static int32 lAddItemOfType(lua_State * L);
    // XP2 declaration 0x2ca8c60
    static int32 lRemoveItem(lua_State * L);
    // XP2 declaration 0x2ca9560
    static int32 lRemoveItemByID(lua_State * L);
    // XP2 declaration 0x2ca9570
    static int32 lSetUnacceptableItem(lua_State * L);
    // XP2 declaration 0x2ca9580
    static int32 lSetUnacceptableItemByID(lua_State * L);
    // XP2 declaration 0x2ca9590
    static int32 lHasUnacceptableItems(lua_State * L);
    // XP2 declaration 0x2ca95a0
    static int32 lIsDemand(lua_State * L);
    // XP2 declaration 0x2ca95b0
    static int32 lIsGift(lua_State * L);
    // XP2 declaration 0x2ca8f00
    static int32 lFindItemByValueType(lua_State * L);
    // XP2 declaration 0x2ca9200
    static int32 lFindItemByType(lua_State * L);
    // XP2 declaration 0x2ca92f0
    static int32 lFindItemByID(lua_State * L);
    // XP2 declaration 0x2ca9000
    static int32 lFindItemsByType(lua_State * L);
    // XP2 declaration 0x2ca8ce0
    static int32 lFindItemsByValueType(lua_State * L);
    // XP2 declaration 0x2ca9360
    static int32 lGetItemParent(lua_State * L);
    // XP2 declaration 0x2ca93f0
    static int32 lItems(lua_State * L);
    // XP2 declaration 0x2ca9450
    static int32 lItemsAux(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"

namespace GameCore::Lua {
inline int32 IDeal::lSetUnacceptableItem(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::SetUnacceptableItem);
}
}
namespace GameCore::Lua {
inline int32 IDeal::lSetUnacceptableItemByID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::SetUnacceptableItemByID);
}
}
namespace GameCore::Lua {
inline const char * IDeal::GetTypeName() { return "DiplomacyDeal"; }
}
namespace GameCore::Lua {
inline int32 IDeal::lHasUnacceptableItems(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::HasUnacceptableItems);
}
}
namespace GameCore::Lua {
inline int32 IDeal::lIsDemand(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::IsDemand);
}
}
namespace GameCore::Lua {
inline int32 IDeal::lIsGift(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::IsGift);
}
}
namespace GameCore::Lua {
inline int32 IDeal::lRemoveItemByID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::RemoveItemByID);
}
}
