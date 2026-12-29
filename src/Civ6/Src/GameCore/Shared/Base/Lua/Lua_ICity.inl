#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
namespace GameCore::Lua {
inline const char * ICity::GetTypeName() { return "City"; }
}
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
namespace GameCore::Lua {
inline int32 ICity::lGetPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetPopulation);
}
}
namespace GameCore::Lua {
inline int32 ICity::lChangePopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::ChangePopulation);
}
}
namespace GameCore::Lua {
inline int32 ICity::lSetName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Instance::SetName);
}
}
