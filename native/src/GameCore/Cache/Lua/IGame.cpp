#include "GameCore/Cache/Lua/IGame.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2786b60
Game::Instance* IGame::GetInstance(lua_State*, int) {
    return const_cast<Game::Instance*>(&Context::GetGame());
}

// Linux XP2 RVA 0x2786af0
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGame.cpp",
            79, 51, 0) IGame());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua
