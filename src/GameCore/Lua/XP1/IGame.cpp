#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Lua/IGameEras.hpp"
#include "GameCore/Lua/XP1/IGame.hpp"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea400
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGame>();
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cea470
void IGame::RegisterMembers(lua_State* L) {
    GameCore::Lua::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetEras, "GetEras");
}

// Linux XP2 RVA 0x2cea490
int32_t IGame::lGetEras(lua_State* L) {
    auto* game = GetInstance(L, 0);
    if (!game) return 0;
    IGameEras::Push(L, game->components ? Game::Eras::Edit(*game->components) : nullptr);
    return 1;
}

// Linux XP2 RVA 0x2cea4d0
IGame::IGame() = default;

} // namespace GameCore::Lua::XP1
