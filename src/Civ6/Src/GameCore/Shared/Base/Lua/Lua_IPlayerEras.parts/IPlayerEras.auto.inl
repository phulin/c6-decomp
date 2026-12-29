#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerEras.h"
namespace GameCore::Lua {
inline const char * IPlayerEras::GetTypeName() { return "PlayerEras"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
namespace GameCore::Lua {
inline void IPlayerEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IPlayerEras::lGetEra(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Eras::GetEra);
}
}
