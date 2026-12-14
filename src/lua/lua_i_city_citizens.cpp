
#if 0 // XP2 scaffold
// GameCore::Lua::ICityCitizens
// XP2 pending 0x2ca4430
void GameCore::Lua::ICityCitizens::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ca4430: push   rbp
    0x2ca4431: push   rbx
    0x2ca4432: push   rax
    0x2ca4433: mov    ebp,esi
    0x2ca4435: mov    rbx,rdi
    0x2ca4438: mov    rsi,QWORD PTR [rip+0xe6c241]        # 3b10680 <GameCore::Lua::ICityCitizens::lIsYieldFavored(lua_State*)+0xe6c180>
    0x2ca443f: lea    rcx,[rip+0x2d700f]        # 2f7b455 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1f5>
    0x2ca4446: xor    edx,edx
    0x2ca4448: xor    r8d,r8d
    0x2ca444b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca4450: lea    rdx,[rip+0x2d6fff]        # 2f7b456 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1f6>
    0x2ca4457: mov    rdi,rbx
    0x2ca445a: mov    esi,ebp
    0x2ca445c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca4461: mov    rsi,QWORD PTR [rip+0xe75068]        # 3b194d0 <GameCore::Lua::ICityCitizens::lIsYieldDisfavored(lua_State*)+0xe74fc0>
    0x2ca4468: lea    rcx,[rip+0x2d6ff6]        # 2f7b465 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x205>
    0x2ca446f: xor    edx,edx
    0x2ca4471: xor    r8d,r8d
    0x2ca4474: mov    rdi,rbx
    0x2ca4477: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca447c: lea    rdx,[rip+0x2d6fe3]        # 2f7b466 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x206>
    0x2ca4483: mov    rdi,rbx
    0x2ca4486: mov    esi,ebp
    0x2ca4488: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca448d: mov    rsi,QWORD PTR [rip+0xe6d26c]        # 3b11700 <GameCore::Lua::ICityCitizens::lSetFavoredYield(lua_State*)+0xe6d1e0>
    0x2ca4494: lea    rcx,[rip+0x2d6fdd]        # 2f7b478 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x218>
    0x2ca449b: xor    edx,edx
    0x2ca449d: xor    r8d,r8d
    0x2ca44a0: mov    rdi,rbx
    0x2ca44a3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca44a8: lea    rdx,[rip+0x2d6fca]        # 2f7b479 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x219>
    0x2ca44af: mov    rdi,rbx
    0x2ca44b2: mov    esi,ebp
    0x2ca44b4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca44b9: mov    rsi,QWORD PTR [rip+0xe62bb0]        # 3b07070 <GameCore::Lua::ICityCitizens::lSetDisfavoredYield(lua_State*)+0xe62b40>
    0x2ca44c0: lea    rcx,[rip+0x2d6fc2]        # 2f7b489 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x229>
    0x2ca44c7: xor    edx,edx
    0x2ca44c9: xor    r8d,r8d
    0x2ca44cc: mov    rdi,rbx
    0x2ca44cf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca44d4: lea    rdx,[rip+0x2d6faf]        # 2f7b48a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x22a>
    0x2ca44db: mov    rdi,rbx
    0x2ca44de: mov    esi,ebp
    0x2ca44e0: add    rsp,0x8
    0x2ca44e4: pop    rbx
    0x2ca44e5: pop    rbp
    0x2ca44e6: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca4430";
}
// XP2 pending 0x2ca44f0
void GameCore::Lua::ICityCitizens::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca44f0: jmp    1e05660 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca44f0";
}
// XP2 pending 0x2ca3090
const char * GameCore::Lua::ICityCitizens::GetTypeName() {
    /* XP2 assembly
    0x2ca3090: lea    rax,[rip+0x266f33]        # 2f09fca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2ba>
    0x2ca3097: ret
    */
    throw "TODO: reconstruct 0x2ca3090";
}
// XP2 pending 0x2ca4500
int32 GameCore::Lua::ICityCitizens::lIsYieldFavored(lua_State * L) {
    /* XP2 assembly
    0x2ca4500: mov    rsi,QWORD PTR [rip+0xe63929]        # 3b07e30 <GameCore::City::Citizens::IsYieldFavored(GameCore::YieldTypes) const+0x1298340>
    0x2ca4507: xor    edx,edx
    0x2ca4509: jmp    1e4efb0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State*, bool (GameCore::City::Citizens::*)(GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2ca4500";
}
// XP2 pending 0x2ca4510
int32 GameCore::Lua::ICityCitizens::lIsYieldDisfavored(lua_State * L) {
    /* XP2 assembly
    0x2ca4510: mov    rsi,QWORD PTR [rip+0xe76d69]        # 3b1b280 <GameCore::City::Citizens::IsYieldDisfavored(GameCore::YieldTypes) const+0x12ab770>
    0x2ca4517: xor    edx,edx
    0x2ca4519: jmp    1e4efb0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State*, bool (GameCore::City::Citizens::*)(GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2ca4510";
}
// XP2 pending 0x2ca4520
int32 GameCore::Lua::ICityCitizens::lSetFavoredYield(lua_State * L) {
    /* XP2 assembly
    0x2ca4520: mov    rsi,QWORD PTR [rip+0xe76219]        # 3b1a740 <GameCore::City::Citizens::SetFavoredYield(GameCore::YieldTypes, bool)+0x12aad10>
    0x2ca4527: xor    edx,edx
    0x2ca4529: jmp    1e50340 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::BasicLuaMethod<GameCore::YieldTypes, bool>(lua_State*, void (GameCore::City::Citizens::*)(GameCore::YieldTypes, bool))@plt>
    */
    throw "TODO: reconstruct 0x2ca4520";
}
// XP2 pending 0x2ca4530
int32 GameCore::Lua::ICityCitizens::lSetDisfavoredYield(lua_State * L) {
    /* XP2 assembly
    0x2ca4530: mov    rsi,QWORD PTR [rip+0xe6d761]        # 3b11c98 <GameCore::City::Citizens::SetDisfavoredYield(GameCore::YieldTypes, bool)+0x12a2208>
    0x2ca4537: xor    edx,edx
    0x2ca4539: jmp    1e50340 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::BasicLuaMethod<GameCore::YieldTypes, bool>(lua_State*, void (GameCore::City::Citizens::*)(GameCore::YieldTypes, bool))@plt>
    */
    throw "TODO: reconstruct 0x2ca4530";
}
#endif // XP2 scaffold
