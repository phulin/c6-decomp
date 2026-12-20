#include "GameCore/Cache/Lua/XP2/IGame.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28126e0
void IGame::RegisterMembers(lua_State * L) {
    GameCore::Cache::Lua::XP1::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetWorldCongress, "GetWorldCongress");
}

// Linux XP2 RVA 0x2812670
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IGame>();
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua::XP2
