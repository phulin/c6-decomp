#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IDealItem : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance">> {
public:
    // XP2 declaration 0x2ca9940
    static const char * GetTypeName();
    // XP2 declaration 0x2ca9bd0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2caa240
    // DWARF: static int32 lGetSubTypeID(lua_State * L);
    static int32_t lGetSubTypeID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa330
    // DWARF: static int32 lGetSubTypeNameID(lua_State * L);
    static int32_t lGetSubTypeNameID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa420
    // DWARF: static int32 lGetValueType(lua_State * L);
    static int32_t lGetValueType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa480
    // DWARF: static int32 lSetValueType(lua_State * L);
    static int32_t lSetValueType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa540
    // DWARF: static int32 lGetValueTypeID(lua_State * L);
    static int32_t lGetValueTypeID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa630
    // DWARF: static int32 lGetValueTypeNameID(lua_State * L);
    static int32_t lGetValueTypeNameID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa720
    // DWARF: static int32 lIsValid(lua_State * L);
    static int32_t lIsValid(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa860
    // DWARF: static int32 lHasPossibleValues(lua_State * L);
    static int32_t lHasPossibleValues(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa8a0
    // DWARF: static int32 lHasPossibleAmounts(lua_State * L);
    static int32_t lHasPossibleAmounts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa8e0
    // DWARF: static int32 lHasPossibleDurations(lua_State * L);
    static int32_t lHasPossibleDurations(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa920
    // DWARF: static int32 lGetFromPlayerID(lua_State * L);
    static int32_t lGetFromPlayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa950
    // DWARF: static int32 lSetFromPlayerID(lua_State * L);
    static int32_t lSetFromPlayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa990
    // DWARF: static int32 lGetToPlayerID(lua_State * L);
    static int32_t lGetToPlayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caa9c0
    // DWARF: static int32 lSetToPlayerID(lua_State * L);
    static int32_t lSetToPlayerID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caaa00
    // DWARF: static int32 lSetPlayerIDs(lua_State * L);
    static int32_t lSetPlayerIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caaa60
    // DWARF: static int32 lGetPlayerIDs(lua_State * L);
    static int32_t lGetPlayerIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caaab0
    // DWARF: static int32 lGetParameterValue(lua_State * L);
    static int32_t lGetParameterValue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caab30
    // DWARF: static int32 lSetParameterValue(lua_State * L);
    static int32_t lSetParameterValue(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2caac00
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caac10
    // DWARF: static GameCore::Diplomacy::Deal::Item::Types GetItemType(lua_State * L, int indx);
    static GameCore::Diplomacy::Deal::Item::Types GetItemType(xp2::Type<"lua_State"> * L, int indx);
    // XP2 declaration 0x2caac20
    // DWARF: static uint GetItemValueType(lua_State * L, int indx, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType);
    static unsigned int GetItemValueType(xp2::Type<"lua_State"> * L, int indx, GameCore::Diplomacy::Deal::Item::Types eType, unsigned int uiSubType);
protected:
    // XP2 declaration 0x2caac50
    // DWARF: static int32 lGetType(lua_State * L);
    static int32_t lGetType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caac60
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caac70
    // DWARF: static int32 lGetParentID(lua_State * L);
    static int32_t lGetParentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caac80
    // DWARF: static int32 lIsChild(lua_State * L);
    static int32_t lIsChild(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caac90
    // DWARF: static int32 lGetSubType(lua_State * L);
    static int32_t lGetSubType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caaca0
    // DWARF: static int32 lSetSubType(lua_State * L);
    static int32_t lSetSubType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caacb0
    // DWARF: static int32 lGetValueCategory(lua_State * L);
    static int32_t lGetValueCategory(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caacc0
    // DWARF: static int32 lGetEnactedTurn(lua_State * L);
    static int32_t lGetEnactedTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caacd0
    // DWARF: static int32 lGetEndTurn(lua_State * L);
    static int32_t lGetEndTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caace0
    // DWARF: static int32 lGetDuration(lua_State * L);
    static int32_t lGetDuration(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caacf0
    // DWARF: static int32 lSetDuration(lua_State * L);
    static int32_t lSetDuration(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caad00
    // DWARF: static int32 lGetAmount(lua_State * L);
    static int32_t lGetAmount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caad10
    // DWARF: static int32 lSetAmount(lua_State * L);
    static int32_t lSetAmount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caad20
    // DWARF: static int32 lGetMaxAmount(lua_State * L);
    static int32_t lGetMaxAmount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caad30
    // DWARF: static int32 lGetMinAmount(lua_State * L);
    static int32_t lGetMinAmount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caad40
    // DWARF: static int32 lIsExpired(lua_State * L);
    static int32_t lIsExpired(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caad50
    // DWARF: static int32 lIsLocked(lua_State * L);
    static int32_t lIsLocked(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caad60
    // DWARF: static int32 lIsUnacceptable(lua_State * L);
    static int32_t lIsUnacceptable(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2caad70
    // DWARF: static int32 lSetLocked(lua_State * L);
    static int32_t lSetLocked(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
