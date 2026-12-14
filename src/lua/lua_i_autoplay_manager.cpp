
#if 0 // XP2 scaffold
// GameCore::Lua::IAutoplayManager
// XP2 pending 0x2ce99d0
const char * GameCore::Lua::IAutoplayManager::GetInstanceName() {
    /* XP2 assembly
    0x2ce99d0: lea    rax,[rip+0x29960e]        # 2f82fe5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x6e5>
    0x2ce99d7: ret
    */
    throw "TODO: reconstruct 0x2ce99d0";
}
// XP2 pending 0x2ca0500
GameCore::Game::Autoplay::Manager * GameCore::Lua::IAutoplayManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ca0500: xor    eax,eax
    0x2ca0502: ret
    */
    throw "TODO: reconstruct 0x2ca0500";
}
// XP2 pending 0x2ca0510
void GameCore::Lua::IAutoplayManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2ca0510: push   rbx
    0x2ca0511: mov    rbx,rdi
    0x2ca0514: mov    rsi,QWORD PTR [rip+0xe7dadd]        # 3b1dff8 <GameCore::Lua::IAutoplayManager::lSetTurns(lua_State*)+0xe7da08>
    0x2ca051b: lea    rdx,[rip+0x2daa80]        # 2f7afa2 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x1d2>
    0x2ca0522: call   1ef5c10 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca0527: mov    rsi,QWORD PTR [rip+0xe6b6f2]        # 3b0bc20 <GameCore::Lua::IAutoplayManager::lGetTurns(lua_State*)+0xe6b610>
    0x2ca052e: lea    rdx,[rip+0x2daa76]        # 2f7afab <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x1db>
    0x2ca0535: mov    rdi,rbx
    0x2ca0538: call   1ef5c10 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca053d: mov    rsi,QWORD PTR [rip+0xe69f64]        # 3b0a4a8 <GameCore::Lua::IAutoplayManager::lSetReturnAsPlayer(lua_State*)+0xe69e78>
    0x2ca0544: lea    rdx,[rip+0x2daa69]        # 2f7afb4 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x1e4>
    0x2ca054b: mov    rdi,rbx
    0x2ca054e: call   1ef5c10 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca0553: mov    rsi,QWORD PTR [rip+0xe66ed6]        # 3b07430 <GameCore::Lua::IAutoplayManager::lGetReturnAsPlayer(lua_State*)+0xe66dd0>
    0x2ca055a: lea    rdx,[rip+0x2daa65]        # 2f7afc6 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x1f6>
    0x2ca0561: mov    rdi,rbx
    0x2ca0564: call   1ef5c10 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca0569: mov    rsi,QWORD PTR [rip+0xe80fc0]        # 3b21530 <GameCore::Lua::IAutoplayManager::lSetObserveAsPlayer(lua_State*)+0xe80eb0>
    0x2ca0570: lea    rdx,[rip+0x2daa61]        # 2f7afd8 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x208>
    0x2ca0577: mov    rdi,rbx
    0x2ca057a: call   1ef5c10 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca057f: mov    rsi,QWORD PTR [rip+0xe7e41a]        # 3b1e9a0 <GameCore::Lua::IAutoplayManager::lGetObserveAsPlayer(lua_State*)+0xe7e2d0>
    0x2ca0586: lea    rdx,[rip+0x2daa5e]        # 2f7afeb <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x21b>
    0x2ca058d: mov    rdi,rbx
    0x2ca0590: call   1ef5c10 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca0595: mov    rsi,QWORD PTR [rip+0xe7e9fc]        # 3b1ef98 <GameCore::Lua::IAutoplayManager::lSetDisableAssertsForAutoplay(lua_State*)+0xe7e8a8>
    0x2ca059c: lea    rdx,[rip+0x2daa5b]        # 2f7affe <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x22e>
    0x2ca05a3: mov    rdi,rbx
    0x2ca05a6: call   1ef5c10 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca05ab: mov    rsi,QWORD PTR [rip+0xe7b016]        # 3b1b5c8 <GameCore::Lua::IAutoplayManager::lGetDisableAssertsForAutoplay(lua_State*)+0xe7aeb8>
    0x2ca05b2: lea    rdx,[rip+0x2daa62]        # 2f7b01b <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x24b>
    0x2ca05b9: mov    rdi,rbx
    0x2ca05bc: call   1ef5c10 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca05c1: mov    rsi,QWORD PTR [rip+0xe67b00]        # 3b080c8 <GameCore::Lua::IAutoplayManager::lSetActive(lua_State*)+0xe67998>
    0x2ca05c8: lea    rdx,[rip+0x2daa69]        # 2f7b038 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x268>
    0x2ca05cf: mov    rdi,rbx
    0x2ca05d2: call   1ef5c10 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ca05d7: mov    rsi,QWORD PTR [rip+0xe7a682]        # 3b1ac60 <GameCore::Lua::IAutoplayManager::lIsActive(lua_State*)+0xe7a510>
    0x2ca05de: lea    rdx,[rip+0x2daa5d]        # 2f7b042 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x272>
    0x2ca05e5: mov    rdi,rbx
    0x2ca05e8: pop    rbx
    0x2ca05e9: jmp    1ef5c10 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca0510";
}
// XP2 pending 0x2ca05f0
int32 GameCore::Lua::IAutoplayManager::lSetTurns(lua_State * L) {
    /* XP2 assembly
    0x2ca05f0: push   rax
    0x2ca05f1: mov    esi,0x1
    0x2ca05f6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca05fb: mov    edi,eax
    0x2ca05fd: call   1e0ea40 <GameCore::Game::Autoplay::Manager::SetTurns(int)@plt>
    0x2ca0602: xor    eax,eax
    0x2ca0604: pop    rcx
    0x2ca0605: ret
    */
    throw "TODO: reconstruct 0x2ca05f0";
}
// XP2 pending 0x2ca0610
int32 GameCore::Lua::IAutoplayManager::lGetTurns(lua_State * L) {
    /* XP2 assembly
    0x2ca0610: push   rbx
    0x2ca0611: mov    rbx,rdi
    0x2ca0614: call   1f84310 <GameCore::Game::Autoplay::Manager::GetTurns()@plt>
    0x2ca0619: mov    rdi,rbx
    0x2ca061c: mov    esi,eax
    0x2ca061e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca0623: mov    eax,0x1
    0x2ca0628: pop    rbx
    0x2ca0629: ret
    */
    throw "TODO: reconstruct 0x2ca0610";
}
// XP2 pending 0x2ca0630
int32 GameCore::Lua::IAutoplayManager::lSetReturnAsPlayer(lua_State * L) {
    /* XP2 assembly
    0x2ca0630: push   rax
    0x2ca0631: mov    esi,0x1
    0x2ca0636: call   1e63150 <GameCore::Lua::Utility::GetPlayerInstance(lua_State*, int)@plt>
    0x2ca063b: test   rax,rax
    0x2ca063e: je     2ca064c
    0x2ca0640: mov    rdi,rax
    0x2ca0643: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2ca0648: mov    edi,eax
    0x2ca064a: jmp    2ca0651
    0x2ca064c: mov    edi,0xffffffff
    0x2ca0651: call   1f35110 <GameCore::Game::Autoplay::Manager::SetReturnAsPlayer(GameCore::PlayerTypes)@plt>
    0x2ca0656: xor    eax,eax
    0x2ca0658: pop    rcx
    0x2ca0659: ret
    */
    throw "TODO: reconstruct 0x2ca0630";
}
// XP2 pending 0x2ca0660
int32 GameCore::Lua::IAutoplayManager::lGetReturnAsPlayer(lua_State * L) {
    /* XP2 assembly
    0x2ca0660: push   rbx
    0x2ca0661: mov    rbx,rdi
    0x2ca0664: call   1e95720 <GameCore::Game::Autoplay::Manager::GetReturnAsPlayer()@plt>
    0x2ca0669: mov    rdi,rbx
    0x2ca066c: mov    esi,eax
    0x2ca066e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca0673: mov    eax,0x1
    0x2ca0678: pop    rbx
    0x2ca0679: ret
    */
    throw "TODO: reconstruct 0x2ca0660";
}
// XP2 pending 0x2ca0680
int32 GameCore::Lua::IAutoplayManager::lSetObserveAsPlayer(lua_State * L) {
    /* XP2 assembly
    0x2ca0680: push   rbx
    0x2ca0681: mov    rbx,rdi
    0x2ca0684: mov    esi,0x1
    0x2ca0689: call   1e63150 <GameCore::Lua::Utility::GetPlayerInstance(lua_State*, int)@plt>
    0x2ca068e: test   rax,rax
    0x2ca0691: je     2ca069f
    0x2ca0693: mov    rdi,rax
    0x2ca0696: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2ca069b: mov    edi,eax
    0x2ca069d: jmp    2ca06bf
    0x2ca069f: mov    esi,0x1
    0x2ca06a4: mov    rdi,rbx
    0x2ca06a7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca06ac: cmp    eax,0x3e8
    0x2ca06b1: jne    2ca06ba
    0x2ca06b3: mov    edi,0x3e8
    0x2ca06b8: jmp    2ca06bf
    0x2ca06ba: mov    edi,0xffffffff
    0x2ca06bf: call   1f01cc0 <GameCore::Game::Autoplay::Manager::SetObserveAsPlayer(GameCore::PlayerTypes)@plt>
    0x2ca06c4: xor    eax,eax
    0x2ca06c6: pop    rbx
    0x2ca06c7: ret
    */
    throw "TODO: reconstruct 0x2ca0680";
}
// XP2 pending 0x2ca06d0
int32 GameCore::Lua::IAutoplayManager::lGetObserveAsPlayer(lua_State * L) {
    /* XP2 assembly
    0x2ca06d0: push   rbx
    0x2ca06d1: mov    rbx,rdi
    0x2ca06d4: call   1e4cf70 <GameCore::Game::Autoplay::Manager::GetObserveAsPlayer()@plt>
    0x2ca06d9: mov    rdi,rbx
    0x2ca06dc: mov    esi,eax
    0x2ca06de: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca06e3: mov    eax,0x1
    0x2ca06e8: pop    rbx
    0x2ca06e9: ret
    */
    throw "TODO: reconstruct 0x2ca06d0";
}
// XP2 pending 0x2ca06f0
int32 GameCore::Lua::IAutoplayManager::lSetDisableAssertsForAutoplay(lua_State * L) {
    /* XP2 assembly
    0x2ca06f0: push   rax
    0x2ca06f1: mov    esi,0x1
    0x2ca06f6: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ca06fb: movzx  edi,al
    0x2ca06fe: call   1e2beb0 <GameCore::Game::Autoplay::Manager::SetDisableAssertsForAutoplay(bool)@plt>
    0x2ca0703: xor    eax,eax
    0x2ca0705: pop    rcx
    0x2ca0706: ret
    */
    throw "TODO: reconstruct 0x2ca06f0";
}
// XP2 pending 0x2ca0710
int32 GameCore::Lua::IAutoplayManager::lGetDisableAssertsForAutoplay(lua_State * L) {
    /* XP2 assembly
    0x2ca0710: push   rbx
    0x2ca0711: mov    rbx,rdi
    0x2ca0714: call   1f40490 <GameCore::Game::Autoplay::Manager::GetDisableAssertsForAutoplay()@plt>
    0x2ca0719: movzx  esi,al
    0x2ca071c: mov    rdi,rbx
    0x2ca071f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca0724: mov    eax,0x1
    0x2ca0729: pop    rbx
    0x2ca072a: ret
    */
    throw "TODO: reconstruct 0x2ca0710";
}
// XP2 pending 0x2ca0730
int32 GameCore::Lua::IAutoplayManager::lSetActive(lua_State * L) {
    /* XP2 assembly
    0x2ca0730: push   rax
    0x2ca0731: mov    esi,0x1
    0x2ca0736: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ca073b: movzx  edi,al
    0x2ca073e: call   1e73590 <GameCore::Game::Autoplay::Manager::SetActive(bool)@plt>
    0x2ca0743: xor    eax,eax
    0x2ca0745: pop    rcx
    0x2ca0746: ret
    */
    throw "TODO: reconstruct 0x2ca0730";
}
// XP2 pending 0x2ca0750
int32 GameCore::Lua::IAutoplayManager::lIsActive(lua_State * L) {
    /* XP2 assembly
    0x2ca0750: push   rbx
    0x2ca0751: mov    rbx,rdi
    0x2ca0754: call   1ebe470 <GameCore::Game::Autoplay::Manager::IsActive()@plt>
    0x2ca0759: movzx  esi,al
    0x2ca075c: mov    rdi,rbx
    0x2ca075f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca0764: mov    eax,0x1
    0x2ca0769: pop    rbx
    0x2ca076a: ret
    */
    throw "TODO: reconstruct 0x2ca0750";
}
#endif // XP2 scaffold
