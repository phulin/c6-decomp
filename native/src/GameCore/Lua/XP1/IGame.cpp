#include "GameCore/Lua/XP1/IGame.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Lua/IGameEras.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea470
void IGame::RegisterMembers(lua_State * L) {
    GameCore::Lua::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetEras, "GetEras");
}

} // namespace GameCore::Lua::XP1
