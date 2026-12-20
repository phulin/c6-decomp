#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Lua/IBarbarianTribes.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Barbarian/Manager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca07f0
void IBarbarianTribes::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "CreateTribeOfType", lCreateTribeOfType);
    GameCore::Lua::detail::setMethod(L, t, "CreateSpecificTribe", lCreateSpecificTribe);
    GameCore::Lua::detail::setMethod(L, t, "CreateTribeUnits", lCreateTribeUnits);
    GameCore::Lua::detail::setMethod(L, t, "StartOperationWithCityTarget", lStartOperationWithCityTarget);
}

// Linux XP2 RVA 0x2ca08c0
int32_t IBarbarianTribes::lCreateTribeOfType(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    const auto type = Args::toValue<BarbarianTribeTypes>(L, 2);
    const int plot = Args::toValue<int>(L, 3);
    if (!manager->build) return luaL_error(L, "Barbarian camps are not bound to a game.");
    auto& gameplay = manager->build->game.grants.game.gameplay;
    Args::pushValue(L, manager->CreateTribeOfType(int(type), plot, gameplay));
    return 1;
}

// XP2 pending 0x2ca08d0
int32_t IBarbarianTribes::lCreateSpecificTribe(lua_State * L) {
    /* XP2 assembly
    0x2ca08d0: mov    rsi,QWORD PTR [rip+0xe7e561]        # 3b1ee38 <GameCore::Barbarian::Manager::CreateSpecificTribe(GameCore::BarbarianNameTypes, int)+0x12ee4a8>
    0x2ca08d7: xor    edx,edx
    0x2ca08d9: jmp    1f76df0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<int, GameCore::BarbarianNameTypes, int>(lua_State*, int (GameCore::Barbarian::Manager::*)(GameCore::BarbarianNameTypes, int))@plt>
    */
    xp2::unimplemented(0x2ca08d0);
}

// Linux XP2 RVA 0x2ca08e0
int32_t IBarbarianTribes::lCreateTribeUnits(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    const int tribe = Args::toValue<int>(L, 2);
    const char* tag = Args::toValue<const char*>(L, 3);
    const int count = Args::toValue<int>(L, 4);
    const int plot = Args::toValue<int>(L, 5);
    const int radius = Args::toValue<int>(L, 6);
    Args::pushValue(L, manager->CreateTribeUnits(tribe, tag ? tag : "", count, plot, radius));
    return 1;
}

// Linux XP2 RVA 0x2ca08f0
int32_t IBarbarianTribes::lStartOperationWithCityTarget(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    const int tribe = Args::toValue<int>(L, 2);
    const char* operation = Args::toValue<const char*>(L, 3);
    const auto owner = Args::toValue<PlayerTypes>(L, 4);
    const auto city = Args::toValue<unsigned>(L, 5);
    try {
        Args::pushValue(L, operation && manager->StartOperationWithCityTarget(tribe, operation, int(owner), city));
        return 1;
    } catch (const std::bad_function_call&) {
        // The simulator host may have supplied the map without operation services.
    }
    return luaL_error(L, "Barbarian operation services are not bound.");
}

// Linux XP2 RVA 0x2ca08b0
void IBarbarianTribes::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca0a90
const char* IBarbarianTribes::GetTypeName() { return "IBarbarianTribes"; }

} // namespace GameCore::Lua
