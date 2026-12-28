#pragma once
#include "GameCore/Lua/IGameDiplomacy.hpp"
namespace GameCore::Lua {
inline const char * IGameDiplomacy::GetTypeName() { return "GameDiplomacy"; }
}
#include "lua_State.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
namespace GameCore::Lua {
inline void IGameDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IGameDiplomacy::lSetAlliesShareVisFlag(lua_State * L) {
    return BasicLuaMethod(L, &Game::DiplomaticRelations::SetAlliesShareVisFlag);
}
}
