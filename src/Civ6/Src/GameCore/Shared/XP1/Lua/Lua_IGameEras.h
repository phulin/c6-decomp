#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Eras; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGameEras : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras> {
public:
    // XP2 declaration 0x2cbd080
    static void Register(lua_State * L);
    // XP2 declaration 0x2cbd100
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cbd0f0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cbd340
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cbd1e0
    static int32 lGetCurrentEra(lua_State * L);
    // XP2 declaration 0x2cbd170
    static int32 lChangePlayerEraScore(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IGameEras::GetTypeName() { return "GameEras"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
namespace GameCore::Lua {
inline void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IGameEras::lGetCurrentEra(lua_State * L) {
    return BasicLuaMethod(L, &Game::Eras::GetCurrentEra);
}
}
