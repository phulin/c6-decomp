#include "GameCore/Lua/IDeal.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Lua/IDealItem.hpp"
#include "lua_State.hpp"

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

} // namespace GameCore::Lua
