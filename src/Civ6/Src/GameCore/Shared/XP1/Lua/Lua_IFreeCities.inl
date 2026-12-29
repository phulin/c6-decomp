#pragma once

#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IFreeCities.h"
namespace GameCore::Lua {
inline const char * IFreeCities::GetTypeName() { return "FreeCities"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
namespace GameCore::Lua {
inline void IFreeCities::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IFreeCities::lGetIndex(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetIndex);
}
}
namespace GameCore::Lua {
inline int32 IFreeCities::lGetX(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetX);
}
}
namespace GameCore::Lua {
inline int32 IFreeCities::lGetY(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetY);
}
}
namespace GameCore::Lua {
inline int32 IFreeCities::lGetUrbanDefenses(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetUrbanDefenses);
}
}
