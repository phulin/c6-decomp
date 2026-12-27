#pragma once
#include "GameCore/Lua/IPlayer.hpp"
namespace GameCore::Lua {
inline const char * IPlayer::GetTypeName() { return "Player"; }
}
