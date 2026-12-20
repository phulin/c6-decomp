#include "GameCore/Lua/IGameRandomEvents.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9b50
const char * IGameRandomEvents::GetInstanceName() { return "GameRandomEvents"; }

} // namespace GameCore::Lua
