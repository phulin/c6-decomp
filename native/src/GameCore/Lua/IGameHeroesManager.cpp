#include "GameCore/Lua/IGameHeroesManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb55e0
const char * IGameHeroesManager::GetTypeName() { return "GameHeroesManager"; }

// Linux XP2 RVA 0x2cbdd20
void IGameHeroesManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cbdcb0
void IGameHeroesManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameHeroesManager.cpp",
            32, 51, 0) IGameHeroesManager());
    }
}

// Linux XP2 RVA 0x2cbdd30
void IGameHeroesManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lSetHeroDiscovered, 0, "lSetHeroDiscovered", 0);
    lua_setfield(L, t, "SetHeroDiscovered");
    hks_pushnamedcclosure(L, lIsHeroDiscovered, 0, "lIsHeroDiscovered", 0);
    lua_setfield(L, t, "IsHeroDiscovered");
    hks_pushnamedcclosure(L, lCreateHero, 0, "lCreateHero", 0);
    lua_setfield(L, t, "CreateHero");
    hks_pushnamedcclosure(L, lPlayerDiscoverNextHero, 0, "lPlayerDiscoverNextHero", 0);
    lua_setfield(L, t, "PlayerDiscoverNextHero");
}

} // namespace GameCore::Lua
