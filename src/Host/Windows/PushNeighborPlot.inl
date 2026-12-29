#pragma once
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"

namespace GameCore::Lua {

// The live and cached maps expose the same Lua plot handles.
struct PushNeighborPlot {
    explicit PushNeighborPlot(lua_State* L) : state(L) {}

    lua_State* state;
    int index = 1;

    void operator()(const Map::Plot::Instance* plot) {
        IMapPlot::Push(state, const_cast<Map::Plot::Instance*>(plot));
        lua_rawseti(state, -2, index++);
    }
};

} // namespace GameCore::Lua
