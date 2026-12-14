
#if 0 // XP2 scaffold
// GameCore::Lua::IAiReligious
// XP2 pending 0x2ca0310
void GameCore::Lua::IAiReligious::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ca0310: push   rbp
    0x2ca0311: push   rbx
    0x2ca0312: push   rax
    0x2ca0313: mov    ebp,esi
    0x2ca0315: mov    rbx,rdi
    0x2ca0318: mov    rsi,QWORD PTR [rip+0xe6acd1]        # 3b0aff0 <GameCore::Lua::IAiReligious::lSetFavoredReligion(lua_State*)+0xe6ac90>
    0x2ca031f: lea    rcx,[rip+0x2dac5c]        # 2f7af82 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x1b2>
    0x2ca0326: xor    edx,edx
    0x2ca0328: xor    r8d,r8d
    0x2ca032b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca0330: lea    rdx,[rip+0x2dac4c]        # 2f7af83 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x1b3>
    0x2ca0337: mov    rdi,rbx
    0x2ca033a: mov    esi,ebp
    0x2ca033c: add    rsp,0x8
    0x2ca0340: pop    rbx
    0x2ca0341: pop    rbp
    0x2ca0342: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca0310";
}
// XP2 pending 0x2ca0350
void GameCore::Lua::IAiReligious::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca0350: jmp    1e68650 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca0350";
}
// XP2 pending 0x2ca04f0
const char * GameCore::Lua::IAiReligious::GetTypeName() {
    /* XP2 assembly
    0x2ca04f0: lea    rax,[rip+0x2daa9f]        # 2f7af96 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x1c6>
    0x2ca04f7: ret
    */
    throw "TODO: reconstruct 0x2ca04f0";
}
// XP2 pending 0x2ca0360
int32 GameCore::Lua::IAiReligious::lSetFavoredReligion(lua_State * L) {
    /* XP2 assembly
    0x2ca0360: mov    rsi,QWORD PTR [rip+0xe7d1b9]        # 3b1d520 <GameCore::AI::Religious::SetFavoredReligion(GameCore::ReligionTypes)+0xe7d140>
    0x2ca0367: xor    edx,edx
    0x2ca0369: jmp    1f0bf80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, void (GameCore::AI::Religious::*)(GameCore::ReligionTypes))@plt>
    */
    throw "TODO: reconstruct 0x2ca0360";
}
#endif // XP2 scaffold
