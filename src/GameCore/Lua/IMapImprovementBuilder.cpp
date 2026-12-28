#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Lua/IMapImprovementBuilder.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "lua_State.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Map/Instance.hpp"
#include "au/GameCore/Lua/IMapImprovementBuilder.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc6a10
void IMapImprovementBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetImprovementType, "SetImprovementType");
    RegisterMethod(L, lSetImprovementPillaged, "SetImprovementPillaged");
    RegisterMethod(L, lCanHaveImprovement, "CanHaveImprovement");
}

// Linux XP2 RVA 0x2ce9160
const char * IMapImprovementBuilder::GetInstanceName() { return "ImprovementBuilder"; }

// Linux XP2 RVA 0x2cc6a60
int32 IMapImprovementBuilder::lSetImprovementType(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto type = ImprovementTypes(luaL_checkinteger(L, 2));
    const auto player = int(type) == -1 ? PlayerTypes(-1) : PlayerTypes(luaL_checkinteger(L, 3));
    Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
        plot, type, player, DirectionTypes(-1), false);
    return 0;
}

// Linux XP2 RVA 0x2cc6b30
int32 IMapImprovementBuilder::lCanHaveImprovement(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const auto type = ImprovementTypes(luaL_checkinteger(L, 2));
    const auto player = PlayerTypes(luaL_checkinteger(L, 3));
    lua_pushboolean(L, Context::Globals::GetMap()->GetImprovementBuilder().CanHaveImprovement(
        plot, type, player, false));
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc6ad0
int32 IMapImprovementBuilder::lSetImprovementPillaged(lua_State * L) {
    auto* instance = GameCore::Lua::IMapPlot::GetInstance(L, 1, true);
    const auto value = lua_toboolean(L, 2);
    auto& improvementBuilder = GameCore::Context::Globals::EditMap()->GetImprovementBuilder();
    improvementBuilder.SetImprovementPillaged(instance, value, static_cast<GameCore::PlayerTypes>(-1));
    return 0;
}

} // namespace GameCore::Lua
