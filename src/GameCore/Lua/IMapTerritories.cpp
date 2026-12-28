#include "GameCore/Map/Functions.hpp"
#include "auto/GameCore/Map/Territory/Container.inl"
#include "GameCore/Lua/IMapTerritory.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/IMapTerritories.hpp"
#include "GameCore/Map/Territory/Container.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IMapTerritories.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccead0
void IMapTerritories::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lMembers, "Members");
    RegisterMethod(L, lMembersAux, "MembersAux");
    RegisterMethod(L, lGetTerritory, "GetTerritory");
    RegisterMethod(L, lGetTerritoryAt, "GetTerritoryAt");
    RegisterMethod(L, lGetCount, "GetCount");
}



} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cceca0
int32 IMapTerritories::lGetCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetCount());
    return 1;
}

// Linux XP2 RVA 0x2cceb40
int32 IMapTerritories::lMembers(lua_State * L) {
    hks_pushnamedcclosure(L, GameCore::Lua::IMapTerritories::lMembersAux, 0, "IMapTerritories::lMembersAux", 0);
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccebf0
int32 IMapTerritories::lGetTerritory(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto* instance = GetInstance(L, 1);
    auto* value2 = instance->Get(value);
    if (value2) {
        GameCore::Lua::IMapTerritory::Push(L, value2);
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccec40
int32 IMapTerritories::lGetTerritoryAt(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        auto* instance = GetInstance(L, 1);
        auto* atPlot = instance->GetAtPlot(intValue);
        if (atPlot) {
            GameCore::Lua::IMapTerritory::Push(L, const_cast<GameCore::Map::Territory::Instance *>(atPlot));
            return 1;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cceac0
GameCore::Map::Territory::Container * IMapTerritories::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Map::Territory::Container::Edit();
}

} // namespace GameCore::Lua
