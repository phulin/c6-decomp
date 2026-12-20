#include "GameCore/Cache/Lua/IGame.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b1d0
const char * IGame::GetInstanceName() { return "Game"; }

// Linux XP2 RVA 0x2786af0
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IGame>();
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua
