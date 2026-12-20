#include "GameCore/Lua/IMapAreaBuilder.hpp"
#include "GameCore/Map/Area/Builder.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5550
void IMapAreaBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lRecalculate, "Recalculate");
    RegisterMethod(L, lCalculate, "Calculate");
}

// Linux XP2 RVA 0x2ce9360
const char * IMapAreaBuilder::GetInstanceName() { return "AreaBuilder"; }

} // namespace GameCore::Lua
