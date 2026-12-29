#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Trade; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IUnitTrade : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade> {
public:
    // XP2 declaration 0x27b4900
    static void Register(lua_State * L);
    // XP2 declaration 0x27b4980
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27b4970
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27af6d0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27b49f0
    static int32 lGetLastOriginTradeCityComponentID(lua_State * L);
    // XP2 declaration 0x27b4a30
    static int32 lGetLastDestinationTradeCityComponentID(lua_State * L);
};

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {
inline const char * IUnitTrade::GetTypeName() { return "CacheUnitTrade"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline void IUnitTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
