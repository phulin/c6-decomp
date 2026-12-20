#include "GameCore/Lua/IGameEras.hpp"
#include "GameCore/Game/Eras.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd0f0
void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cbd1e0
int32 IGameEras::lGetCurrentEra(lua_State * L) {
    return BasicLuaMethod(L, &Game::Eras::GetCurrentEra);
}

// Linux XP2 RVA 0x2cbd340
const char * IGameEras::GetTypeName() { return "GameEras"; }

} // namespace GameCore::Lua
