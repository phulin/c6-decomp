#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
namespace GameCore::Lua {
inline const char * IPlayer::GetTypeName() { return "Player"; }
}
