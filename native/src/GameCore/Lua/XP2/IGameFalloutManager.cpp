#include "GameCore/Lua/XP2/IGameFalloutManager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb0b0
int32 IGameFalloutManager::lGetReactorCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Game::Fallout::Manager::GetReactorCount);
}

} // namespace GameCore::Lua::XP2
