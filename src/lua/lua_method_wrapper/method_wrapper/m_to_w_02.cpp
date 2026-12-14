
#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>
// XP2 pending 0x277ebf0
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::City::Power::* func)() const) {
    /* XP2 assembly
    0x277ebf0: push   r15
    0x277ebf2: push   r14
    0x277ebf4: push   rbx
    0x277ebf5: sub    rsp,0x10
    0x277ebf9: mov    r15,rdx
    0x277ebfc: mov    rbx,rsi
    0x277ebff: mov    r14,rdi
    0x277ec02: mov    esi,0x1
    0x277ec07: mov    edx,0x1
    0x277ec0c: call   1ecd440 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::GetInstance(lua_State*, int, bool)@plt>
    0x277ec11: add    rax,r15
    0x277ec14: test   bl,0x1
    0x277ec17: je     277ec21
    0x277ec19: mov    rcx,QWORD PTR [rax]
    0x277ec1c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277ec21: lea    r15,[rsp+0x8]
    0x277ec26: mov    rdi,r15
    0x277ec29: mov    rsi,rax
    0x277ec2c: call   rbx
    0x277ec2e: mov    rdi,r14
    0x277ec31: mov    rsi,r15
    0x277ec34: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x277ec39: mov    eax,0x1
    0x277ec3e: add    rsp,0x10
    0x277ec42: pop    rbx
    0x277ec43: pop    r14
    0x277ec45: pop    r15
    0x277ec47: ret
    */
    throw "TODO: reconstruct 0x277ebf0";
}
// XP2 pending 0x277ed00
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::City::Power::* func)() const) {
    /* XP2 assembly
    0x277ed00: push   r15
    0x277ed02: push   r14
    0x277ed04: push   rbx
    0x277ed05: mov    r15,rdx
    0x277ed08: mov    rbx,rsi
    0x277ed0b: mov    r14,rdi
    0x277ed0e: mov    esi,0x1
    0x277ed13: mov    edx,0x1
    0x277ed18: call   1ecd440 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::GetInstance(lua_State*, int, bool)@plt>
    0x277ed1d: add    rax,r15
    0x277ed20: test   bl,0x1
    0x277ed23: je     277ed2d
    0x277ed25: mov    rcx,QWORD PTR [rax]
    0x277ed28: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277ed2d: mov    rdi,rax
    0x277ed30: call   rbx
    0x277ed32: movzx  esi,al
    0x277ed35: mov    rdi,r14
    0x277ed38: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x277ed3d: mov    eax,0x1
    0x277ed42: pop    rbx
    0x277ed43: pop    r14
    0x277ed45: pop    r15
    0x277ed47: ret
    */
    throw "TODO: reconstruct 0x277ed00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>
// XP2 pending 0x278c510
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Game::Economic::Manager::* func)(GameCore::PlayerTypes) const) {
    /* XP2 assembly
    0x278c510: push   rbp
    0x278c511: push   r15
    0x278c513: push   r14
    0x278c515: push   r12
    0x278c517: push   rbx
    0x278c518: mov    r12,rdx
    0x278c51b: mov    rbx,rsi
    0x278c51e: mov    r14,rdi
    0x278c521: call   1e8a4a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetStartingArgIndex()@plt>
    0x278c526: mov    r15d,eax
    0x278c529: mov    esi,0x1
    0x278c52e: mov    edx,0x1
    0x278c533: mov    rdi,r14
    0x278c536: call   1e425c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x278c53b: mov    rbp,rax
    0x278c53e: add    rbp,r12
    0x278c541: test   bl,0x1
    0x278c544: je     278c54f
    0x278c546: mov    rax,QWORD PTR [rbp+0x0]
    0x278c54a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x278c54f: mov    rdi,r14
    0x278c552: mov    esi,r15d
    0x278c555: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278c55a: mov    rdi,rbp
    0x278c55d: mov    esi,eax
    0x278c55f: call   rbx
    0x278c561: movzx  esi,al
    0x278c564: mov    rdi,r14
    0x278c567: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x278c56c: mov    eax,0x1
    0x278c571: pop    rbx
    0x278c572: pop    r12
    0x278c574: pop    r14
    0x278c576: pop    r15
    0x278c578: pop    rbp
    0x278c579: ret
    */
    throw "TODO: reconstruct 0x278c510";
}
// XP2 pending 0x278c470
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::ResourceTypes>(lua_State * L, bool (GameCore::Cache::Game::Economic::Manager::* func)(GameCore::PlayerTypes, GameCore::ResourceTypes) const) {
    /* XP2 assembly
    0x278c470: push   rbp
    0x278c471: push   r15
    0x278c473: push   r14
    0x278c475: push   r12
    0x278c477: push   rbx
    0x278c478: mov    r12,rdx
    0x278c47b: mov    r14,rsi
    0x278c47e: mov    r15,rdi
    0x278c481: call   1e8a4a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetStartingArgIndex()@plt>
    0x278c486: mov    ebp,eax
    0x278c488: mov    esi,0x1
    0x278c48d: mov    edx,0x1
    0x278c492: mov    rdi,r15
    0x278c495: call   1e425c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x278c49a: mov    rbx,rax
    0x278c49d: add    rbx,r12
    0x278c4a0: test   r14b,0x1
    0x278c4a4: je     278c4ae
    0x278c4a6: mov    rax,QWORD PTR [rbx]
    0x278c4a9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x278c4ae: mov    rdi,r15
    0x278c4b1: mov    esi,ebp
    0x278c4b3: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278c4b8: mov    r12d,eax
    0x278c4bb: add    ebp,0x1
    0x278c4be: mov    rdi,r15
    0x278c4c1: mov    esi,ebp
    0x278c4c3: call   1e95830 <GameCore::ResourceTypes GameCore::Lua::Args::toValue<GameCore::ResourceTypes>(lua_State*, int)@plt>
    0x278c4c8: mov    rdi,rbx
    0x278c4cb: mov    esi,r12d
    0x278c4ce: mov    edx,eax
    0x278c4d0: call   r14
    0x278c4d3: movzx  esi,al
    0x278c4d6: mov    rdi,r15
    0x278c4d9: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x278c4de: mov    eax,0x1
    0x278c4e3: pop    rbx
    0x278c4e4: pop    r12
    0x278c4e6: pop    r14
    0x278c4e8: pop    r15
    0x278c4ea: pop    rbp
    0x278c4eb: ret
    */
    throw "TODO: reconstruct 0x278c470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>
// XP2 pending 0x2786a60
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::Fallout::Manager::* func)() const) {
    /* XP2 assembly
    0x2786a60: push   r15
    0x2786a62: push   r14
    0x2786a64: push   rbx
    0x2786a65: mov    r15,rdx
    0x2786a68: mov    rbx,rsi
    0x2786a6b: mov    r14,rdi
    0x2786a6e: mov    esi,0x1
    0x2786a73: mov    edx,0x1
    0x2786a78: call   1e32910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2786a7d: add    rax,r15
    0x2786a80: test   bl,0x1
    0x2786a83: je     2786a8d
    0x2786a85: mov    rcx,QWORD PTR [rax]
    0x2786a88: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2786a8d: mov    rdi,rax
    0x2786a90: call   rbx
    0x2786a92: mov    rdi,r14
    0x2786a95: mov    esi,eax
    0x2786a97: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2786a9c: mov    eax,0x1
    0x2786aa1: pop    rbx
    0x2786aa2: pop    r14
    0x2786aa4: pop    r15
    0x2786aa6: ret
    */
    throw "TODO: reconstruct 0x2786a60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>
// XP2 pending 0x2792b80
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::History::Manager::* func)() const) {
    /* XP2 assembly
    0x2792b80: push   r15
    0x2792b82: push   r14
    0x2792b84: push   rbx
    0x2792b85: mov    r15,rdx
    0x2792b88: mov    rbx,rsi
    0x2792b8b: mov    r14,rdi
    0x2792b8e: mov    esi,0x1
    0x2792b93: mov    edx,0x1
    0x2792b98: call   1f357a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2792b9d: add    rax,r15
    0x2792ba0: test   bl,0x1
    0x2792ba3: je     2792bad
    0x2792ba5: mov    rcx,QWORD PTR [rax]
    0x2792ba8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2792bad: mov    rdi,rax
    0x2792bb0: call   rbx
    0x2792bb2: mov    rdi,r14
    0x2792bb5: mov    esi,eax
    0x2792bb7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2792bbc: mov    eax,0x1
    0x2792bc1: pop    rbx
    0x2792bc2: pop    r14
    0x2792bc4: pop    r15
    0x2792bc6: ret
    */
    throw "TODO: reconstruct 0x2792b80";
}
// XP2 pending 0x2792af0
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::BasicLuaMethod<GameCore::MomentTypes, int>(lua_State * L, GameCore::MomentTypes (GameCore::Cache::Game::History::Manager::* func)(int) const) {
    /* XP2 assembly
    0x2792af0: push   rbp
    0x2792af1: push   r15
    0x2792af3: push   r14
    0x2792af5: push   r12
    0x2792af7: push   rbx
    0x2792af8: mov    r12,rdx
    0x2792afb: mov    rbx,rsi
    0x2792afe: mov    r14,rdi
    0x2792b01: call   1eb7fc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::GetStartingArgIndex()@plt>
    0x2792b06: mov    r15d,eax
    0x2792b09: mov    esi,0x1
    0x2792b0e: mov    edx,0x1
    0x2792b13: mov    rdi,r14
    0x2792b16: call   1f357a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2792b1b: mov    rbp,rax
    0x2792b1e: add    rbp,r12
    0x2792b21: test   bl,0x1
    0x2792b24: je     2792b2f
    0x2792b26: mov    rax,QWORD PTR [rbp+0x0]
    0x2792b2a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2792b2f: mov    rdi,r14
    0x2792b32: mov    esi,r15d
    0x2792b35: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2792b3a: mov    rdi,rbp
    0x2792b3d: mov    esi,eax
    0x2792b3f: call   rbx
    0x2792b41: mov    rdi,r14
    0x2792b44: mov    esi,eax
    0x2792b46: call   1e05120 <void GameCore::Lua::Args::pushValue<GameCore::MomentTypes>(lua_State*, GameCore::MomentTypes)@plt>
    0x2792b4b: mov    eax,0x1
    0x2792b50: pop    rbx
    0x2792b51: pop    r12
    0x2792b53: pop    r14
    0x2792b55: pop    r15
    0x2792b57: pop    rbp
    0x2792b58: ret
    */
    throw "TODO: reconstruct 0x2792af0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>
// XP2 pending 0x27a6520
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Manager::* func)() const) {
    /* XP2 assembly
    0x27a6520: push   r15
    0x27a6522: push   r14
    0x27a6524: push   rbx
    0x27a6525: mov    r15,rdx
    0x27a6528: mov    rbx,rsi
    0x27a652b: mov    r14,rdi
    0x27a652e: call   1e4a150 <GameCore::Cache::Lua::IPlayerManager::GetInstance(lua_State*, int)@plt>
    0x27a6533: add    rax,r15
    0x27a6536: test   bl,0x1
    0x27a6539: je     27a6543
    0x27a653b: mov    rcx,QWORD PTR [rax]
    0x27a653e: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a6543: mov    rdi,rax
    0x27a6546: call   rbx
    0x27a6548: mov    rdi,r14
    0x27a654b: mov    esi,eax
    0x27a654d: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a6552: mov    eax,0x1
    0x27a6557: pop    rbx
    0x27a6558: pop    r14
    0x27a655a: pop    r15
    0x27a655c: ret
    */
    throw "TODO: reconstruct 0x27a6520";
}
// XP2 pending 0x27a65b0
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Manager::* func)(GameCore::PlayerTypes) const) {
    /* XP2 assembly
    0x27a65b0: push   rbp
    0x27a65b1: push   r15
    0x27a65b3: push   r14
    0x27a65b5: push   r12
    0x27a65b7: push   rbx
    0x27a65b8: mov    r12,rdx
    0x27a65bb: mov    rbx,rsi
    0x27a65be: mov    r14,rdi
    0x27a65c1: call   1f0ffc0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::GetStartingArgIndex()@plt>
    0x27a65c6: mov    r15d,eax
    0x27a65c9: call   1e4a150 <GameCore::Cache::Lua::IPlayerManager::GetInstance(lua_State*, int)@plt>
    0x27a65ce: mov    rbp,rax
    0x27a65d1: add    rbp,r12
    0x27a65d4: test   bl,0x1
    0x27a65d7: je     27a65e2
    0x27a65d9: mov    rax,QWORD PTR [rbp+0x0]
    0x27a65dd: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a65e2: mov    rdi,r14
    0x27a65e5: mov    esi,r15d
    0x27a65e8: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a65ed: mov    rdi,rbp
    0x27a65f0: mov    esi,eax
    0x27a65f2: call   rbx
    0x27a65f4: movzx  esi,al
    0x27a65f7: mov    rdi,r14
    0x27a65fa: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a65ff: mov    eax,0x1
    0x27a6604: pop    rbx
    0x27a6605: pop    r12
    0x27a6607: pop    r14
    0x27a6609: pop    r15
    0x27a660b: pop    rbp
    0x27a660c: ret
    */
    throw "TODO: reconstruct 0x27a65b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>
// XP2 pending 0x27a7a40
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::BasicLuaMethod<bool, GameCore::ResourceTypes>(lua_State * L, bool (GameCore::Cache::Player::Resources::* func)(GameCore::ResourceTypes) const) {
    /* XP2 assembly
    0x27a7a40: push   rbp
    0x27a7a41: push   r15
    0x27a7a43: push   r14
    0x27a7a45: push   r12
    0x27a7a47: push   rbx
    0x27a7a48: mov    r12,rdx
    0x27a7a4b: mov    rbx,rsi
    0x27a7a4e: mov    r14,rdi
    0x27a7a51: call   1f464e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetStartingArgIndex()@plt>
    0x27a7a56: mov    r15d,eax
    0x27a7a59: mov    esi,0x1
    0x27a7a5e: mov    edx,0x1
    0x27a7a63: mov    rdi,r14
    0x27a7a66: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x27a7a6b: mov    rbp,rax
    0x27a7a6e: add    rbp,r12
    0x27a7a71: test   bl,0x1
    0x27a7a74: je     27a7a7f
    0x27a7a76: mov    rax,QWORD PTR [rbp+0x0]
    0x27a7a7a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a7a7f: mov    rdi,r14
    0x27a7a82: mov    esi,r15d
    0x27a7a85: call   1e95830 <GameCore::ResourceTypes GameCore::Lua::Args::toValue<GameCore::ResourceTypes>(lua_State*, int)@plt>
    0x27a7a8a: mov    rdi,rbp
    0x27a7a8d: mov    esi,eax
    0x27a7a8f: call   rbx
    0x27a7a91: movzx  esi,al
    0x27a7a94: mov    rdi,r14
    0x27a7a97: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a7a9c: mov    eax,0x1
    0x27a7aa1: pop    rbx
    0x27a7aa2: pop    r12
    0x27a7aa4: pop    r14
    0x27a7aa6: pop    r15
    0x27a7aa8: pop    rbp
    0x27a7aa9: ret
    */
    throw "TODO: reconstruct 0x27a7a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>
// XP2 pending 0x27a7ed0
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Stats::* func)() const) {
    /* XP2 assembly
    0x27a7ed0: push   r15
    0x27a7ed2: push   r14
    0x27a7ed4: push   rbx
    0x27a7ed5: mov    r15,rdx
    0x27a7ed8: mov    rbx,rsi
    0x27a7edb: mov    r14,rdi
    0x27a7ede: mov    esi,0x1
    0x27a7ee3: mov    edx,0x1
    0x27a7ee8: call   1e99120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x27a7eed: add    rax,r15
    0x27a7ef0: test   bl,0x1
    0x27a7ef3: je     27a7efd
    0x27a7ef5: mov    rcx,QWORD PTR [rax]
    0x27a7ef8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a7efd: mov    rdi,rax
    0x27a7f00: call   rbx
    0x27a7f02: mov    rdi,r14
    0x27a7f05: mov    esi,eax
    0x27a7f07: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a7f0c: mov    eax,0x1
    0x27a7f11: pop    rbx
    0x27a7f12: pop    r14
    0x27a7f14: pop    r15
    0x27a7f16: ret
    */
    throw "TODO: reconstruct 0x27a7ed0";
}
// XP2 pending 0x27a8090
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Stats::* func)() const) {
    /* XP2 assembly
    0x27a8090: push   r15
    0x27a8092: push   r14
    0x27a8094: push   rbx
    0x27a8095: sub    rsp,0x10
    0x27a8099: mov    r15,rdx
    0x27a809c: mov    rbx,rsi
    0x27a809f: mov    r14,rdi
    0x27a80a2: mov    esi,0x1
    0x27a80a7: mov    edx,0x1
    0x27a80ac: call   1e99120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x27a80b1: add    rax,r15
    0x27a80b4: test   bl,0x1
    0x27a80b7: je     27a80c1
    0x27a80b9: mov    rcx,QWORD PTR [rax]
    0x27a80bc: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a80c1: lea    r15,[rsp+0x8]
    0x27a80c6: mov    rdi,r15
    0x27a80c9: mov    rsi,rax
    0x27a80cc: call   rbx
    0x27a80ce: mov    rdi,r14
    0x27a80d1: mov    rsi,r15
    0x27a80d4: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27a80d9: mov    eax,0x1
    0x27a80de: add    rsp,0x10
    0x27a80e2: pop    rbx
    0x27a80e3: pop    r14
    0x27a80e5: pop    r15
    0x27a80e7: ret
    */
    throw "TODO: reconstruct 0x27a8090";
}
// XP2 pending 0x27a80f0
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Stats::* func)() const) {
    /* XP2 assembly
    0x27a80f0: push   r15
    0x27a80f2: push   r14
    0x27a80f4: push   rbx
    0x27a80f5: sub    rsp,0x20
    0x27a80f9: mov    r15,rdx
    0x27a80fc: mov    rbx,rsi
    0x27a80ff: mov    r14,rdi
    0x27a8102: mov    esi,0x1
    0x27a8107: mov    edx,0x1
    0x27a810c: call   1e99120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x27a8111: add    rax,r15
    0x27a8114: test   bl,0x1
    0x27a8117: je     27a8121
    0x27a8119: mov    rcx,QWORD PTR [rax]
    0x27a811c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a8121: lea    r15,[rsp+0x8]
    0x27a8126: mov    rdi,r15
    0x27a8129: mov    rsi,rax
    0x27a812c: call   rbx
    0x27a812e: mov    rdi,r14
    0x27a8131: mov    rsi,r15
    0x27a8134: call   1e80160 <void GameCore::Lua::Args::pushValue<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >)@plt>
    0x27a8139: lea    rdi,[rsp+0x8]
    0x27a813e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27a8143: mov    eax,0x1
    0x27a8148: add    rsp,0x20
    0x27a814c: pop    rbx
    0x27a814d: pop    r14
    0x27a814f: pop    r15
    0x27a8151: ret
    0x27a8152: mov    rbx,rax
    0x27a8155: lea    rdi,[rsp+0x8]
    0x27a815a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27a815f: mov    rdi,rbx
    0x27a8162: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a80f0";
}
// XP2 pending 0x27a8000
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int, GameCore::ProjectTypes>(lua_State * L, int (GameCore::Cache::Player::Stats::* func)(GameCore::ProjectTypes) const) {
    /* XP2 assembly
    0x27a8000: push   rbp
    0x27a8001: push   r15
    0x27a8003: push   r14
    0x27a8005: push   r12
    0x27a8007: push   rbx
    0x27a8008: mov    r12,rdx
    0x27a800b: mov    rbx,rsi
    0x27a800e: mov    r14,rdi
    0x27a8011: call   1e3e9f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetStartingArgIndex()@plt>
    0x27a8016: mov    r15d,eax
    0x27a8019: mov    esi,0x1
    0x27a801e: mov    edx,0x1
    0x27a8023: mov    rdi,r14
    0x27a8026: call   1e99120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x27a802b: mov    rbp,rax
    0x27a802e: add    rbp,r12
    0x27a8031: test   bl,0x1
    0x27a8034: je     27a803f
    0x27a8036: mov    rax,QWORD PTR [rbp+0x0]
    0x27a803a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a803f: mov    rdi,r14
    0x27a8042: mov    esi,r15d
    0x27a8045: call   1ebc880 <GameCore::ProjectTypes GameCore::Lua::Args::toValue<GameCore::ProjectTypes>(lua_State*, int)@plt>
    0x27a804a: mov    rdi,rbp
    0x27a804d: mov    esi,eax
    0x27a804f: call   rbx
    0x27a8051: mov    rdi,r14
    0x27a8054: mov    esi,eax
    0x27a8056: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a805b: mov    eax,0x1
    0x27a8060: pop    rbx
    0x27a8061: pop    r12
    0x27a8063: pop    r14
    0x27a8065: pop    r15
    0x27a8067: pop    rbp
    0x27a8068: ret
    */
    throw "TODO: reconstruct 0x27a8000";
}
// XP2 pending 0x27a8170
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Cache::Player::Stats::* func)(GameCore::BuildingTypes) const) {
    /* XP2 assembly
    0x27a8170: push   rbp
    0x27a8171: push   r15
    0x27a8173: push   r14
    0x27a8175: push   r12
    0x27a8177: push   rbx
    0x27a8178: mov    r12,rdx
    0x27a817b: mov    rbx,rsi
    0x27a817e: mov    r14,rdi
    0x27a8181: call   1e3e9f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetStartingArgIndex()@plt>
    0x27a8186: mov    r15d,eax
    0x27a8189: mov    esi,0x1
    0x27a818e: mov    edx,0x1
    0x27a8193: mov    rdi,r14
    0x27a8196: call   1e99120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x27a819b: mov    rbp,rax
    0x27a819e: add    rbp,r12
    0x27a81a1: test   bl,0x1
    0x27a81a4: je     27a81af
    0x27a81a6: mov    rax,QWORD PTR [rbp+0x0]
    0x27a81aa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a81af: mov    rdi,r14
    0x27a81b2: mov    esi,r15d
    0x27a81b5: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x27a81ba: mov    rdi,rbp
    0x27a81bd: mov    esi,eax
    0x27a81bf: call   rbx
    0x27a81c1: mov    rdi,r14
    0x27a81c4: mov    esi,eax
    0x27a81c6: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a81cb: mov    eax,0x1
    0x27a81d0: pop    rbx
    0x27a81d1: pop    r12
    0x27a81d3: pop    r14
    0x27a81d5: pop    r15
    0x27a81d7: pop    rbp
    0x27a81d8: ret
    */
    throw "TODO: reconstruct 0x27a8170";
}
// XP2 pending 0x28142c0
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Stats::* func)(GameCore::PlayerTypes) const) {
    /* XP2 assembly
    0x28142c0: push   rbp
    0x28142c1: push   r15
    0x28142c3: push   r14
    0x28142c5: push   r12
    0x28142c7: push   rbx
    0x28142c8: mov    r12,rdx
    0x28142cb: mov    rbx,rsi
    0x28142ce: mov    r14,rdi
    0x28142d1: call   1e3e9f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetStartingArgIndex()@plt>
    0x28142d6: mov    r15d,eax
    0x28142d9: mov    esi,0x1
    0x28142de: mov    edx,0x1
    0x28142e3: mov    rdi,r14
    0x28142e6: call   1e99120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x28142eb: mov    rbp,rax
    0x28142ee: add    rbp,r12
    0x28142f1: test   bl,0x1
    0x28142f4: je     28142ff
    0x28142f6: mov    rax,QWORD PTR [rbp+0x0]
    0x28142fa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x28142ff: mov    rdi,r14
    0x2814302: mov    esi,r15d
    0x2814305: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x281430a: mov    rdi,rbp
    0x281430d: mov    esi,eax
    0x281430f: call   rbx
    0x2814311: movzx  esi,al
    0x2814314: mov    rdi,r14
    0x2814317: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x281431c: mov    eax,0x1
    0x2814321: pop    rbx
    0x2814322: pop    r12
    0x2814324: pop    r14
    0x2814326: pop    r15
    0x2814328: pop    rbp
    0x2814329: ret
    */
    throw "TODO: reconstruct 0x28142c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>
// XP2 pending 0x27a8b80
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Techs::* func)() const) {
    /* XP2 assembly
    0x27a8b80: push   r15
    0x27a8b82: push   r14
    0x27a8b84: push   rbx
    0x27a8b85: sub    rsp,0x10
    0x27a8b89: mov    r15,rdx
    0x27a8b8c: mov    rbx,rsi
    0x27a8b8f: mov    r14,rdi
    0x27a8b92: mov    esi,0x1
    0x27a8b97: mov    edx,0x1
    0x27a8b9c: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a8ba1: add    rax,r15
    0x27a8ba4: test   bl,0x1
    0x27a8ba7: je     27a8bb1
    0x27a8ba9: mov    rcx,QWORD PTR [rax]
    0x27a8bac: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a8bb1: lea    r15,[rsp+0x8]
    0x27a8bb6: mov    rdi,r15
    0x27a8bb9: mov    rsi,rax
    0x27a8bbc: call   rbx
    0x27a8bbe: mov    rdi,r14
    0x27a8bc1: mov    rsi,r15
    0x27a8bc4: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27a8bc9: mov    eax,0x1
    0x27a8bce: add    rsp,0x10
    0x27a8bd2: pop    rbx
    0x27a8bd3: pop    r14
    0x27a8bd5: pop    r15
    0x27a8bd7: ret
    */
    throw "TODO: reconstruct 0x27a8b80";
}
// XP2 pending 0x27a8c00
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Techs::* func)() const) {
    /* XP2 assembly
    0x27a8c00: push   r15
    0x27a8c02: push   r14
    0x27a8c04: push   rbx
    0x27a8c05: sub    rsp,0x20
    0x27a8c09: mov    r15,rdx
    0x27a8c0c: mov    rbx,rsi
    0x27a8c0f: mov    r14,rdi
    0x27a8c12: mov    esi,0x1
    0x27a8c17: mov    edx,0x1
    0x27a8c1c: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a8c21: add    rax,r15
    0x27a8c24: test   bl,0x1
    0x27a8c27: je     27a8c31
    0x27a8c29: mov    rcx,QWORD PTR [rax]
    0x27a8c2c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a8c31: lea    r15,[rsp+0x8]
    0x27a8c36: mov    rdi,r15
    0x27a8c39: mov    rsi,rax
    0x27a8c3c: call   rbx
    0x27a8c3e: mov    rdi,r14
    0x27a8c41: mov    rsi,r15
    0x27a8c44: call   1e80160 <void GameCore::Lua::Args::pushValue<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >)@plt>
    0x27a8c49: lea    rdi,[rsp+0x8]
    0x27a8c4e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27a8c53: mov    eax,0x1
    0x27a8c58: add    rsp,0x20
    0x27a8c5c: pop    rbx
    0x27a8c5d: pop    r14
    0x27a8c5f: pop    r15
    0x27a8c61: ret
    0x27a8c62: mov    rbx,rax
    0x27a8c65: lea    rdi,[rsp+0x8]
    0x27a8c6a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27a8c6f: mov    rdi,rbx
    0x27a8c72: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a8c00";
}
// XP2 pending 0x27a8d00
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<GameCore::TechTypes>(lua_State * L, GameCore::TechTypes (GameCore::Cache::Player::Techs::* func)() const) {
    /* XP2 assembly
    0x27a8d00: push   r15
    0x27a8d02: push   r14
    0x27a8d04: push   rbx
    0x27a8d05: mov    r15,rdx
    0x27a8d08: mov    rbx,rsi
    0x27a8d0b: mov    r14,rdi
    0x27a8d0e: mov    esi,0x1
    0x27a8d13: mov    edx,0x1
    0x27a8d18: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a8d1d: add    rax,r15
    0x27a8d20: test   bl,0x1
    0x27a8d23: je     27a8d2d
    0x27a8d25: mov    rcx,QWORD PTR [rax]
    0x27a8d28: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a8d2d: mov    rdi,rax
    0x27a8d30: call   rbx
    0x27a8d32: mov    rdi,r14
    0x27a8d35: mov    esi,eax
    0x27a8d37: call   1e2dc70 <void GameCore::Lua::Args::pushValue<GameCore::TechTypes>(lua_State*, GameCore::TechTypes)@plt>
    0x27a8d3c: mov    eax,0x1
    0x27a8d41: pop    rbx
    0x27a8d42: pop    r14
    0x27a8d44: pop    r15
    0x27a8d46: ret
    */
    throw "TODO: reconstruct 0x27a8d00";
}
// XP2 pending 0x27a8c80
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State * L, bool (GameCore::Cache::Player::Techs::* func)(GameCore::TechTypes) const) {
    /* XP2 assembly
    0x27a8c80: push   rbp
    0x27a8c81: push   r15
    0x27a8c83: push   r14
    0x27a8c85: push   r12
    0x27a8c87: push   rbx
    0x27a8c88: mov    r12,rdx
    0x27a8c8b: mov    rbx,rsi
    0x27a8c8e: mov    r14,rdi
    0x27a8c91: call   1f9f190 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetStartingArgIndex()@plt>
    0x27a8c96: mov    r15d,eax
    0x27a8c99: mov    esi,0x1
    0x27a8c9e: mov    edx,0x1
    0x27a8ca3: mov    rdi,r14
    0x27a8ca6: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a8cab: mov    rbp,rax
    0x27a8cae: add    rbp,r12
    0x27a8cb1: test   bl,0x1
    0x27a8cb4: je     27a8cbf
    0x27a8cb6: mov    rax,QWORD PTR [rbp+0x0]
    0x27a8cba: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a8cbf: mov    rdi,r14
    0x27a8cc2: mov    esi,r15d
    0x27a8cc5: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x27a8cca: mov    rdi,rbp
    0x27a8ccd: mov    esi,eax
    0x27a8ccf: call   rbx
    0x27a8cd1: movzx  esi,al
    0x27a8cd4: mov    rdi,r14
    0x27a8cd7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a8cdc: mov    eax,0x1
    0x27a8ce1: pop    rbx
    0x27a8ce2: pop    r12
    0x27a8ce4: pop    r14
    0x27a8ce6: pop    r15
    0x27a8ce8: pop    rbp
    0x27a8ce9: ret
    */
    throw "TODO: reconstruct 0x27a8c80";
}
// XP2 pending 0x27a8d60
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<int, GameCore::TechTypes>(lua_State * L, int (GameCore::Cache::Player::Techs::* func)(GameCore::TechTypes) const) {
    /* XP2 assembly
    0x27a8d60: push   rbp
    0x27a8d61: push   r15
    0x27a8d63: push   r14
    0x27a8d65: push   r12
    0x27a8d67: push   rbx
    0x27a8d68: mov    r12,rdx
    0x27a8d6b: mov    rbx,rsi
    0x27a8d6e: mov    r14,rdi
    0x27a8d71: call   1f9f190 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetStartingArgIndex()@plt>
    0x27a8d76: mov    r15d,eax
    0x27a8d79: mov    esi,0x1
    0x27a8d7e: mov    edx,0x1
    0x27a8d83: mov    rdi,r14
    0x27a8d86: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a8d8b: mov    rbp,rax
    0x27a8d8e: add    rbp,r12
    0x27a8d91: test   bl,0x1
    0x27a8d94: je     27a8d9f
    0x27a8d96: mov    rax,QWORD PTR [rbp+0x0]
    0x27a8d9a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a8d9f: mov    rdi,r14
    0x27a8da2: mov    esi,r15d
    0x27a8da5: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x27a8daa: mov    rdi,rbp
    0x27a8dad: mov    esi,eax
    0x27a8daf: call   rbx
    0x27a8db1: mov    rdi,r14
    0x27a8db4: mov    esi,eax
    0x27a8db6: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a8dbb: mov    eax,0x1
    0x27a8dc0: pop    rbx
    0x27a8dc1: pop    r12
    0x27a8dc3: pop    r14
    0x27a8dc5: pop    r15
    0x27a8dc7: pop    rbp
    0x27a8dc8: ret
    */
    throw "TODO: reconstruct 0x27a8d60";
}
// XP2 pending 0x27a8dd0
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::BasicLuaMethod<FixedPointT<8>, GameCore::TechTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Techs::* func)(GameCore::TechTypes) const) {
    /* XP2 assembly
    0x27a8dd0: push   rbp
    0x27a8dd1: push   r15
    0x27a8dd3: push   r14
    0x27a8dd5: push   r12
    0x27a8dd7: push   rbx
    0x27a8dd8: sub    rsp,0x10
    0x27a8ddc: mov    r12,rdx
    0x27a8ddf: mov    rbx,rsi
    0x27a8de2: mov    r14,rdi
    0x27a8de5: call   1f9f190 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetStartingArgIndex()@plt>
    0x27a8dea: mov    r15d,eax
    0x27a8ded: mov    esi,0x1
    0x27a8df2: mov    edx,0x1
    0x27a8df7: mov    rdi,r14
    0x27a8dfa: call   1e5b5d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27a8dff: mov    rbp,rax
    0x27a8e02: add    rbp,r12
    0x27a8e05: test   bl,0x1
    0x27a8e08: je     27a8e13
    0x27a8e0a: mov    rax,QWORD PTR [rbp+0x0]
    0x27a8e0e: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a8e13: mov    rdi,r14
    0x27a8e16: mov    esi,r15d
    0x27a8e19: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x27a8e1e: lea    r15,[rsp+0x8]
    0x27a8e23: mov    rdi,r15
    0x27a8e26: mov    rsi,rbp
    0x27a8e29: mov    edx,eax
    0x27a8e2b: call   rbx
    0x27a8e2d: mov    rdi,r14
    0x27a8e30: mov    rsi,r15
    0x27a8e33: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27a8e38: mov    eax,0x1
    0x27a8e3d: add    rsp,0x10
    0x27a8e41: pop    rbx
    0x27a8e42: pop    r12
    0x27a8e44: pop    r14
    0x27a8e46: pop    r15
    0x27a8e48: pop    rbp
    0x27a8e49: ret
    */
    throw "TODO: reconstruct 0x27a8dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>
// XP2 pending 0x27a97b0
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Treasury::* func)() const) {
    /* XP2 assembly
    0x27a97b0: push   r15
    0x27a97b2: push   r14
    0x27a97b4: push   rbx
    0x27a97b5: sub    rsp,0x10
    0x27a97b9: mov    r15,rdx
    0x27a97bc: mov    rbx,rsi
    0x27a97bf: mov    r14,rdi
    0x27a97c2: mov    esi,0x1
    0x27a97c7: mov    edx,0x1
    0x27a97cc: call   1e7c340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::GetInstance(lua_State*, int, bool)@plt>
    0x27a97d1: add    rax,r15
    0x27a97d4: test   bl,0x1
    0x27a97d7: je     27a97e1
    0x27a97d9: mov    rcx,QWORD PTR [rax]
    0x27a97dc: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a97e1: lea    r15,[rsp+0x8]
    0x27a97e6: mov    rdi,r15
    0x27a97e9: mov    rsi,rax
    0x27a97ec: call   rbx
    0x27a97ee: mov    rdi,r14
    0x27a97f1: mov    rsi,r15
    0x27a97f4: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27a97f9: mov    eax,0x1
    0x27a97fe: add    rsp,0x10
    0x27a9802: pop    rbx
    0x27a9803: pop    r14
    0x27a9805: pop    r15
    0x27a9807: ret
    */
    throw "TODO: reconstruct 0x27a97b0";
}
// XP2 pending 0x27a9810
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Treasury::* func)() const) {
    /* XP2 assembly
    0x27a9810: push   r15
    0x27a9812: push   r14
    0x27a9814: push   rbx
    0x27a9815: sub    rsp,0x20
    0x27a9819: mov    r15,rdx
    0x27a981c: mov    rbx,rsi
    0x27a981f: mov    r14,rdi
    0x27a9822: mov    esi,0x1
    0x27a9827: mov    edx,0x1
    0x27a982c: call   1e7c340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9831: add    rax,r15
    0x27a9834: test   bl,0x1
    0x27a9837: je     27a9841
    0x27a9839: mov    rcx,QWORD PTR [rax]
    0x27a983c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a9841: lea    r15,[rsp+0x8]
    0x27a9846: mov    rdi,r15
    0x27a9849: mov    rsi,rax
    0x27a984c: call   rbx
    0x27a984e: mov    rdi,r14
    0x27a9851: mov    rsi,r15
    0x27a9854: call   1e80160 <void GameCore::Lua::Args::pushValue<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >)@plt>
    0x27a9859: lea    rdi,[rsp+0x8]
    0x27a985e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27a9863: mov    eax,0x1
    0x27a9868: add    rsp,0x20
    0x27a986c: pop    rbx
    0x27a986d: pop    r14
    0x27a986f: pop    r15
    0x27a9871: ret
    0x27a9872: mov    rbx,rax
    0x27a9875: lea    rdi,[rsp+0x8]
    0x27a987a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27a987f: mov    rdi,rbx
    0x27a9882: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a9810";
}
// XP2 pending 0x27a9890
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Treasury::* func)() const) {
    /* XP2 assembly
    0x27a9890: push   r15
    0x27a9892: push   r14
    0x27a9894: push   rbx
    0x27a9895: mov    r15,rdx
    0x27a9898: mov    rbx,rsi
    0x27a989b: mov    r14,rdi
    0x27a989e: mov    esi,0x1
    0x27a98a3: mov    edx,0x1
    0x27a98a8: call   1e7c340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::GetInstance(lua_State*, int, bool)@plt>
    0x27a98ad: add    rax,r15
    0x27a98b0: test   bl,0x1
    0x27a98b3: je     27a98bd
    0x27a98b5: mov    rcx,QWORD PTR [rax]
    0x27a98b8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a98bd: mov    rdi,rax
    0x27a98c0: call   rbx
    0x27a98c2: mov    rdi,r14
    0x27a98c5: mov    esi,eax
    0x27a98c7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a98cc: mov    eax,0x1
    0x27a98d1: pop    rbx
    0x27a98d2: pop    r14
    0x27a98d4: pop    r15
    0x27a98d6: ret
    */
    throw "TODO: reconstruct 0x27a9890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>
// XP2 pending 0x27ab280
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes>(lua_State * L, bool (GameCore::Cache::Quests::Manager::* func)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const) {
    /* XP2 assembly
    0x27ab280: push   rbp
    0x27ab281: push   r15
    0x27ab283: push   r14
    0x27ab285: push   r13
    0x27ab287: push   r12
    0x27ab289: push   rbx
    0x27ab28a: push   rax
    0x27ab28b: mov    r13,rdx
    0x27ab28e: mov    r14,rsi
    0x27ab291: mov    r15,rdi
    0x27ab294: call   1f08500 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::GetStartingArgIndex()@plt>
    0x27ab299: mov    ebx,eax
    0x27ab29b: mov    esi,0x1
    0x27ab2a0: mov    edx,0x1
    0x27ab2a5: mov    rdi,r15
    0x27ab2a8: call   1eace10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ab2ad: mov    r12,rax
    0x27ab2b0: add    r12,r13
    0x27ab2b3: test   r14b,0x1
    0x27ab2b7: je     27ab2c2
    0x27ab2b9: mov    rax,QWORD PTR [r12]
    0x27ab2bd: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27ab2c2: mov    rdi,r15
    0x27ab2c5: mov    esi,ebx
    0x27ab2c7: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27ab2cc: mov    r13d,eax
    0x27ab2cf: lea    esi,[rbx+0x1]
    0x27ab2d2: mov    rdi,r15
    0x27ab2d5: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27ab2da: mov    ebp,eax
    0x27ab2dc: add    ebx,0x2
    0x27ab2df: mov    rdi,r15
    0x27ab2e2: mov    esi,ebx
    0x27ab2e4: call   1f1d9c0 <GameCore::QuestTypes GameCore::Lua::Args::toValue<GameCore::QuestTypes>(lua_State*, int)@plt>
    0x27ab2e9: mov    rdi,r12
    0x27ab2ec: mov    esi,r13d
    0x27ab2ef: mov    edx,ebp
    0x27ab2f1: mov    ecx,eax
    0x27ab2f3: call   r14
    0x27ab2f6: movzx  esi,al
    0x27ab2f9: mov    rdi,r15
    0x27ab2fc: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27ab301: mov    eax,0x1
    0x27ab306: add    rsp,0x8
    0x27ab30a: pop    rbx
    0x27ab30b: pop    r12
    0x27ab30d: pop    r13
    0x27ab30f: pop    r14
    0x27ab311: pop    r15
    0x27ab313: pop    rbp
    0x27ab314: ret
    */
    throw "TODO: reconstruct 0x27ab280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>
// XP2 pending 0x27acc00
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::YieldTypes) const) {
    /* XP2 assembly
    0x27acc00: push   rbp
    0x27acc01: push   r15
    0x27acc03: push   r14
    0x27acc05: push   r13
    0x27acc07: push   r12
    0x27acc09: push   rbx
    0x27acc0a: push   rax
    0x27acc0b: mov    r13,rdx
    0x27acc0e: mov    r14,rsi
    0x27acc11: mov    r15,rdi
    0x27acc14: call   1e1f300 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetStartingArgIndex()@plt>
    0x27acc19: mov    ebx,eax
    0x27acc1b: mov    esi,0x1
    0x27acc20: mov    edx,0x1
    0x27acc25: mov    rdi,r15
    0x27acc28: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27acc2d: mov    r12,rax
    0x27acc30: add    r12,r13
    0x27acc33: test   r14b,0x1
    0x27acc37: je     27acc42
    0x27acc39: mov    rax,QWORD PTR [r12]
    0x27acc3d: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27acc42: mov    rdi,r15
    0x27acc45: mov    esi,ebx
    0x27acc47: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27acc4c: mov    r13d,eax
    0x27acc4f: lea    esi,[rbx+0x1]
    0x27acc52: mov    rdi,r15
    0x27acc55: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x27acc5a: mov    ebp,eax
    0x27acc5c: add    ebx,0x2
    0x27acc5f: mov    rdi,r15
    0x27acc62: mov    esi,ebx
    0x27acc64: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x27acc69: mov    rbx,rsp
    0x27acc6c: mov    rdi,rbx
    0x27acc6f: mov    rsi,r12
    0x27acc72: mov    edx,r13d
    0x27acc75: mov    ecx,ebp
    0x27acc77: mov    r8d,eax
    0x27acc7a: call   r14
    0x27acc7d: mov    rdi,r15
    0x27acc80: mov    rsi,rbx
    0x27acc83: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27acc88: mov    eax,0x1
    0x27acc8d: add    rsp,0x8
    0x27acc91: pop    rbx
    0x27acc92: pop    r12
    0x27acc94: pop    r13
    0x27acc96: pop    r14
    0x27acc98: pop    r15
    0x27acc9a: pop    rbp
    0x27acc9b: ret
    */
    throw "TODO: reconstruct 0x27acc00";
}
// XP2 pending 0x27ac8b0
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes>(lua_State * L, bool (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes) const) {
    /* XP2 assembly
    0x27ac8b0: push   rbp
    0x27ac8b1: push   r15
    0x27ac8b3: push   r14
    0x27ac8b5: push   r13
    0x27ac8b7: push   r12
    0x27ac8b9: push   rbx
    0x27ac8ba: push   rax
    0x27ac8bb: mov    rbp,rdx
    0x27ac8be: mov    r14,rsi
    0x27ac8c1: mov    r15,rdi
    0x27ac8c4: call   1e1f300 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetStartingArgIndex()@plt>
    0x27ac8c9: mov    ebx,eax
    0x27ac8cb: mov    esi,0x1
    0x27ac8d0: mov    edx,0x1
    0x27ac8d5: mov    rdi,r15
    0x27ac8d8: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ac8dd: mov    r12,rax
    0x27ac8e0: add    r12,rbp
    0x27ac8e3: test   r14b,0x1
    0x27ac8e7: je     27ac8f2
    0x27ac8e9: mov    rax,QWORD PTR [r12]
    0x27ac8ed: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27ac8f2: mov    rdi,r15
    0x27ac8f5: mov    esi,ebx
    0x27ac8f7: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27ac8fc: mov    DWORD PTR [rsp+0x4],eax
    0x27ac900: lea    esi,[rbx+0x1]
    0x27ac903: mov    rdi,r15
    0x27ac906: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x27ac90b: mov    DWORD PTR [rsp],eax
    0x27ac90e: lea    esi,[rbx+0x2]
    0x27ac911: mov    rdi,r15
    0x27ac914: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27ac919: mov    r13d,eax
    0x27ac91c: lea    esi,[rbx+0x3]
    0x27ac91f: mov    rdi,r15
    0x27ac922: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x27ac927: mov    ebp,eax
    0x27ac929: add    ebx,0x4
    0x27ac92c: mov    rdi,r15
    0x27ac92f: mov    esi,ebx
    0x27ac931: call   1e95830 <GameCore::ResourceTypes GameCore::Lua::Args::toValue<GameCore::ResourceTypes>(lua_State*, int)@plt>
    0x27ac936: mov    rdi,r12
    0x27ac939: mov    esi,DWORD PTR [rsp+0x4]
    0x27ac93d: mov    edx,DWORD PTR [rsp]
    0x27ac940: mov    ecx,r13d
    0x27ac943: mov    r8d,ebp
    0x27ac946: mov    r9d,eax
    0x27ac949: call   r14
    0x27ac94c: movzx  esi,al
    0x27ac94f: mov    rdi,r15
    0x27ac952: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27ac957: mov    eax,0x1
    0x27ac95c: add    rsp,0x8
    0x27ac960: pop    rbx
    0x27ac961: pop    r12
    0x27ac963: pop    r13
    0x27ac965: pop    r14
    0x27ac967: pop    r15
    0x27ac969: pop    rbp
    0x27ac96a: ret
    */
    throw "TODO: reconstruct 0x27ac8b0";
}
// XP2 pending 0x27ac980
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const) {
    /* XP2 assembly
    0x27ac980: push   rbp
    0x27ac981: push   r15
    0x27ac983: push   r14
    0x27ac985: push   r13
    0x27ac987: push   r12
    0x27ac989: push   rbx
    0x27ac98a: sub    rsp,0x18
    0x27ac98e: mov    rbp,rdx
    0x27ac991: mov    r14,rsi
    0x27ac994: mov    r12,rdi
    0x27ac997: call   1e1f300 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetStartingArgIndex()@plt>
    0x27ac99c: mov    ebx,eax
    0x27ac99e: mov    esi,0x1
    0x27ac9a3: mov    edx,0x1
    0x27ac9a8: mov    rdi,r12
    0x27ac9ab: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27ac9b0: mov    r15,rax
    0x27ac9b3: add    r15,rbp
    0x27ac9b6: test   r14b,0x1
    0x27ac9ba: je     27ac9c4
    0x27ac9bc: mov    rax,QWORD PTR [r15]
    0x27ac9bf: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27ac9c4: mov    rdi,r12
    0x27ac9c7: mov    esi,ebx
    0x27ac9c9: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27ac9ce: mov    DWORD PTR [rsp+0xc],eax
    0x27ac9d2: lea    esi,[rbx+0x1]
    0x27ac9d5: mov    rdi,r12
    0x27ac9d8: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x27ac9dd: mov    DWORD PTR [rsp+0x8],eax
    0x27ac9e1: lea    esi,[rbx+0x2]
    0x27ac9e4: mov    rdi,r12
    0x27ac9e7: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27ac9ec: mov    r13d,eax
    0x27ac9ef: lea    esi,[rbx+0x3]
    0x27ac9f2: mov    rdi,r12
    0x27ac9f5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x27ac9fa: mov    ebp,eax
    0x27ac9fc: add    ebx,0x4
    0x27ac9ff: mov    rdi,r12
    0x27aca02: mov    esi,ebx
    0x27aca04: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x27aca09: mov    DWORD PTR [rsp],eax
    0x27aca0c: lea    rbx,[rsp+0x10]
    0x27aca11: mov    rdi,rbx
    0x27aca14: mov    rsi,r15
    0x27aca17: mov    edx,DWORD PTR [rsp+0xc]
    0x27aca1b: mov    ecx,DWORD PTR [rsp+0x8]
    0x27aca1f: mov    r8d,r13d
    0x27aca22: mov    r9d,ebp
    0x27aca25: call   r14
    0x27aca28: mov    rdi,r12
    0x27aca2b: mov    rsi,rbx
    0x27aca2e: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27aca33: mov    eax,0x1
    0x27aca38: add    rsp,0x18
    0x27aca3c: pop    rbx
    0x27aca3d: pop    r12
    0x27aca3f: pop    r13
    0x27aca41: pop    r14
    0x27aca43: pop    r15
    0x27aca45: pop    rbp
    0x27aca46: ret
    */
    throw "TODO: reconstruct 0x27ac980";
}
// XP2 pending 0x27acb30
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const) {
    /* XP2 assembly
    0x27acb30: push   rbp
    0x27acb31: push   r15
    0x27acb33: push   r14
    0x27acb35: push   r13
    0x27acb37: push   r12
    0x27acb39: push   rbx
    0x27acb3a: sub    rsp,0x18
    0x27acb3e: mov    rbp,rdx
    0x27acb41: mov    r14,rsi
    0x27acb44: mov    r12,rdi
    0x27acb47: call   1e1f300 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetStartingArgIndex()@plt>
    0x27acb4c: mov    ebx,eax
    0x27acb4e: mov    esi,0x1
    0x27acb53: mov    edx,0x1
    0x27acb58: mov    rdi,r12
    0x27acb5b: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27acb60: mov    r15,rax
    0x27acb63: add    r15,rbp
    0x27acb66: test   r14b,0x1
    0x27acb6a: je     27acb74
    0x27acb6c: mov    rax,QWORD PTR [r15]
    0x27acb6f: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27acb74: mov    rdi,r12
    0x27acb77: mov    esi,ebx
    0x27acb79: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27acb7e: mov    DWORD PTR [rsp+0xc],eax
    0x27acb82: lea    esi,[rbx+0x1]
    0x27acb85: mov    rdi,r12
    0x27acb88: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x27acb8d: mov    DWORD PTR [rsp+0x8],eax
    0x27acb91: lea    esi,[rbx+0x2]
    0x27acb94: mov    rdi,r12
    0x27acb97: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27acb9c: mov    r13d,eax
    0x27acb9f: lea    esi,[rbx+0x3]
    0x27acba2: mov    rdi,r12
    0x27acba5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x27acbaa: mov    ebp,eax
    0x27acbac: add    ebx,0x4
    0x27acbaf: mov    rdi,r12
    0x27acbb2: mov    esi,ebx
    0x27acbb4: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x27acbb9: mov    DWORD PTR [rsp],eax
    0x27acbbc: lea    rbx,[rsp+0x10]
    0x27acbc1: mov    rdi,rbx
    0x27acbc4: mov    rsi,r15
    0x27acbc7: mov    edx,DWORD PTR [rsp+0xc]
    0x27acbcb: mov    ecx,DWORD PTR [rsp+0x8]
    0x27acbcf: mov    r8d,r13d
    0x27acbd2: mov    r9d,ebp
    0x27acbd5: call   r14
    0x27acbd8: mov    rdi,r12
    0x27acbdb: mov    rsi,rbx
    0x27acbde: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27acbe3: mov    eax,0x1
    0x27acbe8: add    rsp,0x18
    0x27acbec: pop    rbx
    0x27acbed: pop    r12
    0x27acbef: pop    r13
    0x27acbf1: pop    r14
    0x27acbf3: pop    r15
    0x27acbf5: pop    rbp
    0x27acbf6: ret
    */
    throw "TODO: reconstruct 0x27acb30";
}
// XP2 pending 0x27aca50
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const) {
    /* XP2 assembly
    0x27aca50: push   rbp
    0x27aca51: push   r15
    0x27aca53: push   r14
    0x27aca55: push   r13
    0x27aca57: push   r12
    0x27aca59: push   rbx
    0x27aca5a: sub    rsp,0x18
    0x27aca5e: mov    r14,rdx
    0x27aca61: mov    rbp,rsi
    0x27aca64: mov    r15,rdi
    0x27aca67: call   1e1f300 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetStartingArgIndex()@plt>
    0x27aca6c: mov    ebx,eax
    0x27aca6e: mov    esi,0x1
    0x27aca73: mov    edx,0x1
    0x27aca78: mov    rdi,r15
    0x27aca7b: call   1f568d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27aca80: mov    r12,rax
    0x27aca83: add    r12,r14
    0x27aca86: test   bpl,0x1
    0x27aca8a: je     27aca95
    0x27aca8c: mov    rax,QWORD PTR [r12]
    0x27aca90: mov    rbp,QWORD PTR [rax+rbp*1-0x1]
    0x27aca95: mov    QWORD PTR [rsp+0x8],rbp
    0x27aca9a: mov    rdi,r15
    0x27aca9d: mov    esi,ebx
    0x27aca9f: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27acaa4: mov    DWORD PTR [rsp+0x4],eax
    0x27acaa8: lea    esi,[rbx+0x1]
    0x27acaab: mov    rdi,r15
    0x27acaae: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x27acab3: mov    DWORD PTR [rsp],eax
    0x27acab6: lea    esi,[rbx+0x2]
    0x27acab9: mov    rdi,r15
    0x27acabc: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27acac1: mov    r13d,eax
    0x27acac4: lea    esi,[rbx+0x3]
    0x27acac7: mov    rdi,r15
    0x27acaca: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x27acacf: mov    ebp,eax
    0x27acad1: lea    esi,[rbx+0x4]
    0x27acad4: mov    rdi,r15
    0x27acad7: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x27acadc: mov    r14d,eax
    0x27acadf: add    ebx,0x5
    0x27acae2: mov    rdi,r15
    0x27acae5: mov    esi,ebx
    0x27acae7: call   1e95830 <GameCore::ResourceTypes GameCore::Lua::Args::toValue<GameCore::ResourceTypes>(lua_State*, int)@plt>
    0x27acaec: lea    rbx,[rsp+0x10]
    0x27acaf1: mov    rdi,rbx
    0x27acaf4: mov    rsi,r12
    0x27acaf7: mov    edx,DWORD PTR [rsp+0x4]
    0x27acafb: mov    ecx,DWORD PTR [rsp]
    0x27acafe: mov    r8d,r13d
    0x27acb01: mov    r9d,ebp
    0x27acb04: push   rax
    0x27acb05: push   r14
    0x27acb07: call   QWORD PTR [rsp+0x18]
    0x27acb0b: add    rsp,0x10
    0x27acb0f: mov    rdi,r15
    0x27acb12: mov    rsi,rbx
    0x27acb15: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27acb1a: mov    eax,0x1
    0x27acb1f: add    rsp,0x18
    0x27acb23: pop    rbx
    0x27acb24: pop    r12
    0x27acb26: pop    r13
    0x27acb28: pop    r14
    0x27acb2a: pop    r15
    0x27acb2c: pop    rbp
    0x27acb2d: ret
    */
    throw "TODO: reconstruct 0x27aca50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>
// XP2 pending 0x27b4850
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Unit::RockBand::* func)() const) {
    /* XP2 assembly
    0x27b4850: push   r15
    0x27b4852: push   r14
    0x27b4854: push   rbx
    0x27b4855: mov    r15,rdx
    0x27b4858: mov    rbx,rsi
    0x27b485b: mov    r14,rdi
    0x27b485e: mov    esi,0x1
    0x27b4863: mov    edx,0x1
    0x27b4868: call   1e914d0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::GetInstance(lua_State*, int, bool)@plt>
    0x27b486d: add    rax,r15
    0x27b4870: test   bl,0x1
    0x27b4873: je     27b487d
    0x27b4875: mov    rcx,QWORD PTR [rax]
    0x27b4878: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27b487d: mov    rdi,rax
    0x27b4880: call   rbx
    0x27b4882: mov    rdi,r14
    0x27b4885: mov    esi,eax
    0x27b4887: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27b488c: mov    eax,0x1
    0x27b4891: pop    rbx
    0x27b4892: pop    r14
    0x27b4894: pop    r15
    0x27b4896: ret
    */
    throw "TODO: reconstruct 0x27b4850";
}
// XP2 pending 0x27b48a0
int32 GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Unit::RockBand::* func)() const) {
    /* XP2 assembly
    0x27b48a0: push   r15
    0x27b48a2: push   r14
    0x27b48a4: push   rbx
    0x27b48a5: mov    r15,rdx
    0x27b48a8: mov    rbx,rsi
    0x27b48ab: mov    r14,rdi
    0x27b48ae: mov    esi,0x1
    0x27b48b3: mov    edx,0x1
    0x27b48b8: call   1e914d0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::GetInstance(lua_State*, int, bool)@plt>
    0x27b48bd: add    rax,r15
    0x27b48c0: test   bl,0x1
    0x27b48c3: je     27b48cd
    0x27b48c5: mov    rcx,QWORD PTR [rax]
    0x27b48c8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27b48cd: mov    rdi,rax
    0x27b48d0: call   rbx
    0x27b48d2: movzx  esi,al
    0x27b48d5: mov    rdi,r14
    0x27b48d8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27b48dd: mov    eax,0x1
    0x27b48e2: pop    rbx
    0x27b48e3: pop    r14
    0x27b48e5: pop    r15
    0x27b48e7: ret
    */
    throw "TODO: reconstruct 0x27b48a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>
// XP2 pending 0x2c9ff70
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<bool>(lua_State * L, bool (GameCore::AI::Military::* func)() const) {
    /* XP2 assembly
    0x2c9ff70: push   r15
    0x2c9ff72: push   r14
    0x2c9ff74: push   rbx
    0x2c9ff75: mov    r15,rdx
    0x2c9ff78: mov    rbx,rsi
    0x2c9ff7b: mov    r14,rdi
    0x2c9ff7e: mov    esi,0x1
    0x2c9ff83: mov    edx,0x1
    0x2c9ff88: call   1e972f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9ff8d: add    rax,r15
    0x2c9ff90: test   bl,0x1
    0x2c9ff93: je     2c9ff9d
    0x2c9ff95: mov    rcx,QWORD PTR [rax]
    0x2c9ff98: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2c9ff9d: mov    rdi,rax
    0x2c9ffa0: call   rbx
    0x2c9ffa2: movzx  esi,al
    0x2c9ffa5: mov    rdi,r14
    0x2c9ffa8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2c9ffad: mov    eax,0x1
    0x2c9ffb2: pop    rbx
    0x2c9ffb3: pop    r14
    0x2c9ffb5: pop    r15
    0x2c9ffb7: ret
    */
    throw "TODO: reconstruct 0x2c9ff70";
}
// XP2 pending 0x2c9fc70
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<bool, GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS>(lua_State * L, bool (GameCore::AI::Military::* func)(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const) {
    /* XP2 assembly
    0x2c9fc70: push   rbp
    0x2c9fc71: push   r15
    0x2c9fc73: push   r14
    0x2c9fc75: push   r13
    0x2c9fc77: push   r12
    0x2c9fc79: push   rbx
    0x2c9fc7a: push   rax
    0x2c9fc7b: mov    r13,rdx
    0x2c9fc7e: mov    r14,rsi
    0x2c9fc81: mov    r15,rdi
    0x2c9fc84: call   1e89230 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetStartingArgIndex()@plt>
    0x2c9fc89: mov    ebx,eax
    0x2c9fc8b: mov    esi,0x1
    0x2c9fc90: mov    edx,0x1
    0x2c9fc95: mov    rdi,r15
    0x2c9fc98: call   1e972f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9fc9d: mov    r12,rax
    0x2c9fca0: add    r12,r13
    0x2c9fca3: test   r14b,0x1
    0x2c9fca7: je     2c9fcb2
    0x2c9fca9: mov    rax,QWORD PTR [r12]
    0x2c9fcad: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2c9fcb2: mov    rdi,r15
    0x2c9fcb5: mov    esi,ebx
    0x2c9fcb7: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2c9fcbc: mov    DWORD PTR [rsp+0x4],eax
    0x2c9fcc0: lea    esi,[rbx+0x1]
    0x2c9fcc3: mov    rdi,r15
    0x2c9fcc6: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2c9fccb: mov    r13d,eax
    0x2c9fcce: lea    esi,[rbx+0x2]
    0x2c9fcd1: mov    rdi,r15
    0x2c9fcd4: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2c9fcd9: mov    ebp,eax
    0x2c9fcdb: add    ebx,0x3
    0x2c9fcde: mov    rdi,r15
    0x2c9fce1: mov    esi,ebx
    0x2c9fce3: call   1f0c850 <GameCore::AI::Operation::OPERATION_POINTS GameCore::Lua::Args::toValue<GameCore::AI::Operation::OPERATION_POINTS>(lua_State*, int)@plt>
    0x2c9fce8: movzx  edx,r13b
    0x2c9fcec: mov    rdi,r12
    0x2c9fcef: mov    esi,DWORD PTR [rsp+0x4]
    0x2c9fcf3: mov    ecx,ebp
    0x2c9fcf5: mov    r8d,eax
    0x2c9fcf8: call   r14
    0x2c9fcfb: movzx  esi,al
    0x2c9fcfe: mov    rdi,r15
    0x2c9fd01: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2c9fd06: mov    eax,0x1
    0x2c9fd0b: add    rsp,0x8
    0x2c9fd0f: pop    rbx
    0x2c9fd10: pop    r12
    0x2c9fd12: pop    r13
    0x2c9fd14: pop    r14
    0x2c9fd16: pop    r15
    0x2c9fd18: pop    rbp
    0x2c9fd19: ret
    */
    throw "TODO: reconstruct 0x2c9fc70";
}
// XP2 pending 0x2ca00e0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, const char *, GameCore::PlayerTypes>(lua_State * L, unsigned int (GameCore::AI::Military::* func)(const char *, GameCore::PlayerTypes)) {
    /* XP2 assembly
    0x2ca00e0: push   rbp
    0x2ca00e1: push   r15
    0x2ca00e3: push   r14
    0x2ca00e5: push   r12
    0x2ca00e7: push   rbx
    0x2ca00e8: mov    r12,rdx
    0x2ca00eb: mov    r14,rsi
    0x2ca00ee: mov    r15,rdi
    0x2ca00f1: call   1e89230 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetStartingArgIndex()@plt>
    0x2ca00f6: mov    ebp,eax
    0x2ca00f8: mov    esi,0x1
    0x2ca00fd: mov    edx,0x1
    0x2ca0102: mov    rdi,r15
    0x2ca0105: call   1e972f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca010a: mov    rbx,rax
    0x2ca010d: add    rbx,r12
    0x2ca0110: test   r14b,0x1
    0x2ca0114: je     2ca011e
    0x2ca0116: mov    rax,QWORD PTR [rbx]
    0x2ca0119: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca011e: mov    rdi,r15
    0x2ca0121: mov    esi,ebp
    0x2ca0123: call   1f3ad30 <char const* GameCore::Lua::Args::toValue<char const*>(lua_State*, int)@plt>
    0x2ca0128: mov    r12,rax
    0x2ca012b: add    ebp,0x1
    0x2ca012e: mov    rdi,r15
    0x2ca0131: mov    esi,ebp
    0x2ca0133: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2ca0138: mov    rdi,rbx
    0x2ca013b: mov    rsi,r12
    0x2ca013e: mov    edx,eax
    0x2ca0140: call   r14
    0x2ca0143: mov    rdi,r15
    0x2ca0146: mov    esi,eax
    0x2ca0148: call   1f72420 <void GameCore::Lua::Args::pushValue<unsigned int>(lua_State*, unsigned int)@plt>
    0x2ca014d: mov    eax,0x1
    0x2ca0152: pop    rbx
    0x2ca0153: pop    r12
    0x2ca0155: pop    r14
    0x2ca0157: pop    r15
    0x2ca0159: pop    rbp
    0x2ca015a: ret
    */
    throw "TODO: reconstruct 0x2ca00e0";
}
// XP2 pending 0x2ca0020
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, const char *, GameCore::PlayerTypes, int, int>(lua_State * L, unsigned int (GameCore::AI::Military::* func)(const char *, GameCore::PlayerTypes, int, int)) {
    /* XP2 assembly
    0x2ca0020: push   rbp
    0x2ca0021: push   r15
    0x2ca0023: push   r14
    0x2ca0025: push   r13
    0x2ca0027: push   r12
    0x2ca0029: push   rbx
    0x2ca002a: push   rax
    0x2ca002b: mov    r13,rdx
    0x2ca002e: mov    r14,rsi
    0x2ca0031: mov    r15,rdi
    0x2ca0034: call   1e89230 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetStartingArgIndex()@plt>
    0x2ca0039: mov    ebx,eax
    0x2ca003b: mov    esi,0x1
    0x2ca0040: mov    edx,0x1
    0x2ca0045: mov    rdi,r15
    0x2ca0048: call   1e972f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca004d: mov    r12,rax
    0x2ca0050: add    r12,r13
    0x2ca0053: test   r14b,0x1
    0x2ca0057: je     2ca0062
    0x2ca0059: mov    rax,QWORD PTR [r12]
    0x2ca005d: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca0062: mov    rdi,r15
    0x2ca0065: mov    esi,ebx
    0x2ca0067: call   1f3ad30 <char const* GameCore::Lua::Args::toValue<char const*>(lua_State*, int)@plt>
    0x2ca006c: mov    QWORD PTR [rsp],rax
    0x2ca0070: lea    esi,[rbx+0x1]
    0x2ca0073: mov    rdi,r15
    0x2ca0076: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2ca007b: mov    ebp,eax
    0x2ca007d: lea    esi,[rbx+0x2]
    0x2ca0080: mov    rdi,r15
    0x2ca0083: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca0088: mov    r13d,eax
    0x2ca008b: add    ebx,0x3
    0x2ca008e: mov    rdi,r15
    0x2ca0091: mov    esi,ebx
    0x2ca0093: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca0098: mov    rdi,r12
    0x2ca009b: mov    rsi,QWORD PTR [rsp]
    0x2ca009f: mov    edx,ebp
    0x2ca00a1: mov    ecx,r13d
    0x2ca00a4: mov    r8d,eax
    0x2ca00a7: call   r14
    0x2ca00aa: mov    rdi,r15
    0x2ca00ad: mov    esi,eax
    0x2ca00af: call   1f72420 <void GameCore::Lua::Args::pushValue<unsigned int>(lua_State*, unsigned int)@plt>
    0x2ca00b4: mov    eax,0x1
    0x2ca00b9: add    rsp,0x8
    0x2ca00bd: pop    rbx
    0x2ca00be: pop    r12
    0x2ca00c0: pop    r13
    0x2ca00c2: pop    r14
    0x2ca00c4: pop    r15
    0x2ca00c6: pop    rbp
    0x2ca00c7: ret
    */
    throw "TODO: reconstruct 0x2ca0020";
}
// XP2 pending 0x2ca02d0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod(lua_State * L, void (GameCore::AI::Military::* func)()) {
    /* XP2 assembly
    0x2ca02d0: push   r14
    0x2ca02d2: push   rbx
    0x2ca02d3: push   rax
    0x2ca02d4: mov    r14,rdx
    0x2ca02d7: mov    rbx,rsi
    0x2ca02da: mov    esi,0x1
    0x2ca02df: mov    edx,0x1
    0x2ca02e4: call   1e972f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca02e9: add    rax,r14
    0x2ca02ec: test   bl,0x1
    0x2ca02ef: je     2ca02f9
    0x2ca02f1: mov    rcx,QWORD PTR [rax]
    0x2ca02f4: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ca02f9: mov    rdi,rax
    0x2ca02fc: call   rbx
    0x2ca02fe: xor    eax,eax
    0x2ca0300: add    rsp,0x8
    0x2ca0304: pop    rbx
    0x2ca0305: pop    r14
    0x2ca0307: ret
    */
    throw "TODO: reconstruct 0x2ca02d0";
}
// XP2 pending 0x2c9fea0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<bool>(lua_State * L, void (GameCore::AI::Military::* func)(bool)) {
    /* XP2 assembly
    0x2c9fea0: push   rbp
    0x2c9fea1: push   r15
    0x2c9fea3: push   r14
    0x2c9fea5: push   r12
    0x2c9fea7: push   rbx
    0x2c9fea8: mov    r12,rdx
    0x2c9feab: mov    rbx,rsi
    0x2c9feae: mov    r14,rdi
    0x2c9feb1: call   1e89230 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetStartingArgIndex()@plt>
    0x2c9feb6: mov    r15d,eax
    0x2c9feb9: mov    esi,0x1
    0x2c9febe: mov    edx,0x1
    0x2c9fec3: mov    rdi,r14
    0x2c9fec6: call   1e972f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9fecb: mov    rbp,rax
    0x2c9fece: add    rbp,r12
    0x2c9fed1: test   bl,0x1
    0x2c9fed4: je     2c9fedf
    0x2c9fed6: mov    rax,QWORD PTR [rbp+0x0]
    0x2c9feda: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2c9fedf: mov    rdi,r14
    0x2c9fee2: mov    esi,r15d
    0x2c9fee5: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2c9feea: movzx  esi,al
    0x2c9feed: mov    rdi,rbp
    0x2c9fef0: call   rbx
    0x2c9fef2: xor    eax,eax
    0x2c9fef4: pop    rbx
    0x2c9fef5: pop    r12
    0x2c9fef7: pop    r14
    0x2c9fef9: pop    r15
    0x2c9fefb: pop    rbp
    0x2c9fefc: ret
    */
    throw "TODO: reconstruct 0x2c9fea0";
}
// XP2 pending 0x2c9ffc0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, void (GameCore::AI::Military::* func)(GameCore::PlayerTypes)) {
    /* XP2 assembly
    0x2c9ffc0: push   rbp
    0x2c9ffc1: push   r15
    0x2c9ffc3: push   r14
    0x2c9ffc5: push   r12
    0x2c9ffc7: push   rbx
    0x2c9ffc8: mov    r12,rdx
    0x2c9ffcb: mov    rbx,rsi
    0x2c9ffce: mov    r14,rdi
    0x2c9ffd1: call   1e89230 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetStartingArgIndex()@plt>
    0x2c9ffd6: mov    r15d,eax
    0x2c9ffd9: mov    esi,0x1
    0x2c9ffde: mov    edx,0x1
    0x2c9ffe3: mov    rdi,r14
    0x2c9ffe6: call   1e972f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9ffeb: mov    rbp,rax
    0x2c9ffee: add    rbp,r12
    0x2c9fff1: test   bl,0x1
    0x2c9fff4: je     2c9ffff
    0x2c9fff6: mov    rax,QWORD PTR [rbp+0x0]
    0x2c9fffa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2c9ffff: mov    rdi,r14
    0x2ca0002: mov    esi,r15d
    0x2ca0005: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2ca000a: mov    rdi,rbp
    0x2ca000d: mov    esi,eax
    0x2ca000f: call   rbx
    0x2ca0011: xor    eax,eax
    0x2ca0013: pop    rbx
    0x2ca0014: pop    r12
    0x2ca0016: pop    r14
    0x2ca0018: pop    r15
    0x2ca001a: pop    rbp
    0x2ca001b: ret
    */
    throw "TODO: reconstruct 0x2c9ffc0";
}
// XP2 pending 0x2ca0200
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int>(lua_State * L, void (GameCore::AI::Military::* func)(unsigned int)) {
    /* XP2 assembly
    0x2ca0200: push   rbp
    0x2ca0201: push   r15
    0x2ca0203: push   r14
    0x2ca0205: push   r12
    0x2ca0207: push   rbx
    0x2ca0208: mov    r12,rdx
    0x2ca020b: mov    rbx,rsi
    0x2ca020e: mov    r14,rdi
    0x2ca0211: call   1e89230 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetStartingArgIndex()@plt>
    0x2ca0216: mov    r15d,eax
    0x2ca0219: mov    esi,0x1
    0x2ca021e: mov    edx,0x1
    0x2ca0223: mov    rdi,r14
    0x2ca0226: call   1e972f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca022b: mov    rbp,rax
    0x2ca022e: add    rbp,r12
    0x2ca0231: test   bl,0x1
    0x2ca0234: je     2ca023f
    0x2ca0236: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca023a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca023f: mov    rdi,r14
    0x2ca0242: mov    esi,r15d
    0x2ca0245: call   1f4fbf0 <unsigned int GameCore::Lua::Args::toValue<unsigned int>(lua_State*, int)@plt>
    0x2ca024a: mov    rdi,rbp
    0x2ca024d: mov    esi,eax
    0x2ca024f: call   rbx
    0x2ca0251: xor    eax,eax
    0x2ca0253: pop    rbx
    0x2ca0254: pop    r12
    0x2ca0256: pop    r14
    0x2ca0258: pop    r15
    0x2ca025a: pop    rbp
    0x2ca025b: ret
    */
    throw "TODO: reconstruct 0x2ca0200";
}
// XP2 pending 0x2c9fe30
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State * L, void (GameCore::AI::Military::* func)(GameCore::PlayerTypes, bool)) {
    /* XP2 assembly
    0x2c9fe30: push   rbp
    0x2c9fe31: push   r15
    0x2c9fe33: push   r14
    0x2c9fe35: push   r12
    0x2c9fe37: push   rbx
    0x2c9fe38: mov    r12,rdx
    0x2c9fe3b: mov    r14,rsi
    0x2c9fe3e: mov    r15,rdi
    0x2c9fe41: call   1e89230 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetStartingArgIndex()@plt>
    0x2c9fe46: mov    ebp,eax
    0x2c9fe48: mov    esi,0x1
    0x2c9fe4d: mov    edx,0x1
    0x2c9fe52: mov    rdi,r15
    0x2c9fe55: call   1e972f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9fe5a: mov    rbx,rax
    0x2c9fe5d: add    rbx,r12
    0x2c9fe60: test   r14b,0x1
    0x2c9fe64: je     2c9fe6e
    0x2c9fe66: mov    rax,QWORD PTR [rbx]
    0x2c9fe69: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2c9fe6e: mov    rdi,r15
    0x2c9fe71: mov    esi,ebp
    0x2c9fe73: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2c9fe78: mov    r12d,eax
    0x2c9fe7b: add    ebp,0x1
    0x2c9fe7e: mov    rdi,r15
    0x2c9fe81: mov    esi,ebp
    0x2c9fe83: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2c9fe88: movzx  edx,al
    0x2c9fe8b: mov    rdi,rbx
    0x2c9fe8e: mov    esi,r12d
    0x2c9fe91: call   r14
    0x2c9fe94: xor    eax,eax
    0x2c9fe96: pop    rbx
    0x2c9fe97: pop    r12
    0x2c9fe99: pop    r14
    0x2c9fe9b: pop    r15
    0x2c9fe9d: pop    rbp
    0x2c9fe9e: ret
    */
    throw "TODO: reconstruct 0x2c9fe30";
}
// XP2 pending 0x2ca0260
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, unsigned int>(lua_State * L, void (GameCore::AI::Military::* func)(unsigned int, unsigned int)) {
    /* XP2 assembly
    0x2ca0260: push   rbp
    0x2ca0261: push   r15
    0x2ca0263: push   r14
    0x2ca0265: push   r12
    0x2ca0267: push   rbx
    0x2ca0268: mov    r12,rdx
    0x2ca026b: mov    r14,rsi
    0x2ca026e: mov    r15,rdi
    0x2ca0271: call   1e89230 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetStartingArgIndex()@plt>
    0x2ca0276: mov    ebp,eax
    0x2ca0278: mov    esi,0x1
    0x2ca027d: mov    edx,0x1
    0x2ca0282: mov    rdi,r15
    0x2ca0285: call   1e972f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca028a: mov    rbx,rax
    0x2ca028d: add    rbx,r12
    0x2ca0290: test   r14b,0x1
    0x2ca0294: je     2ca029e
    0x2ca0296: mov    rax,QWORD PTR [rbx]
    0x2ca0299: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca029e: mov    rdi,r15
    0x2ca02a1: mov    esi,ebp
    0x2ca02a3: call   1f4fbf0 <unsigned int GameCore::Lua::Args::toValue<unsigned int>(lua_State*, int)@plt>
    0x2ca02a8: mov    r12d,eax
    0x2ca02ab: add    ebp,0x1
    0x2ca02ae: mov    rdi,r15
    0x2ca02b1: mov    esi,ebp
    0x2ca02b3: call   1f4fbf0 <unsigned int GameCore::Lua::Args::toValue<unsigned int>(lua_State*, int)@plt>
    0x2ca02b8: mov    rdi,rbx
    0x2ca02bb: mov    esi,r12d
    0x2ca02be: mov    edx,eax
    0x2ca02c0: call   r14
    0x2ca02c3: xor    eax,eax
    0x2ca02c5: pop    rbx
    0x2ca02c6: pop    r12
    0x2ca02c8: pop    r14
    0x2ca02ca: pop    r15
    0x2ca02cc: pop    rbp
    0x2ca02cd: ret
    */
    throw "TODO: reconstruct 0x2ca0260";
}
// XP2 pending 0x2ca0160
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::BasicLuaMethod<unsigned int, int, int>(lua_State * L, void (GameCore::AI::Military::* func)(unsigned int, int, int)) {
    /* XP2 assembly
    0x2ca0160: push   rbp
    0x2ca0161: push   r15
    0x2ca0163: push   r14
    0x2ca0165: push   r13
    0x2ca0167: push   r12
    0x2ca0169: push   rbx
    0x2ca016a: push   rax
    0x2ca016b: mov    r13,rdx
    0x2ca016e: mov    r14,rsi
    0x2ca0171: mov    r15,rdi
    0x2ca0174: call   1e89230 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetStartingArgIndex()@plt>
    0x2ca0179: mov    ebx,eax
    0x2ca017b: mov    esi,0x1
    0x2ca0180: mov    edx,0x1
    0x2ca0185: mov    rdi,r15
    0x2ca0188: call   1e972f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca018d: mov    r12,rax
    0x2ca0190: add    r12,r13
    0x2ca0193: test   r14b,0x1
    0x2ca0197: je     2ca01a2
    0x2ca0199: mov    rax,QWORD PTR [r12]
    0x2ca019d: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca01a2: mov    rdi,r15
    0x2ca01a5: mov    esi,ebx
    0x2ca01a7: call   1f4fbf0 <unsigned int GameCore::Lua::Args::toValue<unsigned int>(lua_State*, int)@plt>
    0x2ca01ac: mov    r13d,eax
    0x2ca01af: lea    esi,[rbx+0x1]
    0x2ca01b2: mov    rdi,r15
    0x2ca01b5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca01ba: mov    ebp,eax
    0x2ca01bc: add    ebx,0x2
    0x2ca01bf: mov    rdi,r15
    0x2ca01c2: mov    esi,ebx
    0x2ca01c4: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca01c9: mov    rdi,r12
    0x2ca01cc: mov    esi,r13d
    0x2ca01cf: mov    edx,ebp
    0x2ca01d1: mov    ecx,eax
    0x2ca01d3: call   r14
    0x2ca01d6: xor    eax,eax
    0x2ca01d8: add    rsp,0x8
    0x2ca01dc: pop    rbx
    0x2ca01dd: pop    r12
    0x2ca01df: pop    r13
    0x2ca01e1: pop    r14
    0x2ca01e3: pop    r15
    0x2ca01e5: pop    rbp
    0x2ca01e6: ret
    */
    throw "TODO: reconstruct 0x2ca0160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IAiReligious, GameCore::AI::Religious>
// XP2 pending 0x2ca0380
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, void (GameCore::AI::Religious::* func)(GameCore::ReligionTypes)) {
    /* XP2 assembly
    0x2ca0380: push   rbp
    0x2ca0381: push   r15
    0x2ca0383: push   r14
    0x2ca0385: push   r12
    0x2ca0387: push   rbx
    0x2ca0388: mov    r12,rdx
    0x2ca038b: mov    rbx,rsi
    0x2ca038e: mov    r14,rdi
    0x2ca0391: call   1ee8230 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::GetStartingArgIndex()@plt>
    0x2ca0396: mov    r15d,eax
    0x2ca0399: mov    esi,0x1
    0x2ca039e: mov    edx,0x1
    0x2ca03a3: mov    rdi,r14
    0x2ca03a6: call   1e18100 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca03ab: mov    rbp,rax
    0x2ca03ae: add    rbp,r12
    0x2ca03b1: test   bl,0x1
    0x2ca03b4: je     2ca03bf
    0x2ca03b6: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca03ba: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca03bf: mov    rdi,r14
    0x2ca03c2: mov    esi,r15d
    0x2ca03c5: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x2ca03ca: mov    rdi,rbp
    0x2ca03cd: mov    esi,eax
    0x2ca03cf: call   rbx
    0x2ca03d1: xor    eax,eax
    0x2ca03d3: pop    rbx
    0x2ca03d4: pop    r12
    0x2ca03d6: pop    r14
    0x2ca03d8: pop    r15
    0x2ca03da: pop    rbp
    0x2ca03db: ret
    */
    throw "TODO: reconstruct 0x2ca0380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>
// XP2 pending 0x2ca0910
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<int, GameCore::BarbarianTribeTypes, int>(lua_State * L, int (GameCore::Barbarian::Manager::* func)(GameCore::BarbarianTribeTypes, int)) {
    /* XP2 assembly
    0x2ca0910: push   rbp
    0x2ca0911: push   r15
    0x2ca0913: push   r14
    0x2ca0915: push   r12
    0x2ca0917: push   rbx
    0x2ca0918: mov    r12,rdx
    0x2ca091b: mov    r14,rsi
    0x2ca091e: mov    r15,rdi
    0x2ca0921: call   1f7ef40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x2ca0926: mov    ebp,eax
    0x2ca0928: mov    esi,0x1
    0x2ca092d: mov    edx,0x1
    0x2ca0932: mov    rdi,r15
    0x2ca0935: call   1e6b640 <GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca093a: mov    rbx,rax
    0x2ca093d: add    rbx,r12
    0x2ca0940: test   r14b,0x1
    0x2ca0944: je     2ca094e
    0x2ca0946: mov    rax,QWORD PTR [rbx]
    0x2ca0949: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca094e: mov    rdi,r15
    0x2ca0951: mov    esi,ebp
    0x2ca0953: call   1f687a0 <GameCore::BarbarianTribeTypes GameCore::Lua::Args::toValue<GameCore::BarbarianTribeTypes>(lua_State*, int)@plt>
    0x2ca0958: mov    r12d,eax
    0x2ca095b: add    ebp,0x1
    0x2ca095e: mov    rdi,r15
    0x2ca0961: mov    esi,ebp
    0x2ca0963: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca0968: mov    rdi,rbx
    0x2ca096b: mov    esi,r12d
    0x2ca096e: mov    edx,eax
    0x2ca0970: call   r14
    0x2ca0973: mov    rdi,r15
    0x2ca0976: mov    esi,eax
    0x2ca0978: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ca097d: mov    eax,0x1
    0x2ca0982: pop    rbx
    0x2ca0983: pop    r12
    0x2ca0985: pop    r14
    0x2ca0987: pop    r15
    0x2ca0989: pop    rbp
    0x2ca098a: ret
    */
    throw "TODO: reconstruct 0x2ca0910";
}
// XP2 pending 0x2ca0aa0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<int, GameCore::BarbarianNameTypes, int>(lua_State * L, int (GameCore::Barbarian::Manager::* func)(GameCore::BarbarianNameTypes, int)) {
    /* XP2 assembly
    0x2ca0aa0: push   rbp
    0x2ca0aa1: push   r15
    0x2ca0aa3: push   r14
    0x2ca0aa5: push   r12
    0x2ca0aa7: push   rbx
    0x2ca0aa8: mov    r12,rdx
    0x2ca0aab: mov    r14,rsi
    0x2ca0aae: mov    r15,rdi
    0x2ca0ab1: call   1f7ef40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x2ca0ab6: mov    ebp,eax
    0x2ca0ab8: mov    esi,0x1
    0x2ca0abd: mov    edx,0x1
    0x2ca0ac2: mov    rdi,r15
    0x2ca0ac5: call   1e6b640 <GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca0aca: mov    rbx,rax
    0x2ca0acd: add    rbx,r12
    0x2ca0ad0: test   r14b,0x1
    0x2ca0ad4: je     2ca0ade
    0x2ca0ad6: mov    rax,QWORD PTR [rbx]
    0x2ca0ad9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca0ade: mov    rdi,r15
    0x2ca0ae1: mov    esi,ebp
    0x2ca0ae3: call   1e73340 <GameCore::BarbarianNameTypes GameCore::Lua::Args::toValue<GameCore::BarbarianNameTypes>(lua_State*, int)@plt>
    0x2ca0ae8: mov    r12d,eax
    0x2ca0aeb: add    ebp,0x1
    0x2ca0aee: mov    rdi,r15
    0x2ca0af1: mov    esi,ebp
    0x2ca0af3: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca0af8: mov    rdi,rbx
    0x2ca0afb: mov    esi,r12d
    0x2ca0afe: mov    edx,eax
    0x2ca0b00: call   r14
    0x2ca0b03: mov    rdi,r15
    0x2ca0b06: mov    esi,eax
    0x2ca0b08: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ca0b0d: mov    eax,0x1
    0x2ca0b12: pop    rbx
    0x2ca0b13: pop    r12
    0x2ca0b15: pop    r14
    0x2ca0b17: pop    r15
    0x2ca0b19: pop    rbp
    0x2ca0b1a: ret
    */
    throw "TODO: reconstruct 0x2ca0aa0";
}
// XP2 pending 0x2ca0c00
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<bool, int, const char *, GameCore::PlayerTypes, unsigned int>(lua_State * L, bool (GameCore::Barbarian::Manager::* func)(int, const char *, GameCore::PlayerTypes, unsigned int)) {
    /* XP2 assembly
    0x2ca0c00: push   rbp
    0x2ca0c01: push   r15
    0x2ca0c03: push   r14
    0x2ca0c05: push   r13
    0x2ca0c07: push   r12
    0x2ca0c09: push   rbx
    0x2ca0c0a: push   rax
    0x2ca0c0b: mov    r13,rdx
    0x2ca0c0e: mov    r14,rsi
    0x2ca0c11: mov    r15,rdi
    0x2ca0c14: call   1f7ef40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x2ca0c19: mov    ebx,eax
    0x2ca0c1b: mov    esi,0x1
    0x2ca0c20: mov    edx,0x1
    0x2ca0c25: mov    rdi,r15
    0x2ca0c28: call   1e6b640 <GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca0c2d: mov    r12,rax
    0x2ca0c30: add    r12,r13
    0x2ca0c33: test   r14b,0x1
    0x2ca0c37: je     2ca0c42
    0x2ca0c39: mov    rax,QWORD PTR [r12]
    0x2ca0c3d: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca0c42: mov    rdi,r15
    0x2ca0c45: mov    esi,ebx
    0x2ca0c47: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca0c4c: mov    DWORD PTR [rsp+0x4],eax
    0x2ca0c50: lea    esi,[rbx+0x1]
    0x2ca0c53: mov    rdi,r15
    0x2ca0c56: call   1f3ad30 <char const* GameCore::Lua::Args::toValue<char const*>(lua_State*, int)@plt>
    0x2ca0c5b: mov    rbp,rax
    0x2ca0c5e: lea    esi,[rbx+0x2]
    0x2ca0c61: mov    rdi,r15
    0x2ca0c64: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2ca0c69: mov    r13d,eax
    0x2ca0c6c: add    ebx,0x3
    0x2ca0c6f: mov    rdi,r15
    0x2ca0c72: mov    esi,ebx
    0x2ca0c74: call   1f4fbf0 <unsigned int GameCore::Lua::Args::toValue<unsigned int>(lua_State*, int)@plt>
    0x2ca0c79: mov    rdi,r12
    0x2ca0c7c: mov    esi,DWORD PTR [rsp+0x4]
    0x2ca0c80: mov    rdx,rbp
    0x2ca0c83: mov    ecx,r13d
    0x2ca0c86: mov    r8d,eax
    0x2ca0c89: call   r14
    0x2ca0c8c: movzx  esi,al
    0x2ca0c8f: mov    rdi,r15
    0x2ca0c92: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ca0c97: mov    eax,0x1
    0x2ca0c9c: add    rsp,0x8
    0x2ca0ca0: pop    rbx
    0x2ca0ca1: pop    r12
    0x2ca0ca3: pop    r13
    0x2ca0ca5: pop    r14
    0x2ca0ca7: pop    r15
    0x2ca0ca9: pop    rbp
    0x2ca0caa: ret
    */
    throw "TODO: reconstruct 0x2ca0c00";
}
// XP2 pending 0x2ca0b30
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::BasicLuaMethod<bool, int, const char *, int, int, int>(lua_State * L, bool (GameCore::Barbarian::Manager::* func)(int, const char *, int, int, int)) {
    /* XP2 assembly
    0x2ca0b30: push   rbp
    0x2ca0b31: push   r15
    0x2ca0b33: push   r14
    0x2ca0b35: push   r13
    0x2ca0b37: push   r12
    0x2ca0b39: push   rbx
    0x2ca0b3a: sub    rsp,0x18
    0x2ca0b3e: mov    rbp,rdx
    0x2ca0b41: mov    r14,rsi
    0x2ca0b44: mov    r15,rdi
    0x2ca0b47: call   1f7ef40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x2ca0b4c: mov    ebx,eax
    0x2ca0b4e: mov    esi,0x1
    0x2ca0b53: mov    edx,0x1
    0x2ca0b58: mov    rdi,r15
    0x2ca0b5b: call   1e6b640 <GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca0b60: mov    r12,rax
    0x2ca0b63: add    r12,rbp
    0x2ca0b66: test   r14b,0x1
    0x2ca0b6a: je     2ca0b75
    0x2ca0b6c: mov    rax,QWORD PTR [r12]
    0x2ca0b70: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca0b75: mov    rdi,r15
    0x2ca0b78: mov    esi,ebx
    0x2ca0b7a: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca0b7f: mov    DWORD PTR [rsp+0xc],eax
    0x2ca0b83: lea    esi,[rbx+0x1]
    0x2ca0b86: mov    rdi,r15
    0x2ca0b89: call   1f3ad30 <char const* GameCore::Lua::Args::toValue<char const*>(lua_State*, int)@plt>
    0x2ca0b8e: mov    QWORD PTR [rsp+0x10],rax
    0x2ca0b93: lea    esi,[rbx+0x2]
    0x2ca0b96: mov    rdi,r15
    0x2ca0b99: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca0b9e: mov    r13d,eax
    0x2ca0ba1: lea    esi,[rbx+0x3]
    0x2ca0ba4: mov    rdi,r15
    0x2ca0ba7: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca0bac: mov    ebp,eax
    0x2ca0bae: add    ebx,0x4
    0x2ca0bb1: mov    rdi,r15
    0x2ca0bb4: mov    esi,ebx
    0x2ca0bb6: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca0bbb: mov    rdi,r12
    0x2ca0bbe: mov    esi,DWORD PTR [rsp+0xc]
    0x2ca0bc2: mov    rdx,QWORD PTR [rsp+0x10]
    0x2ca0bc7: mov    ecx,r13d
    0x2ca0bca: mov    r8d,ebp
    0x2ca0bcd: mov    r9d,eax
    0x2ca0bd0: call   r14
    0x2ca0bd3: movzx  esi,al
    0x2ca0bd6: mov    rdi,r15
    0x2ca0bd9: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ca0bde: mov    eax,0x1
    0x2ca0be3: add    rsp,0x18
    0x2ca0be7: pop    rbx
    0x2ca0be8: pop    r12
    0x2ca0bea: pop    r13
    0x2ca0bec: pop    r14
    0x2ca0bee: pop    r15
    0x2ca0bf0: pop    rbp
    0x2ca0bf1: ret
    */
    throw "TODO: reconstruct 0x2ca0b30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>
// XP2 pending 0x2ceb0c0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Game::Fallout::Manager::* func)() const) {
    /* XP2 assembly
    0x2ceb0c0: push   r15
    0x2ceb0c2: push   r14
    0x2ceb0c4: push   rbx
    0x2ceb0c5: mov    r15,rdx
    0x2ceb0c8: mov    rbx,rsi
    0x2ceb0cb: mov    r14,rdi
    0x2ceb0ce: mov    esi,0x1
    0x2ceb0d3: mov    edx,0x1
    0x2ceb0d8: call   1f6fe20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceb0dd: add    rax,r15
    0x2ceb0e0: test   bl,0x1
    0x2ceb0e3: je     2ceb0ed
    0x2ceb0e5: mov    rcx,QWORD PTR [rax]
    0x2ceb0e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ceb0ed: mov    rdi,rax
    0x2ceb0f0: call   rbx
    0x2ceb0f2: mov    rdi,r14
    0x2ceb0f5: mov    esi,eax
    0x2ceb0f7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ceb0fc: mov    eax,0x1
    0x2ceb101: pop    rbx
    0x2ceb102: pop    r14
    0x2ceb104: pop    r15
    0x2ceb106: ret
    */
    throw "TODO: reconstruct 0x2ceb0c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>
// XP2 pending 0x2cc9c60
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Map::Plot::Instance::* func)() const) {
    /* XP2 assembly
    0x2cc9c60: push   r15
    0x2cc9c62: push   r14
    0x2cc9c64: push   rbx
    0x2cc9c65: mov    r15,rdx
    0x2cc9c68: mov    rbx,rsi
    0x2cc9c6b: mov    r14,rdi
    0x2cc9c6e: mov    esi,0x1
    0x2cc9c73: mov    edx,0x1
    0x2cc9c78: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc9c7d: add    rax,r15
    0x2cc9c80: test   bl,0x1
    0x2cc9c83: je     2cc9c8d
    0x2cc9c85: mov    rcx,QWORD PTR [rax]
    0x2cc9c88: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cc9c8d: mov    rdi,rax
    0x2cc9c90: call   rbx
    0x2cc9c92: mov    rdi,r14
    0x2cc9c95: mov    esi,eax
    0x2cc9c97: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cc9c9c: mov    eax,0x1
    0x2cc9ca1: pop    rbx
    0x2cc9ca2: pop    r14
    0x2cc9ca4: pop    r15
    0x2cc9ca6: ret
    */
    throw "TODO: reconstruct 0x2cc9c60";
}
// XP2 pending 0x2cc9d60
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Map::Plot::Instance::* func)() const) {
    /* XP2 assembly
    0x2cc9d60: push   r15
    0x2cc9d62: push   r14
    0x2cc9d64: push   rbx
    0x2cc9d65: mov    r15,rdx
    0x2cc9d68: mov    rbx,rsi
    0x2cc9d6b: mov    r14,rdi
    0x2cc9d6e: mov    esi,0x1
    0x2cc9d73: mov    edx,0x1
    0x2cc9d78: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc9d7d: add    rax,r15
    0x2cc9d80: test   bl,0x1
    0x2cc9d83: je     2cc9d8d
    0x2cc9d85: mov    rcx,QWORD PTR [rax]
    0x2cc9d88: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cc9d8d: mov    rdi,rax
    0x2cc9d90: call   rbx
    0x2cc9d92: mov    rdi,r14
    0x2cc9d95: mov    esi,eax
    0x2cc9d97: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cc9d9c: mov    eax,0x1
    0x2cc9da1: pop    rbx
    0x2cc9da2: pop    r14
    0x2cc9da4: pop    r15
    0x2cc9da6: ret
    */
    throw "TODO: reconstruct 0x2cc9d60";
}
// XP2 pending 0x2cc9db0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)() const) {
    /* XP2 assembly
    0x2cc9db0: push   r15
    0x2cc9db2: push   r14
    0x2cc9db4: push   rbx
    0x2cc9db5: mov    r15,rdx
    0x2cc9db8: mov    rbx,rsi
    0x2cc9dbb: mov    r14,rdi
    0x2cc9dbe: mov    esi,0x1
    0x2cc9dc3: mov    edx,0x1
    0x2cc9dc8: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc9dcd: add    rax,r15
    0x2cc9dd0: test   bl,0x1
    0x2cc9dd3: je     2cc9ddd
    0x2cc9dd5: mov    rcx,QWORD PTR [rax]
    0x2cc9dd8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cc9ddd: mov    rdi,rax
    0x2cc9de0: call   rbx
    0x2cc9de2: movzx  esi,al
    0x2cc9de5: mov    rdi,r14
    0x2cc9de8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cc9ded: mov    eax,0x1
    0x2cc9df2: pop    rbx
    0x2cc9df3: pop    r14
    0x2cc9df5: pop    r15
    0x2cc9df7: ret
    */
    throw "TODO: reconstruct 0x2cc9db0";
}
// XP2 pending 0x2cc9f40
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::FlowDirectionTypes>(lua_State * L, GameCore::FlowDirectionTypes (GameCore::Map::Plot::Instance::* func)() const) {
    /* XP2 assembly
    0x2cc9f40: push   r15
    0x2cc9f42: push   r14
    0x2cc9f44: push   rbx
    0x2cc9f45: mov    r15,rdx
    0x2cc9f48: mov    rbx,rsi
    0x2cc9f4b: mov    r14,rdi
    0x2cc9f4e: mov    esi,0x1
    0x2cc9f53: mov    edx,0x1
    0x2cc9f58: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc9f5d: add    rax,r15
    0x2cc9f60: test   bl,0x1
    0x2cc9f63: je     2cc9f6d
    0x2cc9f65: mov    rcx,QWORD PTR [rax]
    0x2cc9f68: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cc9f6d: mov    rdi,rax
    0x2cc9f70: call   rbx
    0x2cc9f72: mov    rdi,r14
    0x2cc9f75: mov    esi,eax
    0x2cc9f77: call   1f33e80 <void GameCore::Lua::Args::pushValue<GameCore::FlowDirectionTypes>(lua_State*, GameCore::FlowDirectionTypes)@plt>
    0x2cc9f7c: mov    eax,0x1
    0x2cc9f81: pop    rbx
    0x2cc9f82: pop    r14
    0x2cc9f84: pop    r15
    0x2cc9f86: ret
    */
    throw "TODO: reconstruct 0x2cc9f40";
}
// XP2 pending 0x2cca010
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::RouteTypes>(lua_State * L, GameCore::RouteTypes (GameCore::Map::Plot::Instance::* func)() const) {
    /* XP2 assembly
    0x2cca010: push   r15
    0x2cca012: push   r14
    0x2cca014: push   rbx
    0x2cca015: mov    r15,rdx
    0x2cca018: mov    rbx,rsi
    0x2cca01b: mov    r14,rdi
    0x2cca01e: mov    esi,0x1
    0x2cca023: mov    edx,0x1
    0x2cca028: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cca02d: add    rax,r15
    0x2cca030: test   bl,0x1
    0x2cca033: je     2cca03d
    0x2cca035: mov    rcx,QWORD PTR [rax]
    0x2cca038: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cca03d: mov    rdi,rax
    0x2cca040: call   rbx
    0x2cca042: mov    rdi,r14
    0x2cca045: mov    esi,eax
    0x2cca047: call   1eb4fa0 <void GameCore::Lua::Args::pushValue<GameCore::RouteTypes>(lua_State*, GameCore::RouteTypes)@plt>
    0x2cca04c: mov    eax,0x1
    0x2cca051: pop    rbx
    0x2cca052: pop    r14
    0x2cca054: pop    r15
    0x2cca056: ret
    */
    throw "TODO: reconstruct 0x2cca010";
}
// XP2 pending 0x2cca070
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::ImprovementTypes>(lua_State * L, GameCore::ImprovementTypes (GameCore::Map::Plot::Instance::* func)() const) {
    /* XP2 assembly
    0x2cca070: push   r15
    0x2cca072: push   r14
    0x2cca074: push   rbx
    0x2cca075: mov    r15,rdx
    0x2cca078: mov    rbx,rsi
    0x2cca07b: mov    r14,rdi
    0x2cca07e: mov    esi,0x1
    0x2cca083: mov    edx,0x1
    0x2cca088: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cca08d: add    rax,r15
    0x2cca090: test   bl,0x1
    0x2cca093: je     2cca09d
    0x2cca095: mov    rcx,QWORD PTR [rax]
    0x2cca098: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cca09d: mov    rdi,rax
    0x2cca0a0: call   rbx
    0x2cca0a2: mov    rdi,r14
    0x2cca0a5: mov    esi,eax
    0x2cca0a7: call   1e7d9f0 <void GameCore::Lua::Args::pushValue<GameCore::ImprovementTypes>(lua_State*, GameCore::ImprovementTypes)@plt>
    0x2cca0ac: mov    eax,0x1
    0x2cca0b1: pop    rbx
    0x2cca0b2: pop    r14
    0x2cca0b4: pop    r15
    0x2cca0b6: ret
    */
    throw "TODO: reconstruct 0x2cca070";
}
// XP2 pending 0x2cc9ec0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, GameCore::DirectionTypes>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(GameCore::DirectionTypes) const) {
    /* XP2 assembly
    0x2cc9ec0: push   rbp
    0x2cc9ec1: push   r15
    0x2cc9ec3: push   r14
    0x2cc9ec5: push   r12
    0x2cc9ec7: push   rbx
    0x2cc9ec8: mov    r12,rdx
    0x2cc9ecb: mov    rbx,rsi
    0x2cc9ece: mov    r14,rdi
    0x2cc9ed1: call   1e9b640 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetStartingArgIndex()@plt>
    0x2cc9ed6: mov    r15d,eax
    0x2cc9ed9: mov    esi,0x1
    0x2cc9ede: mov    edx,0x1
    0x2cc9ee3: mov    rdi,r14
    0x2cc9ee6: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc9eeb: mov    rbp,rax
    0x2cc9eee: add    rbp,r12
    0x2cc9ef1: test   bl,0x1
    0x2cc9ef4: je     2cc9eff
    0x2cc9ef6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cc9efa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cc9eff: mov    rdi,r14
    0x2cc9f02: mov    esi,r15d
    0x2cc9f05: call   1f50610 <GameCore::DirectionTypes GameCore::Lua::Args::toValue<GameCore::DirectionTypes>(lua_State*, int)@plt>
    0x2cc9f0a: mov    rdi,rbp
    0x2cc9f0d: mov    esi,eax
    0x2cc9f0f: call   rbx
    0x2cc9f11: movzx  esi,al
    0x2cc9f14: mov    rdi,r14
    0x2cc9f17: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cc9f1c: mov    eax,0x1
    0x2cc9f21: pop    rbx
    0x2cc9f22: pop    r12
    0x2cc9f24: pop    r14
    0x2cc9f26: pop    r15
    0x2cc9f28: pop    rbp
    0x2cc9f29: ret
    */
    throw "TODO: reconstruct 0x2cc9ec0";
}
// XP2 pending 0x2cc9fa0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, int>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(int) const) {
    /* XP2 assembly
    0x2cc9fa0: push   rbp
    0x2cc9fa1: push   r15
    0x2cc9fa3: push   r14
    0x2cc9fa5: push   r12
    0x2cc9fa7: push   rbx
    0x2cc9fa8: mov    r12,rdx
    0x2cc9fab: mov    rbx,rsi
    0x2cc9fae: mov    r14,rdi
    0x2cc9fb1: call   1e9b640 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetStartingArgIndex()@plt>
    0x2cc9fb6: mov    r15d,eax
    0x2cc9fb9: mov    esi,0x1
    0x2cc9fbe: mov    edx,0x1
    0x2cc9fc3: mov    rdi,r14
    0x2cc9fc6: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc9fcb: mov    rbp,rax
    0x2cc9fce: add    rbp,r12
    0x2cc9fd1: test   bl,0x1
    0x2cc9fd4: je     2cc9fdf
    0x2cc9fd6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cc9fda: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cc9fdf: mov    rdi,r14
    0x2cc9fe2: mov    esi,r15d
    0x2cc9fe5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2cc9fea: mov    rdi,rbp
    0x2cc9fed: mov    esi,eax
    0x2cc9fef: call   rbx
    0x2cc9ff1: movzx  esi,al
    0x2cc9ff4: mov    rdi,r14
    0x2cc9ff7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cc9ffc: mov    eax,0x1
    0x2cca001: pop    rbx
    0x2cca002: pop    r12
    0x2cca004: pop    r14
    0x2cca006: pop    r15
    0x2cca008: pop    rbp
    0x2cca009: ret
    */
    throw "TODO: reconstruct 0x2cc9fa0";
}
// XP2 pending 0x2cc9cb0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, int, int>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(int, int) const) {
    /* XP2 assembly
    0x2cc9cb0: push   rbp
    0x2cc9cb1: push   r15
    0x2cc9cb3: push   r14
    0x2cc9cb5: push   r12
    0x2cc9cb7: push   rbx
    0x2cc9cb8: mov    r12,rdx
    0x2cc9cbb: mov    r14,rsi
    0x2cc9cbe: mov    r15,rdi
    0x2cc9cc1: call   1e9b640 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetStartingArgIndex()@plt>
    0x2cc9cc6: mov    ebp,eax
    0x2cc9cc8: mov    esi,0x1
    0x2cc9ccd: mov    edx,0x1
    0x2cc9cd2: mov    rdi,r15
    0x2cc9cd5: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc9cda: mov    rbx,rax
    0x2cc9cdd: add    rbx,r12
    0x2cc9ce0: test   r14b,0x1
    0x2cc9ce4: je     2cc9cee
    0x2cc9ce6: mov    rax,QWORD PTR [rbx]
    0x2cc9ce9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cc9cee: mov    rdi,r15
    0x2cc9cf1: mov    esi,ebp
    0x2cc9cf3: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2cc9cf8: mov    r12d,eax
    0x2cc9cfb: add    ebp,0x1
    0x2cc9cfe: mov    rdi,r15
    0x2cc9d01: mov    esi,ebp
    0x2cc9d03: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2cc9d08: mov    rdi,rbx
    0x2cc9d0b: mov    esi,r12d
    0x2cc9d0e: mov    edx,eax
    0x2cc9d10: call   r14
    0x2cc9d13: movzx  esi,al
    0x2cc9d16: mov    rdi,r15
    0x2cc9d19: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cc9d1e: mov    eax,0x1
    0x2cc9d23: pop    rbx
    0x2cc9d24: pop    r12
    0x2cc9d26: pop    r14
    0x2cc9d28: pop    r15
    0x2cc9d2a: pop    rbp
    0x2cc9d2b: ret
    */
    throw "TODO: reconstruct 0x2cc9cb0";
}
// XP2 pending 0x2cca0d0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, GameCore::PlayerTypes, bool>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(GameCore::PlayerTypes, bool) const) {
    /* XP2 assembly
    0x2cca0d0: push   rbp
    0x2cca0d1: push   r15
    0x2cca0d3: push   r14
    0x2cca0d5: push   r12
    0x2cca0d7: push   rbx
    0x2cca0d8: mov    r12,rdx
    0x2cca0db: mov    r14,rsi
    0x2cca0de: mov    r15,rdi
    0x2cca0e1: call   1e9b640 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetStartingArgIndex()@plt>
    0x2cca0e6: mov    ebp,eax
    0x2cca0e8: mov    esi,0x1
    0x2cca0ed: mov    edx,0x1
    0x2cca0f2: mov    rdi,r15
    0x2cca0f5: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cca0fa: mov    rbx,rax
    0x2cca0fd: add    rbx,r12
    0x2cca100: test   r14b,0x1
    0x2cca104: je     2cca10e
    0x2cca106: mov    rax,QWORD PTR [rbx]
    0x2cca109: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cca10e: mov    rdi,r15
    0x2cca111: mov    esi,ebp
    0x2cca113: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cca118: mov    r12d,eax
    0x2cca11b: add    ebp,0x1
    0x2cca11e: mov    rdi,r15
    0x2cca121: mov    esi,ebp
    0x2cca123: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cca128: movzx  edx,al
    0x2cca12b: mov    rdi,rbx
    0x2cca12e: mov    esi,r12d
    0x2cca131: call   r14
    0x2cca134: movzx  esi,al
    0x2cca137: mov    rdi,r15
    0x2cca13a: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cca13f: mov    eax,0x1
    0x2cca144: pop    rbx
    0x2cca145: pop    r12
    0x2cca147: pop    r14
    0x2cca149: pop    r15
    0x2cca14b: pop    rbp
    0x2cca14c: ret
    */
    throw "TODO: reconstruct 0x2cca0d0";
}
// XP2 pending 0x2cc98c0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::PlayerTypes, unsigned int>(lua_State * L, void (GameCore::Map::Plot::Instance::* func)(GameCore::PlayerTypes, unsigned int)) {
    /* XP2 assembly
    0x2cc98c0: push   rbp
    0x2cc98c1: push   r15
    0x2cc98c3: push   r14
    0x2cc98c5: push   r12
    0x2cc98c7: push   rbx
    0x2cc98c8: mov    r12,rdx
    0x2cc98cb: mov    r14,rsi
    0x2cc98ce: mov    r15,rdi
    0x2cc98d1: call   1e9b640 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetStartingArgIndex()@plt>
    0x2cc98d6: mov    ebp,eax
    0x2cc98d8: mov    esi,0x1
    0x2cc98dd: mov    edx,0x1
    0x2cc98e2: mov    rdi,r15
    0x2cc98e5: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc98ea: mov    rbx,rax
    0x2cc98ed: add    rbx,r12
    0x2cc98f0: test   r14b,0x1
    0x2cc98f4: je     2cc98fe
    0x2cc98f6: mov    rax,QWORD PTR [rbx]
    0x2cc98f9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cc98fe: mov    rdi,r15
    0x2cc9901: mov    esi,ebp
    0x2cc9903: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cc9908: mov    r12d,eax
    0x2cc990b: add    ebp,0x1
    0x2cc990e: mov    rdi,r15
    0x2cc9911: mov    esi,ebp
    0x2cc9913: call   1f4fbf0 <unsigned int GameCore::Lua::Args::toValue<unsigned int>(lua_State*, int)@plt>
    0x2cc9918: mov    rdi,rbx
    0x2cc991b: mov    esi,r12d
    0x2cc991e: mov    edx,eax
    0x2cc9920: call   r14
    0x2cc9923: xor    eax,eax
    0x2cc9925: pop    rbx
    0x2cc9926: pop    r12
    0x2cc9928: pop    r14
    0x2cc992a: pop    r15
    0x2cc992c: pop    rbp
    0x2cc992d: ret
    */
    throw "TODO: reconstruct 0x2cc98c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>
