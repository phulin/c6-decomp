#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Lua/IMapArea.hpp"
#include "GameCore/Lua/IMapFeature.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc9090
void IMapPlot::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cc90a0
const char * IMapPlot::GetTypeName() { return "Plot"; }

// Linux XP2 RVA 0x2cc9600
int32 IMapPlot::lIsRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiver);
}

// Linux XP2 RVA 0x2cc9640
int32 IMapPlot::lIsFreshWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsFreshWater);
}

// Linux XP2 RVA 0x2cc96a0
int32 IMapPlot::lIsUnit(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsUnit);
}

// Linux XP2 RVA 0x2cc96f0
int32 IMapPlot::lIsNEOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNEOfRiver);
}

// Linux XP2 RVA 0x2cc9700
int32 IMapPlot::lIsWOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsWOfRiver);
}

// Linux XP2 RVA 0x2cc9710
int32 IMapPlot::lIsNWOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNWOfRiver);
}

// Linux XP2 RVA 0x2cc9770
int32 IMapPlot::lIsNEOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNEOfCliff);
}

// Linux XP2 RVA 0x2cc9780
int32 IMapPlot::lIsWOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsWOfCliff);
}

// Linux XP2 RVA 0x2cc9790
int32 IMapPlot::lIsNWOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNWOfCliff);
}

// Linux XP2 RVA 0x2cc9850
int32 IMapPlot::lIsAdjacentOwned(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentOwned);
}

} // namespace GameCore::Lua
