#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Citizens; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityCitizens : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens> {
public:
    // XP2 declaration 0x2776740
    static void Register(lua_State * L);
    // XP2 declaration 0x27767c0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27767b0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2773e40
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2776860
    static int32 lIsPlotWorked(lua_State * L);
    // XP2 declaration 0x2776910
    static int32 lIsFavoredYield(lua_State * L);
    // XP2 declaration 0x2776920
    static int32 lIsDisfavoredYield(lua_State * L);
};

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {
inline const char * ICityCitizens::GetTypeName() { return "CacheCityCitizens"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens.h"
namespace GameCore::Cache::Lua {
inline void ICityCitizens::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityCitizens::lIsFavoredYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::IsFavoredYield);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityCitizens::lIsDisfavoredYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::IsDisfavoredYield);
}
}
