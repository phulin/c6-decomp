#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Area { class Builder; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IMapAreaBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder> {
public:
    // XP2 declaration 0x2ce9360
    static const char * GetInstanceName();
    // XP2 declaration 0x2cc5540
    static GameCore::Map::Area::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc5550
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc5580
    static int32 lRecalculate(lua_State * L);
    // XP2 declaration 0x2cc55a0
    static int32 lCalculate(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IMapAreaBuilder::GetInstanceName() { return "AreaBuilder"; }
}
