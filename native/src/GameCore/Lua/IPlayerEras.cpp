#include "GameCore/Lua/IPlayerEras.hpp"
#include "GameCore/Player/Eras.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd62d0
const char * IPlayerEras::GetTypeName() { return "PlayerEras"; }

// Linux XP2 RVA 0x2cd9c30
void IPlayerEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd9b20
void IPlayerEras::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetEra, 0, "lGetEra", 0);
    lua_setfield(L, t, "GetEra");
    hks_pushnamedcclosure(L, lSetEra, 0, "lSetEra", 0);
    lua_setfield(L, t, "SetEra");
    hks_pushnamedcclosure(L, lSetStartingEra, 0, "lSetStartingEra", 0);
    lua_setfield(L, t, "SetStartingEra");
}

} // namespace GameCore::Lua
