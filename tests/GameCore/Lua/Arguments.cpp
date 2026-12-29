#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTechs.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameReligion.h"

namespace GameCore::Lua {
bool GetOriginAndDestination(lua_State*, int, Player::CityID&, Player::CityID&);
}

#include <cstring>
#include <stdexcept>

namespace {
void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

}

int luaL_error(lua_State*, const char* message, ...) {
    throw std::runtime_error(message);
}

int Platform::strcmp(const char* a, const char* b) { return std::strcmp(a, b); }

int main() {
    using namespace GameCore;
    HksObject stack[16]{};
    lua_State state{};
    state.m_apistack = {stack, stack, stack + 16, stack};
    auto* L = &state;
    Player::CityID from(PlayerTypes(9), 17), to(PlayerTypes(8), 19);
    lua_pushnil(L);
    for (int n : {1, -2, 3, 42}) lua_pushinteger(L, n);
    check(!GameCore::Lua::GetOriginAndDestination(L, 2, from, to) &&
          from.GetID() == 17 && to.GetID() == 19, "four city fields alone are rejected");
    lua_pushnil(L);
    check(GameCore::Lua::GetOriginAndDestination(L, 2, from, to) &&
          from.GetPlayer() == PlayerTypes(1) && from.GetID() == 0xfffffffeu &&
          to.GetPlayer() == PlayerTypes(3) && to.GetID() == 42 &&
          from.GetType() == Player::ComponentID::CITY && to.GetType() == Player::ComponentID::CITY &&
          lua_gettop(L) == 6, "endpoint order, width and component type");

    using Plot = GameCore::Lua::IMapPlot;
    int index = 91, next = -1;
    check(!Plot::GetPlotIndex(L, &index, 2, 0, &next) && next == 2 && index == 91,
          "excess plot arguments");
    check(Plot::GetPlotIndex(L, &index, 3, 3, &next) && next == 4 && index == -2 &&
          lua_gettop(L) == 6, "single plot index with trailing arguments");
    const Map::Plot::Instance* plot = nullptr;
    check(!Plot::GetPlotInstance(L, &plot, 3, 4, &next) && next == 3, "no plot argument");

    struct Techs : GameCore::Lua::IPlayerTechs { using IPlayerTechs::lResearchQueueAux; };
    struct Religion : GameCore::Lua::IGameReligion { using IGameReligion::lGetReligions; };
    for (auto binding : {Techs::lResearchQueueAux, Religion::lGetReligions}) {
        lua_settop(L, 0);
        lua_pushnil(L);
        try {
            binding(L);
        } catch (const std::runtime_error& error) {
            check(std::strstr(error.what(), "Not a valid instance"), "reject a nil receiver");
            continue;
        }
        throw std::runtime_error("accepted a nil receiver");
    }
}
