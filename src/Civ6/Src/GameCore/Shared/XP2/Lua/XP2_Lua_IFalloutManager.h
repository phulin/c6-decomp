#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IFalloutManager.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua::XP2 {

class IGameFalloutManager : public GameCore::Lua::IGameFalloutManager {
public:
    // XP2 declaration 0x2cead60
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceadd0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ceb0b0
    static int32 lGetReactorCount(lua_State * L);
    // XP2 declaration 0x2ceae40
    static int32 lGetReactorByIndex(lua_State * L);
};

} // namespace GameCore::Lua::XP2

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua::XP2 {
inline int32 IGameFalloutManager::lGetReactorCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Game::Fallout::Manager::GetReactorCount);
}
}
