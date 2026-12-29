#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameDiplomacy.h"
namespace GameCore::Lua {
inline const char * IGameDiplomacy::GetTypeName() { return "GameDiplomacy"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
namespace GameCore::Lua {
inline void IGameDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IGameDiplomacy::lSetAlliesShareVisFlag(lua_State * L) {
    return BasicLuaMethod(L, &Game::DiplomaticRelations::SetAlliesShareVisFlag);
}
}
