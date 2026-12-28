#pragma once
#include "GameCore/Lua/IDealItem.hpp"
namespace GameCore::Lua {
inline const char * IDealItem::GetTypeName() { return "DiplomacyDealItem"; }
}
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "lua_State.hpp"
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
