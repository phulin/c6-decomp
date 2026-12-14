
#if 0 // XP2 scaffold
// GameCore::Lua::IMapRoutes
// XP2 pending 0x2ce9ed0
const char * GameCore::Lua::IMapRoutes::GetInstanceName() {
    /* XP2 assembly
    0x2ce9ed0: lea    rax,[rip+0x29916a]        # 2f83041 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x741>
    0x2ce9ed7: ret
    */
    throw "TODO: reconstruct 0x2ce9ed0";
}
// XP2 pending 0x2ccc6d0
GameCore::Map::Route::Manager * GameCore::Lua::IMapRoutes::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ccc6d0: push   rax
    0x2ccc6d1: call   1ea3cb0 <GameCore::Map::Route::Manager::Edit()@plt>
    0x2ccc6d6: pop    rcx
    0x2ccc6d7: ret
    */
    throw "TODO: reconstruct 0x2ccc6d0";
}
// XP2 pending 0x2ccc6e0
void GameCore::Lua::IMapRoutes::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2ccc6e0: push   rbx
    0x2ccc6e1: mov    rbx,rdi
    0x2ccc6e4: mov    rsi,QWORD PTR [rip+0xe46395]        # 3b12a80 <GameCore::Lua::IMapRoutes::lGetPortalCount(lua_State*)+0xe46370>
    0x2ccc6eb: lea    rdx,[rip+0x2b4b31]        # 2f81223 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa63>
    0x2ccc6f2: call   1e8ec70 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccc6f7: mov    rsi,QWORD PTR [rip+0xe483d2]        # 3b14ad0 <GameCore::Lua::IMapRoutes::lGetIndexedPortal(lua_State*)+0xe48390>
    0x2ccc6fe: lea    rdx,[rip+0x2b4b2d]        # 2f81232 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa72>
    0x2ccc705: mov    rdi,rbx
    0x2ccc708: pop    rbx
    0x2ccc709: jmp    1e8ec70 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ccc6e0";
}
// XP2 pending 0x2ccc710
int32 GameCore::Lua::IMapRoutes::lGetPortalCount(lua_State * L) {
    /* XP2 assembly
    0x2ccc710: push   rbx
    0x2ccc711: mov    rbx,rdi
    0x2ccc714: call   1ed6450 <GameCore::Lua::IMapRoutes::GetInstance(lua_State*, int)@plt>
    0x2ccc719: mov    rdi,rax
    0x2ccc71c: call   1f77bb0 <GameCore::Map::Route::Manager::GetPortalCount() const@plt>
    0x2ccc721: mov    rdi,rbx
    0x2ccc724: mov    esi,eax
    0x2ccc726: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccc72b: mov    eax,0x1
    0x2ccc730: pop    rbx
    0x2ccc731: ret
    */
    throw "TODO: reconstruct 0x2ccc710";
}
// XP2 pending 0x2ccc740
int32 GameCore::Lua::IMapRoutes::lGetIndexedPortal(lua_State * L) {
    /* XP2 assembly
    0x2ccc740: push   rbp
    0x2ccc741: push   r14
    0x2ccc743: push   rbx
    0x2ccc744: mov    rbx,rdi
    0x2ccc747: mov    r14d,0x1
    0x2ccc74d: mov    esi,0x1
    0x2ccc752: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccc757: mov    ebp,eax
    0x2ccc759: call   1ed6450 <GameCore::Lua::IMapRoutes::GetInstance(lua_State*, int)@plt>
    0x2ccc75e: mov    rdi,rax
    0x2ccc761: mov    esi,ebp
    0x2ccc763: call   1e59cf0 <GameCore::Map::Route::Manager::GetIndexedPortal(unsigned int) const@plt>
    0x2ccc768: test   rax,rax
    0x2ccc76b: je     2ccc77a
    0x2ccc76d: mov    rdi,rbx
    0x2ccc770: mov    rsi,rax
    0x2ccc773: call   1ec7140 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>::Push(lua_State*, GameCore::Map::Route::Portal::AreaInstance*)@plt>
    0x2ccc778: jmp    2ccc77d
    0x2ccc77a: xor    r14d,r14d
    0x2ccc77d: mov    eax,r14d
    0x2ccc780: pop    rbx
    0x2ccc781: pop    r14
    0x2ccc783: pop    rbp
    0x2ccc784: ret
    */
    throw "TODO: reconstruct 0x2ccc740";
}
#endif // XP2 scaffold
