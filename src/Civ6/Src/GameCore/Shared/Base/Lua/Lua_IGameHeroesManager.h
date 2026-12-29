#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class HeroesManager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGameHeroesManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager> {
public:
    // XP2 declaration 0x2cbdcb0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cbdd30
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cbdd20
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb55e0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cbddf0
    static int32 lSetHeroDiscovered(lua_State * L);
    // XP2 declaration 0x2cbdea0
    static int32 lIsHeroDiscovered(lua_State * L);
    // XP2 declaration 0x2cbdf20
    static int32 lCreateHero(lua_State * L);
    // XP2 declaration 0x2cbdfb0
    static int32 lPlayerDiscoverNextHero(lua_State * L);
};

} // namespace GameCore::Lua

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
namespace GameCore::Lua {
inline const char * IGameHeroesManager::GetTypeName() { return "GameHeroesManager"; }
}
namespace GameCore::Lua {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void IGameHeroesManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IGameHeroesManager.cpp"),
            32, 51, 0) IGameHeroesManager());
    }
}
}
