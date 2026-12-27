#pragma once
#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
namespace GameCore::Cache::Lua {
inline const char * IUnit::GetTypeName() { return "CacheUnit"; }
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetActionCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnit::lGetHeroClassType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::GetHeroClassType);
}
}
