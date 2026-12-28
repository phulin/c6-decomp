#include "auto/GameCore/Map/Route/Manager.inl"
#include "GameCore/Lua/IMapAreaPortal.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/IMapRoutes.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Route/Portal/AreaInstance.hpp"
#include "GameCore/Map/SparseAttributeTable.inl"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IMapRoutes.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc6e0
void IMapRoutes::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetPortalCount, "GetPortalCount");
    RegisterMethod(L, lGetIndexedPortal, "GetIndexedPortal");
}



} // namespace GameCore::Lua



namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc710
int32 IMapRoutes::lGetPortalCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetPortalCount());
    return 1;
}

} // namespace GameCore::Lua
