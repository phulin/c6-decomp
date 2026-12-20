#include "GameCore/Lua/XP1/IPlayerManager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ceac90
void IPlayerManager::RegisterMembers(lua_State * L) {
    GameCore::Lua::IPlayerManager::RegisterMembers(L);
    RegisterMethod(L, lGetFreeCitiesPlayer, "GetFreeCitiesPlayer");
    RegisterMethod(L, lGetFreeCitiesPlayerID, "GetFreeCitiesPlayerID");
}

// Linux XP2 RVA 0x2ceac20
void IPlayerManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerManager>();
    RegisterMethods(L);
}

} // namespace GameCore::Lua::XP1
