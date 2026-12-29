#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal::Item { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Lua {

class IDealItem : public GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance> {
public:
    // XP2 declaration 0x2ca9bd0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2caac00
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca9940
    static const char * GetTypeName();
    // XP2 declaration 0x2caac10
    static GameCore::Diplomacy::Deal::Item::Types GetItemType(lua_State * L, int indx);
    // XP2 declaration 0x2caac20
    static uint GetItemValueType(lua_State * L, int indx, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType);
protected:
    // XP2 declaration 0x2caac50
    static int32 lGetType(lua_State * L);
    // XP2 declaration 0x2caac60
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2caac70
    static int32 lGetParentID(lua_State * L);
    // XP2 declaration 0x2caac80
    static int32 lIsChild(lua_State * L);
    // XP2 declaration 0x2caac90
    static int32 lGetSubType(lua_State * L);
    // XP2 declaration 0x2caaca0
    static int32 lSetSubType(lua_State * L);
    // XP2 declaration 0x2caa240
    static int32 lGetSubTypeID(lua_State * L);
    // XP2 declaration 0x2caa330
    static int32 lGetSubTypeNameID(lua_State * L);
    // XP2 declaration 0x2caa420
    static int32 lGetValueType(lua_State * L);
    // XP2 declaration 0x2caa480
    static int32 lSetValueType(lua_State * L);
    // XP2 declaration 0x2caa540
    static int32 lGetValueTypeID(lua_State * L);
    // XP2 declaration 0x2caa630
    static int32 lGetValueTypeNameID(lua_State * L);
    // XP2 declaration 0x2caacb0
    static int32 lGetValueCategory(lua_State * L);
    // XP2 declaration 0x2caacc0
    static int32 lGetEnactedTurn(lua_State * L);
    // XP2 declaration 0x2caacd0
    static int32 lGetEndTurn(lua_State * L);
    // XP2 declaration 0x2caace0
    static int32 lGetDuration(lua_State * L);
    // XP2 declaration 0x2caacf0
    static int32 lSetDuration(lua_State * L);
    // XP2 declaration 0x2caad00
    static int32 lGetAmount(lua_State * L);
    // XP2 declaration 0x2caad10
    static int32 lSetAmount(lua_State * L);
    // XP2 declaration 0x2caad40
    static int32 lIsExpired(lua_State * L);
    // XP2 declaration 0x2caad20
    static int32 lGetMaxAmount(lua_State * L);
    // XP2 declaration 0x2caad30
    static int32 lGetMinAmount(lua_State * L);
    // XP2 declaration 0x2caad70
    static int32 lSetLocked(lua_State * L);
    // XP2 declaration 0x2caad50
    static int32 lIsLocked(lua_State * L);
    // XP2 declaration 0x2caad60
    static int32 lIsUnacceptable(lua_State * L);
    // XP2 declaration 0x2caa860
    static int32 lHasPossibleValues(lua_State * L);
    // XP2 declaration 0x2caa8a0
    static int32 lHasPossibleAmounts(lua_State * L);
    // XP2 declaration 0x2caa8e0
    static int32 lHasPossibleDurations(lua_State * L);
    // XP2 declaration 0x2caa920
    static int32 lGetFromPlayerID(lua_State * L);
    // XP2 declaration 0x2caa950
    static int32 lSetFromPlayerID(lua_State * L);
    // XP2 declaration 0x2caa990
    static int32 lGetToPlayerID(lua_State * L);
    // XP2 declaration 0x2caa9c0
    static int32 lSetToPlayerID(lua_State * L);
    // XP2 declaration 0x2caaa00
    static int32 lSetPlayerIDs(lua_State * L);
    // XP2 declaration 0x2caaa60
    static int32 lGetPlayerIDs(lua_State * L);
    // XP2 declaration 0x2caaab0
    static int32 lGetParameterValue(lua_State * L);
    // XP2 declaration 0x2caab30
    static int32 lSetParameterValue(lua_State * L);
    // XP2 declaration 0x2caa720
    static int32 lIsValid(lua_State * L);
};

inline const char * IDealItem::GetTypeName() { return "DiplomacyDealItem"; }
}
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline int32 IDealItem::lIsChild(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsChild);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lIsExpired(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsExpired);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lIsLocked(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsLocked);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lIsUnacceptable(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsUnacceptable);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lSetLocked(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetLocked);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lGetType(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetType);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetID);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lGetParentID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetParentID);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lGetSubType(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetSubType);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lSetSubType(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetSubType);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lGetValueCategory(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetValueCategory);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lGetEnactedTurn(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetEnactedTurn);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lGetEndTurn(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetEndTurn);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lGetDuration(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetDuration);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lSetDuration(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetDuration);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lGetAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetAmount);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lSetAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetAmount);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lGetMaxAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetMaxAmount);
}
}
namespace GameCore::Lua {
inline int32 IDealItem::lGetMinAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetMinAmount);
}
}
