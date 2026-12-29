#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapResourceBuilder.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "au/GameCore/Lua/IMapResourceBuilder.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccabc0
void IMapResourceBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetResourceType, "SetResourceType");
    RegisterMethod(L, lSetResourceCount, "SetResourceCount");
    RegisterMethod(L, lGetAdjacentResourceCount, "GetAdjacentResourceCount");
    RegisterMethod(L, lChangeResourceCount, "ChangeResourceCount");
    RegisterMethod(L, lCanHaveResource, "CanHaveResource");
}

// Linux XP2 RVA 0x2ccac30
int32_t IMapResourceBuilder::lSetResourceType(lua_State * L) {
    auto * plot = IMapPlot::GetInstance(L, 1, true);
    const auto resource = GameCore::Types::GetIndex(
        static_cast<GameCore::ResourceTypes>(luaL_checkinteger(L, 2)));
    int count = 0;
    if (resource != static_cast<GameCore::ResourceTypes>(-1)) count = static_cast<int>(luaL_checkinteger(L, 3))
       ;
    GameCore::Context::Globals::EditMap()->GetResourceBuilder().SetResourceType(
        plot, resource, count);
    return 0;
}

// Linux XP2 RVA 0x2ccaca0
int32_t IMapResourceBuilder::lSetResourceCount(lua_State * L) {
    auto * plot = IMapPlot::GetInstance(L, 1, true);
    const int count = luaL_checkinteger(L, 2) > 0
        ? static_cast<int>(luaL_checkinteger(L, 2))
        : 0;
    GameCore::Context::Globals::EditMap()->GetResourceBuilder().SetResourceCount(
        plot, count);
    return 0;
}

// Linux XP2 RVA 0x2ccad10
int32_t IMapResourceBuilder::lGetAdjacentResourceCount(lua_State * L) {
    GameCore::PlotCoord location;
    int count = 0;
    if (IMapPlot::GetPlotLocation(L, &location, 1, 0, nullptr)) {
        const auto * map = GameCore::Context::Globals::GetMap();
        for (int direction = 0; direction < 6; ++direction) {
            const auto * plot = map->GetAdjacentPlot(
                location, static_cast<GameCore::DirectionTypes>(direction));
            if (plot) count += plot->GetResourceCount();
        }
    }
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2ccada0
int32_t IMapResourceBuilder::lChangeResourceCount(lua_State * L) {
    auto * plot = IMapPlot::GetInstance(L, 1, true);
    const int count = static_cast<int>(luaL_checkinteger(L, 2));
    GameCore::Context::Globals::EditMap()->GetResourceBuilder().ChangeResourceCount(
        plot, count);
    return 0;
}

// Linux XP2 RVA 0x2ccadf0
int32_t IMapResourceBuilder::lCanHaveResource(lua_State * L) {
    auto * plot = IMapPlot::GetInstance(L, 1, true);
    const auto * resource = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<unsigned>(luaL_checkinteger(L, 2)));
    if (resource) {
        const auto index = static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex());
        const auto * map = GameCore::Context::Globals::GetMap();
        lua_pushboolean(L, map->GetResourceBuilder().CanHaveResource(plot, index, false));
    }
    return 1;
}

} // namespace GameCore::Lua
