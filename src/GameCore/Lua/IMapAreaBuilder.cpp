#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Lua/IMapAreaBuilder.hpp"
#include "GameCore/Map/Area/Builder.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IMapAreaBuilder.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5550
void IMapAreaBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lRecalculate, "Recalculate");
    RegisterMethod(L, lCalculate, "Calculate");
}

// Linux XP2 RVA 0x2ce9360
const char * IMapAreaBuilder::GetInstanceName() { return "AreaBuilder"; }

// Linux XP2 RVA 0x2cc5580
int32 IMapAreaBuilder::lRecalculate(lua_State*) {
    Context::Globals::EditMap()->GetAreaBuilder().Recalculate();
    return 0;
}

// Linux XP2 RVA 0x2cc55a0
int32 IMapAreaBuilder::lCalculate(lua_State*) {
    Context::Globals::EditMap()->GetAreaBuilder().Calculate();
    return 0;
}

} // namespace GameCore::Lua
