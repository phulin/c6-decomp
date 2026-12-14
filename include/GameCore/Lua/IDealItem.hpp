#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IDealItem : public GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance> {
public:
    // Linux XP2 RVA 0x2ca9940
    static const char* GetTypeName() { return "DiplomacyDealItem"; }
    // XP2 declaration 0x2ca9bd0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2caa240
    static int32_t lGetSubTypeID(lua_State * L);
    // XP2 declaration 0x2caa330
    static int32_t lGetSubTypeNameID(lua_State * L);
    // XP2 declaration 0x2caa420
    static int32_t lGetValueType(lua_State * L);
    // XP2 declaration 0x2caa480
    static int32_t lSetValueType(lua_State * L);
    // XP2 declaration 0x2caa540
    static int32_t lGetValueTypeID(lua_State * L);
    // XP2 declaration 0x2caa630
    static int32_t lGetValueTypeNameID(lua_State * L);
    // XP2 declaration 0x2caa720
    static int32_t lIsValid(lua_State * L);
    // XP2 declaration 0x2caa860
    static int32_t lHasPossibleValues(lua_State * L);
    // XP2 declaration 0x2caa8a0
    static int32_t lHasPossibleAmounts(lua_State * L);
    // XP2 declaration 0x2caa8e0
    static int32_t lHasPossibleDurations(lua_State * L);
    // XP2 declaration 0x2caa920
    static int32_t lGetFromPlayerID(lua_State * L);
    // XP2 declaration 0x2caa950
    static int32_t lSetFromPlayerID(lua_State * L);
    // XP2 declaration 0x2caa990
    static int32_t lGetToPlayerID(lua_State * L);
    // XP2 declaration 0x2caa9c0
    static int32_t lSetToPlayerID(lua_State * L);
    // XP2 declaration 0x2caaa00
    static int32_t lSetPlayerIDs(lua_State * L);
    // XP2 declaration 0x2caaa60
    static int32_t lGetPlayerIDs(lua_State * L);
    // XP2 declaration 0x2caaab0
    static int32_t lGetParameterValue(lua_State * L);
    // XP2 declaration 0x2caab30
    static int32_t lSetParameterValue(lua_State * L);
public:
    // Linux XP2 RVA 0x2caac00
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2caac10
    static GameCore::Diplomacy::Deal::Item::Types GetItemType(lua_State * L, int indx);
    // XP2 declaration 0x2caac20
    // DWARF: static uint GetItemValueType(lua_State * L, int indx, GameCore::Diplomacy::Deal::Item::Types eType, uint uiSubType);
    static unsigned int GetItemValueType(lua_State * L, int indx, GameCore::Diplomacy::Deal::Item::Types eType, unsigned int uiSubType);
protected:
    // XP2 declaration 0x2caac50
    static int32_t lGetType(lua_State * L);
    // XP2 declaration 0x2caac60
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x2caac70
    static int32_t lGetParentID(lua_State * L);
    // XP2 declaration 0x2caac80
    static int32_t lIsChild(lua_State * L);
    // XP2 declaration 0x2caac90
    static int32_t lGetSubType(lua_State * L);
    // XP2 declaration 0x2caaca0
    static int32_t lSetSubType(lua_State * L);
    // XP2 declaration 0x2caacb0
    static int32_t lGetValueCategory(lua_State * L);
    // XP2 declaration 0x2caacc0
    static int32_t lGetEnactedTurn(lua_State * L);
    // XP2 declaration 0x2caacd0
    static int32_t lGetEndTurn(lua_State * L);
    // XP2 declaration 0x2caace0
    static int32_t lGetDuration(lua_State * L);
    // XP2 declaration 0x2caacf0
    static int32_t lSetDuration(lua_State * L);
    // XP2 declaration 0x2caad00
    static int32_t lGetAmount(lua_State * L);
    // XP2 declaration 0x2caad10
    static int32_t lSetAmount(lua_State * L);
    // XP2 declaration 0x2caad20
    static int32_t lGetMaxAmount(lua_State * L);
    // XP2 declaration 0x2caad30
    static int32_t lGetMinAmount(lua_State * L);
    // XP2 declaration 0x2caad40
    static int32_t lIsExpired(lua_State * L);
    // XP2 declaration 0x2caad50
    static int32_t lIsLocked(lua_State * L);
    // XP2 declaration 0x2caad60
    static int32_t lIsUnacceptable(lua_State * L);
    // XP2 declaration 0x2caad70
    static int32_t lSetLocked(lua_State * L);
};

} // namespace GameCore::Lua
