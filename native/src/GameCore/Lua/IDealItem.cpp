#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/IDealItem.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Lua/IDeal.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca9940
const char * IDealItem::GetTypeName() { return "DiplomacyDealItem"; }

// Linux XP2 RVA 0x2caac00
void IDealItem::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2caac80
int32 IDealItem::lIsChild(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsChild);
}

// Linux XP2 RVA 0x2caad40
int32 IDealItem::lIsExpired(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsExpired);
}

// Linux XP2 RVA 0x2caad50
int32 IDealItem::lIsLocked(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsLocked);
}

// Linux XP2 RVA 0x2caad60
int32 IDealItem::lIsUnacceptable(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsUnacceptable);
}

// Linux XP2 RVA 0x2caad70
int32 IDealItem::lSetLocked(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetLocked);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2caac10
GameCore::Diplomacy::Deal::Item::Types IDealItem::GetItemType(lua_State * L, int indx) {
    return static_cast<Diplomacy::Deal::Item::Types>(Utility::GetNumberOrHash(L, indx));
}

} // namespace GameCore::Lua
