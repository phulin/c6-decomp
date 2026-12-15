#include "GameCore/Lua/IAiMilitary.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2c9f9b0
void IAiMilitary::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "HasOperationAgainst", lHasOperationAgainst);
    GameCore::Lua::detail::setMethod(L, t, "PrepareForWarWith", lPrepareForWarWith);
    GameCore::Lua::detail::setMethod(L, t, "AllowUnitConstruction", lAllowUnitConstruction);
    GameCore::Lua::detail::setMethod(L, t, "CanConstructUnits", lCanConstructUnits);
    GameCore::Lua::detail::setMethod(L, t, "SetRival", lSetRival);
    GameCore::Lua::detail::setMethod(L, t, "StartScriptedOperationWithTargetAndRally", lStartScriptedOperationWithTargetAndRally);
    GameCore::Lua::detail::setMethod(L, t, "StartScriptedOperation", lStartScriptedOperation);
    GameCore::Lua::detail::setMethod(L, t, "SetScriptedTargetAndRally", lSetScriptedTargetAndRally);
    GameCore::Lua::detail::setMethod(L, t, "SetScriptedOperationReady", lSetScriptedOperationReady);
    GameCore::Lua::detail::setMethod(L, t, "AddUnitToScriptedOperation", lAddUnitToScriptedOperation);
    GameCore::Lua::detail::setMethod(L, t, "ScriptForceUpdateTargets", lScriptForceUpdateTargets);
}

// XP2 pending 0x2c9fbb0
int32_t IAiMilitary::lHasOperationAgainst(lua_State * L) {
    /* XP2 assembly
    0x2c9fbb0: mov    rsi,QWORD PTR [rip+0xe70581]        # 3b10138 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const+0x19c39b8>
    0x2c9fbb7: xor    edx,edx
    0x2c9fbb9: jmp    1ebf690 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<bool, GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS>(lua_State*, bool (GameCore::AI::Military::*)(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const)@plt>
    */
    xp2::unimplemented(0x2c9fbb0);
}

// XP2 pending 0x2c9fbc0
int32_t IAiMilitary::lPrepareForWarWith(lua_State * L) {
    /* XP2 assembly
    0x2c9fbc0: mov    rsi,QWORD PTR [rip+0xe7da01]        # 3b1d5c8 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)+0x19d0eb8>
    0x2c9fbc7: xor    edx,edx
    0x2c9fbc9: jmp    1e7a250 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes, bool))@plt>
    */
    xp2::unimplemented(0x2c9fbc0);
}

// XP2 pending 0x2c9fbd0
int32_t IAiMilitary::lAllowUnitConstruction(lua_State * L) {
    /* XP2 assembly
    0x2c9fbd0: mov    rsi,QWORD PTR [rip+0xe66769]        # 3b06340 <GameCore::AI::Military::AllowUnitConstruction(bool)+0xe66440>
    0x2c9fbd7: xor    edx,edx
    0x2c9fbd9: jmp    1e8fc80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<bool>(lua_State*, void (GameCore::AI::Military::*)(bool))@plt>
    */
    xp2::unimplemented(0x2c9fbd0);
}

// XP2 pending 0x2c9fbe0
int32_t IAiMilitary::lCanConstructUnits(lua_State * L) {
    /* XP2 assembly
    0x2c9fbe0: mov    rsi,QWORD PTR [rip+0xe81589]        # 3b21170 <GameCore::AI::Military::CanConstructUnits() const+0x1b3eb20>
    0x2c9fbe7: xor    edx,edx
    0x2c9fbe9: jmp    1e1f170 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::AI::Military::*)() const)@plt>
    */
    xp2::unimplemented(0x2c9fbe0);
}

// XP2 pending 0x2c9fbf0
int32_t IAiMilitary::lSetRival(lua_State * L) {
    /* XP2 assembly
    0x2c9fbf0: mov    rsi,QWORD PTR [rip+0xe6f769]        # 3b0f360 <GameCore::AI::Military::SetRival(GameCore::PlayerTypes)+0x19c2a20>
    0x2c9fbf7: xor    edx,edx
    0x2c9fbf9: jmp    1e63ab0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))@plt>
    */
    xp2::unimplemented(0x2c9fbf0);
}

