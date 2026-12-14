
#if 0 // XP2 scaffold
// GameCore::Lua::IUnitExperience
// XP2 pending 0x2ce3fc0
void GameCore::Lua::IUnitExperience::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ce3fc0: push   rbp
    0x2ce3fc1: push   rbx
    0x2ce3fc2: push   rax
    0x2ce3fc3: mov    ebp,esi
    0x2ce3fc5: mov    rbx,rdi
    0x2ce3fc8: mov    rsi,QWORD PTR [rip+0xe36049]        # 3b1a018 <GameCore::Lua::IUnitExperience::lGetExperiencePoints(lua_State*)+0xe35d88>
    0x2ce3fcf: lea    rcx,[rip+0x22fe8e]        # 2f13e64 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xb4>
    0x2ce3fd6: xor    edx,edx
    0x2ce3fd8: xor    r8d,r8d
    0x2ce3fdb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce3fe0: lea    rdx,[rip+0x22fe7e]        # 2f13e65 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xb5>
    0x2ce3fe7: mov    rdi,rbx
    0x2ce3fea: mov    esi,ebp
    0x2ce3fec: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce3ff1: mov    rsi,QWORD PTR [rip+0xe29540]        # 3b0d538 <GameCore::Lua::IUnitExperience::lGetExperienceForNextLevel(lua_State*)+0xe29298>
    0x2ce3ff8: lea    rcx,[rip+0x22fe7a]        # 2f13e79 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xc9>
    0x2ce3fff: xor    edx,edx
    0x2ce4001: xor    r8d,r8d
    0x2ce4004: mov    rdi,rbx
    0x2ce4007: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce400c: lea    rdx,[rip+0x22fe67]        # 2f13e7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xca>
    0x2ce4013: mov    rdi,rbx
    0x2ce4016: mov    esi,ebp
    0x2ce4018: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce401d: mov    rsi,QWORD PTR [rip+0xe27544]        # 3b0b568 <GameCore::Lua::IUnitExperience::lChangeExperience(lua_State*)+0xe272b8>
    0x2ce4024: lea    rcx,[rip+0x29ebc3]        # 2f82bee <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x2ee>
    0x2ce402b: xor    edx,edx
    0x2ce402d: xor    r8d,r8d
    0x2ce4030: mov    rdi,rbx
    0x2ce4033: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce4038: lea    rdx,[rip+0x29ebb0]        # 2f82bef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x2ef>
    0x2ce403f: mov    rdi,rbx
    0x2ce4042: mov    esi,ebp
    0x2ce4044: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce4049: mov    rsi,QWORD PTR [rip+0xe2ddc8]        # 3b11e18 <GameCore::Lua::IUnitExperience::lSetExperienceLocked(lua_State*)+0xe2db58>
    0x2ce4050: lea    rcx,[rip+0x29eba9]        # 2f82c00 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x300>
    0x2ce4057: xor    edx,edx
    0x2ce4059: xor    r8d,r8d
    0x2ce405c: mov    rdi,rbx
    0x2ce405f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce4064: lea    rdx,[rip+0x29eb96]        # 2f82c01 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x301>
    0x2ce406b: mov    rdi,rbx
    0x2ce406e: mov    esi,ebp
    0x2ce4070: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce4075: mov    rsi,QWORD PTR [rip+0xe26a14]        # 3b0aa90 <GameCore::Lua::IUnitExperience::lHasPromotion(lua_State*)+0xe267c0>
    0x2ce407c: lea    rcx,[rip+0x22b68f]        # 2f0f712 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x122>
    0x2ce4083: xor    edx,edx
    0x2ce4085: xor    r8d,r8d
    0x2ce4088: mov    rdi,rbx
    0x2ce408b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce4090: lea    rdx,[rip+0x22b67c]        # 2f0f713 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x123>
    0x2ce4097: mov    rdi,rbx
    0x2ce409a: mov    esi,ebp
    0x2ce409c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce40a1: mov    rsi,QWORD PTR [rip+0xe32c10]        # 3b16cb8 <GameCore::Lua::IUnitExperience::lSetPromotion(lua_State*)+0xe329d8>
    0x2ce40a8: lea    rcx,[rip+0x29eb66]        # 2f82c15 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x315>
    0x2ce40af: xor    edx,edx
    0x2ce40b1: xor    r8d,r8d
    0x2ce40b4: mov    rdi,rbx
    0x2ce40b7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce40bc: lea    rdx,[rip+0x29eb53]        # 2f82c16 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x316>
    0x2ce40c3: mov    rdi,rbx
    0x2ce40c6: mov    esi,ebp
    0x2ce40c8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce40cd: mov    rsi,QWORD PTR [rip+0xe2a0c4]        # 3b0e198 <GameCore::Lua::IUnitExperience::lChangeStoredPromotions(lua_State*)+0xe29ea8>
    0x2ce40d4: lea    rcx,[rip+0x29eb48]        # 2f82c23 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x323>
    0x2ce40db: xor    edx,edx
    0x2ce40dd: xor    r8d,r8d
    0x2ce40e0: mov    rdi,rbx
    0x2ce40e3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce40e8: lea    rdx,[rip+0x29eb35]        # 2f82c24 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x324>
    0x2ce40ef: mov    rdi,rbx
    0x2ce40f2: mov    esi,ebp
    0x2ce40f4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce40f9: mov    rsi,QWORD PTR [rip+0xe385c8]        # 3b1c6c8 <GameCore::Lua::IUnitExperience::lCanPromote(lua_State*)+0xe383c8>
    0x2ce4100: lea    rcx,[rip+0x22d187]        # 2f1128e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xfe>
    0x2ce4107: xor    edx,edx
    0x2ce4109: xor    r8d,r8d
    0x2ce410c: mov    rdi,rbx
    0x2ce410f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce4114: lea    rdx,[rip+0x22d174]        # 2f1128f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xff>
    0x2ce411b: mov    rdi,rbx
    0x2ce411e: mov    esi,ebp
    0x2ce4120: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce4125: mov    rsi,QWORD PTR [rip+0xe3c46c]        # 3b20598 <GameCore::Lua::IUnitExperience::lGetVeteranName(lua_State*)+0xe3c408>
    0x2ce412c: lea    rcx,[rip+0x22fd7a]        # 2f13ead <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xfd>
    0x2ce4133: xor    edx,edx
    0x2ce4135: xor    r8d,r8d
    0x2ce4138: mov    rdi,rbx
    0x2ce413b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce4140: lea    rdx,[rip+0x22fd67]        # 2f13eae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xfe>
    0x2ce4147: mov    rdi,rbx
    0x2ce414a: mov    esi,ebp
    0x2ce414c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce4151: mov    rsi,QWORD PTR [rip+0xe2f280]        # 3b133d8 <GameCore::Lua::IUnitExperience::lSetVeteranName(lua_State*)+0xe2f208>
    0x2ce4158: lea    rcx,[rip+0x29eadc]        # 2f82c3b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x33b>
    0x2ce415f: xor    edx,edx
    0x2ce4161: xor    r8d,r8d
    0x2ce4164: mov    rdi,rbx
    0x2ce4167: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce416c: lea    rdx,[rip+0x29eac9]        # 2f82c3c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x33c>
    0x2ce4173: mov    rdi,rbx
    0x2ce4176: mov    esi,ebp
    0x2ce4178: add    rsp,0x8
    0x2ce417c: pop    rbx
    0x2ce417d: pop    rbp
    0x2ce417e: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ce3fc0";
}
// XP2 pending 0x2ce4280
void GameCore::Lua::IUnitExperience::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce4280: jmp    1e8ca70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ce4280";
}
// XP2 pending 0x2ce39d0
const char * GameCore::Lua::IUnitExperience::GetTypeName() {
    /* XP2 assembly
    0x2ce39d0: lea    rax,[rip+0x29f17f]        # 2f82b56 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x256>
    0x2ce39d7: ret
    */
    throw "TODO: reconstruct 0x2ce39d0";
}
// XP2 pending 0x2ce4290
int32 GameCore::Lua::IUnitExperience::lGetExperiencePoints(lua_State * L) {
    /* XP2 assembly
    0x2ce4290: mov    rsi,QWORD PTR [rip+0xe3a209]        # 3b1e4a0 <GameCore::Unit::Experience::GetExperiencePoints() const+0xf05d70>
    0x2ce4297: xor    edx,edx
    0x2ce4299: jmp    1ef86b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Experience::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce4290";
}
// XP2 pending 0x2ce42a0
int32 GameCore::Lua::IUnitExperience::lGetExperienceForNextLevel(lua_State * L) {
    /* XP2 assembly
    0x2ce42a0: mov    rsi,QWORD PTR [rip+0xe35ac1]        # 3b19d68 <GameCore::Unit::Experience::GetExperienceForNextLevel() const+0xf01678>
    0x2ce42a7: xor    edx,edx
    0x2ce42a9: jmp    1ef86b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Experience::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce42a0";
}
// XP2 pending 0x2ce42b0
int32 GameCore::Lua::IUnitExperience::lChangeExperience(lua_State * L) {
    /* XP2 assembly
    0x2ce42b0: mov    rsi,QWORD PTR [rip+0xe35439]        # 3b196f0 <GameCore::Unit::Experience::ChangeExperience(int)+0xf00fb0>
    0x2ce42b7: xor    edx,edx
    0x2ce42b9: jmp    1f62820 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Experience::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce42b0";
}
// XP2 pending 0x2ce42c0
int32 GameCore::Lua::IUnitExperience::lSetExperienceLocked(lua_State * L) {
    /* XP2 assembly
    0x2ce42c0: mov    rsi,QWORD PTR [rip+0xe2e709]        # 3b129d0 <GameCore::Unit::Experience::SetExperienceLocked(bool)+0xe2e4b0>
    0x2ce42c7: xor    edx,edx
    0x2ce42c9: jmp    1e8eb30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Unit::Experience::*)(bool))@plt>
    */
    throw "TODO: reconstruct 0x2ce42c0";
}
// XP2 pending 0x2ce42d0
int32 GameCore::Lua::IUnitExperience::lHasPromotion(lua_State * L) {
    /* XP2 assembly
    0x2ce42d0: mov    rsi,QWORD PTR [rip+0xe2eb31]        # 3b12e08 <GameCore::Unit::Experience::HasPromotion(GameCore::UnitPromotionTypes) const+0xefaad8>
    0x2ce42d7: xor    edx,edx
    0x2ce42d9: jmp    1f83ee0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<bool, GameCore::UnitPromotionTypes>(lua_State*, bool (GameCore::Unit::Experience::*)(GameCore::UnitPromotionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2ce42d0";
}
// XP2 pending 0x2ce42e0
int32 GameCore::Lua::IUnitExperience::lSetPromotion(lua_State * L) {
    /* XP2 assembly
    0x2ce42e0: mov    rsi,QWORD PTR [rip+0xe30c39]        # 3b14f20 <GameCore::Unit::Experience::SetPromotion(GameCore::UnitPromotionTypes)+0xefcb50>
    0x2ce42e7: xor    edx,edx
    0x2ce42e9: jmp    1f95dd0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<GameCore::UnitPromotionTypes>(lua_State*, void (GameCore::Unit::Experience::*)(GameCore::UnitPromotionTypes))@plt>
    */
    throw "TODO: reconstruct 0x2ce42e0";
}
// XP2 pending 0x2ce42f0
int32 GameCore::Lua::IUnitExperience::lChangeStoredPromotions(lua_State * L) {
    /* XP2 assembly
    0x2ce42f0: mov    rsi,QWORD PTR [rip+0xe293a1]        # 3b0d698 <GameCore::Unit::Experience::ChangeStoredPromotions(int)+0x1250948>
    0x2ce42f7: xor    edx,edx
    0x2ce42f9: jmp    1f62820 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Experience::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce42f0";
}
// XP2 pending 0x2ce4300
int32 GameCore::Lua::IUnitExperience::lCanPromote(lua_State * L) {
    /* XP2 assembly
    0x2ce4300: mov    rsi,QWORD PTR [rip+0xe3d011]        # 3b21318 <GameCore::Unit::Experience::CanPromote() const+0xf09158>
    0x2ce4307: xor    edx,edx
    0x2ce4309: jmp    1f4d720 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::Experience::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce4300";
}
// XP2 pending 0x2ce4190
int32 GameCore::Lua::IUnitExperience::lGetVeteranName(lua_State * L) {
    /* XP2 assembly
    0x2ce4190: push   rbx
    0x2ce4191: mov    rbx,rdi
    0x2ce4194: mov    esi,0x1
    0x2ce4199: mov    edx,0x1
    0x2ce419e: call   1f72fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce41a3: mov    rdi,rax
    0x2ce41a6: call   1f24320 <GameCore::Unit::Experience::GetVeteranName() const@plt>
    0x2ce41ab: mov    rdi,rax
    0x2ce41ae: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2ce41b3: mov    rdi,rbx
    0x2ce41b6: mov    rsi,rax
    0x2ce41b9: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce41be: mov    eax,0x1
    0x2ce41c3: pop    rbx
    0x2ce41c4: ret
    */
    throw "TODO: reconstruct 0x2ce4190";
}
// XP2 pending 0x2ce41d0
int32 GameCore::Lua::IUnitExperience::lSetVeteranName(lua_State * L) {
    /* XP2 assembly
    0x2ce41d0: push   r14
    0x2ce41d2: push   rbx
    0x2ce41d3: sub    rsp,0x18
    0x2ce41d7: mov    rbx,rdi
    0x2ce41da: mov    esi,0x1
    0x2ce41df: mov    edx,0x1
    0x2ce41e4: call   1f72fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce41e9: mov    r14,rax
    0x2ce41ec: mov    esi,0x2
    0x2ce41f1: mov    rdi,rbx
    0x2ce41f4: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ce41f9: lea    rbx,[rsp+0x10]
    0x2ce41fe: mov    rdi,rbx
    0x2ce4201: mov    rsi,rax
    0x2ce4204: call   1ef59a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(char const*)@plt>
    0x2ce4209: mov    rdi,rbx
    0x2ce420c: call   1f45e10 <String::Base<(String::Encoding)1>::IsEmpty() const@plt>
    0x2ce4211: test   al,al
    0x2ce4213: jne    2ce423b
    0x2ce4215: lea    rdi,[rsp+0x8]
    0x2ce421a: lea    rsi,[rsp+0x10]
    0x2ce421f: call   1e8d9a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x2ce4224: lea    rsi,[rsp+0x8]
    0x2ce4229: mov    rdi,r14
    0x2ce422c: call   1e67a60 <GameCore::Unit::Experience::SetVeteranName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>)@plt>
    0x2ce4231: lea    rdi,[rsp+0x8]
    0x2ce4236: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2ce423b: lea    rdi,[rsp+0x10]
    0x2ce4240: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2ce4245: xor    eax,eax
    0x2ce4247: add    rsp,0x18
    0x2ce424b: pop    rbx
    0x2ce424c: pop    r14
    0x2ce424e: ret
    0x2ce424f: mov    rbx,rax
    0x2ce4252: lea    rdi,[rsp+0x8]
    0x2ce4257: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2ce425c: jmp    2ce4261
    0x2ce425e: mov    rbx,rax
    0x2ce4261: lea    rdi,[rsp+0x10]
    0x2ce4266: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2ce426b: mov    rdi,rbx
    0x2ce426e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ce41d0";
}
#endif // XP2 scaffold
