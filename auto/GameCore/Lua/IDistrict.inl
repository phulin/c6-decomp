#pragma once
#include "GameCore/Lua/IDistrict.hpp"
namespace GameCore::Lua {
inline const char * IDistrict::GetTypeName() { return "District"; }
}
#include "GameCore/City/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.inl"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline int32 IDistrict::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetX);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetY);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetID);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lIsComplete(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::IsComplete);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lIsPillaged(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::IsPillaged);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetOwner);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetType(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetType);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetDamage(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetDamage);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lSetDamage(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::SetDamage);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lChangeDamage(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::ChangeDamage);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetMaxDamage(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::District::Instance::GetMaxDamage);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetYield(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::District::Instance::GetYield);
}
}
