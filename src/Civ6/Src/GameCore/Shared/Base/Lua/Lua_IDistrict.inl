#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDistrict.h"
namespace GameCore::Lua {
inline const char * IDistrict::GetTypeName() { return "District"; }
}
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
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
