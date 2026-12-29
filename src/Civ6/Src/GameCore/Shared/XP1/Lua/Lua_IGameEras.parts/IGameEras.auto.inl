#pragma once
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IGameEras.h"
namespace GameCore::Lua {
inline const char * IGameEras::GetTypeName() { return "GameEras"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
namespace GameCore::Lua {
inline void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IGameEras::lGetCurrentEra(lua_State * L) {
    return BasicLuaMethod(L, &Game::Eras::GetCurrentEra);
}
}