// XP2 pending 0x2cd0370
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Reporting::Notification::Instance::* func)() const) {
    /* XP2 assembly
    0x2cd0370: push   r15
    0x2cd0372: push   r14
    0x2cd0374: push   rbx
    0x2cd0375: mov    r15,rdx
    0x2cd0378: mov    rbx,rsi
    0x2cd037b: mov    r14,rdi
    0x2cd037e: mov    esi,0x1
    0x2cd0383: mov    edx,0x1
    0x2cd0388: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd038d: add    rax,r15
    0x2cd0390: test   bl,0x1
    0x2cd0393: je     2cd039d
    0x2cd0395: mov    rcx,QWORD PTR [rax]
    0x2cd0398: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd039d: mov    rdi,rax
    0x2cd03a0: call   rbx
    0x2cd03a2: movzx  esi,al
    0x2cd03a5: mov    rdi,r14
    0x2cd03a8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd03ad: mov    eax,0x1
    0x2cd03b2: pop    rbx
    0x2cd03b3: pop    r14
    0x2cd03b5: pop    r15
    0x2cd03b7: ret
    */
    throw "TODO: reconstruct 0x2cd0370";
}
// XP2 pending 0x2cd03c0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Reporting::Notification::Instance::* func)() const) {
    /* XP2 assembly
    0x2cd03c0: push   r15
    0x2cd03c2: push   r14
    0x2cd03c4: push   rbx
    0x2cd03c5: mov    r15,rdx
    0x2cd03c8: mov    rbx,rsi
    0x2cd03cb: mov    r14,rdi
    0x2cd03ce: mov    esi,0x1
    0x2cd03d3: mov    edx,0x1
    0x2cd03d8: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd03dd: add    rax,r15
    0x2cd03e0: test   bl,0x1
    0x2cd03e3: je     2cd03ed
    0x2cd03e5: mov    rcx,QWORD PTR [rax]
    0x2cd03e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd03ed: mov    rdi,rax
    0x2cd03f0: call   rbx
    0x2cd03f2: mov    rdi,r14
    0x2cd03f5: mov    esi,eax
    0x2cd03f7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cd03fc: mov    eax,0x1
    0x2cd0401: pop    rbx
    0x2cd0402: pop    r14
    0x2cd0404: pop    r15
    0x2cd0406: ret
    */
    throw "TODO: reconstruct 0x2cd03c0";
}
// XP2 pending 0x2cd0430
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::EndTurnBlockingTypes>(lua_State * L, GameCore::EndTurnBlockingTypes (GameCore::Reporting::Notification::Instance::* func)() const) {
    /* XP2 assembly
    0x2cd0430: push   r15
    0x2cd0432: push   r14
    0x2cd0434: push   rbx
    0x2cd0435: mov    r15,rdx
    0x2cd0438: mov    rbx,rsi
    0x2cd043b: mov    r14,rdi
    0x2cd043e: mov    esi,0x1
    0x2cd0443: mov    edx,0x1
    0x2cd0448: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd044d: add    rax,r15
    0x2cd0450: test   bl,0x1
    0x2cd0453: je     2cd045d
    0x2cd0455: mov    rcx,QWORD PTR [rax]
    0x2cd0458: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd045d: mov    rdi,rax
    0x2cd0460: call   rbx
    0x2cd0462: mov    rdi,r14
    0x2cd0465: mov    esi,eax
    0x2cd0467: call   1ea97e0 <void GameCore::Lua::Args::pushValue<GameCore::EndTurnBlockingTypes>(lua_State*, GameCore::EndTurnBlockingTypes)@plt>
    0x2cd046c: mov    eax,0x1
    0x2cd0471: pop    rbx
    0x2cd0472: pop    r14
    0x2cd0474: pop    r15
    0x2cd0476: ret
    */
    throw "TODO: reconstruct 0x2cd0430";
}
// XP2 pending 0x2cd04a0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::Notifications::Group::Types>(lua_State * L, GameCore::Notifications::Group::Types (GameCore::Reporting::Notification::Instance::* func)() const) {
    /* XP2 assembly
    0x2cd04a0: push   r15
    0x2cd04a2: push   r14
    0x2cd04a4: push   rbx
    0x2cd04a5: mov    r15,rdx
    0x2cd04a8: mov    rbx,rsi
    0x2cd04ab: mov    r14,rdi
    0x2cd04ae: mov    esi,0x1
    0x2cd04b3: mov    edx,0x1
    0x2cd04b8: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd04bd: add    rax,r15
    0x2cd04c0: test   bl,0x1
    0x2cd04c3: je     2cd04cd
    0x2cd04c5: mov    rcx,QWORD PTR [rax]
    0x2cd04c8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd04cd: mov    rdi,rax
    0x2cd04d0: call   rbx
    0x2cd04d2: mov    rdi,r14
    0x2cd04d5: mov    esi,eax
    0x2cd04d7: call   1f9d520 <void GameCore::Lua::Args::pushValue<GameCore::Notifications::Group::Types>(lua_State*, GameCore::Notifications::Group::Types)@plt>
    0x2cd04dc: mov    eax,0x1
    0x2cd04e1: pop    rbx
    0x2cd04e2: pop    r14
    0x2cd04e4: pop    r15
    0x2cd04e6: ret
    */
    throw "TODO: reconstruct 0x2cd04a0";
}
// XP2 pending 0x2cd0510
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Reporting::Notification::Instance::* func)() const) {
    /* XP2 assembly
    0x2cd0510: push   r15
    0x2cd0512: push   r14
    0x2cd0514: push   rbx
    0x2cd0515: mov    r15,rdx
    0x2cd0518: mov    rbx,rsi
    0x2cd051b: mov    r14,rdi
    0x2cd051e: mov    esi,0x1
    0x2cd0523: mov    edx,0x1
    0x2cd0528: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd052d: add    rax,r15
    0x2cd0530: test   bl,0x1
    0x2cd0533: je     2cd053d
    0x2cd0535: mov    rcx,QWORD PTR [rax]
    0x2cd0538: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd053d: mov    rdi,rax
    0x2cd0540: call   rbx
    0x2cd0542: mov    rdi,r14
    0x2cd0545: mov    esi,eax
    0x2cd0547: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cd054c: mov    eax,0x1
    0x2cd0551: pop    rbx
    0x2cd0552: pop    r14
    0x2cd0554: pop    r15
    0x2cd0556: ret
    */
    throw "TODO: reconstruct 0x2cd0510";
}
// XP2 pending 0x2cd0570
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::Notifications::Severity::Types>(lua_State * L, GameCore::Notifications::Severity::Types (GameCore::Reporting::Notification::Instance::* func)() const) {
    /* XP2 assembly
    0x2cd0570: push   r15
    0x2cd0572: push   r14
    0x2cd0574: push   rbx
    0x2cd0575: mov    r15,rdx
    0x2cd0578: mov    rbx,rsi
    0x2cd057b: mov    r14,rdi
    0x2cd057e: mov    esi,0x1
    0x2cd0583: mov    edx,0x1
    0x2cd0588: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd058d: add    rax,r15
    0x2cd0590: test   bl,0x1
    0x2cd0593: je     2cd059d
    0x2cd0595: mov    rcx,QWORD PTR [rax]
    0x2cd0598: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd059d: mov    rdi,rax
    0x2cd05a0: call   rbx
    0x2cd05a2: mov    rdi,r14
    0x2cd05a5: mov    esi,eax
    0x2cd05a7: call   1e50030 <void GameCore::Lua::Args::pushValue<GameCore::Notifications::Severity::Types>(lua_State*, GameCore::Notifications::Severity::Types)@plt>
    0x2cd05ac: mov    eax,0x1
    0x2cd05b1: pop    rbx
    0x2cd05b2: pop    r14
    0x2cd05b4: pop    r15
    0x2cd05b6: ret
    */
    throw "TODO: reconstruct 0x2cd0570";
}
// XP2 pending 0x2cd05e0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::Notifications::Types>(lua_State * L, GameCore::Notifications::Types (GameCore::Reporting::Notification::Instance::* func)() const) {
    /* XP2 assembly
    0x2cd05e0: push   r15
    0x2cd05e2: push   r14
    0x2cd05e4: push   rbx
    0x2cd05e5: mov    r15,rdx
    0x2cd05e8: mov    rbx,rsi
    0x2cd05eb: mov    r14,rdi
    0x2cd05ee: mov    esi,0x1
    0x2cd05f3: mov    edx,0x1
    0x2cd05f8: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd05fd: add    rax,r15
    0x2cd0600: test   bl,0x1
    0x2cd0603: je     2cd060d
    0x2cd0605: mov    rcx,QWORD PTR [rax]
    0x2cd0608: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd060d: mov    rdi,rax
    0x2cd0610: call   rbx
    0x2cd0612: mov    rdi,r14
    0x2cd0615: mov    esi,eax
    0x2cd0617: call   1f0ddf0 <void GameCore::Lua::Args::pushValue<GameCore::Notifications::Types>(lua_State*, GameCore::Notifications::Types)@plt>
    0x2cd061c: mov    eax,0x1
    0x2cd0621: pop    rbx
    0x2cd0622: pop    r14
    0x2cd0624: pop    r15
    0x2cd0626: ret
    */
    throw "TODO: reconstruct 0x2cd05e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>
