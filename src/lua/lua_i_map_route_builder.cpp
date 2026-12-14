
#if 0 // XP2 scaffold
// GameCore::Lua::IMapRouteBuilder
// XP2 pending 0x2ce9260
const char * GameCore::Lua::IMapRouteBuilder::GetInstanceName() {
    /* XP2 assembly
    0x2ce9260: lea    rax,[rip+0x299d12]        # 2f82f79 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x679>
    0x2ce9267: ret
    */
    throw "TODO: reconstruct 0x2ce9260";
}
// XP2 pending 0x2ccc500
GameCore::Map::Route::Builder * GameCore::Lua::IMapRouteBuilder::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ccc500: push   rax
    0x2ccc501: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccc506: mov    rdi,rax
    0x2ccc509: call   1f48ba0 <GameCore::Map::Instance::GetRouteBuilder()@plt>
    0x2ccc50e: pop    rcx
    0x2ccc50f: ret
    */
    throw "TODO: reconstruct 0x2ccc500";
}
// XP2 pending 0x2ccc510
void GameCore::Lua::IMapRouteBuilder::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2ccc510: push   rbx
    0x2ccc511: mov    rbx,rdi
    0x2ccc514: mov    rsi,QWORD PTR [rip+0xe53865]        # 3b1fd80 <GameCore::Lua::IMapRouteBuilder::lSetRouteType(lua_State*)+0xe53820>
    0x2ccc51b: lea    rdx,[rip+0x2bb7ba]        # 2f87cdc <GameSummaryRepository_CurrentVersion+0x66c>
    0x2ccc522: call   1e05550 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccc527: mov    rsi,QWORD PTR [rip+0xe50f72]        # 3b1d4a0 <GameCore::Lua::IMapRouteBuilder::lSetRoutePillaged(lua_State*)+0xe50ee0>
    0x2ccc52e: lea    rdx,[rip+0x2b4cd0]        # 2f81205 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa45>
    0x2ccc535: mov    rdi,rbx
    0x2ccc538: call   1e05550 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccc53d: mov    rsi,QWORD PTR [rip+0xe446a4]        # 3b10be8 <GameCore::Lua::IMapRouteBuilder::lCanHaveRoute(lua_State*)+0xe445c8>
    0x2ccc544: lea    rdx,[rip+0x2b4ccb]        # 2f81216 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa56>
    0x2ccc54b: mov    rdi,rbx
    0x2ccc54e: pop    rbx
    0x2ccc54f: jmp    1e05550 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ccc510";
}
// XP2 pending 0x2ccc560
int32 GameCore::Lua::IMapRouteBuilder::lSetRouteType(lua_State * L) {
    /* XP2 assembly
    0x2ccc560: push   rbx
    0x2ccc561: sub    rsp,0x10
    0x2ccc565: mov    rbx,rdi
    0x2ccc568: lea    rsi,[rsp+0x8]
    0x2ccc56d: lea    r8,[rsp+0x4]
    0x2ccc572: mov    edx,0x1
    0x2ccc577: mov    ecx,0x1
    0x2ccc57c: call   1e25cf0 <GameCore::Lua::Utility::GetPlotInstance(lua_State*, GameCore::Map::Plot::Instance const**, int, int, int*)@plt>
    0x2ccc581: test   al,al
    0x2ccc583: je     2ccc5b4
    0x2ccc585: mov    esi,DWORD PTR [rsp+0x4]
    0x2ccc589: mov    rdi,rbx
    0x2ccc58c: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ccc591: mov    ebx,eax
    0x2ccc593: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccc598: mov    rdi,rax
    0x2ccc59b: call   1f48ba0 <GameCore::Map::Instance::GetRouteBuilder()@plt>
    0x2ccc5a0: mov    rsi,QWORD PTR [rsp+0x8]
    0x2ccc5a5: mov    ecx,0xffffffff
    0x2ccc5aa: mov    rdi,rax
    0x2ccc5ad: mov    edx,ebx
    0x2ccc5af: call   1f63620 <GameCore::Map::Route::Builder::SetRouteType(GameCore::Map::Plot::Instance*, GameCore::RouteTypes, GameCore::PlayerTypes)@plt>
    0x2ccc5b4: xor    eax,eax
    0x2ccc5b6: add    rsp,0x10
    0x2ccc5ba: pop    rbx
    0x2ccc5bb: ret
    */
    throw "TODO: reconstruct 0x2ccc560";
}
// XP2 pending 0x2ccc5c0
int32 GameCore::Lua::IMapRouteBuilder::lSetRoutePillaged(lua_State * L) {
    /* XP2 assembly
    0x2ccc5c0: push   rbx
    0x2ccc5c1: sub    rsp,0x10
    0x2ccc5c5: mov    rbx,rdi
    0x2ccc5c8: lea    rsi,[rsp+0x8]
    0x2ccc5cd: lea    r8,[rsp+0x4]
    0x2ccc5d2: mov    edx,0x1
    0x2ccc5d7: mov    ecx,0x1
    0x2ccc5dc: call   1e25cf0 <GameCore::Lua::Utility::GetPlotInstance(lua_State*, GameCore::Map::Plot::Instance const**, int, int, int*)@plt>
    0x2ccc5e1: test   al,al
    0x2ccc5e3: je     2ccc610
    0x2ccc5e5: mov    esi,DWORD PTR [rsp+0x4]
    0x2ccc5e9: mov    rdi,rbx
    0x2ccc5ec: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ccc5f1: mov    ebx,eax
    0x2ccc5f3: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccc5f8: mov    rdi,rax
    0x2ccc5fb: call   1f48ba0 <GameCore::Map::Instance::GetRouteBuilder()@plt>
    0x2ccc600: mov    rsi,QWORD PTR [rsp+0x8]
    0x2ccc605: movzx  edx,bl
    0x2ccc608: mov    rdi,rax
    0x2ccc60b: call   1ee9fc0 <GameCore::Map::Route::Builder::SetRoutePillaged(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2ccc610: xor    eax,eax
    0x2ccc612: add    rsp,0x10
    0x2ccc616: pop    rbx
    0x2ccc617: ret
    */
    throw "TODO: reconstruct 0x2ccc5c0";
}
// XP2 pending 0x2ccc620
int32 GameCore::Lua::IMapRouteBuilder::lCanHaveRoute(lua_State * L) {
    /* XP2 assembly
    0x2ccc620: push   rbp
    0x2ccc621: push   rbx
    0x2ccc622: sub    rsp,0x18
    0x2ccc626: mov    rbx,rdi
    0x2ccc629: lea    rsi,[rsp+0x10]
    0x2ccc62e: lea    r8,[rsp+0xc]
    0x2ccc633: mov    edx,0x1
    0x2ccc638: mov    ecx,0x1
    0x2ccc63d: call   1e25cf0 <GameCore::Lua::Utility::GetPlotInstance(lua_State*, GameCore::Map::Plot::Instance const**, int, int, int*)@plt>
    0x2ccc642: test   al,al
    0x2ccc644: je     2ccc675
    0x2ccc646: mov    esi,DWORD PTR [rsp+0xc]
    0x2ccc64a: mov    rdi,rbx
    0x2ccc64d: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ccc652: mov    ebp,eax
    0x2ccc654: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ccc659: mov    rdi,rax
    0x2ccc65c: call   1e31ae0 <GameCore::Map::Instance::GetRouteBuilder() const@plt>
    0x2ccc661: mov    rsi,QWORD PTR [rsp+0x10]
    0x2ccc666: mov    rdi,rax
    0x2ccc669: mov    edx,ebp
    0x2ccc66b: call   1e56ce0 <GameCore::Map::Route::Builder::CanHaveRoute(GameCore::Map::Plot::Instance const*, GameCore::RouteTypes) const@plt>
    0x2ccc670: movzx  esi,al
    0x2ccc673: jmp    2ccc677
    0x2ccc675: xor    esi,esi
    0x2ccc677: mov    rdi,rbx
    0x2ccc67a: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccc67f: mov    eax,0x1
    0x2ccc684: add    rsp,0x18
    0x2ccc688: pop    rbx
    0x2ccc689: pop    rbp
    0x2ccc68a: ret
    */
    throw "TODO: reconstruct 0x2ccc620";
}
#endif // XP2 scaffold
