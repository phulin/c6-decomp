#include "GameCore/Cache/Lua/XP2/IGame.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28126e0
void IGame::RegisterMembers(lua_State * L) {
    GameCore::Cache::Lua::XP1::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetWorldCongress, "GetWorldCongress");
}

} // namespace GameCore::Cache::Lua::XP2
