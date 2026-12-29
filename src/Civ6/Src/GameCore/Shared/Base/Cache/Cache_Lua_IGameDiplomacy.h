#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class DiplomaticRelations; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGameDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations> {
public:
    // XP2 declaration 0x278b9f0
    static void Register(lua_State * L);
    // XP2 declaration 0x278ba70
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x278ba60
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b260
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x278bae0
    static int32 lGetMinPeaceDuration(lua_State * L);
    // XP2 declaration 0x278bb10
    static int32 lGetDenounceTimeLimit(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IGameDiplomacy::GetTypeName() { return "CacheGameDiplomacy"; }
}