// XP2 pending 0x2cdbbb0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Manager::* func)() const) {
    /* XP2 assembly
    0x2cdbbb0: push   r15
    0x2cdbbb2: push   r14
    0x2cdbbb4: push   rbx
    0x2cdbbb5: mov    r15,rdx
    0x2cdbbb8: mov    rbx,rsi
    0x2cdbbbb: mov    r14,rdi
    0x2cdbbbe: call   1faae00 <GameCore::Lua::IPlayerManager::GetInstance(lua_State*, int)@plt>
    0x2cdbbc3: add    rax,r15
    0x2cdbbc6: test   bl,0x1
    0x2cdbbc9: je     2cdbbd3
    0x2cdbbcb: mov    rcx,QWORD PTR [rax]
    0x2cdbbce: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cdbbd3: mov    rdi,rax
    0x2cdbbd6: call   rbx
    0x2cdbbd8: mov    rdi,r14
    0x2cdbbdb: mov    esi,eax
    0x2cdbbdd: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cdbbe2: mov    eax,0x1
    0x2cdbbe7: pop    rbx
    0x2cdbbe8: pop    r14
    0x2cdbbea: pop    r15
    0x2cdbbec: ret
    */
    throw "TODO: reconstruct 0x2cdbbb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>
// XP2 pending 0x2cdcb80
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Stats::* func)() const) {
    /* XP2 assembly
    0x2cdcb80: push   r15
    0x2cdcb82: push   r14
    0x2cdcb84: push   rbx
    0x2cdcb85: mov    r15,rdx
    0x2cdcb88: mov    rbx,rsi
    0x2cdcb8b: mov    r14,rdi
    0x2cdcb8e: mov    esi,0x1
    0x2cdcb93: mov    edx,0x1
    0x2cdcb98: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdcb9d: add    rax,r15
    0x2cdcba0: test   bl,0x1
    0x2cdcba3: je     2cdcbad
    0x2cdcba5: mov    rcx,QWORD PTR [rax]
    0x2cdcba8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cdcbad: mov    rdi,rax
    0x2cdcbb0: call   rbx
    0x2cdcbb2: mov    rdi,r14
    0x2cdcbb5: mov    esi,eax
    0x2cdcbb7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cdcbbc: mov    eax,0x1
    0x2cdcbc1: pop    rbx
    0x2cdcbc2: pop    r14
    0x2cdcbc4: pop    r15
    0x2cdcbc6: ret
    */
    throw "TODO: reconstruct 0x2cdcb80";
}
// XP2 pending 0x2cdcb00
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int, GameCore::ReligionTypes>(lua_State * L, int (GameCore::Player::Stats::* func)(GameCore::ReligionTypes) const) {
    /* XP2 assembly
    0x2cdcb00: push   rbp
    0x2cdcb01: push   r15
    0x2cdcb03: push   r14
    0x2cdcb05: push   r12
    0x2cdcb07: push   rbx
    0x2cdcb08: mov    r12,rdx
    0x2cdcb0b: mov    rbx,rsi
    0x2cdcb0e: mov    r14,rdi
    0x2cdcb11: call   1f6c200 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetStartingArgIndex()@plt>
    0x2cdcb16: mov    r15d,eax
    0x2cdcb19: mov    esi,0x1
    0x2cdcb1e: mov    edx,0x1
    0x2cdcb23: mov    rdi,r14
    0x2cdcb26: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdcb2b: mov    rbp,rax
    0x2cdcb2e: add    rbp,r12
    0x2cdcb31: test   bl,0x1
    0x2cdcb34: je     2cdcb3f
    0x2cdcb36: mov    rax,QWORD PTR [rbp+0x0]
    0x2cdcb3a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cdcb3f: mov    rdi,r14
    0x2cdcb42: mov    esi,r15d
    0x2cdcb45: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x2cdcb4a: mov    rdi,rbp
    0x2cdcb4d: mov    esi,eax
    0x2cdcb4f: call   rbx
    0x2cdcb51: mov    rdi,r14
    0x2cdcb54: mov    esi,eax
    0x2cdcb56: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cdcb5b: mov    eax,0x1
    0x2cdcb60: pop    rbx
    0x2cdcb61: pop    r12
    0x2cdcb63: pop    r14
    0x2cdcb65: pop    r15
    0x2cdcb67: pop    rbp
    0x2cdcb68: ret
    */
    throw "TODO: reconstruct 0x2cdcb00";
}
// XP2 pending 0x2cdcbd0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int>(lua_State * L, void (GameCore::Player::Stats::* func)(int)) {
    /* XP2 assembly
    0x2cdcbd0: push   rbp
    0x2cdcbd1: push   r15
    0x2cdcbd3: push   r14
    0x2cdcbd5: push   r12
    0x2cdcbd7: push   rbx
    0x2cdcbd8: mov    r12,rdx
    0x2cdcbdb: mov    rbx,rsi
    0x2cdcbde: mov    r14,rdi
    0x2cdcbe1: call   1f6c200 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetStartingArgIndex()@plt>
    0x2cdcbe6: mov    r15d,eax
    0x2cdcbe9: mov    esi,0x1
    0x2cdcbee: mov    edx,0x1
    0x2cdcbf3: mov    rdi,r14
    0x2cdcbf6: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdcbfb: mov    rbp,rax
    0x2cdcbfe: add    rbp,r12
    0x2cdcc01: test   bl,0x1
    0x2cdcc04: je     2cdcc0f
    0x2cdcc06: mov    rax,QWORD PTR [rbp+0x0]
    0x2cdcc0a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cdcc0f: mov    rdi,r14
    0x2cdcc12: mov    esi,r15d
    0x2cdcc15: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2cdcc1a: mov    rdi,rbp
    0x2cdcc1d: mov    esi,eax
    0x2cdcc1f: call   rbx
    0x2cdcc21: xor    eax,eax
    0x2cdcc23: pop    rbx
    0x2cdcc24: pop    r12
    0x2cdcc26: pop    r14
    0x2cdcc28: pop    r15
    0x2cdcc2a: pop    rbp
    0x2cdcc2b: ret
    */
    throw "TODO: reconstruct 0x2cdcbd0";
}
// XP2 pending 0x2cebbf0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<FixedPointT<8> >(lua_State * L, void (GameCore::Player::Stats::* func)(FixedPointT<8>)) {
    /* XP2 assembly
    0x2cebbf0: push   rbp
    0x2cebbf1: push   r15
    0x2cebbf3: push   r14
    0x2cebbf5: push   r12
    0x2cebbf7: push   rbx
    0x2cebbf8: sub    rsp,0x10
    0x2cebbfc: mov    r12,rdx
    0x2cebbff: mov    rbx,rsi
    0x2cebc02: mov    r14,rdi
    0x2cebc05: call   1f6c200 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetStartingArgIndex()@plt>
    0x2cebc0a: mov    r15d,eax
    0x2cebc0d: mov    esi,0x1
    0x2cebc12: mov    edx,0x1
    0x2cebc17: mov    rdi,r14
    0x2cebc1a: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cebc1f: mov    rbp,rax
    0x2cebc22: add    rbp,r12
    0x2cebc25: test   bl,0x1
    0x2cebc28: je     2cebc33
    0x2cebc2a: mov    rax,QWORD PTR [rbp+0x0]
    0x2cebc2e: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cebc33: lea    r12,[rsp+0x8]
    0x2cebc38: mov    rdi,r12
    0x2cebc3b: mov    rsi,r14
    0x2cebc3e: mov    edx,r15d
    0x2cebc41: call   1fb3850 <FixedPointT<8u> GameCore::Lua::Args::toValue<FixedPointT<8u> >(lua_State*, int)@plt>
    0x2cebc46: mov    rdi,rbp
    0x2cebc49: mov    rsi,r12
    0x2cebc4c: call   rbx
    0x2cebc4e: xor    eax,eax
    0x2cebc50: add    rsp,0x10
    0x2cebc54: pop    rbx
    0x2cebc55: pop    r12
    0x2cebc57: pop    r14
    0x2cebc59: pop    r15
    0x2cebc5b: pop    rbp
    0x2cebc5c: ret
    */
    throw "TODO: reconstruct 0x2cebbf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>
