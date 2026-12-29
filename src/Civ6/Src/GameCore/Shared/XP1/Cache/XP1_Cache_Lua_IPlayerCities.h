#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCities.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayerCities : public GameCore::Cache::Lua::IPlayerCities {
public:
    // XP2 declaration 0x280f070
    static void Register(lua_State * L);
    // XP2 declaration 0x280f0e0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280f120
    static int32 lGetNextRebelledCity(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1
