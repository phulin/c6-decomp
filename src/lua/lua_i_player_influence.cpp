
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerInfluence
// XP2 pending 0x2cda4b0
void GameCore::Lua::IPlayerInfluence::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cda4b0: push   rbp
    0x2cda4b1: push   rbx
    0x2cda4b2: push   rax
    0x2cda4b3: mov    ebp,esi
    0x2cda4b5: mov    rbx,rdi
    0x2cda4b8: mov    rsi,QWORD PTR [rip+0xe2c219]        # 3b066d8 <GameCore::Lua::IPlayerInfluence::lCanGiveInfluence(lua_State*)+0xe2bfb8>
    0x2cda4bf: lea    rcx,[rip+0x237355]        # 2f1181b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xbb>
    0x2cda4c6: xor    edx,edx
    0x2cda4c8: xor    r8d,r8d
    0x2cda4cb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda4d0: lea    rdx,[rip+0x237345]        # 2f1181c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xbc>
    0x2cda4d7: mov    rdi,rbx
    0x2cda4da: mov    esi,ebp
    0x2cda4dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda4e1: mov    rsi,QWORD PTR [rip+0xe43ef0]        # 3b1e3d8 <GameCore::Lua::IPlayerInfluence::lGiveFreeTokenToPlayer(lua_State*)+0xe43d08>
    0x2cda4e8: lea    rcx,[rip+0x2a7d79]        # 2f82268 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x88>
    0x2cda4ef: xor    edx,edx
    0x2cda4f1: xor    r8d,r8d
    0x2cda4f4: mov    rdi,rbx
    0x2cda4f7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda4fc: lea    rdx,[rip+0x2a7d66]        # 2f82269 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x89>
    0x2cda503: mov    rdi,rbx
    0x2cda506: mov    esi,ebp
    0x2cda508: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda50d: mov    rsi,QWORD PTR [rip+0xe2fee4]        # 3b0a3f8 <GameCore::Lua::IPlayerInfluence::lGetPointsEarned(lua_State*)+0xe2fcc8>
    0x2cda514: lea    rcx,[rip+0x237329]        # 2f11844 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xe4>
    0x2cda51b: xor    edx,edx
    0x2cda51d: xor    r8d,r8d
    0x2cda520: mov    rdi,rbx
    0x2cda523: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda528: lea    rdx,[rip+0x237316]        # 2f11845 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xe5>
    0x2cda52f: mov    rdi,rbx
    0x2cda532: mov    esi,ebp
    0x2cda534: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda539: mov    rsi,QWORD PTR [rip+0xe40f98]        # 3b1b4d8 <GameCore::Lua::IPlayerInfluence::lGetPointsPerTurn(lua_State*)+0xe40d98>
    0x2cda540: lea    rcx,[rip+0x236fe5]        # 2f1152c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>+0xcc>
    0x2cda547: xor    edx,edx
    0x2cda549: xor    r8d,r8d
    0x2cda54c: mov    rdi,rbx
    0x2cda54f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda554: lea    rdx,[rip+0x236fd2]        # 2f1152d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>+0xcd>
    0x2cda55b: mov    rdi,rbx
    0x2cda55e: mov    esi,ebp
    0x2cda560: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda565: mov    rsi,QWORD PTR [rip+0xe30324]        # 3b0a890 <GameCore::Lua::IPlayerInfluence::lGetPointsThreshold(lua_State*)+0xe30140>
    0x2cda56c: lea    rcx,[rip+0x2372e2]        # 2f11855 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xf5>
    0x2cda573: xor    edx,edx
    0x2cda575: xor    r8d,r8d
    0x2cda578: mov    rdi,rbx
    0x2cda57b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda580: lea    rdx,[rip+0x2372cf]        # 2f11856 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0xf6>
    0x2cda587: mov    rdi,rbx
    0x2cda58a: mov    esi,ebp
    0x2cda58c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda591: mov    rsi,QWORD PTR [rip+0xe3d6a8]        # 3b17c40 <GameCore::Lua::IPlayerInfluence::lGetTokensPerThreshold(lua_State*)+0xe3d4e0>
    0x2cda598: lea    rcx,[rip+0x2372ca]        # 2f11869 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x109>
    0x2cda59f: xor    edx,edx
    0x2cda5a1: xor    r8d,r8d
    0x2cda5a4: mov    rdi,rbx
    0x2cda5a7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda5ac: lea    rdx,[rip+0x2372b7]        # 2f1186a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x10a>
    0x2cda5b3: mov    rdi,rbx
    0x2cda5b6: mov    esi,ebp
    0x2cda5b8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda5bd: mov    rsi,QWORD PTR [rip+0xe2c204]        # 3b067c8 <GameCore::Lua::IPlayerInfluence::lGetTokensToGive(lua_State*)+0xe2c058>
    0x2cda5c4: lea    rcx,[rip+0x2372b5]        # 2f11880 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x120>
    0x2cda5cb: xor    edx,edx
    0x2cda5cd: xor    r8d,r8d
    0x2cda5d0: mov    rdi,rbx
    0x2cda5d3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda5d8: lea    rdx,[rip+0x2372a2]        # 2f11881 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x121>
    0x2cda5df: mov    rdi,rbx
    0x2cda5e2: mov    esi,ebp
    0x2cda5e4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda5e9: mov    rsi,QWORD PTR [rip+0xe3ef50]        # 3b19540 <GameCore::Lua::IPlayerInfluence::lChangeTokensToGive(lua_State*)+0xe3edc0>
    0x2cda5f0: lea    rcx,[rip+0x2a7c88]        # 2f8227f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x9f>
    0x2cda5f7: xor    edx,edx
    0x2cda5f9: xor    r8d,r8d
    0x2cda5fc: mov    rdi,rbx
    0x2cda5ff: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda604: lea    rdx,[rip+0x2a7c75]        # 2f82280 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0xa0>
    0x2cda60b: mov    rdi,rbx
    0x2cda60e: mov    esi,ebp
    0x2cda610: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda615: mov    rsi,QWORD PTR [rip+0xe3015c]        # 3b0a778 <GameCore::Lua::IPlayerInfluence::lCanReceiveInfluence(lua_State*)+0xe2ffe8>
    0x2cda61c: lea    rcx,[rip+0x2372c9]        # 2f118ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x18c>
    0x2cda623: xor    edx,edx
    0x2cda625: xor    r8d,r8d
    0x2cda628: mov    rdi,rbx
    0x2cda62b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda630: lea    rdx,[rip+0x2372b6]        # 2f118ed <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x18d>
    0x2cda637: mov    rdi,rbx
    0x2cda63a: mov    esi,ebp
    0x2cda63c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda641: mov    rsi,QWORD PTR [rip+0xe3ec48]        # 3b19290 <GameCore::Lua::IPlayerInfluence::lGetSuzerain(lua_State*)+0xe3eaf0>
    0x2cda648: lea    rcx,[rip+0x2372b2]        # 2f11901 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1a1>
    0x2cda64f: xor    edx,edx
    0x2cda651: xor    r8d,r8d
    0x2cda654: mov    rdi,rbx
    0x2cda657: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda65c: lea    rdx,[rip+0x23729f]        # 2f11902 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1a2>
    0x2cda663: mov    rdi,rbx
    0x2cda666: mov    esi,ebp
    0x2cda668: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda66d: mov    rsi,QWORD PTR [rip+0xe2b594]        # 3b05c08 <GameCore::Lua::IPlayerInfluence::lGetTokensReceived(lua_State*)+0xe2b458>
    0x2cda674: lea    rcx,[rip+0x237293]        # 2f1190e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1ae>
    0x2cda67b: xor    edx,edx
    0x2cda67d: xor    r8d,r8d
    0x2cda680: mov    rdi,rbx
    0x2cda683: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda688: lea    rdx,[rip+0x237280]        # 2f1190f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1af>
    0x2cda68f: mov    rdi,rbx
    0x2cda692: mov    esi,ebp
    0x2cda694: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda699: mov    rsi,QWORD PTR [rip+0xe37880]        # 3b11f20 <GameCore::Lua::IPlayerInfluence::lGetMostTokensReceived(lua_State*)+0xe37760>
    0x2cda6a0: lea    rcx,[rip+0x23727a]        # 2f11921 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1c1>
    0x2cda6a7: xor    edx,edx
    0x2cda6a9: xor    r8d,r8d
    0x2cda6ac: mov    rdi,rbx
    0x2cda6af: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda6b4: lea    rdx,[rip+0x237267]        # 2f11922 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>+0x1c2>
    0x2cda6bb: mov    rdi,rbx
    0x2cda6be: mov    esi,ebp
    0x2cda6c0: add    rsp,0x8
    0x2cda6c4: pop    rbx
    0x2cda6c5: pop    rbp
    0x2cda6c6: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cda4b0";
}
// XP2 pending 0x2cda710
void GameCore::Lua::IPlayerInfluence::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cda710: jmp    1f7f990 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cda710";
}
// XP2 pending 0x2cd62c0
const char * GameCore::Lua::IPlayerInfluence::GetTypeName() {
    /* XP2 assembly
    0x2cd62c0: lea    rax,[rip+0x23a00b]        # 2f102d2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x312>
    0x2cd62c7: ret
    */
    throw "TODO: reconstruct 0x2cd62c0";
}
// XP2 pending 0x2cda720
int32 GameCore::Lua::IPlayerInfluence::lCanGiveInfluence(lua_State * L) {
    /* XP2 assembly
    0x2cda720: mov    rsi,QWORD PTR [rip+0xe3ffd1]        # 3b1a6f8 <GameCore::Player::Influence::CanGiveInfluence() const+0xff9d98>
    0x2cda727: xor    edx,edx
    0x2cda729: jmp    1f80df0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cda720";
}
// XP2 pending 0x2cda6d0
int32 GameCore::Lua::IPlayerInfluence::lGiveFreeTokenToPlayer(lua_State * L) {
    /* XP2 assembly
    0x2cda6d0: push   r14
    0x2cda6d2: push   rbx
    0x2cda6d3: push   rax
    0x2cda6d4: mov    rbx,rdi
    0x2cda6d7: mov    esi,0x1
    0x2cda6dc: mov    edx,0x1
    0x2cda6e1: call   1f79e60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x2cda6e6: mov    r14,rax
    0x2cda6e9: mov    esi,0x2
    0x2cda6ee: mov    rdi,rbx
    0x2cda6f1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cda6f6: mov    rdi,r14
    0x2cda6f9: mov    esi,eax
    0x2cda6fb: call   1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    0x2cda700: xor    eax,eax
    0x2cda702: add    rsp,0x8
    0x2cda706: pop    rbx
    0x2cda707: pop    r14
    0x2cda709: ret
    */
    throw "TODO: reconstruct 0x2cda6d0";
}
// XP2 pending 0x2cda730
int32 GameCore::Lua::IPlayerInfluence::lGetPointsEarned(lua_State * L) {
    /* XP2 assembly
    0x2cda730: mov    rsi,QWORD PTR [rip+0xe2f439]        # 3b09b70 <GameCore::Player::Influence::GetPointsEarned() const+0x132b1b0>
    0x2cda737: xor    edx,edx
    0x2cda739: jmp    1f59600 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cda730";
}
// XP2 pending 0x2cda740
int32 GameCore::Lua::IPlayerInfluence::lGetPointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2cda740: mov    rsi,QWORD PTR [rip+0xe3d921]        # 3b18068 <GameCore::Player::Influence::GetPointsPerTurn() const+0xff7668>
    0x2cda747: xor    edx,edx
    0x2cda749: jmp    1f59600 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cda740";
}
// XP2 pending 0x2cda750
int32 GameCore::Lua::IPlayerInfluence::lGetPointsThreshold(lua_State * L) {
    /* XP2 assembly
    0x2cda750: mov    rsi,QWORD PTR [rip+0xe31a21]        # 3b0c178 <GameCore::Player::Influence::GetPointsThreshold() const+0x1a2d528>
    0x2cda757: xor    edx,edx
    0x2cda759: jmp    1e8bb20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cda750";
}
// XP2 pending 0x2cda760
int32 GameCore::Lua::IPlayerInfluence::lGetTokensPerThreshold(lua_State * L) {
    /* XP2 assembly
    0x2cda760: mov    rsi,QWORD PTR [rip+0xe42281]        # 3b1c9e8 <GameCore::Player::Influence::GetTokensPerThreshold() const+0x1a8dd98>
    0x2cda767: xor    edx,edx
    0x2cda769: jmp    1e8bb20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cda760";
}
// XP2 pending 0x2cda770
int32 GameCore::Lua::IPlayerInfluence::lGetTokensToGive(lua_State * L) {
    /* XP2 assembly
    0x2cda770: mov    rsi,QWORD PTR [rip+0xe447a9]        # 3b1ef20 <GameCore::Player::Influence::GetTokensToGive() const+0x1a902e0>
    0x2cda777: xor    edx,edx
    0x2cda779: jmp    1e8bb20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cda770";
}
// XP2 pending 0x2cda780
int32 GameCore::Lua::IPlayerInfluence::lChangeTokensToGive(lua_State * L) {
    /* XP2 assembly
    0x2cda780: mov    rsi,QWORD PTR [rip+0xe3a7e9]        # 3b14f70 <GameCore::Player::Influence::ChangeTokensToGive(int)+0x16f10e0>
    0x2cda787: xor    edx,edx
    0x2cda789: jmp    1f2d920 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int>(lua_State*, void (GameCore::Player::Influence::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2cda780";
}
// XP2 pending 0x2cda790
int32 GameCore::Lua::IPlayerInfluence::lCanReceiveInfluence(lua_State * L) {
    /* XP2 assembly
    0x2cda790: mov    rsi,QWORD PTR [rip+0xe339a9]        # 3b0e140 <GameCore::Player::Influence::CanReceiveInfluence() const+0xfec280>
    0x2cda797: xor    edx,edx
    0x2cda799: jmp    1f80df0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cda790";
}
// XP2 pending 0x2cda7a0
int32 GameCore::Lua::IPlayerInfluence::lGetSuzerain(lua_State * L) {
    /* XP2 assembly
    0x2cda7a0: mov    rsi,QWORD PTR [rip+0xe32e79]        # 3b0d620 <GameCore::Player::Influence::GetSuzerain() const+0xfeccd0>
    0x2cda7a7: xor    edx,edx
    0x2cda7a9: jmp    1ea7d10 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cda7a0";
}
// XP2 pending 0x2cda7b0
int32 GameCore::Lua::IPlayerInfluence::lGetTokensReceived(lua_State * L) {
    /* XP2 assembly
    0x2cda7b0: mov    rsi,QWORD PTR [rip+0xe3a759]        # 3b14f10 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const+0xff3ac0>
    0x2cda7b7: xor    edx,edx
    0x2cda7b9: jmp    1f00970 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Player::Influence::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cda7b0";
}
// XP2 pending 0x2cda7c0
int32 GameCore::Lua::IPlayerInfluence::lGetMostTokensReceived(lua_State * L) {
    /* XP2 assembly
    0x2cda7c0: mov    rsi,QWORD PTR [rip+0xe434b9]        # 3b1dc80 <GameCore::Player::Influence::GetMostTokensReceived() const+0xffb010>
    0x2cda7c7: xor    edx,edx
    0x2cda7c9: jmp    1e8bb20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cda7c0";
}
#endif // XP2 scaffold
