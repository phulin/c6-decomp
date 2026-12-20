#include "GameCore/Lua/IGameClimate.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9dd0
const char * IGameClimate::GetInstanceName() { return "GameClimate"; }

} // namespace GameCore::Lua
