#include "GameCore/Lua/XP1/ICityManager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea100
void ICityManager::RegisterMembers(lua_State * L) {
    GameCore::Lua::ICityManager::RegisterMembers(L);
    RegisterMethod(L, lGetFreeCityAt, "GetFreeCityAt");
}

} // namespace GameCore::Lua::XP1
