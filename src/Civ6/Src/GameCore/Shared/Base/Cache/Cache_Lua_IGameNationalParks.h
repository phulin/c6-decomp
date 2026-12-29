#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class NationalParks; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGameNationalParks : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks> {
public:
    // XP2 declaration 0x2795470
    static void Register(lua_State * L);
    // XP2 declaration 0x27954f0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27954e0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b240
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2795640
    static int32 lIsNationalPark(lua_State * L);
    // XP2 declaration 0x27956d0
    static int32 lGetNationalParkName(lua_State * L);
    // XP2 declaration 0x27957a0
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x27957d0
    static int32 lGetAtIndex(lua_State * L);
    // XP2 declaration 0x2795830
    static int32 lGetAtLocation(lua_State * L);
    // XP2 declaration 0x27958c0
    static int32 lGetPossibleParkTiles(lua_State * L);
    // XP2 declaration 0x2795ae0
    static int32 lEnumerateNationalParks(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IGameNationalParks::GetTypeName() { return "CacheGameNationalParks"; }
}
