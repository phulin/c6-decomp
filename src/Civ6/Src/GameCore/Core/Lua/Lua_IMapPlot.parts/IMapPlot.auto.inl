#pragma once
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiver);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsFreshWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsFreshWater);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsUnit(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsUnit);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsNEOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNEOfRiver);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsWOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsWOfRiver);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsNWOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNWOfRiver);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsNEOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNEOfCliff);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsWOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsWOfCliff);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsNWOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNWOfCliff);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsAdjacentOwned(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentOwned);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetX);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetY);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetIndex(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetIndex);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRiverAdjacent(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiverAdjacent);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRiverSide(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiverSide);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetImprovementType(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetImprovementType);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetImprovementOwner(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetImprovementOwner);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsImprovementPillaged(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsImprovementPillaged);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsAt(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsAt);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetOwner);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsOwned(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsOwned);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsFlatlands(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsFlatlands);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsHills(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsHills);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsOpenGround(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsOpenGround);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRoughGround(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRoughGround);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsMountain(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsMountain);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsCanyon(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsCanyon);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsWater(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsWater);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsLake(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsLake);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsImpassable(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsImpassable);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsNaturalWonder(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsNaturalWonder);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsStartingPlot(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsStartingPlot);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetWorkerCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetWorkerCount);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsCity(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsCity);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetUnitCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetUnitCount);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRiverConnection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRiverConnection);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetRiverEFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverEFlowDirection);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetRiverSEFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverSEFlowDirection);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetRiverSWFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverSWFlowDirection);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetRiverCrossingCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverCrossingCount);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRiverCrossing(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRiverCrossing);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsCoastalLand(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsCoastalLand);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetResourceCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetResourceCount);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetRouteType(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRouteType);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRoute(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRoute);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRoutePillaged(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRoutePillaged);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lHasFeatureBeenAdded(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::HasFeatureBeenAdded);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsAdjacentPlayer(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsAdjacentPlayer);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetAppeal(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetAppeal);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsAdjacentToLand(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentToLand);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsAdjacentToShallowWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentToShallowWater);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsShallowWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsShallowWater);
}
}
