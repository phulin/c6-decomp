#include "GameCore/Lua/IMapAreas.hpp"
#include "GameCore/Lua/IMapArea.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5620
void IMapAreas::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lMembers, "Members");
    RegisterMethod(L, lMembersAux, "MembersAux");
    RegisterMethod(L, lGetArea, "GetArea");
    RegisterMethod(L, lFindBiggestArea, "FindBiggestArea");
    RegisterMethod(L, lGetCount, "GetCount");
    RegisterMethod(L, lGetLandCount, "GetLandCount");
}

// Linux XP2 RVA 0x2ce90e0
const char * IMapAreas::GetInstanceName() { return "Areas"; }

} // namespace GameCore::Lua
