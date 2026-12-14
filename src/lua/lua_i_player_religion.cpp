
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerReligion
// XP2 pending 0x2cdbca0
void GameCore::Lua::IPlayerReligion::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cdbca0: push   rbp
    0x2cdbca1: push   rbx
    0x2cdbca2: push   rax
    0x2cdbca3: mov    ebp,esi
    0x2cdbca5: mov    rbx,rdi
    0x2cdbca8: mov    rsi,QWORD PTR [rip+0xe30ac1]        # 3b0c770 <GameCore::Lua::IPlayerReligion::lGetFaithYield(lua_State*)+0xe30850>
    0x2cdbcaf: lea    rcx,[rip+0x236069]        # 2f11d1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xaf>
    0x2cdbcb6: xor    edx,edx
    0x2cdbcb8: xor    r8d,r8d
    0x2cdbcbb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbcc0: lea    rdx,[rip+0x236059]        # 2f11d20 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xb0>
    0x2cdbcc7: mov    rdi,rbx
    0x2cdbcca: mov    esi,ebp
    0x2cdbccc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdbcd1: mov    rsi,QWORD PTR [rip+0xe30a10]        # 3b0c6e8 <GameCore::Lua::IPlayerReligion::lGetFaithBalance(lua_State*)+0xe307b8>
    0x2cdbcd8: lea    rcx,[rip+0x236065]        # 2f11d44 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xd4>
    0x2cdbcdf: xor    edx,edx
    0x2cdbce1: xor    r8d,r8d
    0x2cdbce4: mov    rdi,rbx
    0x2cdbce7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbcec: lea    rdx,[rip+0x236052]        # 2f11d45 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xd5>
    0x2cdbcf3: mov    rdi,rbx
    0x2cdbcf6: mov    esi,ebp
    0x2cdbcf8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdbcfd: mov    rsi,QWORD PTR [rip+0xe3dfc4]        # 3b19cc8 <GameCore::Lua::IPlayerReligion::lSetFaithBalance(lua_State*)+0xe3dd88>
    0x2cdbd04: lea    rcx,[rip+0x2a670e]        # 2f82419 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>+0x49>
    0x2cdbd0b: xor    edx,edx
    0x2cdbd0d: xor    r8d,r8d
    0x2cdbd10: mov    rdi,rbx
    0x2cdbd13: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbd18: lea    rdx,[rip+0x2a66fb]        # 2f8241a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>+0x4a>
    0x2cdbd1f: mov    rdi,rbx
    0x2cdbd22: mov    esi,ebp
    0x2cdbd24: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdbd29: mov    rsi,QWORD PTR [rip+0xe379e0]        # 3b13710 <GameCore::Lua::IPlayerReligion::lChangeFaithBalance(lua_State*)+0xe377c0>
    0x2cdbd30: lea    rcx,[rip+0x2a66f3]        # 2f8242a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>+0x5a>
    0x2cdbd37: xor    edx,edx
    0x2cdbd39: xor    r8d,r8d
    0x2cdbd3c: mov    rdi,rbx
    0x2cdbd3f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbd44: lea    rdx,[rip+0x2a66e0]        # 2f8242b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>+0x5b>
    0x2cdbd4b: mov    rdi,rbx
    0x2cdbd4e: mov    esi,ebp
    0x2cdbd50: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdbd55: mov    rsi,QWORD PTR [rip+0xe2f154]        # 3b0aeb0 <GameCore::Lua::IPlayerReligion::lHasLaunchedInquisition(lua_State*)+0xe2ef50>
    0x2cdbd5c: lea    rcx,[rip+0x236044]        # 2f11da7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x137>
    0x2cdbd63: xor    edx,edx
    0x2cdbd65: xor    r8d,r8d
    0x2cdbd68: mov    rdi,rbx
    0x2cdbd6b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbd70: lea    rdx,[rip+0x236031]        # 2f11da8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x138>
    0x2cdbd77: mov    rdi,rbx
    0x2cdbd7a: mov    esi,ebp
    0x2cdbd7c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdbd81: mov    rsi,QWORD PTR [rip+0xe41b98]        # 3b1d920 <GameCore::Lua::IPlayerReligion::lGetPantheon(lua_State*)+0xe419b0>
    0x2cdbd88: lea    rcx,[rip+0x235fde]        # 2f11d6d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xfd>
    0x2cdbd8f: xor    edx,edx
    0x2cdbd91: xor    r8d,r8d
    0x2cdbd94: mov    rdi,rbx
    0x2cdbd97: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbd9c: lea    rdx,[rip+0x235fcb]        # 2f11d6e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xfe>
    0x2cdbda3: mov    rdi,rbx
    0x2cdbda6: mov    esi,ebp
    0x2cdbda8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdbdad: mov    rsi,QWORD PTR [rip+0xe41434]        # 3b1d1e8 <GameCore::Lua::IPlayerReligion::lCanCreatePantheon(lua_State*)+0xe41268>
    0x2cdbdb4: lea    rcx,[rip+0x235fbf]        # 2f11d7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x10a>
    0x2cdbdbb: xor    edx,edx
    0x2cdbdbd: xor    r8d,r8d
    0x2cdbdc0: mov    rdi,rbx
    0x2cdbdc3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbdc8: lea    rdx,[rip+0x235fac]        # 2f11d7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x10b>
    0x2cdbdcf: mov    rdi,rbx
    0x2cdbdd2: mov    esi,ebp
    0x2cdbdd4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdbdd9: mov    rsi,QWORD PTR [rip+0xe459e0]        # 3b217c0 <GameCore::Lua::IPlayerReligion::lGetReligionInMajorityOfCities(lua_State*)+0xe45830>
    0x2cdbde0: lea    rcx,[rip+0x235fd8]        # 2f11dbf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x14f>
    0x2cdbde7: xor    edx,edx
    0x2cdbde9: xor    r8d,r8d
    0x2cdbdec: mov    rdi,rbx
    0x2cdbdef: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbdf4: lea    rdx,[rip+0x235fc5]        # 2f11dc0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0x150>
    0x2cdbdfb: mov    rdi,rbx
    0x2cdbdfe: mov    esi,ebp
    0x2cdbe00: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdbe05: mov    rsi,QWORD PTR [rip+0xe2c29c]        # 3b080a8 <GameCore::Lua::IPlayerReligion::lGetReligionTypeCreated(lua_State*)+0xe2c108>
    0x2cdbe0c: lea    rcx,[rip+0x235f42]        # 2f11d55 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xe5>
    0x2cdbe13: xor    edx,edx
    0x2cdbe15: xor    r8d,r8d
    0x2cdbe18: mov    rdi,rbx
    0x2cdbe1b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbe20: lea    rdx,[rip+0x235f2f]        # 2f11d56 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>+0xe6>
    0x2cdbe27: mov    rdi,rbx
    0x2cdbe2a: mov    esi,ebp
    0x2cdbe2c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdbe31: mov    rsi,QWORD PTR [rip+0xe44e48]        # 3b20c80 <GameCore::Lua::IPlayerReligion::lSetHolyCity(lua_State*)+0xe44df0>
    0x2cdbe38: lea    rcx,[rip+0x2a65ff]        # 2f8243e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>+0x6e>
    0x2cdbe3f: xor    edx,edx
    0x2cdbe41: xor    r8d,r8d
    0x2cdbe44: mov    rdi,rbx
    0x2cdbe47: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbe4c: lea    rdx,[rip+0x2a65ec]        # 2f8243f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>+0x6f>
    0x2cdbe53: mov    rdi,rbx
    0x2cdbe56: mov    esi,ebp
    0x2cdbe58: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdbe5d: mov    rsi,QWORD PTR [rip+0xe3237c]        # 3b0e1e0 <GameCore::Lua::IPlayerReligion::lChangeNumBeliefsEarned(lua_State*)+0xe32310>
    0x2cdbe64: lea    rcx,[rip+0x2a65e0]        # 2f8244b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>+0x7b>
    0x2cdbe6b: xor    edx,edx
    0x2cdbe6d: xor    r8d,r8d
    0x2cdbe70: mov    rdi,rbx
    0x2cdbe73: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbe78: lea    rdx,[rip+0x2a65cd]        # 2f8244c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>+0x7c>
    0x2cdbe7f: mov    rdi,rbx
    0x2cdbe82: mov    esi,ebp
    0x2cdbe84: add    rsp,0x8
    0x2cdbe88: pop    rbx
    0x2cdbe89: pop    rbp
    0x2cdbe8a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cdbca0";
}
// XP2 pending 0x2cdbf10
void GameCore::Lua::IPlayerReligion::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdbf10: jmp    1f76e90 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cdbf10";
}
// XP2 pending 0x2cd6280
const char * GameCore::Lua::IPlayerReligion::GetTypeName() {
    /* XP2 assembly
    0x2cd6280: lea    rax,[rip+0x239fce]        # 2f10255 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x295>
    0x2cd6287: ret
    */
    throw "TODO: reconstruct 0x2cd6280";
}
// XP2 pending 0x2cdbf20
int32 GameCore::Lua::IPlayerReligion::lGetFaithYield(lua_State * L) {
    /* XP2 assembly
    0x2cdbf20: mov    rsi,QWORD PTR [rip+0xe430d9]        # 3b1f000 <GameCore::Player::Religion::GetFaithYield() const+0xfbfb00>
    0x2cdbf27: xor    edx,edx
    0x2cdbf29: jmp    1edee30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbf20";
}
// XP2 pending 0x2cdbf30
int32 GameCore::Lua::IPlayerReligion::lGetFaithBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdbf30: mov    rsi,QWORD PTR [rip+0xe44d41]        # 3b20c78 <GameCore::Player::Religion::GetFaithBalance() const+0x1a421d8>
    0x2cdbf37: xor    edx,edx
    0x2cdbf39: jmp    1edee30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbf30";
}
// XP2 pending 0x2cdbf40
int32 GameCore::Lua::IPlayerReligion::lSetFaithBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdbf40: mov    rsi,QWORD PTR [rip+0xe39e79]        # 3b15dc0 <GameCore::Player::Religion::SetFaithBalance(FixedPointT<8u>)+0xfb5040>
    0x2cdbf47: xor    edx,edx
    0x2cdbf49: jmp    1f05270 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, void (GameCore::Player::Religion::*)(FixedPointT<8u>))@plt>
    */
    throw "TODO: reconstruct 0x2cdbf40";
}
// XP2 pending 0x2cdbf50
int32 GameCore::Lua::IPlayerReligion::lChangeFaithBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdbf50: mov    rsi,QWORD PTR [rip+0xe390e1]        # 3b15038 <GameCore::Player::Religion::ChangeFaithBalance(FixedPointT<8u>)+0xfb5568>
    0x2cdbf57: xor    edx,edx
    0x2cdbf59: jmp    1f05270 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, void (GameCore::Player::Religion::*)(FixedPointT<8u>))@plt>
    */
    throw "TODO: reconstruct 0x2cdbf50";
}
// XP2 pending 0x2cdbf60
int32 GameCore::Lua::IPlayerReligion::lHasLaunchedInquisition(lua_State * L) {
    /* XP2 assembly
    0x2cdbf60: mov    rsi,QWORD PTR [rip+0xe35cf1]        # 3b11c58 <GameCore::Player::Religion::HasLaunchedInquisition() const+0xfb09c8>
    0x2cdbf67: xor    edx,edx
    0x2cdbf69: jmp    1fb41e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbf60";
}
// XP2 pending 0x2cdbf70
int32 GameCore::Lua::IPlayerReligion::lGetPantheon(lua_State * L) {
    /* XP2 assembly
    0x2cdbf70: mov    rsi,QWORD PTR [rip+0xe32a99]        # 3b0ea10 <GameCore::Player::Religion::GetPantheon() const+0xfada20>
    0x2cdbf77: xor    edx,edx
    0x2cdbf79: jmp    1fa7a80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes (GameCore::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbf70";
}
// XP2 pending 0x2cdbf80
int32 GameCore::Lua::IPlayerReligion::lCanCreatePantheon(lua_State * L) {
    /* XP2 assembly
    0x2cdbf80: mov    rsi,QWORD PTR [rip+0xe31f89]        # 3b0df10 <GameCore::Player::Religion::CanCreatePantheon(bool) const+0xfae3f0>
    0x2cdbf87: xor    edx,edx
    0x2cdbf89: jmp    1f47310 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<bool, bool>(lua_State*, bool (GameCore::Player::Religion::*)(bool) const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbf80";
}
// XP2 pending 0x2cdbf90
int32 GameCore::Lua::IPlayerReligion::lGetReligionInMajorityOfCities(lua_State * L) {
    /* XP2 assembly
    0x2cdbf90: mov    rsi,QWORD PTR [rip+0xe3ad31]        # 3b16cc8 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const+0xfb7e78>
    0x2cdbf97: xor    edx,edx
    0x2cdbf99: jmp    1fb3970 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbf90";
}
// XP2 pending 0x2cdbfa0
int32 GameCore::Lua::IPlayerReligion::lGetReligionTypeCreated(lua_State * L) {
    /* XP2 assembly
    0x2cdbfa0: mov    rsi,QWORD PTR [rip+0xe363f1]        # 3b12398 <GameCore::Player::Religion::GetReligionTypeCreated() const+0xfb3578>
    0x2cdbfa7: xor    edx,edx
    0x2cdbfa9: jmp    1fb3970 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Player::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdbfa0";
}
// XP2 pending 0x2cdbe90
int32 GameCore::Lua::IPlayerReligion::lSetHolyCity(lua_State * L) {
    /* XP2 assembly
    0x2cdbe90: push   r14
    0x2cdbe92: push   rbx
    0x2cdbe93: push   rax
    0x2cdbe94: mov    rbx,rdi
    0x2cdbe97: mov    esi,0x1
    0x2cdbe9c: mov    edx,0x1
    0x2cdbea1: call   1e6e2f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdbea6: mov    r14,rax
    0x2cdbea9: mov    esi,0x2
    0x2cdbeae: mov    rdi,rbx
    0x2cdbeb1: call   1ee9aa0 <GameCore::Lua::Utility::GetCityInstance(lua_State*, int)@plt>
    0x2cdbeb6: mov    rdi,r14
    0x2cdbeb9: mov    rsi,rax
    0x2cdbebc: call   1e92c80 <GameCore::Player::Religion::SetHolyCity(GameCore::City::Instance*)@plt>
    0x2cdbec1: xor    eax,eax
    0x2cdbec3: add    rsp,0x8
    0x2cdbec7: pop    rbx
    0x2cdbec8: pop    r14
    0x2cdbeca: ret
    */
    throw "TODO: reconstruct 0x2cdbe90";
}
// XP2 pending 0x2cdbed0
int32 GameCore::Lua::IPlayerReligion::lChangeNumBeliefsEarned(lua_State * L) {
    /* XP2 assembly
    0x2cdbed0: push   r14
    0x2cdbed2: push   rbx
    0x2cdbed3: push   rax
    0x2cdbed4: mov    rbx,rdi
    0x2cdbed7: mov    esi,0x1
    0x2cdbedc: mov    edx,0x1
    0x2cdbee1: call   1e6e2f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdbee6: mov    r14,rax
    0x2cdbee9: mov    esi,0x2
    0x2cdbeee: mov    rdi,rbx
    0x2cdbef1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdbef6: mov    rdi,r14
    0x2cdbef9: mov    esi,eax
    0x2cdbefb: call   1ef5cd0 <GameCore::Player::Religion::ChangeNumBeliefsEarned(int)@plt>
    0x2cdbf00: xor    eax,eax
    0x2cdbf02: add    rsp,0x8
    0x2cdbf06: pop    rbx
    0x2cdbf07: pop    r14
    0x2cdbf09: ret
    */
    throw "TODO: reconstruct 0x2cdbed0";
}
#endif // XP2 scaffold
