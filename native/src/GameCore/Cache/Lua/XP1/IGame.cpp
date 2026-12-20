#include "GameCore/Cache/Lua/XP1/IGame.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280df60
void IGame::RegisterMembers(lua_State * L) {
    GameCore::Cache::Lua::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetHistoryManager, "GetHistoryManager");
    RegisterMethod(L, lGetEras, "GetEras");
    RegisterMethod(L, lGetEmergencyManager, "GetEmergencyManager");
}

// Linux XP2 RVA 0x280def0
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IGame>();
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua::XP1
