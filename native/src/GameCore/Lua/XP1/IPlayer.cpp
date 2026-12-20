#include "GameCore/Lua/XP1/IPlayer.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea760
void IPlayer::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayer>();
    GameCore::Lua::IPlayer::Register(L);
}

// Linux XP2 RVA 0x2cea7d0
void IPlayer::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayer::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetGovernors, 0, "lGetGovernors", 0);
    lua_setfield(L, t, "GetGovernors");
}

} // namespace GameCore::Lua::XP1
