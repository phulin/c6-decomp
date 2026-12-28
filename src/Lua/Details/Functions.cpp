#include "GameCore/PlotCoordXY.inl"
#include "Lua/Details/Functions.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Lua/Table.inl"
#include "lua_State.hpp"
#include "au/Lua/Details/Functions.cpp.h"

namespace Lua::Details {

// Linux XP2 RVA 0x2ce74f0
template<>
GameCore::PlotCoord Get<GameCore::PlotCoord>(lua_State* L, int index) {
    Table table(L, index);
    if (table.Valid()) return GameCore::PlotCoord(table["x"], table["y"]);
    return GameCore::PlotCoord(0, 0);
}

// Linux XP2 RVA 0x2ce75d0
void Push(lua_State* L, const GameCore::PlotCoord& value) {
    lua_createtable(L, 0, 2);
    Table table(L, -1);
    table["x"] = value.x;
    table["y"] = value.y;
}

// Linux XP2 RVA 0x2ce76a0
void Push(lua_State* L, const GameCore::Player::ComponentID& value) {
    lua_createtable(L, 0, 3);
    lua_pushinteger(L, static_cast<int>(value.GetPlayer()));
    lua_setfield(L, -2, "player");
    lua_pushinteger(L, value.GetType());
    lua_setfield(L, -2, "type");
    lua_pushinteger(L, value.GetID());
    lua_setfield(L, -2, "id");
}

// Linux XP2 RVA 0x2ce7730
void Push(lua_State* L, const ::String::Basic& value) {
    Push(L, value.c_str());
}

// Linux XP2 RVA 0x2ce7760
template<>
GameCore::Player::ComponentID Get<GameCore::Player::ComponentID>(lua_State* L, int index) {
    GameCore::Player::ComponentID value;
    Get(L, &value, index);
    return value;
}

// Linux XP2 RVA 0x2ce7790
bool Get(lua_State* L, GameCore::Player::ComponentID* value, int index) {
    if (lua_istable(L, index)) {
        lua_getfield(L, index, "player");
        const auto player = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, -1));
        lua_pop(L, 1);
        lua_getfield(L, index, "type");
        const auto type = static_cast<GameCore::Player::ComponentID::Type>(lua_tointeger(L, -1));
        lua_pop(L, 1);
        lua_getfield(L, index, "id");
        const auto id = lua_tointeger(L, -1);
        lua_pop(L, 1);
        value->SetPlayer(player);
        value->SetID(id);
        value->SetType(type);
        return true;
    }
    return false;
}

} // namespace Lua::Details
