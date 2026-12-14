
#if 0 // XP2 scaffold
// GameCore::Lua::IAiMilitary
// XP2 pending 0x2c9f9b0
void GameCore::Lua::IAiMilitary::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2c9f9b0: push   rbp
    0x2c9f9b1: push   rbx
    0x2c9f9b2: push   rax
    0x2c9f9b3: mov    ebp,esi
    0x2c9f9b5: mov    rbx,rdi
    0x2c9f9b8: mov    rsi,QWORD PTR [rip+0xe80e69]        # 3b20828 <GameCore::Lua::IAiMilitary::lHasOperationAgainst(lua_State*)+0xe80c78>
    0x2c9f9bf: lea    rcx,[rip+0x2db4a7]        # 2f7ae6d <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x9d>
    0x2c9f9c6: xor    edx,edx
    0x2c9f9c8: xor    r8d,r8d
    0x2c9f9cb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9f9d0: lea    rdx,[rip+0x2db497]        # 2f7ae6e <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x9e>
    0x2c9f9d7: mov    rdi,rbx
    0x2c9f9da: mov    esi,ebp
    0x2c9f9dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9f9e1: mov    rsi,QWORD PTR [rip+0xe66bb0]        # 3b06598 <GameCore::Lua::IAiMilitary::lPrepareForWarWith(lua_State*)+0xe669d8>
    0x2c9f9e8: lea    rcx,[rip+0x2db493]        # 2f7ae82 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0xb2>
    0x2c9f9ef: xor    edx,edx
    0x2c9f9f1: xor    r8d,r8d
    0x2c9f9f4: mov    rdi,rbx
    0x2c9f9f7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9f9fc: lea    rdx,[rip+0x2db480]        # 2f7ae83 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0xb3>
    0x2c9fa03: mov    rdi,rbx
    0x2c9fa06: mov    esi,ebp
    0x2c9fa08: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9fa0d: mov    rsi,QWORD PTR [rip+0xe71a14]        # 3b11428 <GameCore::Lua::IAiMilitary::lAllowUnitConstruction(lua_State*)+0xe71858>
    0x2c9fa14: lea    rcx,[rip+0x2db47a]        # 2f7ae95 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0xc5>
    0x2c9fa1b: xor    edx,edx
    0x2c9fa1d: xor    r8d,r8d
    0x2c9fa20: mov    rdi,rbx
    0x2c9fa23: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9fa28: lea    rdx,[rip+0x2db467]        # 2f7ae96 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0xc6>
    0x2c9fa2f: mov    rdi,rbx
    0x2c9fa32: mov    esi,ebp
    0x2c9fa34: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9fa39: mov    rsi,QWORD PTR [rip+0xe717d0]        # 3b11210 <GameCore::Lua::IAiMilitary::lCanConstructUnits(lua_State*)+0xe71630>
    0x2c9fa40: lea    rcx,[rip+0x2db465]        # 2f7aeac <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0xdc>
    0x2c9fa47: xor    edx,edx
    0x2c9fa49: xor    r8d,r8d
    0x2c9fa4c: mov    rdi,rbx
    0x2c9fa4f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9fa54: lea    rdx,[rip+0x2db452]        # 2f7aead <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0xdd>
    0x2c9fa5b: mov    rdi,rbx
    0x2c9fa5e: mov    esi,ebp
    0x2c9fa60: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9fa65: mov    rsi,QWORD PTR [rip+0xe80a34]        # 3b204a0 <GameCore::Lua::IAiMilitary::lSetRival(lua_State*)+0xe808b0>
    0x2c9fa6c: lea    rcx,[rip+0x2db44c]        # 2f7aebf <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0xef>
    0x2c9fa73: xor    edx,edx
    0x2c9fa75: xor    r8d,r8d
    0x2c9fa78: mov    rdi,rbx
    0x2c9fa7b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9fa80: lea    rdx,[rip+0x2db439]        # 2f7aec0 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0xf0>
    0x2c9fa87: mov    rdi,rbx
    0x2c9fa8a: mov    esi,ebp
    0x2c9fa8c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9fa91: mov    rsi,QWORD PTR [rip+0xe7dc60]        # 3b1d6f8 <GameCore::Lua::IAiMilitary::lStartScriptedOperationWithTargetAndRally(lua_State*)+0xe7daf8>
    0x2c9fa98: lea    rcx,[rip+0x2db42a]        # 2f7aec9 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0xf9>
    0x2c9fa9f: xor    edx,edx
    0x2c9faa1: xor    r8d,r8d
    0x2c9faa4: mov    rdi,rbx
    0x2c9faa7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9faac: lea    rdx,[rip+0x2db417]        # 2f7aeca <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0xfa>
    0x2c9fab3: mov    rdi,rbx
    0x2c9fab6: mov    esi,ebp
    0x2c9fab8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9fabd: mov    rsi,QWORD PTR [rip+0xe6eccc]        # 3b0e790 <GameCore::Lua::IAiMilitary::lStartScriptedOperation(lua_State*)+0xe6eb80>
    0x2c9fac4: lea    rcx,[rip+0x2db428]        # 2f7aef3 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x123>
    0x2c9facb: xor    edx,edx
    0x2c9facd: xor    r8d,r8d
    0x2c9fad0: mov    rdi,rbx
    0x2c9fad3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9fad8: lea    rdx,[rip+0x2db415]        # 2f7aef4 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x124>
    0x2c9fadf: mov    rdi,rbx
    0x2c9fae2: mov    esi,ebp
    0x2c9fae4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9fae9: mov    rsi,QWORD PTR [rip+0xe6e658]        # 3b0e148 <GameCore::Lua::IAiMilitary::lSetScriptedTargetAndRally(lua_State*)+0xe6e528>
    0x2c9faf0: lea    rcx,[rip+0x2db414]        # 2f7af0b <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x13b>
    0x2c9faf7: xor    edx,edx
    0x2c9faf9: xor    r8d,r8d
    0x2c9fafc: mov    rdi,rbx
    0x2c9faff: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9fb04: lea    rdx,[rip+0x2db401]        # 2f7af0c <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x13c>
    0x2c9fb0b: mov    rdi,rbx
    0x2c9fb0e: mov    esi,ebp
    0x2c9fb10: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9fb15: mov    rsi,QWORD PTR [rip+0xe81a74]        # 3b21590 <GameCore::Lua::IAiMilitary::lSetScriptedOperationReady(lua_State*)+0xe81960>
    0x2c9fb1c: lea    rcx,[rip+0x2db403]        # 2f7af26 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x156>
    0x2c9fb23: xor    edx,edx
    0x2c9fb25: xor    r8d,r8d
    0x2c9fb28: mov    rdi,rbx
    0x2c9fb2b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9fb30: lea    rdx,[rip+0x2db3f0]        # 2f7af27 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x157>
    0x2c9fb37: mov    rdi,rbx
    0x2c9fb3a: mov    esi,ebp
    0x2c9fb3c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9fb41: mov    rsi,QWORD PTR [rip+0xe709d8]        # 3b10520 <GameCore::Lua::IAiMilitary::lAddUnitToScriptedOperation(lua_State*)+0xe708e0>
    0x2c9fb48: lea    rcx,[rip+0x2db3f2]        # 2f7af41 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x171>
    0x2c9fb4f: xor    edx,edx
    0x2c9fb51: xor    r8d,r8d
    0x2c9fb54: mov    rdi,rbx
    0x2c9fb57: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9fb5c: lea    rdx,[rip+0x2db3df]        # 2f7af42 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x172>
    0x2c9fb63: mov    rdi,rbx
    0x2c9fb66: mov    esi,ebp
    0x2c9fb68: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9fb6d: mov    rsi,QWORD PTR [rip+0xe71a9c]        # 3b11610 <GameCore::Lua::IAiMilitary::lScriptForceUpdateTargets(lua_State*)+0xe719c0>
    0x2c9fb74: lea    rcx,[rip+0x2db3e2]        # 2f7af5d <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x18d>
    0x2c9fb7b: xor    edx,edx
    0x2c9fb7d: xor    r8d,r8d
    0x2c9fb80: mov    rdi,rbx
    0x2c9fb83: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9fb88: lea    rdx,[rip+0x2db3cf]        # 2f7af5e <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x18e>
    0x2c9fb8f: mov    rdi,rbx
    0x2c9fb92: mov    esi,ebp
    0x2c9fb94: add    rsp,0x8
    0x2c9fb98: pop    rbx
    0x2c9fb99: pop    rbp
    0x2c9fb9a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2c9f9b0";
}
// XP2 pending 0x2c9fba0
void GameCore::Lua::IAiMilitary::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2c9fba0: jmp    1e14c20 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2c9fba0";
}
// XP2 pending 0x2c9fe20
const char * GameCore::Lua::IAiMilitary::GetTypeName() {
    /* XP2 assembly
    0x2c9fe20: lea    rax,[rip+0x2db150]        # 2f7af77 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x1a7>
    0x2c9fe27: ret
    */
    throw "TODO: reconstruct 0x2c9fe20";
}
// XP2 pending 0x2c9fbb0
int32 GameCore::Lua::IAiMilitary::lHasOperationAgainst(lua_State * L) {
    /* XP2 assembly
    0x2c9fbb0: mov    rsi,QWORD PTR [rip+0xe70581]        # 3b10138 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const+0x19c39b8>
    0x2c9fbb7: xor    edx,edx
    0x2c9fbb9: jmp    1ebf690 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<bool, GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS>(lua_State*, bool (GameCore::AI::Military::*)(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const)@plt>
    */
    throw "TODO: reconstruct 0x2c9fbb0";
}
// XP2 pending 0x2c9fbc0
int32 GameCore::Lua::IAiMilitary::lPrepareForWarWith(lua_State * L) {
    /* XP2 assembly
    0x2c9fbc0: mov    rsi,QWORD PTR [rip+0xe7da01]        # 3b1d5c8 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)+0x19d0eb8>
    0x2c9fbc7: xor    edx,edx
    0x2c9fbc9: jmp    1e7a250 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes, bool))@plt>
    */
    throw "TODO: reconstruct 0x2c9fbc0";
}
// XP2 pending 0x2c9fbd0
int32 GameCore::Lua::IAiMilitary::lAllowUnitConstruction(lua_State * L) {
    /* XP2 assembly
    0x2c9fbd0: mov    rsi,QWORD PTR [rip+0xe66769]        # 3b06340 <GameCore::AI::Military::AllowUnitConstruction(bool)+0xe66440>
    0x2c9fbd7: xor    edx,edx
    0x2c9fbd9: jmp    1e8fc80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<bool>(lua_State*, void (GameCore::AI::Military::*)(bool))@plt>
    */
    throw "TODO: reconstruct 0x2c9fbd0";
}
// XP2 pending 0x2c9fbe0
int32 GameCore::Lua::IAiMilitary::lCanConstructUnits(lua_State * L) {
    /* XP2 assembly
    0x2c9fbe0: mov    rsi,QWORD PTR [rip+0xe81589]        # 3b21170 <GameCore::AI::Military::CanConstructUnits() const+0x1b3eb20>
    0x2c9fbe7: xor    edx,edx
    0x2c9fbe9: jmp    1e1f170 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::AI::Military::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2c9fbe0";
}
// XP2 pending 0x2c9fbf0
int32 GameCore::Lua::IAiMilitary::lSetRival(lua_State * L) {
    /* XP2 assembly
    0x2c9fbf0: mov    rsi,QWORD PTR [rip+0xe6f769]        # 3b0f360 <GameCore::AI::Military::SetRival(GameCore::PlayerTypes)+0x19c2a20>
    0x2c9fbf7: xor    edx,edx
    0x2c9fbf9: jmp    1e63ab0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x2c9fbf0";
}
// XP2 pending 0x2c9fc00
int32 GameCore::Lua::IAiMilitary::lStartScriptedOperationWithTargetAndRally(lua_State * L) {
    /* XP2 assembly
    0x2c9fc00: mov    rsi,QWORD PTR [rip+0xe77fe1]        # 3b17be8 <GameCore::AI::Military::StartScriptedOperationWithTargetAndRally(char const*, GameCore::PlayerTypes, int, int)+0x19cb278>
    0x2c9fc07: xor    edx,edx
    0x2c9fc09: jmp    1f8feb0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, char const*, GameCore::PlayerTypes, int, int>(lua_State*, unsigned int (GameCore::AI::Military::*)(char const*, GameCore::PlayerTypes, int, int))@plt>
    */
    throw "TODO: reconstruct 0x2c9fc00";
}
// XP2 pending 0x2c9fc10
int32 GameCore::Lua::IAiMilitary::lStartScriptedOperation(lua_State * L) {
    /* XP2 assembly
    0x2c9fc10: mov    rsi,QWORD PTR [rip+0xe80321]        # 3b1ff38 <GameCore::AI::Military::StartScriptedOperation(char const*, GameCore::PlayerTypes)+0x19d3228>
    0x2c9fc17: xor    edx,edx
    0x2c9fc19: jmp    1f2d020 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, char const*, GameCore::PlayerTypes>(lua_State*, unsigned int (GameCore::AI::Military::*)(char const*, GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x2c9fc10";
}
// XP2 pending 0x2c9fc20
int32 GameCore::Lua::IAiMilitary::lSetScriptedTargetAndRally(lua_State * L) {
    /* XP2 assembly
    0x2c9fc20: mov    rsi,QWORD PTR [rip+0xe67589]        # 3b071b0 <GameCore::AI::Military::SetScriptedTargetAndRally(unsigned int, int, int)+0x19ba340>
    0x2c9fc27: xor    edx,edx
    0x2c9fc29: jmp    1e979c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, int, int>(lua_State*, void (GameCore::AI::Military::*)(unsigned int, int, int))@plt>
    */
    throw "TODO: reconstruct 0x2c9fc20";
}
// XP2 pending 0x2c9fc30
int32 GameCore::Lua::IAiMilitary::lSetScriptedOperationReady(lua_State * L) {
    /* XP2 assembly
    0x2c9fc30: mov    rsi,QWORD PTR [rip+0xe67281]        # 3b06eb8 <GameCore::AI::Military::SetScriptedOperationReady(unsigned int)+0x19b9dd8>
    0x2c9fc37: xor    edx,edx
    0x2c9fc39: jmp    1e89f40 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int>(lua_State*, void (GameCore::AI::Military::*)(unsigned int))@plt>
    */
    throw "TODO: reconstruct 0x2c9fc30";
}
// XP2 pending 0x2c9fc40
int32 GameCore::Lua::IAiMilitary::lAddUnitToScriptedOperation(lua_State * L) {
    /* XP2 assembly
    0x2c9fc40: mov    rsi,QWORD PTR [rip+0xe68531]        # 3b08178 <GameCore::AI::Military::AddUnitToScriptedOperation(unsigned int, unsigned int)+0x19bb078>
    0x2c9fc47: xor    edx,edx
    0x2c9fc49: jmp    1f981f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, unsigned int>(lua_State*, void (GameCore::AI::Military::*)(unsigned int, unsigned int))@plt>
    */
    throw "TODO: reconstruct 0x2c9fc40";
}
// XP2 pending 0x2c9fc50
int32 GameCore::Lua::IAiMilitary::lScriptForceUpdateTargets(lua_State * L) {
    /* XP2 assembly
    0x2c9fc50: mov    rsi,QWORD PTR [rip+0xe7ebf1]        # 3b1e848 <GameCore::AI::Military::ScriptForceUpdateTargets()+0x19d16f8>
    0x2c9fc57: xor    edx,edx
    0x2c9fc59: jmp    1e24860 <GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod(lua_State*, void (GameCore::AI::Military::*)())@plt>
    */
    throw "TODO: reconstruct 0x2c9fc50";
}
#endif // XP2 scaffold
