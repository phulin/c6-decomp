#include "GameCore/Lua/IBarbarianTribes.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca07f0
void IBarbarianTribes::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "CreateTribeOfType", lCreateTribeOfType);
    GameCore::Lua::detail::setMethod(L, t, "CreateSpecificTribe", lCreateSpecificTribe);
    GameCore::Lua::detail::setMethod(L, t, "CreateTribeUnits", lCreateTribeUnits);
    GameCore::Lua::detail::setMethod(L, t, "StartOperationWithCityTarget", lStartOperationWithCityTarget);
}

// XP2 pending 0x2ca08c0
int32_t IBarbarianTribes::lCreateTribeOfType(lua_State * L) {
    /* XP2 assembly
    0x2ca08c0: mov    rsi,QWORD PTR [rip+0xe71a79]        # 3b12340 <GameCore::Barbarian::Manager::CreateTribeOfType(GameCore::BarbarianTribeTypes, int)+0x12e1e90>
    0x2ca08c7: xor    edx,edx
    0x2ca08c9: jmp    1e0c500 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<int, GameCore::BarbarianTribeTypes, int>(lua_State*, int (GameCore::Barbarian::Manager::*)(GameCore::BarbarianTribeTypes, int))@plt>
    */
    xp2::unimplemented(0x2ca08c0);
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

// XP2 pending 0x2ca08e0
int32_t IBarbarianTribes::lCreateTribeUnits(lua_State * L) {
    /* XP2 assembly
    0x2ca08e0: mov    rsi,QWORD PTR [rip+0xe77491]        # 3b17d78 <GameCore::Barbarian::Manager::CreateTribeUnits(int, char const*, int, int, int)+0x12e7278>
    0x2ca08e7: xor    edx,edx
    0x2ca08e9: jmp    1e4dc50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<bool, int, char const*, int, int, int>(lua_State*, bool (GameCore::Barbarian::Manager::*)(int, char const*, int, int, int))@plt>
    */
    xp2::unimplemented(0x2ca08e0);
}

// XP2 pending 0x2ca08f0
int32_t IBarbarianTribes::lStartOperationWithCityTarget(lua_State * L) {
    /* XP2 assembly
    0x2ca08f0: mov    rsi,QWORD PTR [rip+0xe6bda1]        # 3b0c698 <GameCore::Barbarian::Manager::StartOperationWithCityTarget(int, char const*, GameCore::PlayerTypes, unsigned int)+0x12dba68>
    0x2ca08f7: xor    edx,edx
    0x2ca08f9: jmp    1eadb10 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<bool, int, char const*, GameCore::PlayerTypes, unsigned int>(lua_State*, bool (GameCore::Barbarian::Manager::*)(int, char const*, GameCore::PlayerTypes, unsigned int))@plt>
    */
    xp2::unimplemented(0x2ca08f0);
}

} // namespace GameCore::Lua
