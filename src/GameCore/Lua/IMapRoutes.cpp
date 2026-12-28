#include "GameCore/Map/Functions.hpp"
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

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc740
int32 IMapRoutes::lGetIndexedPortal(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto* instance = GetInstance(L, 1);
    auto* indexedPortal = instance->GetIndexedPortal(value);
    if (indexedPortal) {
        GameCore::Lua::IMapAreaPortal::Push(L, const_cast<GameCore::Map::Route::Portal::AreaInstance *>(indexedPortal));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc6d0
GameCore::Map::Route::Manager * IMapRoutes::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Map::Route::Manager::Edit();
}

} // namespace GameCore::Lua
