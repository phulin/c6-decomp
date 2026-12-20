#include "GameCore/Lua/XP1/IPlayerManager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ceac90
void IPlayerManager::RegisterMembers(lua_State * L) {
    GameCore::Lua::IPlayerManager::RegisterMembers(L);
    RegisterMethod(L, lGetFreeCitiesPlayer, "GetFreeCitiesPlayer");
    RegisterMethod(L, lGetFreeCitiesPlayerID, "GetFreeCitiesPlayerID");
}

} // namespace GameCore::Lua::XP1
