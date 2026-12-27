#pragma once
#include "GameCore/Lua/IDeal.hpp"
#include "lua_State.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.inl"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
namespace GameCore::Lua {
inline void IDeal::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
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
