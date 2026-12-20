#include "GameCore/Cache/Lua/XP1/IGame.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280df60
void IGame::RegisterMembers(lua_State * L) {
    GameCore::Cache::Lua::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetHistoryManager, "GetHistoryManager");
    RegisterMethod(L, lGetEras, "GetEras");
    RegisterMethod(L, lGetEmergencyManager, "GetEmergencyManager");
}

} // namespace GameCore::Cache::Lua::XP1