// XP2 pending 0x2c9fc00
int32_t IAiMilitary::lStartScriptedOperationWithTargetAndRally(lua_State * L) {
    /* XP2 assembly
    0x2c9fc00: mov    rsi,QWORD PTR [rip+0xe77fe1]        # 3b17be8 <GameCore::AI::Military::StartScriptedOperationWithTargetAndRally(char const*, GameCore::PlayerTypes, int, int)+0x19cb278>
    0x2c9fc07: xor    edx,edx
    0x2c9fc09: jmp    1f8feb0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, char const*, GameCore::PlayerTypes, int, int>(lua_State*, unsigned int (GameCore::AI::Military::*)(char const*, GameCore::PlayerTypes, int, int))@plt>
    */
    xp2::unimplemented(0x2c9fc00);
}

// XP2 pending 0x2c9fc10
int32_t IAiMilitary::lStartScriptedOperation(lua_State * L) {
    /* XP2 assembly
    0x2c9fc10: mov    rsi,QWORD PTR [rip+0xe80321]        # 3b1ff38 <GameCore::AI::Military::StartScriptedOperation(char const*, GameCore::PlayerTypes)+0x19d3228>
    0x2c9fc17: xor    edx,edx
    0x2c9fc19: jmp    1f2d020 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, char const*, GameCore::PlayerTypes>(lua_State*, unsigned int (GameCore::AI::Military::*)(char const*, GameCore::PlayerTypes))@plt>
    */
    xp2::unimplemented(0x2c9fc10);
}

// XP2 pending 0x2c9fc20
int32_t IAiMilitary::lSetScriptedTargetAndRally(lua_State * L) {
    /* XP2 assembly
    0x2c9fc20: mov    rsi,QWORD PTR [rip+0xe67589]        # 3b071b0 <GameCore::AI::Military::SetScriptedTargetAndRally(unsigned int, int, int)+0x19ba340>
    0x2c9fc27: xor    edx,edx
    0x2c9fc29: jmp    1e979c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, int, int>(lua_State*, void (GameCore::AI::Military::*)(unsigned int, int, int))@plt>
    */
    xp2::unimplemented(0x2c9fc20);
}

// XP2 pending 0x2c9fc30
int32_t IAiMilitary::lSetScriptedOperationReady(lua_State * L) {
    /* XP2 assembly
    0x2c9fc30: mov    rsi,QWORD PTR [rip+0xe67281]        # 3b06eb8 <GameCore::AI::Military::SetScriptedOperationReady(unsigned int)+0x19b9dd8>
    0x2c9fc37: xor    edx,edx
    0x2c9fc39: jmp    1e89f40 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int>(lua_State*, void (GameCore::AI::Military::*)(unsigned int))@plt>
    */
    xp2::unimplemented(0x2c9fc30);
}

// XP2 pending 0x2c9fc40
int32_t IAiMilitary::lAddUnitToScriptedOperation(lua_State * L) {
    /* XP2 assembly
    0x2c9fc40: mov    rsi,QWORD PTR [rip+0xe68531]        # 3b08178 <GameCore::AI::Military::AddUnitToScriptedOperation(unsigned int, unsigned int)+0x19bb078>
    0x2c9fc47: xor    edx,edx
    0x2c9fc49: jmp    1f981f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, unsigned int>(lua_State*, void (GameCore::AI::Military::*)(unsigned int, unsigned int))@plt>
    */
    xp2::unimplemented(0x2c9fc40);
}

// XP2 pending 0x2c9fc50
int32_t IAiMilitary::lScriptForceUpdateTargets(lua_State * L) {
    /* XP2 assembly
    0x2c9fc50: mov    rsi,QWORD PTR [rip+0xe7ebf1]        # 3b1e848 <GameCore::AI::Military::ScriptForceUpdateTargets()+0x19d16f8>
    0x2c9fc57: xor    edx,edx
    0x2c9fc59: jmp    1e24860 <GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod(lua_State*, void (GameCore::AI::Military::*)())@plt>
    */
    xp2::unimplemented(0x2c9fc50);
}

// Linux XP2 RVA 0x2c9fba0
void IAiMilitary::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2c9fe20
const char* IAiMilitary::GetTypeName() { return "AiMilitary"; }

} // namespace GameCore::Lua
