#pragma once
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"

namespace GameCore::Lua {

// The pathfinder stores nodes from destination back to origin.
template<class MapType, class Nodes, class Obstacles>
int PushMovementPath(lua_State* L, const MapType& map, const Nodes& nodes, const Obstacles& obstacles) {
    lua_createtable(L, nodes.size(), 0);
    int index = 1;
    for (auto it = nodes.end(); it != nodes.begin();) {
        --it;
        lua_pushinteger(L, map.GetPlotIndex(it->m_iX, it->m_iY));
        lua_rawseti(L, -2, index++);
    }
    lua_createtable(L, nodes.size(), 0);
    index = 1;
    for (auto it = nodes.end(); it != nodes.begin();) {
        --it;
        lua_pushinteger(L, it->GetTurns());
        lua_rawseti(L, -2, index++);
    }
    lua_createtable(L, obstacles.rivers.size(), 0);
    index = 1;
    for (const auto& crossing : obstacles.rivers) {
        lua_pushinteger(L, crossing.plotIndex);
        lua_rawseti(L, -2, index++);
    }
    return 3;
}

} // namespace GameCore::Lua
