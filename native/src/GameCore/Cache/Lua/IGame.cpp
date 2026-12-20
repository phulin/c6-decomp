#include "GameCore/Cache/Lua/IGame.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b1d0
const char * IGame::GetInstanceName() { return "Game"; }

} // namespace GameCore::Cache::Lua
