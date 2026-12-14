
#if 0 // XP2 scaffold
// GameCore::Lua::IDistrict
// XP2 pending 0x2caba10
void GameCore::Lua::IDistrict::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2caba10: push   rbp
    0x2caba11: push   rbx
    0x2caba12: push   rax
    0x2caba13: mov    ebp,esi
    0x2caba15: mov    rbx,rdi
    0x2caba18: mov    rsi,QWORD PTR [rip+0xe688d1]        # 3b142f0 <GameCore::Lua::IDistrict::lGetX(lua_State*)+0xe683b0>
    0x2caba1f: lea    rcx,[rip+0x25e38b]        # 2f09db1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa1>
    0x2caba26: xor    edx,edx
    0x2caba28: xor    r8d,r8d
    0x2caba2b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2caba30: lea    rdx,[rip+0x25e37b]        # 2f09db2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa2>
    0x2caba37: mov    rdi,rbx
    0x2caba3a: mov    esi,ebp
    0x2caba3c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2caba41: mov    rsi,QWORD PTR [rip+0xe6a608]        # 3b16050 <GameCore::Lua::IDistrict::lGetY(lua_State*)+0xe6a100>
    0x2caba48: lea    rcx,[rip+0x25e368]        # 2f09db7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa7>
    0x2caba4f: xor    edx,edx
    0x2caba51: xor    r8d,r8d
    0x2caba54: mov    rdi,rbx
    0x2caba57: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2caba5c: lea    rdx,[rip+0x25e355]        # 2f09db8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa8>
    0x2caba63: mov    rdi,rbx
    0x2caba66: mov    esi,ebp
    0x2caba68: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2caba6d: mov    rsi,QWORD PTR [rip+0xe6c6f4]        # 3b18168 <GameCore::Lua::IDistrict::lGetLocation(lua_State*)+0xe6c428>
    0x2caba74: lea    rcx,[rip+0x25e342]        # 2f09dbd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xad>
    0x2caba7b: xor    edx,edx
    0x2caba7d: xor    r8d,r8d
    0x2caba80: mov    rdi,rbx
    0x2caba83: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2caba88: lea    rdx,[rip+0x25e32f]        # 2f09dbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xae>
    0x2caba8f: mov    rdi,rbx
    0x2caba92: mov    esi,ebp
    0x2caba94: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2caba99: mov    rsi,QWORD PTR [rip+0xe5a1f8]        # 3b05c98 <GameCore::Lua::IDistrict::lGetID(lua_State*)+0xe59d38>
    0x2cabaa0: lea    rcx,[rip+0x25e323]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x2cabaa7: xor    edx,edx
    0x2cabaa9: xor    r8d,r8d
    0x2cabaac: mov    rdi,rbx
    0x2cabaaf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabab4: lea    rdx,[rip+0x25e310]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x2cababb: mov    rdi,rbx
    0x2cababe: mov    esi,ebp
    0x2cabac0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabac5: mov    rsi,QWORD PTR [rip+0xe6f344]        # 3b1ae10 <GameCore::Lua::IDistrict::lIsComplete(lua_State*)+0xe6eea0>
    0x2cabacc: lea    rcx,[rip+0x25f820]        # 2f0b2f3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x133>
    0x2cabad3: xor    edx,edx
    0x2cabad5: xor    r8d,r8d
    0x2cabad8: mov    rdi,rbx
    0x2cabadb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabae0: lea    rdx,[rip+0x28524c]        # 2f30d33 <Serialization::CurrentVersion+0x22b>
    0x2cabae7: mov    rdi,rbx
    0x2cabaea: mov    esi,ebp
    0x2cabaec: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabaf1: mov    rsi,QWORD PTR [rip+0xe5edf8]        # 3b0a8f0 <GameCore::Lua::IDistrict::lIsPillaged(lua_State*)+0xe5e970>
    0x2cabaf8: lea    rcx,[rip+0x25ea37]        # 2f0a536 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xd6>
    0x2cabaff: xor    edx,edx
    0x2cabb01: xor    r8d,r8d
    0x2cabb04: mov    rdi,rbx
    0x2cabb07: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabb0c: lea    rdx,[rip+0x25ea24]        # 2f0a537 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xd7>
    0x2cabb13: mov    rdi,rbx
    0x2cabb16: mov    esi,ebp
    0x2cabb18: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabb1d: mov    rsi,QWORD PTR [rip+0xe6aef4]        # 3b16a18 <GameCore::Lua::IDistrict::lSetPillaged(lua_State*)+0xe6ac88>
    0x2cabb24: lea    rcx,[rip+0x2cf91d]        # 2f7b448 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1e8>
    0x2cabb2b: xor    edx,edx
    0x2cabb2d: xor    r8d,r8d
    0x2cabb30: mov    rdi,rbx
    0x2cabb33: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabb38: lea    rdx,[rip+0x2cf90a]        # 2f7b449 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1e9>
    0x2cabb3f: mov    rdi,rbx
    0x2cabb42: mov    esi,ebp
    0x2cabb44: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabb49: mov    rsi,QWORD PTR [rip+0xe6ab28]        # 3b16678 <GameCore::Lua::IDistrict::lGetOwner(lua_State*)+0xe6a6e8>
    0x2cabb50: lea    rcx,[rip+0x25e289]        # 2f09de0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd0>
    0x2cabb57: xor    edx,edx
    0x2cabb59: xor    r8d,r8d
    0x2cabb5c: mov    rdi,rbx
    0x2cabb5f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabb64: lea    rdx,[rip+0x25e276]        # 2f09de1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd1>
    0x2cabb6b: mov    rdi,rbx
    0x2cabb6e: mov    esi,ebp
    0x2cabb70: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabb75: mov    rsi,QWORD PTR [rip+0xe649ac]        # 3b10528 <GameCore::Lua::IDistrict::lGetCity(lua_State*)+0xe64728>
    0x2cabb7c: lea    rcx,[rip+0x25e610]        # 2f0a193 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x83>
    0x2cabb83: xor    edx,edx
    0x2cabb85: xor    r8d,r8d
    0x2cabb88: mov    rdi,rbx
    0x2cabb8b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabb90: lea    rdx,[rip+0x25e5fd]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x2cabb97: mov    rdi,rbx
    0x2cabb9a: mov    esi,ebp
    0x2cabb9c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabba1: mov    rsi,QWORD PTR [rip+0xe75de8]        # 3b21990 <GameCore::Lua::IDistrict::lGetType(lua_State*)+0xe759f0>
    0x2cabba8: lea    rcx,[rip+0x260d50]        # 2f0c8ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xaf>
    0x2cabbaf: xor    edx,edx
    0x2cabbb1: xor    r8d,r8d
    0x2cabbb4: mov    rdi,rbx
    0x2cabbb7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabbbc: lea    rdx,[rip+0x260d3d]        # 2f0c900 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb0>
    0x2cabbc3: mov    rdi,rbx
    0x2cabbc6: mov    esi,ebp
    0x2cabbc8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabbcd: mov    rsi,QWORD PTR [rip+0xe6d48c]        # 3b19060 <GameCore::Lua::IDistrict::lGetDamage(lua_State*)+0xe6d0b0>
    0x2cabbd4: lea    rcx,[rip+0x260d2d]        # 2f0c908 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb8>
    0x2cabbdb: xor    edx,edx
    0x2cabbdd: xor    r8d,r8d
    0x2cabbe0: mov    rdi,rbx
    0x2cabbe3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabbe8: lea    rdx,[rip+0x260d1a]        # 2f0c909 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb9>
    0x2cabbef: mov    rdi,rbx
    0x2cabbf2: mov    esi,ebp
    0x2cabbf4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabbf9: mov    rsi,QWORD PTR [rip+0xe699c0]        # 3b155c0 <GameCore::Lua::IDistrict::lSetDamage(lua_State*)+0xe69600>
    0x2cabc00: lea    rcx,[rip+0x2d0074]        # 2f7bc7b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x40b>
    0x2cabc07: xor    edx,edx
    0x2cabc09: xor    r8d,r8d
    0x2cabc0c: mov    rdi,rbx
    0x2cabc0f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabc14: lea    rdx,[rip+0x2d0061]        # 2f7bc7c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x40c>
    0x2cabc1b: mov    rdi,rbx
    0x2cabc1e: mov    esi,ebp
    0x2cabc20: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabc25: mov    rsi,QWORD PTR [rip+0xe5fb14]        # 3b0b740 <GameCore::Lua::IDistrict::lChangeDamage(lua_State*)+0xe5f770>
    0x2cabc2c: lea    rcx,[rip+0x2d0053]        # 2f7bc86 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x416>
    0x2cabc33: xor    edx,edx
    0x2cabc35: xor    r8d,r8d
    0x2cabc38: mov    rdi,rbx
    0x2cabc3b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabc40: lea    rdx,[rip+0x2d0040]        # 2f7bc87 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x417>
    0x2cabc47: mov    rdi,rbx
    0x2cabc4a: mov    esi,ebp
    0x2cabc4c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabc51: mov    rsi,QWORD PTR [rip+0xe6bcb0]        # 3b17908 <GameCore::Lua::IDistrict::lGetMaxDamage(lua_State*)+0xe6b928>
    0x2cabc58: lea    rcx,[rip+0x260cb4]        # 2f0c913 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xc3>
    0x2cabc5f: xor    edx,edx
    0x2cabc61: xor    r8d,r8d
    0x2cabc64: mov    rdi,rbx
    0x2cabc67: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabc6c: lea    rdx,[rip+0x260ca1]        # 2f0c914 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xc4>
    0x2cabc73: mov    rdi,rbx
    0x2cabc76: mov    esi,ebp
    0x2cabc78: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabc7d: mov    rsi,QWORD PTR [rip+0xe72e84]        # 3b1eb08 <GameCore::Lua::IDistrict::lGetDefenseStrength(lua_State*)+0xe72cc8>
    0x2cabc84: lea    rcx,[rip+0x260cae]        # 2f0c939 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xe9>
    0x2cabc8b: xor    edx,edx
    0x2cabc8d: xor    r8d,r8d
    0x2cabc90: mov    rdi,rbx
    0x2cabc93: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabc98: lea    rdx,[rip+0x260c9b]        # 2f0c93a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xea>
    0x2cabc9f: mov    rdi,rbx
    0x2cabca2: mov    esi,ebp
    0x2cabca4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabca9: mov    rsi,QWORD PTR [rip+0xe6e888]        # 3b1a538 <GameCore::Lua::IDistrict::lGetYield(lua_State*)+0xe6e548>
    0x2cabcb0: lea    rcx,[rip+0x25e26b]        # 2f09f22 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x212>
    0x2cabcb7: xor    edx,edx
    0x2cabcb9: xor    r8d,r8d
    0x2cabcbc: mov    rdi,rbx
    0x2cabcbf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabcc4: lea    rdx,[rip+0x25e258]        # 2f09f23 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x213>
    0x2cabccb: mov    rdi,rbx
    0x2cabcce: mov    esi,ebp
    0x2cabcd0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabcd5: mov    rsi,QWORD PTR [rip+0xe6c324]        # 3b18000 <GameCore::Lua::IDistrict::lGetProperty(lua_State*)+0xe6c180>
    0x2cabcdc: lea    rcx,[rip+0x25e14b]        # 2f09e2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11e>
    0x2cabce3: xor    edx,edx
    0x2cabce5: xor    r8d,r8d
    0x2cabce8: mov    rdi,rbx
    0x2cabceb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabcf0: lea    rdx,[rip+0x25e138]        # 2f09e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11f>
    0x2cabcf7: mov    rdi,rbx
    0x2cabcfa: mov    esi,ebp
    0x2cabcfc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cabd01: mov    rsi,QWORD PTR [rip+0xe6e1c0]        # 3b19ec8 <GameCore::Lua::IDistrict::lSetProperty(lua_State*)+0xe6e018>
    0x2cabd08: lea    rcx,[rip+0x2cf4b7]        # 2f7b1c6 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f6>
    0x2cabd0f: xor    edx,edx
    0x2cabd11: xor    r8d,r8d
    0x2cabd14: mov    rdi,rbx
    0x2cabd17: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cabd1c: lea    rdx,[rip+0x2cf4a4]        # 2f7b1c7 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f7>
    0x2cabd23: mov    rdi,rbx
    0x2cabd26: mov    esi,ebp
    0x2cabd28: add    rsp,0x8
    0x2cabd2c: pop    rbx
    0x2cabd2d: pop    rbp
    0x2cabd2e: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2caba10";
}
// XP2 pending 0x2cabf30
void GameCore::Lua::IDistrict::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cabf30: jmp    1e3e450 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cabf30";
}
// XP2 pending 0x2ca3d00
const char * GameCore::Lua::IDistrict::GetTypeName() {
    /* XP2 assembly
    0x2ca3d00: lea    rax,[rip+0x156c13]        # 2dfa91a <_fini+0x946>
    0x2ca3d07: ret
    */
    throw "TODO: reconstruct 0x2ca3d00";
}
// XP2 pending 0x2cabf40
int32 GameCore::Lua::IDistrict::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2cabf40: mov    rsi,QWORD PTR [rip+0xe605b9]        # 3b0c500 <GameCore::District::Instance::GetX() const+0xe6d2a0>
    0x2cabf47: xor    edx,edx
    0x2cabf49: jmp    1e04e10 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cabf40";
}
// XP2 pending 0x2cabf50
int32 GameCore::Lua::IDistrict::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2cabf50: mov    rsi,QWORD PTR [rip+0xe657d9]        # 3b11730 <GameCore::District::Instance::GetY() const+0xe724c0>
    0x2cabf57: xor    edx,edx
    0x2cabf59: jmp    1e04e10 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cabf50";
}
// XP2 pending 0x2cabd40
int32 GameCore::Lua::IDistrict::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2cabd40: push   r14
    0x2cabd42: push   rbx
    0x2cabd43: push   rax
    0x2cabd44: mov    r14,rdi
    0x2cabd47: mov    esi,0x1
    0x2cabd4c: mov    edx,0x1
    0x2cabd51: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cabd56: mov    rbx,rax
    0x2cabd59: mov    rdi,rbx
    0x2cabd5c: call   1fb8b90 <GameCore::District::Instance::GetX() const@plt>
    0x2cabd61: mov    rdi,r14
    0x2cabd64: mov    esi,eax
    0x2cabd66: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cabd6b: mov    rdi,rbx
    0x2cabd6e: call   1fb8e38 <GameCore::District::Instance::GetY() const@plt>
    0x2cabd73: mov    rdi,r14
    0x2cabd76: mov    esi,eax
    0x2cabd78: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cabd7d: mov    eax,0x2
    0x2cabd82: add    rsp,0x8
    0x2cabd86: pop    rbx
    0x2cabd87: pop    r14
    0x2cabd89: ret
    */
    throw "TODO: reconstruct 0x2cabd40";
}
// XP2 pending 0x2cabf60
int32 GameCore::Lua::IDistrict::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2cabf60: mov    rsi,QWORD PTR [rip+0xe742b9]        # 3b20220 <GameCore::District::Instance::GetID() const+0x197cb60>
    0x2cabf67: xor    edx,edx
    0x2cabf69: jmp    1ec61b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cabf60";
}
// XP2 pending 0x2cabf90
int32 GameCore::Lua::IDistrict::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x2cabf90: mov    rsi,QWORD PTR [rip+0xe60d81]        # 3b0cd18 <GameCore::District::Instance::GetOwner() const+0x11ee6a8>
    0x2cabf97: xor    edx,edx
    0x2cabf99: jmp    1eab530 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cabf90";
}
// XP2 pending 0x2cabf70
int32 GameCore::Lua::IDistrict::lIsComplete(lua_State * L) {
    /* XP2 assembly
    0x2cabf70: mov    rsi,QWORD PTR [rip+0xe66ba9]        # 3b12b20 <GameCore::District::Instance::IsComplete() const+0x1b30670>
    0x2cabf77: xor    edx,edx
    0x2cabf79: jmp    1f903a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cabf70";
}
// XP2 pending 0x2cabf80
int32 GameCore::Lua::IDistrict::lIsPillaged(lua_State * L) {
    /* XP2 assembly
    0x2cabf80: mov    rsi,QWORD PTR [rip+0xe63c49]        # 3b0fbd0 <GameCore::District::Instance::IsPillaged() const+0x11f10b0>
    0x2cabf87: xor    edx,edx
    0x2cabf89: jmp    1f903a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cabf80";
}
// XP2 pending 0x2cabd90
int32 GameCore::Lua::IDistrict::lSetPillaged(lua_State * L) {
    /* XP2 assembly
    0x2cabd90: push   r14
    0x2cabd92: push   rbx
    0x2cabd93: push   rax
    0x2cabd94: mov    rbx,rdi
    0x2cabd97: mov    esi,0x1
    0x2cabd9c: mov    edx,0x1
    0x2cabda1: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cabda6: mov    r14,rax
    0x2cabda9: test   r14,r14
    0x2cabdac: je     2cabdeb
    0x2cabdae: mov    esi,0x2
    0x2cabdb3: mov    rdi,rbx
    0x2cabdb6: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cabdbb: mov    ebx,eax
    0x2cabdbd: mov    rdi,r14
    0x2cabdc0: call   1e5bee0 <GameCore::District::Instance::EditCity()@plt>
    0x2cabdc5: test   rax,rax
    0x2cabdc8: je     2cabdeb
    0x2cabdca: mov    rdi,rax
    0x2cabdcd: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2cabdd2: movzx  edx,bl
    0x2cabdd5: mov    ecx,0xffffffff
    0x2cabdda: mov    r8d,0xffffffff
    0x2cabde0: mov    rdi,rax
    0x2cabde3: mov    rsi,r14
    0x2cabde6: call   1f19b20 <GameCore::City::Districts::SetPillaged(GameCore::District::Instance*, bool, GameCore::PlayerTypes, GameCore::CityTransferTypes)@plt>
    0x2cabdeb: xor    eax,eax
    0x2cabded: add    rsp,0x8
    0x2cabdf1: pop    rbx
    0x2cabdf2: pop    r14
    0x2cabdf4: ret
    */
    throw "TODO: reconstruct 0x2cabd90";
}
// XP2 pending 0x2cabe00
int32 GameCore::Lua::IDistrict::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2cabe00: push   rbp
    0x2cabe01: push   rbx
    0x2cabe02: push   rax
    0x2cabe03: mov    rbx,rdi
    0x2cabe06: mov    ebp,0x1
    0x2cabe0b: mov    esi,0x1
    0x2cabe10: mov    edx,0x1
    0x2cabe15: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cabe1a: test   rax,rax
    0x2cabe1d: je     2cabe34
    0x2cabe1f: mov    rdi,rax
    0x2cabe22: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x2cabe27: mov    rdi,rbx
    0x2cabe2a: mov    rsi,rax
    0x2cabe2d: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2cabe32: jmp    2cabe36
    0x2cabe34: xor    ebp,ebp
    0x2cabe36: mov    eax,ebp
    0x2cabe38: add    rsp,0x8
    0x2cabe3c: pop    rbx
    0x2cabe3d: pop    rbp
    0x2cabe3e: ret
    */
    throw "TODO: reconstruct 0x2cabe00";
}
// XP2 pending 0x2cabfa0
int32 GameCore::Lua::IDistrict::lGetType(lua_State * L) {
    /* XP2 assembly
    0x2cabfa0: mov    rsi,QWORD PTR [rip+0xe6cd51]        # 3b18cf8 <GameCore::District::Instance::GetType() const+0x1b33528>
    0x2cabfa7: xor    edx,edx
    0x2cabfa9: jmp    1f279a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<GameCore::DistrictTypes>(lua_State*, GameCore::DistrictTypes (GameCore::District::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cabfa0";
}
// XP2 pending 0x2cabfb0
int32 GameCore::Lua::IDistrict::lGetDamage(lua_State * L) {
    /* XP2 assembly
    0x2cabfb0: mov    rsi,QWORD PTR [rip+0xe70089]        # 3b1c040 <GameCore::District::Instance::GetDamage(GameCore::DefenseTypes) const+0x11fc8e0>
    0x2cabfb7: xor    edx,edx
    0x2cabfb9: jmp    1f92050 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<int, GameCore::DefenseTypes>(lua_State*, int (GameCore::District::Instance::*)(GameCore::DefenseTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cabfb0";
}
// XP2 pending 0x2cabfc0
int32 GameCore::Lua::IDistrict::lSetDamage(lua_State * L) {
    /* XP2 assembly
    0x2cabfc0: mov    rsi,QWORD PTR [rip+0xe5a569]        # 3b06530 <GameCore::District::Instance::SetDamage(GameCore::DefenseTypes, int)+0x11e6da0>
    0x2cabfc7: xor    edx,edx
    0x2cabfc9: jmp    1fa26e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<GameCore::DefenseTypes, int>(lua_State*, void (GameCore::District::Instance::*)(GameCore::DefenseTypes, int))@plt>
    */
    throw "TODO: reconstruct 0x2cabfc0";
}
// XP2 pending 0x2cabfd0
int32 GameCore::Lua::IDistrict::lChangeDamage(lua_State * L) {
    /* XP2 assembly
    0x2cabfd0: mov    rsi,QWORD PTR [rip+0xe70fa9]        # 3b1cf80 <GameCore::District::Instance::ChangeDamage(GameCore::DefenseTypes, int, GameCore::PlayerTypes)+0x11fd740>
    0x2cabfd7: xor    edx,edx
    0x2cabfd9: jmp    1e25460 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<GameCore::DefenseTypes, int, GameCore::PlayerTypes>(lua_State*, void (GameCore::District::Instance::*)(GameCore::DefenseTypes, int, GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cabfd0";
}
// XP2 pending 0x2cabfe0
int32 GameCore::Lua::IDistrict::lGetMaxDamage(lua_State * L) {
    /* XP2 assembly
    0x2cabfe0: mov    rsi,QWORD PTR [rip+0xe638f1]        # 3b0f8d8 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const+0x11f0228>
    0x2cabfe7: xor    edx,edx
    0x2cabfe9: jmp    1f92050 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<int, GameCore::DefenseTypes>(lua_State*, int (GameCore::District::Instance::*)(GameCore::DefenseTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cabfe0";
}
// XP2 pending 0x2cabe40
int32 GameCore::Lua::IDistrict::lGetDefenseStrength(lua_State * L) {
    /* XP2 assembly
    0x2cabe40: push   r14
    0x2cabe42: push   rbx
    0x2cabe43: push   rax
    0x2cabe44: mov    rbx,rdi
    0x2cabe47: mov    esi,0x1
    0x2cabe4c: mov    edx,0x1
    0x2cabe51: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cabe56: mov    r14,rsp
    0x2cabe59: xor    edx,edx
    0x2cabe5b: mov    rdi,r14
    0x2cabe5e: mov    rsi,rax
    0x2cabe61: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x2cabe66: mov    rdi,rbx
    0x2cabe69: mov    rsi,r14
    0x2cabe6c: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2cabe71: mov    eax,0x1
    0x2cabe76: add    rsp,0x8
    0x2cabe7a: pop    rbx
    0x2cabe7b: pop    r14
    0x2cabe7d: ret
    */
    throw "TODO: reconstruct 0x2cabe40";
}
// XP2 pending 0x2cabff0
int32 GameCore::Lua::IDistrict::lGetYield(lua_State * L) {
    /* XP2 assembly
    0x2cabff0: mov    rsi,QWORD PTR [rip+0xe6de01]        # 3b19df8 <GameCore::District::Instance::GetYield(GameCore::YieldTypes) const+0x11fb258>
    0x2cabff7: xor    edx,edx
    0x2cabff9: jmp    1e213c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<int, GameCore::YieldTypes>(lua_State*, int (GameCore::District::Instance::*)(GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cabff0";
}
// XP2 pending 0x2cabe80
int32 GameCore::Lua::IDistrict::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x2cabe80: push   rbx
    0x2cabe81: mov    rbx,rdi
    0x2cabe84: mov    esi,0x1
    0x2cabe89: mov    edx,0x1
    0x2cabe8e: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cabe93: mov    rdi,rax
    0x2cabe96: call   1f3ea60 <GameCore::District::Instance::GetDynamicProperties() const@plt>
    0x2cabe9b: mov    esi,0x2
    0x2cabea0: mov    rdi,rbx
    0x2cabea3: mov    rdx,rax
    0x2cabea6: pop    rbx
    0x2cabea7: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    */
    throw "TODO: reconstruct 0x2cabe80";
}
// XP2 pending 0x2cabeb0
int32 GameCore::Lua::IDistrict::lSetProperty(lua_State * L) {
    /* XP2 assembly
    0x2cabeb0: push   r14
    0x2cabeb2: push   rbx
    0x2cabeb3: sub    rsp,0x18
    0x2cabeb7: mov    rbx,rdi
    0x2cabeba: mov    esi,0x1
    0x2cabebf: mov    edx,0x1
    0x2cabec4: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cabec9: mov    r14,rax
    0x2cabecc: mov    rdi,r14
    0x2cabecf: call   1e77e20 <GameCore::District::Instance::EditDynamicProperties()@plt>
    0x2cabed4: lea    rcx,[rsp+0x4]
    0x2cabed9: mov    esi,0x2
    0x2cabede: mov    rdi,rbx
    0x2cabee1: mov    rdx,rax
    0x2cabee4: call   1f2b0c0 <GameCore::Lua::Utility::SetProperty(lua_State*, int, Data::TypedVariantKeyedContainer&, unsigned int*)@plt>
    0x2cabee9: add    eax,0xfffffffd
    0x2cabeec: cmp    eax,0x1
    0x2cabeef: ja     2cabf21
    0x2cabef1: lea    rdi,[rsp+0x8]
    0x2cabef6: mov    esi,0x9ef8f3e7
    0x2cabefb: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2cabf00: lea    rbx,[rsp+0x10]
    0x2cabf05: mov    rdi,rbx
    0x2cabf08: mov    rsi,r14
    0x2cabf0b: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2cabf10: mov    edx,DWORD PTR [rsp+0x4]
    0x2cabf14: mov    rdi,QWORD PTR [rsp+0x8]
    0x2cabf19: mov    rsi,rbx
    0x2cabf1c: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2cabf21: xor    eax,eax
    0x2cabf23: add    rsp,0x18
    0x2cabf27: pop    rbx
    0x2cabf28: pop    r14
    0x2cabf2a: ret
    */
    throw "TODO: reconstruct 0x2cabeb0";
}
#endif // XP2 scaffold
