#include "GameCore/Lua/XP1/IGame.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Lua/IGameEras.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea470
void IGame::RegisterMembers(lua_State * L) {
    GameCore::Lua::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetEras, "GetEras");
}

// Linux XP2 RVA 0x2cea400
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IGame>();
    RegisterMethods(L);
}

} // namespace GameCore::Lua::XP1
