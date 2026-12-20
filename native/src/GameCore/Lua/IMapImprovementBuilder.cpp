#include "GameCore/Lua/IMapImprovementBuilder.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc6a10
void IMapImprovementBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetImprovementType, "SetImprovementType");
    RegisterMethod(L, lSetImprovementPillaged, "SetImprovementPillaged");
    RegisterMethod(L, lCanHaveImprovement, "CanHaveImprovement");
}

// Linux XP2 RVA 0x2ce9160
const char * IMapImprovementBuilder::GetInstanceName() { return "ImprovementBuilder"; }

} // namespace GameCore::Lua