// XP2 pending 0x2cdd410
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Techs::* func)() const) {
    /* XP2 assembly
    0x2cdd410: push   r15
    0x2cdd412: push   r14
    0x2cdd414: push   rbx
    0x2cdd415: sub    rsp,0x10
    0x2cdd419: mov    r15,rdx
    0x2cdd41c: mov    rbx,rsi
    0x2cdd41f: mov    r14,rdi
    0x2cdd422: mov    esi,0x1
    0x2cdd427: mov    edx,0x1
    0x2cdd42c: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd431: add    rax,r15
    0x2cdd434: test   bl,0x1
    0x2cdd437: je     2cdd441
    0x2cdd439: mov    rcx,QWORD PTR [rax]
    0x2cdd43c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cdd441: lea    r15,[rsp+0x8]
    0x2cdd446: mov    rdi,r15
    0x2cdd449: mov    rsi,rax
    0x2cdd44c: call   rbx
    0x2cdd44e: mov    rdi,r14
    0x2cdd451: mov    rsi,r15
    0x2cdd454: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2cdd459: mov    eax,0x1
    0x2cdd45e: add    rsp,0x10
    0x2cdd462: pop    rbx
    0x2cdd463: pop    r14
    0x2cdd465: pop    r15
    0x2cdd467: ret
    */
    throw "TODO: reconstruct 0x2cdd410";
}
// XP2 pending 0x2cdd4f0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes>(lua_State * L, GameCore::TechTypes (GameCore::Player::Techs::* func)() const) {
    /* XP2 assembly
    0x2cdd4f0: push   r15
    0x2cdd4f2: push   r14
    0x2cdd4f4: push   rbx
    0x2cdd4f5: mov    r15,rdx
    0x2cdd4f8: mov    rbx,rsi
    0x2cdd4fb: mov    r14,rdi
    0x2cdd4fe: mov    esi,0x1
    0x2cdd503: mov    edx,0x1
    0x2cdd508: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd50d: add    rax,r15
    0x2cdd510: test   bl,0x1
    0x2cdd513: je     2cdd51d
    0x2cdd515: mov    rcx,QWORD PTR [rax]
    0x2cdd518: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cdd51d: mov    rdi,rax
    0x2cdd520: call   rbx
    0x2cdd522: mov    rdi,r14
    0x2cdd525: mov    esi,eax
    0x2cdd527: call   1e2dc70 <void GameCore::Lua::Args::pushValue<GameCore::TechTypes>(lua_State*, GameCore::TechTypes)@plt>
    0x2cdd52c: mov    eax,0x1
    0x2cdd531: pop    rbx
    0x2cdd532: pop    r14
    0x2cdd534: pop    r15
    0x2cdd536: ret
    */
    throw "TODO: reconstruct 0x2cdd4f0";
}
// XP2 pending 0x2cdd540
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<int, GameCore::TechTypes>(lua_State * L, int (GameCore::Player::Techs::* func)(GameCore::TechTypes) const) {
    /* XP2 assembly
    0x2cdd540: push   rbp
    0x2cdd541: push   r15
    0x2cdd543: push   r14
    0x2cdd545: push   r12
    0x2cdd547: push   rbx
    0x2cdd548: mov    r12,rdx
    0x2cdd54b: mov    rbx,rsi
    0x2cdd54e: mov    r14,rdi
    0x2cdd551: call   1e3b980 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetStartingArgIndex()@plt>
    0x2cdd556: mov    r15d,eax
    0x2cdd559: mov    esi,0x1
    0x2cdd55e: mov    edx,0x1
    0x2cdd563: mov    rdi,r14
    0x2cdd566: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd56b: mov    rbp,rax
    0x2cdd56e: add    rbp,r12
    0x2cdd571: test   bl,0x1
    0x2cdd574: je     2cdd57f
    0x2cdd576: mov    rax,QWORD PTR [rbp+0x0]
    0x2cdd57a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cdd57f: mov    rdi,r14
    0x2cdd582: mov    esi,r15d
    0x2cdd585: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x2cdd58a: mov    rdi,rbp
    0x2cdd58d: mov    esi,eax
    0x2cdd58f: call   rbx
    0x2cdd591: mov    rdi,r14
    0x2cdd594: mov    esi,eax
    0x2cdd596: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cdd59b: mov    eax,0x1
    0x2cdd5a0: pop    rbx
    0x2cdd5a1: pop    r12
    0x2cdd5a3: pop    r14
    0x2cdd5a5: pop    r15
    0x2cdd5a7: pop    rbp
    0x2cdd5a8: ret
    */
    throw "TODO: reconstruct 0x2cdd540";
}
// XP2 pending 0x2cdd5b0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<FixedPointT<8>, GameCore::TechTypes>(lua_State * L, FixedPointT<8> (GameCore::Player::Techs::* func)(GameCore::TechTypes) const) {
    /* XP2 assembly
    0x2cdd5b0: push   rbp
    0x2cdd5b1: push   r15
    0x2cdd5b3: push   r14
    0x2cdd5b5: push   r12
    0x2cdd5b7: push   rbx
    0x2cdd5b8: sub    rsp,0x10
    0x2cdd5bc: mov    r12,rdx
    0x2cdd5bf: mov    rbx,rsi
    0x2cdd5c2: mov    r14,rdi
    0x2cdd5c5: call   1e3b980 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetStartingArgIndex()@plt>
    0x2cdd5ca: mov    r15d,eax
    0x2cdd5cd: mov    esi,0x1
    0x2cdd5d2: mov    edx,0x1
    0x2cdd5d7: mov    rdi,r14
    0x2cdd5da: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd5df: mov    rbp,rax
    0x2cdd5e2: add    rbp,r12
    0x2cdd5e5: test   bl,0x1
    0x2cdd5e8: je     2cdd5f3
    0x2cdd5ea: mov    rax,QWORD PTR [rbp+0x0]
    0x2cdd5ee: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cdd5f3: mov    rdi,r14
    0x2cdd5f6: mov    esi,r15d
    0x2cdd5f9: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x2cdd5fe: lea    r15,[rsp+0x8]
    0x2cdd603: mov    rdi,r15
    0x2cdd606: mov    rsi,rbp
    0x2cdd609: mov    edx,eax
    0x2cdd60b: call   rbx
    0x2cdd60d: mov    rdi,r14
    0x2cdd610: mov    rsi,r15
    0x2cdd613: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2cdd618: mov    eax,0x1
    0x2cdd61d: add    rsp,0x10
    0x2cdd621: pop    rbx
    0x2cdd622: pop    r12
    0x2cdd624: pop    r14
    0x2cdd626: pop    r15
    0x2cdd628: pop    rbp
    0x2cdd629: ret
    */
    throw "TODO: reconstruct 0x2cdd5b0";
}
// XP2 pending 0x2cdd630
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State * L, bool (GameCore::Player::Techs::* func)(GameCore::TechTypes) const) {
    /* XP2 assembly
    0x2cdd630: push   rbp
    0x2cdd631: push   r15
    0x2cdd633: push   r14
    0x2cdd635: push   r12
    0x2cdd637: push   rbx
    0x2cdd638: mov    r12,rdx
    0x2cdd63b: mov    rbx,rsi
    0x2cdd63e: mov    r14,rdi
    0x2cdd641: call   1e3b980 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetStartingArgIndex()@plt>
    0x2cdd646: mov    r15d,eax
    0x2cdd649: mov    esi,0x1
    0x2cdd64e: mov    edx,0x1
    0x2cdd653: mov    rdi,r14
    0x2cdd656: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd65b: mov    rbp,rax
    0x2cdd65e: add    rbp,r12
    0x2cdd661: test   bl,0x1
    0x2cdd664: je     2cdd66f
    0x2cdd666: mov    rax,QWORD PTR [rbp+0x0]
    0x2cdd66a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cdd66f: mov    rdi,r14
    0x2cdd672: mov    esi,r15d
    0x2cdd675: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x2cdd67a: mov    rdi,rbp
    0x2cdd67d: mov    esi,eax
    0x2cdd67f: call   rbx
    0x2cdd681: movzx  esi,al
    0x2cdd684: mov    rdi,r14
    0x2cdd687: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cdd68c: mov    eax,0x1
    0x2cdd691: pop    rbx
    0x2cdd692: pop    r12
    0x2cdd694: pop    r14
    0x2cdd696: pop    r15
    0x2cdd698: pop    rbp
    0x2cdd699: ret
    */
    throw "TODO: reconstruct 0x2cdd630";
}
// XP2 pending 0x2cdd470
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes>(lua_State * L, bool (GameCore::Player::Techs::* func)(GameCore::TechTypes)) {
    /* XP2 assembly
    0x2cdd470: push   rbp
    0x2cdd471: push   r15
    0x2cdd473: push   r14
    0x2cdd475: push   r12
    0x2cdd477: push   rbx
    0x2cdd478: mov    r12,rdx
    0x2cdd47b: mov    rbx,rsi
    0x2cdd47e: mov    r14,rdi
    0x2cdd481: call   1e3b980 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetStartingArgIndex()@plt>
    0x2cdd486: mov    r15d,eax
    0x2cdd489: mov    esi,0x1
    0x2cdd48e: mov    edx,0x1
    0x2cdd493: mov    rdi,r14
    0x2cdd496: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd49b: mov    rbp,rax
    0x2cdd49e: add    rbp,r12
    0x2cdd4a1: test   bl,0x1
    0x2cdd4a4: je     2cdd4af
    0x2cdd4a6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cdd4aa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cdd4af: mov    rdi,r14
    0x2cdd4b2: mov    esi,r15d
    0x2cdd4b5: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x2cdd4ba: mov    rdi,rbp
    0x2cdd4bd: mov    esi,eax
    0x2cdd4bf: call   rbx
    0x2cdd4c1: movzx  esi,al
    0x2cdd4c4: mov    rdi,r14
    0x2cdd4c7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cdd4cc: mov    eax,0x1
    0x2cdd4d1: pop    rbx
    0x2cdd4d2: pop    r12
    0x2cdd4d4: pop    r14
    0x2cdd4d6: pop    r15
    0x2cdd4d8: pop    rbp
    0x2cdd4d9: ret
    */
    throw "TODO: reconstruct 0x2cdd470";
}
// XP2 pending 0x2cdd870
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, FixedPointT<8> >(lua_State * L, bool (GameCore::Player::Techs::* func)(FixedPointT<8>)) {
    /* XP2 assembly
    0x2cdd870: push   rbp
    0x2cdd871: push   r15
    0x2cdd873: push   r14
    0x2cdd875: push   r12
    0x2cdd877: push   rbx
    0x2cdd878: sub    rsp,0x10
    0x2cdd87c: mov    r12,rdx
    0x2cdd87f: mov    rbx,rsi
    0x2cdd882: mov    r14,rdi
    0x2cdd885: call   1e3b980 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetStartingArgIndex()@plt>
    0x2cdd88a: mov    r15d,eax
    0x2cdd88d: mov    esi,0x1
    0x2cdd892: mov    edx,0x1
    0x2cdd897: mov    rdi,r14
    0x2cdd89a: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd89f: mov    rbp,rax
    0x2cdd8a2: add    rbp,r12
    0x2cdd8a5: test   bl,0x1
    0x2cdd8a8: je     2cdd8b3
    0x2cdd8aa: mov    rax,QWORD PTR [rbp+0x0]
    0x2cdd8ae: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cdd8b3: lea    r12,[rsp+0x8]
    0x2cdd8b8: mov    rdi,r12
    0x2cdd8bb: mov    rsi,r14
    0x2cdd8be: mov    edx,r15d
    0x2cdd8c1: call   1fb3850 <FixedPointT<8u> GameCore::Lua::Args::toValue<FixedPointT<8u> >(lua_State*, int)@plt>
    0x2cdd8c6: mov    rdi,rbp
    0x2cdd8c9: mov    rsi,r12
    0x2cdd8cc: call   rbx
    0x2cdd8ce: movzx  esi,al
    0x2cdd8d1: mov    rdi,r14
    0x2cdd8d4: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cdd8d9: mov    eax,0x1
    0x2cdd8de: add    rsp,0x10
    0x2cdd8e2: pop    rbx
    0x2cdd8e3: pop    r12
    0x2cdd8e5: pop    r14
    0x2cdd8e7: pop    r15
    0x2cdd8e9: pop    rbp
    0x2cdd8ea: ret
    */
    throw "TODO: reconstruct 0x2cdd870";
}
// XP2 pending 0x2cdd7e0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<bool, GameCore::TechTypes, FixedPointT<8> >(lua_State * L, bool (GameCore::Player::Techs::* func)(GameCore::TechTypes, FixedPointT<8>)) {
    /* XP2 assembly
    0x2cdd7e0: push   rbp
    0x2cdd7e1: push   r15
    0x2cdd7e3: push   r14
    0x2cdd7e5: push   r13
    0x2cdd7e7: push   r12
    0x2cdd7e9: push   rbx
    0x2cdd7ea: push   rax
    0x2cdd7eb: mov    r12,rdx
    0x2cdd7ee: mov    r14,rsi
    0x2cdd7f1: mov    r15,rdi
    0x2cdd7f4: call   1e3b980 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetStartingArgIndex()@plt>
    0x2cdd7f9: mov    ebp,eax
    0x2cdd7fb: mov    esi,0x1
    0x2cdd800: mov    edx,0x1
    0x2cdd805: mov    rdi,r15
    0x2cdd808: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd80d: mov    rbx,rax
    0x2cdd810: add    rbx,r12
    0x2cdd813: test   r14b,0x1
    0x2cdd817: je     2cdd821
    0x2cdd819: mov    rax,QWORD PTR [rbx]
    0x2cdd81c: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cdd821: mov    rdi,r15
    0x2cdd824: mov    esi,ebp
    0x2cdd826: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x2cdd82b: mov    r12d,eax
    0x2cdd82e: add    ebp,0x1
    0x2cdd831: mov    r13,rsp
    0x2cdd834: mov    rdi,r13
    0x2cdd837: mov    rsi,r15
    0x2cdd83a: mov    edx,ebp
    0x2cdd83c: call   1fb3850 <FixedPointT<8u> GameCore::Lua::Args::toValue<FixedPointT<8u> >(lua_State*, int)@plt>
    0x2cdd841: mov    rdi,rbx
    0x2cdd844: mov    esi,r12d
    0x2cdd847: mov    rdx,r13
    0x2cdd84a: call   r14
    0x2cdd84d: movzx  esi,al
    0x2cdd850: mov    rdi,r15
    0x2cdd853: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cdd858: mov    eax,0x1
    0x2cdd85d: add    rsp,0x8
    0x2cdd861: pop    rbx
    0x2cdd862: pop    r12
    0x2cdd864: pop    r13
    0x2cdd866: pop    r14
    0x2cdd868: pop    r15
    0x2cdd86a: pop    rbp
    0x2cdd86b: ret
    */
    throw "TODO: reconstruct 0x2cdd7e0";
}
// XP2 pending 0x2cdd780
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes>(lua_State * L, void (GameCore::Player::Techs::* func)(GameCore::TechTypes)) {
    /* XP2 assembly
    0x2cdd780: push   rbp
    0x2cdd781: push   r15
    0x2cdd783: push   r14
    0x2cdd785: push   r12
    0x2cdd787: push   rbx
    0x2cdd788: mov    r12,rdx
    0x2cdd78b: mov    rbx,rsi
    0x2cdd78e: mov    r14,rdi
    0x2cdd791: call   1e3b980 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetStartingArgIndex()@plt>
    0x2cdd796: mov    r15d,eax
    0x2cdd799: mov    esi,0x1
    0x2cdd79e: mov    edx,0x1
    0x2cdd7a3: mov    rdi,r14
    0x2cdd7a6: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd7ab: mov    rbp,rax
    0x2cdd7ae: add    rbp,r12
    0x2cdd7b1: test   bl,0x1
    0x2cdd7b4: je     2cdd7bf
    0x2cdd7b6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cdd7ba: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cdd7bf: mov    rdi,r14
    0x2cdd7c2: mov    esi,r15d
    0x2cdd7c5: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x2cdd7ca: mov    rdi,rbp
    0x2cdd7cd: mov    esi,eax
    0x2cdd7cf: call   rbx
    0x2cdd7d1: xor    eax,eax
    0x2cdd7d3: pop    rbx
    0x2cdd7d4: pop    r12
    0x2cdd7d6: pop    r14
    0x2cdd7d8: pop    r15
    0x2cdd7da: pop    rbp
    0x2cdd7db: ret
    */
    throw "TODO: reconstruct 0x2cdd780";
}
// XP2 pending 0x2cdd6a0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes, bool>(lua_State * L, void (GameCore::Player::Techs::* func)(GameCore::TechTypes, bool)) {
    /* XP2 assembly
    0x2cdd6a0: push   rbp
    0x2cdd6a1: push   r15
    0x2cdd6a3: push   r14
    0x2cdd6a5: push   r12
    0x2cdd6a7: push   rbx
    0x2cdd6a8: mov    r12,rdx
    0x2cdd6ab: mov    r14,rsi
    0x2cdd6ae: mov    r15,rdi
    0x2cdd6b1: call   1e3b980 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetStartingArgIndex()@plt>
    0x2cdd6b6: mov    ebp,eax
    0x2cdd6b8: mov    esi,0x1
    0x2cdd6bd: mov    edx,0x1
    0x2cdd6c2: mov    rdi,r15
    0x2cdd6c5: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd6ca: mov    rbx,rax
    0x2cdd6cd: add    rbx,r12
    0x2cdd6d0: test   r14b,0x1
    0x2cdd6d4: je     2cdd6de
    0x2cdd6d6: mov    rax,QWORD PTR [rbx]
    0x2cdd6d9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cdd6de: mov    rdi,r15
    0x2cdd6e1: mov    esi,ebp
    0x2cdd6e3: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x2cdd6e8: mov    r12d,eax
    0x2cdd6eb: add    ebp,0x1
    0x2cdd6ee: mov    rdi,r15
    0x2cdd6f1: mov    esi,ebp
    0x2cdd6f3: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cdd6f8: movzx  edx,al
    0x2cdd6fb: mov    rdi,rbx
    0x2cdd6fe: mov    esi,r12d
    0x2cdd701: call   r14
    0x2cdd704: xor    eax,eax
    0x2cdd706: pop    rbx
    0x2cdd707: pop    r12
    0x2cdd709: pop    r14
    0x2cdd70b: pop    r15
    0x2cdd70d: pop    rbp
    0x2cdd70e: ret
    */
    throw "TODO: reconstruct 0x2cdd6a0";
}
// XP2 pending 0x2cdd710
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::BasicLuaMethod<GameCore::TechTypes, GameCore::BoostSource>(lua_State * L, void (GameCore::Player::Techs::* func)(GameCore::TechTypes, GameCore::BoostSource)) {
    /* XP2 assembly
    0x2cdd710: push   rbp
    0x2cdd711: push   r15
    0x2cdd713: push   r14
    0x2cdd715: push   r12
    0x2cdd717: push   rbx
    0x2cdd718: mov    r12,rdx
    0x2cdd71b: mov    r14,rsi
    0x2cdd71e: mov    r15,rdi
    0x2cdd721: call   1e3b980 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetStartingArgIndex()@plt>
    0x2cdd726: mov    ebp,eax
    0x2cdd728: mov    esi,0x1
    0x2cdd72d: mov    edx,0x1
    0x2cdd732: mov    rdi,r15
    0x2cdd735: call   1fa36a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdd73a: mov    rbx,rax
    0x2cdd73d: add    rbx,r12
    0x2cdd740: test   r14b,0x1
    0x2cdd744: je     2cdd74e
    0x2cdd746: mov    rax,QWORD PTR [rbx]
    0x2cdd749: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cdd74e: mov    rdi,r15
    0x2cdd751: mov    esi,ebp
    0x2cdd753: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x2cdd758: mov    r12d,eax
    0x2cdd75b: add    ebp,0x1
    0x2cdd75e: mov    rdi,r15
    0x2cdd761: mov    esi,ebp
    0x2cdd763: call   1ecc830 <GameCore::BoostSource GameCore::Lua::Args::toValue<GameCore::BoostSource>(lua_State*, int)@plt>
    0x2cdd768: mov    rdi,rbx
    0x2cdd76b: mov    esi,r12d
    0x2cdd76e: mov    edx,eax
    0x2cdd770: call   r14
    0x2cdd773: xor    eax,eax
    0x2cdd775: pop    rbx
    0x2cdd776: pop    r12
    0x2cdd778: pop    r14
    0x2cdd77a: pop    r15
    0x2cdd77c: pop    rbp
    0x2cdd77d: ret
    */
    throw "TODO: reconstruct 0x2cdd710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>
// XP2 pending 0x2cddf20
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Treasury::* func)() const) {
    /* XP2 assembly
    0x2cddf20: push   r15
    0x2cddf22: push   r14
    0x2cddf24: push   rbx
    0x2cddf25: sub    rsp,0x10
    0x2cddf29: mov    r15,rdx
    0x2cddf2c: mov    rbx,rsi
    0x2cddf2f: mov    r14,rdi
    0x2cddf32: mov    esi,0x1
    0x2cddf37: mov    edx,0x1
    0x2cddf3c: call   1e70fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::GetInstance(lua_State*, int, bool)@plt>
    0x2cddf41: add    rax,r15
    0x2cddf44: test   bl,0x1
    0x2cddf47: je     2cddf51
    0x2cddf49: mov    rcx,QWORD PTR [rax]
    0x2cddf4c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cddf51: lea    r15,[rsp+0x8]
    0x2cddf56: mov    rdi,r15
    0x2cddf59: mov    rsi,rax
    0x2cddf5c: call   rbx
    0x2cddf5e: mov    rdi,r14
    0x2cddf61: mov    rsi,r15
    0x2cddf64: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2cddf69: mov    eax,0x1
    0x2cddf6e: add    rsp,0x10
    0x2cddf72: pop    rbx
    0x2cddf73: pop    r14
    0x2cddf75: pop    r15
    0x2cddf77: ret
    */
    throw "TODO: reconstruct 0x2cddf20";
}
// XP2 pending 0x2cde000
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Treasury::* func)() const) {
    /* XP2 assembly
    0x2cde000: push   r15
    0x2cde002: push   r14
    0x2cde004: push   rbx
    0x2cde005: mov    r15,rdx
    0x2cde008: mov    rbx,rsi
    0x2cde00b: mov    r14,rdi
    0x2cde00e: mov    esi,0x1
    0x2cde013: mov    edx,0x1
    0x2cde018: call   1e70fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde01d: add    rax,r15
    0x2cde020: test   bl,0x1
    0x2cde023: je     2cde02d
    0x2cde025: mov    rcx,QWORD PTR [rax]
    0x2cde028: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cde02d: mov    rdi,rax
    0x2cde030: call   rbx
    0x2cde032: mov    rdi,r14
    0x2cde035: mov    esi,eax
    0x2cde037: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cde03c: mov    eax,0x1
    0x2cde041: pop    rbx
    0x2cde042: pop    r14
    0x2cde044: pop    r15
    0x2cde046: ret
    */
    throw "TODO: reconstruct 0x2cde000";
}
// XP2 pending 0x2cddf80
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8> >(lua_State * L, void (GameCore::Player::Treasury::* func)(FixedPointT<8>)) {
    /* XP2 assembly
    0x2cddf80: push   rbp
    0x2cddf81: push   r15
    0x2cddf83: push   r14
    0x2cddf85: push   r12
    0x2cddf87: push   rbx
    0x2cddf88: sub    rsp,0x10
    0x2cddf8c: mov    r12,rdx
    0x2cddf8f: mov    rbx,rsi
    0x2cddf92: mov    r14,rdi
    0x2cddf95: call   1e5a9b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::GetStartingArgIndex()@plt>
    0x2cddf9a: mov    r15d,eax
    0x2cddf9d: mov    esi,0x1
    0x2cddfa2: mov    edx,0x1
    0x2cddfa7: mov    rdi,r14
    0x2cddfaa: call   1e70fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::GetInstance(lua_State*, int, bool)@plt>
    0x2cddfaf: mov    rbp,rax
    0x2cddfb2: add    rbp,r12
    0x2cddfb5: test   bl,0x1
    0x2cddfb8: je     2cddfc3
    0x2cddfba: mov    rax,QWORD PTR [rbp+0x0]
    0x2cddfbe: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cddfc3: lea    r12,[rsp+0x8]
    0x2cddfc8: mov    rdi,r12
    0x2cddfcb: mov    rsi,r14
    0x2cddfce: mov    edx,r15d
    0x2cddfd1: call   1fb3850 <FixedPointT<8u> GameCore::Lua::Args::toValue<FixedPointT<8u> >(lua_State*, int)@plt>
    0x2cddfd6: mov    rdi,rbp
    0x2cddfd9: mov    rsi,r12
    0x2cddfdc: call   rbx
    0x2cddfde: xor    eax,eax
    0x2cddfe0: add    rsp,0x10
    0x2cddfe4: pop    rbx
    0x2cddfe5: pop    r12
    0x2cddfe7: pop    r14
    0x2cddfe9: pop    r15
    0x2cddfeb: pop    rbp
    0x2cddfec: ret
    */
    throw "TODO: reconstruct 0x2cddf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>
// XP2 pending 0x2cde5d0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod<bool, GameCore::UnitTypes>(lua_State * L, bool (GameCore::Player::Units::* func)(GameCore::UnitTypes) const) {
    /* XP2 assembly
    0x2cde5d0: push   rbp
    0x2cde5d1: push   r15
    0x2cde5d3: push   r14
    0x2cde5d5: push   r12
    0x2cde5d7: push   rbx
    0x2cde5d8: mov    r12,rdx
    0x2cde5db: mov    rbx,rsi
    0x2cde5de: mov    r14,rdi
    0x2cde5e1: call   1f1d8d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetStartingArgIndex()@plt>
    0x2cde5e6: mov    r15d,eax
    0x2cde5e9: mov    esi,0x1
    0x2cde5ee: mov    edx,0x1
    0x2cde5f3: mov    rdi,r14
    0x2cde5f6: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde5fb: mov    rbp,rax
    0x2cde5fe: add    rbp,r12
    0x2cde601: test   bl,0x1
    0x2cde604: je     2cde60f
    0x2cde606: mov    rax,QWORD PTR [rbp+0x0]
    0x2cde60a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cde60f: mov    rdi,r14
    0x2cde612: mov    esi,r15d
    0x2cde615: call   1f4b720 <GameCore::UnitTypes GameCore::Lua::Args::toValue<GameCore::UnitTypes>(lua_State*, int)@plt>
    0x2cde61a: mov    rdi,rbp
    0x2cde61d: mov    esi,eax
    0x2cde61f: call   rbx
    0x2cde621: movzx  esi,al
    0x2cde624: mov    rdi,r14
    0x2cde627: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cde62c: mov    eax,0x1
    0x2cde631: pop    rbx
    0x2cde632: pop    r12
    0x2cde634: pop    r14
    0x2cde636: pop    r15
    0x2cde638: pop    rbp
    0x2cde639: ret
    */
    throw "TODO: reconstruct 0x2cde5d0";
}
// XP2 pending 0x2cde6c0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod<int, GameCore::UnitTypes>(lua_State * L, int (GameCore::Player::Units::* func)(GameCore::UnitTypes)) {
    /* XP2 assembly
    0x2cde6c0: push   rbp
    0x2cde6c1: push   r15
    0x2cde6c3: push   r14
    0x2cde6c5: push   r12
    0x2cde6c7: push   rbx
    0x2cde6c8: mov    r12,rdx
    0x2cde6cb: mov    rbx,rsi
    0x2cde6ce: mov    r14,rdi
    0x2cde6d1: call   1f1d8d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetStartingArgIndex()@plt>
    0x2cde6d6: mov    r15d,eax
    0x2cde6d9: mov    esi,0x1
    0x2cde6de: mov    edx,0x1
    0x2cde6e3: mov    rdi,r14
    0x2cde6e6: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde6eb: mov    rbp,rax
    0x2cde6ee: add    rbp,r12
    0x2cde6f1: test   bl,0x1
    0x2cde6f4: je     2cde6ff
    0x2cde6f6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cde6fa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cde6ff: mov    rdi,r14
    0x2cde702: mov    esi,r15d
    0x2cde705: call   1f4b720 <GameCore::UnitTypes GameCore::Lua::Args::toValue<GameCore::UnitTypes>(lua_State*, int)@plt>
    0x2cde70a: mov    rdi,rbp
    0x2cde70d: mov    esi,eax
    0x2cde70f: call   rbx
    0x2cde711: mov    rdi,r14
    0x2cde714: mov    esi,eax
    0x2cde716: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cde71b: mov    eax,0x1
    0x2cde720: pop    rbx
    0x2cde721: pop    r12
    0x2cde723: pop    r14
    0x2cde725: pop    r15
    0x2cde727: pop    rbp
    0x2cde728: ret
    */
    throw "TODO: reconstruct 0x2cde6c0";
}
// XP2 pending 0x2cde730
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod(lua_State * L, void (GameCore::Player::Units::* func)()) {
    /* XP2 assembly
    0x2cde730: push   r14
    0x2cde732: push   rbx
    0x2cde733: push   rax
    0x2cde734: mov    r14,rdx
    0x2cde737: mov    rbx,rsi
    0x2cde73a: mov    esi,0x1
    0x2cde73f: mov    edx,0x1
    0x2cde744: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde749: add    rax,r14
    0x2cde74c: test   bl,0x1
    0x2cde74f: je     2cde759
    0x2cde751: mov    rcx,QWORD PTR [rax]
    0x2cde754: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cde759: mov    rdi,rax
    0x2cde75c: call   rbx
    0x2cde75e: xor    eax,eax
    0x2cde760: add    rsp,0x8
    0x2cde764: pop    rbx
    0x2cde765: pop    r14
    0x2cde767: ret
    */
    throw "TODO: reconstruct 0x2cde730";
}
// XP2 pending 0x2cde650
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod<GameCore::UnitTypes, bool>(lua_State * L, void (GameCore::Player::Units::* func)(GameCore::UnitTypes, bool)) {
    /* XP2 assembly
    0x2cde650: push   rbp
    0x2cde651: push   r15
    0x2cde653: push   r14
    0x2cde655: push   r12
    0x2cde657: push   rbx
    0x2cde658: mov    r12,rdx
    0x2cde65b: mov    r14,rsi
    0x2cde65e: mov    r15,rdi
    0x2cde661: call   1f1d8d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetStartingArgIndex()@plt>
    0x2cde666: mov    ebp,eax
    0x2cde668: mov    esi,0x1
    0x2cde66d: mov    edx,0x1
    0x2cde672: mov    rdi,r15
    0x2cde675: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde67a: mov    rbx,rax
    0x2cde67d: add    rbx,r12
    0x2cde680: test   r14b,0x1
    0x2cde684: je     2cde68e
    0x2cde686: mov    rax,QWORD PTR [rbx]
    0x2cde689: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cde68e: mov    rdi,r15
    0x2cde691: mov    esi,ebp
    0x2cde693: call   1f4b720 <GameCore::UnitTypes GameCore::Lua::Args::toValue<GameCore::UnitTypes>(lua_State*, int)@plt>
    0x2cde698: mov    r12d,eax
    0x2cde69b: add    ebp,0x1
    0x2cde69e: mov    rdi,r15
    0x2cde6a1: mov    esi,ebp
    0x2cde6a3: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cde6a8: movzx  edx,al
    0x2cde6ab: mov    rdi,rbx
    0x2cde6ae: mov    esi,r12d
    0x2cde6b1: call   r14
    0x2cde6b4: xor    eax,eax
    0x2cde6b6: pop    rbx
    0x2cde6b7: pop    r12
    0x2cde6b9: pop    r14
    0x2cde6bb: pop    r15
    0x2cde6bd: pop    rbp
    0x2cde6be: ret
    */
    throw "TODO: reconstruct 0x2cde650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>
// XP2 pending 0x2cdf670
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes>(lua_State * L, bool (GameCore::Quests::Manager::* func)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const) {
    /* XP2 assembly
    0x2cdf670: push   rbp
    0x2cdf671: push   r15
    0x2cdf673: push   r14
    0x2cdf675: push   r13
    0x2cdf677: push   r12
    0x2cdf679: push   rbx
    0x2cdf67a: push   rax
    0x2cdf67b: mov    r13,rdx
    0x2cdf67e: mov    r14,rsi
    0x2cdf681: mov    r15,rdi
    0x2cdf684: call   1f79940 <GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>::GetStartingArgIndex()@plt>
    0x2cdf689: mov    ebx,eax
    0x2cdf68b: mov    esi,0x1
    0x2cdf690: mov    edx,0x1
    0x2cdf695: mov    rdi,r15
    0x2cdf698: call   1f1b7f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdf69d: mov    r12,rax
    0x2cdf6a0: add    r12,r13
    0x2cdf6a3: test   r14b,0x1
    0x2cdf6a7: je     2cdf6b2
    0x2cdf6a9: mov    rax,QWORD PTR [r12]
    0x2cdf6ad: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cdf6b2: mov    rdi,r15
    0x2cdf6b5: mov    esi,ebx
    0x2cdf6b7: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cdf6bc: mov    r13d,eax
    0x2cdf6bf: lea    esi,[rbx+0x1]
    0x2cdf6c2: mov    rdi,r15
    0x2cdf6c5: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cdf6ca: mov    ebp,eax
    0x2cdf6cc: add    ebx,0x2
    0x2cdf6cf: mov    rdi,r15
    0x2cdf6d2: mov    esi,ebx
    0x2cdf6d4: call   1f1d9c0 <GameCore::QuestTypes GameCore::Lua::Args::toValue<GameCore::QuestTypes>(lua_State*, int)@plt>
    0x2cdf6d9: mov    rdi,r12
    0x2cdf6dc: mov    esi,r13d
    0x2cdf6df: mov    edx,ebp
    0x2cdf6e1: mov    ecx,eax
    0x2cdf6e3: call   r14
    0x2cdf6e6: movzx  esi,al
    0x2cdf6e9: mov    rdi,r15
    0x2cdf6ec: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cdf6f1: mov    eax,0x1
    0x2cdf6f6: add    rsp,0x8
    0x2cdf6fa: pop    rbx
    0x2cdf6fb: pop    r12
    0x2cdf6fd: pop    r13
    0x2cdf6ff: pop    r14
    0x2cdf701: pop    r15
    0x2cdf703: pop    rbp
    0x2cdf704: ret
    */
    throw "TODO: reconstruct 0x2cdf670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>
// XP2 pending 0x2ce66c0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::BasicLuaMethod<int>(lua_State * L, int (GameCore::Unit::RockBand::* func)() const) {
    /* XP2 assembly
    0x2ce66c0: push   r15
    0x2ce66c2: push   r14
    0x2ce66c4: push   rbx
    0x2ce66c5: mov    r15,rdx
    0x2ce66c8: mov    rbx,rsi
    0x2ce66cb: mov    r14,rdi
    0x2ce66ce: mov    esi,0x1
    0x2ce66d3: mov    edx,0x1
    0x2ce66d8: call   1e89a10 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce66dd: add    rax,r15
    0x2ce66e0: test   bl,0x1
    0x2ce66e3: je     2ce66ed
    0x2ce66e5: mov    rcx,QWORD PTR [rax]
    0x2ce66e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce66ed: mov    rdi,rax
    0x2ce66f0: call   rbx
    0x2ce66f2: mov    rdi,r14
    0x2ce66f5: mov    esi,eax
    0x2ce66f7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ce66fc: mov    eax,0x1
    0x2ce6701: pop    rbx
    0x2ce6702: pop    r14
    0x2ce6704: pop    r15
    0x2ce6706: ret
    */
    throw "TODO: reconstruct 0x2ce66c0";
}
// XP2 pending 0x2ce6800
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Unit::RockBand::* func)() const) {
    /* XP2 assembly
    0x2ce6800: push   r15
    0x2ce6802: push   r14
    0x2ce6804: push   rbx
    0x2ce6805: mov    r15,rdx
    0x2ce6808: mov    rbx,rsi
    0x2ce680b: mov    r14,rdi
    0x2ce680e: mov    esi,0x1
    0x2ce6813: mov    edx,0x1
    0x2ce6818: call   1e89a10 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce681d: add    rax,r15
    0x2ce6820: test   bl,0x1
    0x2ce6823: je     2ce682d
    0x2ce6825: mov    rcx,QWORD PTR [rax]
    0x2ce6828: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce682d: mov    rdi,rax
    0x2ce6830: call   rbx
    0x2ce6832: movzx  esi,al
    0x2ce6835: mov    rdi,r14
    0x2ce6838: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ce683d: mov    eax,0x1
    0x2ce6842: pop    rbx
    0x2ce6843: pop    r14
    0x2ce6845: pop    r15
    0x2ce6847: ret
    */
    throw "TODO: reconstruct 0x2ce6800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>
// XP2 pending 0x2d42110
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::BasicLuaMethod<bool>(lua_State * L, bool (GameCore::WorldBuilder::Manager::* func)() const) {
    /* XP2 assembly
    0x2d42110: push   r15
    0x2d42112: push   r14
    0x2d42114: push   rbx
    0x2d42115: mov    r15,rdx
    0x2d42118: mov    rbx,rsi
    0x2d4211b: mov    r14,rdi
    0x2d4211e: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d42123: add    rax,r15
    0x2d42126: test   bl,0x1
    0x2d42129: je     2d42133
    0x2d4212b: mov    rcx,QWORD PTR [rax]
    0x2d4212e: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2d42133: mov    rdi,rax
    0x2d42136: call   rbx
    0x2d42138: movzx  esi,al
    0x2d4213b: mov    rdi,r14
    0x2d4213e: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2d42143: mov    eax,0x1
    0x2d42148: pop    rbx
    0x2d42149: pop    r14
    0x2d4214b: pop    r15
    0x2d4214d: ret
    */
    throw "TODO: reconstruct 0x2d42110";
}
// XP2 pending 0x2d42150
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::BasicLuaMethod<bool>(lua_State * L, void (GameCore::WorldBuilder::Manager::* func)(bool)) {
    /* XP2 assembly
    0x2d42150: push   rbp
    0x2d42151: push   r15
    0x2d42153: push   r14
    0x2d42155: push   r12
    0x2d42157: push   rbx
    0x2d42158: mov    rbp,rdx
    0x2d4215b: mov    r15,rsi
    0x2d4215e: mov    r14,rdi
    0x2d42161: call   1e4a8c0 <GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::GetStartingArgIndex()@plt>
    0x2d42166: mov    r12d,eax
    0x2d42169: call   1e48e40 <GameCore::Lua::IWorldBuilderManager::GetInstance(lua_State*, int)@plt>
    0x2d4216e: mov    rbx,rax
    0x2d42171: add    rbx,rbp
    0x2d42174: test   r15b,0x1
    0x2d42178: je     2d42182
    0x2d4217a: mov    rax,QWORD PTR [rbx]
    0x2d4217d: mov    r15,QWORD PTR [rax+r15*1-0x1]
    0x2d42182: mov    rdi,r14
    0x2d42185: mov    esi,r12d
    0x2d42188: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2d4218d: movzx  esi,al
    0x2d42190: mov    rdi,rbx
    0x2d42193: call   r15
    0x2d42196: xor    eax,eax
    0x2d42198: pop    rbx
    0x2d42199: pop    r12
    0x2d4219b: pop    r14
    0x2d4219d: pop    r15
    0x2d4219f: pop    rbp
    0x2d421a0: ret
    */
    throw "TODO: reconstruct 0x2d42150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>
// XP2 pending 0x2d421c0
int32 GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::BasicLuaMethod<bool>(lua_State * L, bool (GameCore::WorldBuilder::Manager::* func)() const) {
    /* XP2 assembly
    0x2d421c0: push   r15
    0x2d421c2: push   r14
    0x2d421c4: push   rbx
    0x2d421c5: mov    r15,rdx
    0x2d421c8: mov    rbx,rsi
    0x2d421cb: mov    r14,rdi
    0x2d421ce: call   1e5c7b0 <GameCore::Lua::IWorldBuilderManager_Inactive::GetInstance(lua_State*, int)@plt>
    0x2d421d3: add    rax,r15
    0x2d421d6: test   bl,0x1
    0x2d421d9: je     2d421e3
    0x2d421db: mov    rcx,QWORD PTR [rax]
    0x2d421de: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2d421e3: mov    rdi,rax
    0x2d421e6: call   rbx
    0x2d421e8: movzx  esi,al
    0x2d421eb: mov    rdi,r14
    0x2d421ee: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2d421f3: mov    eax,0x1
    0x2d421f8: pop    rbx
    0x2d421f9: pop    r14
    0x2d421fb: pop    r15
    0x2d421fd: ret
    */
    throw "TODO: reconstruct 0x2d421c0";
}
#endif // XP2 scaffold
