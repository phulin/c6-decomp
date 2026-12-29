#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::FreeCities { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IFreeCities : public GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance> {
public:
    // XP2 declaration 0x2cb2330
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cb24f0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb2710
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cb2500
    static int32 lGetIndex(lua_State * L);
    // XP2 declaration 0x2cb2450
    static int32 lGetLocation(lua_State * L);
    // XP2 declaration 0x2cb2510
    static int32 lGetX(lua_State * L);
    // XP2 declaration 0x2cb2520
    static int32 lGetY(lua_State * L);
    // XP2 declaration 0x2cb2480
    static int32 lGetPlot(lua_State * L);
    // XP2 declaration 0x2cb2530
    static int32 lGetUrbanDefenses(lua_State * L);
};

inline const char * IFreeCities::GetTypeName() { return "FreeCities"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

namespace GameCore::Lua {
inline int32 IFreeCities::lGetIndex(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetIndex);
}
}
namespace GameCore::Lua {
inline int32 IFreeCities::lGetX(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetX);
}
}
namespace GameCore::Lua {
inline int32 IFreeCities::lGetY(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetY);
}
}
namespace GameCore::Lua {
inline int32 IFreeCities::lGetUrbanDefenses(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::FreeCities::Instance::GetUrbanDefenses);
}
}
