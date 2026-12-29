#include "auto/GameCore/Map/Area/Container.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/IMapAreas.hpp"
#include "GameCore/Lua/IMapArea.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "lua_State.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Map/Instance.hpp"
#include "au/GameCore/Lua/IMapAreas.cpp.h"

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



// Linux XP2 RVA 0x2cc57d0
int32 IMapAreas::lFindBiggestArea(lua_State* L) {
    const bool water = lua_toboolean(L, 1);
    const auto* area = Context::Globals::GetMap()->GetAreas().FindBiggestArea(water);
    if (area) {
        IMapArea::Push(L, const_cast<Map::Area::Instance*>(area));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5830
int32 IMapAreas::lGetCount(lua_State * L) {
    lua_pushinteger(L, GameCore::Context::Globals::GetMap()->GetAreas().GetCount());
    return 1;
}

// Linux XP2 RVA 0x2cc5860
int32 IMapAreas::lGetLandCount(lua_State * L) {
    lua_pushinteger(L, GameCore::Context::Globals::GetMap()->GetAreas().GetLandCount());
    return 1;
}

// Linux XP2 RVA 0x2cc56b0
int32 IMapAreas::lMembers(lua_State * L) {
    hks_pushnamedcclosure(L, GameCore::Lua::IMapAreas::lMembersAux, 0, "IMapAreas::lMembersAux", 0);
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5770
int32 IMapAreas::lGetArea(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& areas = GameCore::Context::Globals::GetMap()->GetAreas();
    auto* value2 = areas.Get(value);
    if (value2) {
        GameCore::Lua::IMapArea::Push(L, const_cast<GameCore::Map::Area::Instance *>(value2));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua

#ifdef _MSC_VER

namespace GameCore::Lua {

int32 IMapAreas::lMembersAux(lua_State* L) {
    const bool next = lua_type(L, 2) > 0;
    int index = next ? lua_tointeger(L, 2) : 0;
    auto& collection = GameCore::Context::Globals::GetMap()->GetAreas();
    auto* member = next ? collection.Next(&index, false) : collection.First(&index, false);
    if (!member) return 0;
    lua_pushinteger(L, index);
    IMapArea::Push(L, const_cast<Map::Area::Instance*>(member));
    return 2;
}

} // namespace GameCore::Lua
#endif
