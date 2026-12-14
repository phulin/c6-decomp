
#if 0 // XP2 scaffold
// GameCore::Lua::IUnitGreatPerson
// XP2 pending 0x2ce4660
void GameCore::Lua::IUnitGreatPerson::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ce4660: push   rbp
    0x2ce4661: push   rbx
    0x2ce4662: push   rax
    0x2ce4663: mov    ebp,esi
    0x2ce4665: mov    rbx,rdi
    0x2ce4668: mov    rsi,QWORD PTR [rip+0xe38c19]        # 3b1d288 <GameCore::Lua::IUnitGreatPerson::lGetIndividual(lua_State*)+0xe38ae8>
    0x2ce466f: lea    rcx,[rip+0x22f99c]        # 2f14012 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xc2>
    0x2ce4676: xor    edx,edx
    0x2ce4678: xor    r8d,r8d
    0x2ce467b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce4680: lea    rdx,[rip+0x22f98c]        # 2f14013 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xc3>
    0x2ce4687: mov    rdi,rbx
    0x2ce468a: mov    esi,ebp
    0x2ce468c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce4691: mov    rsi,QWORD PTR [rip+0xe25c98]        # 3b0a330 <GameCore::Lua::IUnitGreatPerson::lGetClass(lua_State*)+0xe25b80>
    0x2ce4698: lea    rcx,[rip+0x22f982]        # 2f14021 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xd1>
    0x2ce469f: xor    edx,edx
    0x2ce46a1: xor    r8d,r8d
    0x2ce46a4: mov    rdi,rbx
    0x2ce46a7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce46ac: lea    rdx,[rip+0x22f96f]        # 2f14022 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xd2>
    0x2ce46b3: mov    rdi,rbx
    0x2ce46b6: mov    esi,ebp
    0x2ce46b8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce46bd: mov    rsi,QWORD PTR [rip+0xe30734]        # 3b14df8 <GameCore::Lua::IUnitGreatPerson::lGetActionCharges(lua_State*)+0xe30638>
    0x2ce46c4: lea    rcx,[rip+0x22f1c3]        # 2f1388e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2de>
    0x2ce46cb: xor    edx,edx
    0x2ce46cd: xor    r8d,r8d
    0x2ce46d0: mov    rdi,rbx
    0x2ce46d3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce46d8: lea    rdx,[rip+0x22f1b0]        # 2f1388f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2df>
    0x2ce46df: mov    rdi,rbx
    0x2ce46e2: mov    esi,ebp
    0x2ce46e4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce46e9: mov    rsi,QWORD PTR [rip+0xe25c20]        # 3b0a310 <GameCore::Lua::IUnitGreatPerson::lGetIndividualHash(lua_State*)+0xe25bf0>
    0x2ce46f0: lea    rcx,[rip+0x29e554]        # 2f82c4b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x34b>
    0x2ce46f7: xor    edx,edx
    0x2ce46f9: xor    r8d,r8d
    0x2ce46fc: mov    rdi,rbx
    0x2ce46ff: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce4704: lea    rdx,[rip+0x29e541]        # 2f82c4c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x34c>
    0x2ce470b: mov    rdi,rbx
    0x2ce470e: mov    esi,ebp
    0x2ce4710: add    rsp,0x8
    0x2ce4714: pop    rbx
    0x2ce4715: pop    rbp
    0x2ce4716: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ce4660";
}
// XP2 pending 0x2ce4790
void GameCore::Lua::IUnitGreatPerson::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce4790: jmp    1f7eb80 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ce4790";
}
// XP2 pending 0x2ce39e0
const char * GameCore::Lua::IUnitGreatPerson::GetTypeName() {
    /* XP2 assembly
    0x2ce39e0: lea    rax,[rip+0x29f180]        # 2f82b67 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x267>
    0x2ce39e7: ret
    */
    throw "TODO: reconstruct 0x2ce39e0";
}
// XP2 pending 0x2ce47a0
int32 GameCore::Lua::IUnitGreatPerson::lGetIndividual(lua_State * L) {
    /* XP2 assembly
    0x2ce47a0: mov    rsi,QWORD PTR [rip+0xe35d99]        # 3b1a540 <GameCore::Unit::GreatPerson::GetIndividual() const+0x16f0250>
    0x2ce47a7: xor    edx,edx
    0x2ce47a9: jmp    1e65ac0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::BasicLuaMethod<GameCore::GreatPersonIndividualTypes>(lua_State*, GameCore::GreatPersonIndividualTypes (GameCore::Unit::GreatPerson::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce47a0";
}
// XP2 pending 0x2ce47b0
int32 GameCore::Lua::IUnitGreatPerson::lGetClass(lua_State * L) {
    /* XP2 assembly
    0x2ce47b0: mov    rsi,QWORD PTR [rip+0xe2b6a9]        # 3b0fe60 <GameCore::Unit::GreatPerson::GetClass() const+0x16e6110>
    0x2ce47b7: xor    edx,edx
    0x2ce47b9: jmp    1ec4d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::BasicLuaMethod<GameCore::GreatPersonClassTypes>(lua_State*, GameCore::GreatPersonClassTypes (GameCore::Unit::GreatPerson::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce47b0";
}
// XP2 pending 0x2ce47c0
int32 GameCore::Lua::IUnitGreatPerson::lGetActionCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce47c0: mov    rsi,QWORD PTR [rip+0xe36871]        # 3b1b038 <GameCore::Unit::GreatPerson::GetActionCharges() const+0x1317b08>
    0x2ce47c7: xor    edx,edx
    0x2ce47c9: jmp    1fa6f30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::GreatPerson::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce47c0";
}
// XP2 pending 0x2ce4720
int32 GameCore::Lua::IUnitGreatPerson::lGetIndividualHash(lua_State * L) {
    /* XP2 assembly
    0x2ce4720: push   r15
    0x2ce4722: push   r14
    0x2ce4724: push   rbx
    0x2ce4725: mov    r14,rdi
    0x2ce4728: mov    esi,0x1
    0x2ce472d: mov    edx,0x1
    0x2ce4732: call   1e1b430 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce4737: mov    rbx,rax
    0x2ce473a: mov    rdi,rbx
    0x2ce473d: call   1e934a0 <GameCore::Unit::GreatPerson::IsGreatPerson() const@plt>
    0x2ce4742: test   al,al
    0x2ce4744: je     2ce476f
    0x2ce4746: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x2ce474b: mov    r15,rax
    0x2ce474e: mov    rdi,rbx
    0x2ce4751: call   1fb93b0 <GameCore::Unit::GreatPerson::GetIndividual() const@plt>
    0x2ce4756: mov    rdi,r15
    0x2ce4759: mov    esi,eax
    0x2ce475b: call   1f75080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::Find(unsigned int) const@plt>
    0x2ce4760: mov    rdi,rax
    0x2ce4763: call   1f2b1a0 <GameCore::Definition::GreatPersonIndividual::GetTypeHash() const@plt>
    0x2ce4768: mov    rdi,r14
    0x2ce476b: mov    esi,eax
    0x2ce476d: jmp    2ce4777
    0x2ce476f: mov    esi,0xffffffff
    0x2ce4774: mov    rdi,r14
    0x2ce4777: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce477c: mov    eax,0x1
    0x2ce4781: pop    rbx
    0x2ce4782: pop    r14
    0x2ce4784: pop    r15
    0x2ce4786: ret
    */
    throw "TODO: reconstruct 0x2ce4720";
}
#endif // XP2 scaffold
