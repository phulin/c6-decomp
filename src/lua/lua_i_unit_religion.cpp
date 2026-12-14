
#if 0 // XP2 scaffold
// GameCore::Lua::IUnitReligion
// XP2 pending 0x2ce5a70
void GameCore::Lua::IUnitReligion::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ce5a70: push   rbp
    0x2ce5a71: push   rbx
    0x2ce5a72: push   rax
    0x2ce5a73: mov    ebp,esi
    0x2ce5a75: mov    rbx,rdi
    0x2ce5a78: mov    rsi,QWORD PTR [rip+0xe354c1]        # 3b1af40 <GameCore::Lua::IUnitReligion::lGetReligiousStrength(lua_State*)+0xe34fe0>
    0x2ce5a7f: lea    rcx,[rip+0x22de1a]        # 2f138a0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2f0>
    0x2ce5a86: xor    edx,edx
    0x2ce5a88: xor    r8d,r8d
    0x2ce5a8b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5a90: lea    rdx,[rip+0x22de0a]        # 2f138a1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2f1>
    0x2ce5a97: mov    rdi,rbx
    0x2ce5a9a: mov    esi,ebp
    0x2ce5a9c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5aa1: mov    rsi,QWORD PTR [rip+0xe3a228]        # 3b1fcd0 <GameCore::Lua::IUnitReligion::lChangeReligiousStrength(lua_State*)+0xe39d60>
    0x2ce5aa8: lea    rcx,[rip+0x29d26d]        # 2f82d1c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x41c>
    0x2ce5aaf: xor    edx,edx
    0x2ce5ab1: xor    r8d,r8d
    0x2ce5ab4: mov    rdi,rbx
    0x2ce5ab7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5abc: lea    rdx,[rip+0x29d25a]        # 2f82d1d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x41d>
    0x2ce5ac3: mov    rdi,rbx
    0x2ce5ac6: mov    esi,ebp
    0x2ce5ac8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5acd: mov    rsi,QWORD PTR [rip+0xe301ac]        # 3b15c80 <GameCore::Lua::IUnitReligion::lGetReligionType(lua_State*)+0xe2fd00>
    0x2ce5ad4: lea    rcx,[rip+0x22dddb]        # 2f138b6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x306>
    0x2ce5adb: xor    edx,edx
    0x2ce5add: xor    r8d,r8d
    0x2ce5ae0: mov    rdi,rbx
    0x2ce5ae3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5ae8: lea    rdx,[rip+0x22ddc8]        # 2f138b7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x307>
    0x2ce5aef: mov    rdi,rbx
    0x2ce5af2: mov    esi,ebp
    0x2ce5af4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5af9: mov    rsi,QWORD PTR [rip+0xe2f388]        # 3b14e88 <GameCore::Lua::IUnitReligion::lSetReligionType(lua_State*)+0xe2ef88>
    0x2ce5b00: lea    rcx,[rip+0x29d22e]        # 2f82d35 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x435>
    0x2ce5b07: xor    edx,edx
    0x2ce5b09: xor    r8d,r8d
    0x2ce5b0c: mov    rdi,rbx
    0x2ce5b0f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5b14: lea    rdx,[rip+0x29d21b]        # 2f82d36 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x436>
    0x2ce5b1b: mov    rdi,rbx
    0x2ce5b1e: mov    esi,ebp
    0x2ce5b20: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5b25: mov    rsi,QWORD PTR [rip+0xe20594]        # 3b060c0 <GameCore::Lua::IUnitReligion::lGetSpreadCharges(lua_State*)+0xe20130>
    0x2ce5b2c: lea    rcx,[rip+0x22dd30]        # 2f13863 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2b3>
    0x2ce5b33: xor    edx,edx
    0x2ce5b35: xor    r8d,r8d
    0x2ce5b38: mov    rdi,rbx
    0x2ce5b3b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5b40: lea    rdx,[rip+0x22dd1d]        # 2f13864 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2b4>
    0x2ce5b47: mov    rdi,rbx
    0x2ce5b4a: mov    esi,ebp
    0x2ce5b4c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5b51: mov    rsi,QWORD PTR [rip+0xe2d0b0]        # 3b12c08 <GameCore::Lua::IUnitReligion::lChangeSpreadCharges(lua_State*)+0xe2cc68>
    0x2ce5b58: lea    rcx,[rip+0x29d1e7]        # 2f82d46 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x446>
    0x2ce5b5f: xor    edx,edx
    0x2ce5b61: xor    r8d,r8d
    0x2ce5b64: mov    rdi,rbx
    0x2ce5b67: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5b6c: lea    rdx,[rip+0x29d1d4]        # 2f82d47 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x447>
    0x2ce5b73: mov    rdi,rbx
    0x2ce5b76: mov    esi,ebp
    0x2ce5b78: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5b7d: mov    rsi,QWORD PTR [rip+0xe25c3c]        # 3b0b7c0 <GameCore::Lua::IUnitReligion::lGetReligiousHealCharges(lua_State*)+0xe25810>
    0x2ce5b84: lea    rcx,[rip+0x22dcea]        # 2f13875 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2c5>
    0x2ce5b8b: xor    edx,edx
    0x2ce5b8d: xor    r8d,r8d
    0x2ce5b90: mov    rdi,rbx
    0x2ce5b93: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5b98: lea    rdx,[rip+0x22dcd7]        # 2f13876 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2c6>
    0x2ce5b9f: mov    rdi,rbx
    0x2ce5ba2: mov    esi,ebp
    0x2ce5ba4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5ba9: mov    rsi,QWORD PTR [rip+0xe21968]        # 3b07518 <GameCore::Lua::IUnitReligion::lChangeReligiousHealCharges(lua_State*)+0xe21558>
    0x2ce5bb0: lea    rcx,[rip+0x29d1a4]        # 2f82d5b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x45b>
    0x2ce5bb7: xor    edx,edx
    0x2ce5bb9: xor    r8d,r8d
    0x2ce5bbc: mov    rdi,rbx
    0x2ce5bbf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5bc4: lea    rdx,[rip+0x29d191]        # 2f82d5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x45c>
    0x2ce5bcb: mov    rdi,rbx
    0x2ce5bce: mov    esi,ebp
    0x2ce5bd0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5bd5: mov    rsi,QWORD PTR [rip+0xe38f64]        # 3b1eb40 <GameCore::Lua::IUnitReligion::lGetNWDeferredCharges(lua_State*)+0xe38b70>
    0x2ce5bdc: lea    rcx,[rip+0x29d194]        # 2f82d77 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x477>
    0x2ce5be3: xor    edx,edx
    0x2ce5be5: xor    r8d,r8d
    0x2ce5be8: mov    rdi,rbx
    0x2ce5beb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5bf0: lea    rdx,[rip+0x29d181]        # 2f82d78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x478>
    0x2ce5bf7: mov    rdi,rbx
    0x2ce5bfa: mov    esi,ebp
    0x2ce5bfc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5c01: mov    rsi,QWORD PTR [rip+0xe23c90]        # 3b09898 <GameCore::Lua::IUnitReligion::lChangeNWDeferredCharges(lua_State*)+0xe238b8>
    0x2ce5c08: lea    rcx,[rip+0x29d17e]        # 2f82d8d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x48d>
    0x2ce5c0f: xor    edx,edx
    0x2ce5c11: xor    r8d,r8d
    0x2ce5c14: mov    rdi,rbx
    0x2ce5c17: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5c1c: lea    rdx,[rip+0x29d16b]        # 2f82d8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x48e>
    0x2ce5c23: mov    rdi,rbx
    0x2ce5c26: mov    esi,ebp
    0x2ce5c28: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5c2d: mov    rsi,QWORD PTR [rip+0xe39b0c]        # 3b1f740 <GameCore::Lua::IUnitReligion::lGetInitiationYield(lua_State*)+0xe39750>
    0x2ce5c34: lea    rcx,[rip+0x29d16b]        # 2f82da6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x4a6>
    0x2ce5c3b: xor    edx,edx
    0x2ce5c3d: xor    r8d,r8d
    0x2ce5c40: mov    rdi,rbx
    0x2ce5c43: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5c48: lea    rdx,[rip+0x29d158]        # 2f82da7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x4a7>
    0x2ce5c4f: mov    rdi,rbx
    0x2ce5c52: mov    esi,ebp
    0x2ce5c54: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5c59: mov    rsi,QWORD PTR [rip+0xe24620]        # 3b0a280 <GameCore::Lua::IUnitReligion::lSetInitiationYield(lua_State*)+0xe24280>
    0x2ce5c60: lea    rcx,[rip+0x29d153]        # 2f82dba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x4ba>
    0x2ce5c67: xor    edx,edx
    0x2ce5c69: xor    r8d,r8d
    0x2ce5c6c: mov    rdi,rbx
    0x2ce5c6f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5c74: lea    rdx,[rip+0x29d140]        # 2f82dbb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x4bb>
    0x2ce5c7b: mov    rdi,rbx
    0x2ce5c7e: mov    esi,ebp
    0x2ce5c80: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5c85: mov    rsi,QWORD PTR [rip+0xe27ad4]        # 3b0d760 <GameCore::Lua::IUnitReligion::lGetInitiationAmount(lua_State*)+0xe27750>
    0x2ce5c8c: lea    rcx,[rip+0x29d13b]        # 2f82dce <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x4ce>
    0x2ce5c93: xor    edx,edx
    0x2ce5c95: xor    r8d,r8d
    0x2ce5c98: mov    rdi,rbx
    0x2ce5c9b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5ca0: lea    rdx,[rip+0x29d128]        # 2f82dcf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x4cf>
    0x2ce5ca7: mov    rdi,rbx
    0x2ce5caa: mov    esi,ebp
    0x2ce5cac: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5cb1: mov    rsi,QWORD PTR [rip+0xe295e0]        # 3b0f298 <GameCore::Lua::IUnitReligion::lSetInitiationAmount(lua_State*)+0xe29278>
    0x2ce5cb8: lea    rcx,[rip+0x29d124]        # 2f82de3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x4e3>
    0x2ce5cbf: xor    edx,edx
    0x2ce5cc1: xor    r8d,r8d
    0x2ce5cc4: mov    rdi,rbx
    0x2ce5cc7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5ccc: lea    rdx,[rip+0x29d111]        # 2f82de4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x4e4>
    0x2ce5cd3: mov    rdi,rbx
    0x2ce5cd6: mov    esi,ebp
    0x2ce5cd8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5cdd: mov    rsi,QWORD PTR [rip+0xe2d8bc]        # 3b135a0 <GameCore::Lua::IUnitReligion::lGetEvictPercent(lua_State*)+0xe2d570>
    0x2ce5ce4: lea    rcx,[rip+0x29d10d]        # 2f82df8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x4f8>
    0x2ce5ceb: xor    edx,edx
    0x2ce5ced: xor    r8d,r8d
    0x2ce5cf0: mov    rdi,rbx
    0x2ce5cf3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5cf8: lea    rdx,[rip+0x29d0fa]        # 2f82df9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x4f9>
    0x2ce5cff: mov    rdi,rbx
    0x2ce5d02: mov    esi,ebp
    0x2ce5d04: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5d09: mov    rsi,QWORD PTR [rip+0xe25110]        # 3b0ae20 <GameCore::Lua::IUnitReligion::lSetEvictPercent(lua_State*)+0xe24de0>
    0x2ce5d10: lea    rcx,[rip+0x29d0f2]        # 2f82e09 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x509>
    0x2ce5d17: xor    edx,edx
    0x2ce5d19: xor    r8d,r8d
    0x2ce5d1c: mov    rdi,rbx
    0x2ce5d1f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5d24: lea    rdx,[rip+0x29d0df]        # 2f82e0a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x50a>
    0x2ce5d2b: mov    rdi,rbx
    0x2ce5d2e: mov    esi,ebp
    0x2ce5d30: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5d35: mov    rsi,QWORD PTR [rip+0xe28b7c]        # 3b0e8b8 <GameCore::Lua::IUnitReligion::lChangeEvictPercent(lua_State*)+0xe28868>
    0x2ce5d3c: lea    rcx,[rip+0x29d0d7]        # 2f82e1a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x51a>
    0x2ce5d43: xor    edx,edx
    0x2ce5d45: xor    r8d,r8d
    0x2ce5d48: mov    rdi,rbx
    0x2ce5d4b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5d50: lea    rdx,[rip+0x29d0c4]        # 2f82e1b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x51b>
    0x2ce5d57: mov    rdi,rbx
    0x2ce5d5a: mov    esi,ebp
    0x2ce5d5c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5d61: mov    rsi,QWORD PTR [rip+0xe318e0]        # 3b17648 <GameCore::Lua::IUnitReligion::lGetForeignSpreadModifier(lua_State*)+0xe315e8>
    0x2ce5d68: lea    rcx,[rip+0x29d0bf]        # 2f82e2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x52e>
    0x2ce5d6f: xor    edx,edx
    0x2ce5d71: xor    r8d,r8d
    0x2ce5d74: mov    rdi,rbx
    0x2ce5d77: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5d7c: lea    rdx,[rip+0x29d0ac]        # 2f82e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x52f>
    0x2ce5d83: mov    rdi,rbx
    0x2ce5d86: mov    esi,ebp
    0x2ce5d88: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5d8d: mov    rsi,QWORD PTR [rip+0xe239dc]        # 3b09770 <GameCore::Lua::IUnitReligion::lSetForeignSpreadModifier(lua_State*)+0xe23700>
    0x2ce5d94: lea    rcx,[rip+0x29d0ad]        # 2f82e48 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x548>
    0x2ce5d9b: xor    edx,edx
    0x2ce5d9d: xor    r8d,r8d
    0x2ce5da0: mov    rdi,rbx
    0x2ce5da3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5da8: lea    rdx,[rip+0x29d09a]        # 2f82e49 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x549>
    0x2ce5daf: mov    rdi,rbx
    0x2ce5db2: mov    esi,ebp
    0x2ce5db4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5db9: mov    rsi,QWORD PTR [rip+0xe29868]        # 3b0f628 <GameCore::Lua::IUnitReligion::lChangeForeignSpreadModifier(lua_State*)+0xe295a8>
    0x2ce5dc0: lea    rcx,[rip+0x29d09b]        # 2f82e62 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x562>
    0x2ce5dc7: xor    edx,edx
    0x2ce5dc9: xor    r8d,r8d
    0x2ce5dcc: mov    rdi,rbx
    0x2ce5dcf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5dd4: lea    rdx,[rip+0x29d088]        # 2f82e63 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x563>
    0x2ce5ddb: mov    rdi,rbx
    0x2ce5dde: mov    esi,ebp
    0x2ce5de0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5de5: mov    rsi,QWORD PTR [rip+0xe2a7cc]        # 3b105b8 <GameCore::Lua::IUnitReligion::lIsConvertsBarbarians(lua_State*)+0xe2a528>
    0x2ce5dec: lea    rcx,[rip+0x29d08c]        # 2f82e7f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x57f>
    0x2ce5df3: xor    edx,edx
    0x2ce5df5: xor    r8d,r8d
    0x2ce5df8: mov    rdi,rbx
    0x2ce5dfb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5e00: lea    rdx,[rip+0x29d079]        # 2f82e80 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x580>
    0x2ce5e07: mov    rdi,rbx
    0x2ce5e0a: mov    esi,ebp
    0x2ce5e0c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5e11: mov    rsi,QWORD PTR [rip+0xe2cc60]        # 3b12a78 <GameCore::Lua::IUnitReligion::lSetConvertsBarbarians(lua_State*)+0xe2c9d8>
    0x2ce5e18: lea    rcx,[rip+0x29d076]        # 2f82e95 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x595>
    0x2ce5e1f: xor    edx,edx
    0x2ce5e21: xor    r8d,r8d
    0x2ce5e24: mov    rdi,rbx
    0x2ce5e27: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5e2c: lea    rdx,[rip+0x29d063]        # 2f82e96 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x596>
    0x2ce5e33: mov    rdi,rbx
    0x2ce5e36: mov    esi,ebp
    0x2ce5e38: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5e3d: mov    rsi,QWORD PTR [rip+0xe3137c]        # 3b171c0 <GameCore::Lua::IUnitReligion::lIsNoForeignSpread(lua_State*)+0xe31110>
    0x2ce5e44: lea    rcx,[rip+0x29d061]        # 2f82eac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x5ac>
    0x2ce5e4b: xor    edx,edx
    0x2ce5e4d: xor    r8d,r8d
    0x2ce5e50: mov    rdi,rbx
    0x2ce5e53: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5e58: lea    rdx,[rip+0x29d04e]        # 2f82ead <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x5ad>
    0x2ce5e5f: mov    rdi,rbx
    0x2ce5e62: mov    esi,ebp
    0x2ce5e64: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5e69: mov    rsi,QWORD PTR [rip+0xe35130]        # 3b1afa0 <GameCore::Lua::IUnitReligion::lSetNoForeignSpread(lua_State*)+0xe34ee0>
    0x2ce5e70: lea    rcx,[rip+0x29d048]        # 2f82ebf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x5bf>
    0x2ce5e77: xor    edx,edx
    0x2ce5e79: xor    r8d,r8d
    0x2ce5e7c: mov    rdi,rbx
    0x2ce5e7f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5e84: lea    rdx,[rip+0x29d035]        # 2f82ec0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x5c0>
    0x2ce5e8b: mov    rdi,rbx
    0x2ce5e8e: mov    esi,ebp
    0x2ce5e90: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5e95: mov    rsi,QWORD PTR [rip+0xe25584]        # 3b0b420 <GameCore::Lua::IUnitReligion::lIsRelicUponDeath(lua_State*)+0xe25350>
    0x2ce5e9c: lea    rcx,[rip+0x29d030]        # 2f82ed3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x5d3>
    0x2ce5ea3: xor    edx,edx
    0x2ce5ea5: xor    r8d,r8d
    0x2ce5ea8: mov    rdi,rbx
    0x2ce5eab: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5eb0: lea    rdx,[rip+0x29d01d]        # 2f82ed4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x5d4>
    0x2ce5eb7: mov    rdi,rbx
    0x2ce5eba: mov    esi,ebp
    0x2ce5ebc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce5ec1: mov    rsi,QWORD PTR [rip+0xe25858]        # 3b0b720 <GameCore::Lua::IUnitReligion::lSetRelicUponDeath(lua_State*)+0xe25640>
    0x2ce5ec8: lea    rcx,[rip+0x29d016]        # 2f82ee5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x5e5>
    0x2ce5ecf: xor    edx,edx
    0x2ce5ed1: xor    r8d,r8d
    0x2ce5ed4: mov    rdi,rbx
    0x2ce5ed7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce5edc: lea    rdx,[rip+0x29d003]        # 2f82ee6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x5e6>
    0x2ce5ee3: mov    rdi,rbx
    0x2ce5ee6: mov    esi,ebp
    0x2ce5ee8: add    rsp,0x8
    0x2ce5eec: pop    rbx
    0x2ce5eed: pop    rbp
    0x2ce5eee: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ce5a70";
}
// XP2 pending 0x2ce5f50
void GameCore::Lua::IUnitReligion::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce5f50: jmp    1f44e30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ce5f50";
}
// XP2 pending 0x2ce39f0
const char * GameCore::Lua::IUnitReligion::GetTypeName() {
    /* XP2 assembly
    0x2ce39f0: lea    rax,[rip+0x29f182]        # 2f82b79 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x279>
    0x2ce39f7: ret
    */
    throw "TODO: reconstruct 0x2ce39f0";
}
// XP2 pending 0x2ce5f60
int32 GameCore::Lua::IUnitReligion::lGetReligiousStrength(lua_State * L) {
    /* XP2 assembly
    0x2ce5f60: mov    rsi,QWORD PTR [rip+0xe236b1]        # 3b09618 <GameCore::Unit::Religion::GetReligiousStrength() const+0x19cc788>
    0x2ce5f67: xor    edx,edx
    0x2ce5f69: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce5f60";
}
// XP2 pending 0x2ce5f70
int32 GameCore::Lua::IUnitReligion::lChangeReligiousStrength(lua_State * L) {
    /* XP2 assembly
    0x2ce5f70: mov    rsi,QWORD PTR [rip+0xe2ec91]        # 3b14c08 <GameCore::Unit::Religion::ChangeReligiousStrength(int)+0xe2e978>
    0x2ce5f77: xor    edx,edx
    0x2ce5f79: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce5f70";
}
// XP2 pending 0x2ce5f80
int32 GameCore::Lua::IUnitReligion::lGetReligionType(lua_State * L) {
    /* XP2 assembly
    0x2ce5f80: mov    rsi,QWORD PTR [rip+0xe27a79]        # 3b0da00 <GameCore::Unit::Religion::GetReligionType() const+0x19d0b80>
    0x2ce5f87: xor    edx,edx
    0x2ce5f89: jmp    1fa0850 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce5f80";
}
// XP2 pending 0x2ce5f00
int32 GameCore::Lua::IUnitReligion::lSetReligionType(lua_State * L) {
    /* XP2 assembly
    0x2ce5f00: push   r14
    0x2ce5f02: push   rbx
    0x2ce5f03: push   rax
    0x2ce5f04: mov    rbx,rdi
    0x2ce5f07: mov    esi,0x1
    0x2ce5f0c: mov    edx,0x1
    0x2ce5f11: call   1e5b540 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce5f16: mov    r14,rax
    0x2ce5f19: test   r14,r14
    0x2ce5f1c: je     2ce5f42
    0x2ce5f1e: mov    rdi,rbx
    0x2ce5f21: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce5f26: cmp    eax,0x2
    0x2ce5f29: jl     2ce5f42
    0x2ce5f2b: mov    esi,0x2
    0x2ce5f30: mov    rdi,rbx
    0x2ce5f33: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ce5f38: mov    rdi,r14
    0x2ce5f3b: mov    esi,eax
    0x2ce5f3d: call   1e8c400 <GameCore::Unit::Religion::SetReligionType(GameCore::ReligionTypes)@plt>
    0x2ce5f42: xor    eax,eax
    0x2ce5f44: add    rsp,0x8
    0x2ce5f48: pop    rbx
    0x2ce5f49: pop    r14
    0x2ce5f4b: ret
    */
    throw "TODO: reconstruct 0x2ce5f00";
}
// XP2 pending 0x2ce5f90
int32 GameCore::Lua::IUnitReligion::lGetSpreadCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5f90: mov    rsi,QWORD PTR [rip+0xe29009]        # 3b0efa0 <GameCore::Unit::Religion::GetSpreadCharges() const+0x19d22e0>
    0x2ce5f97: xor    edx,edx
    0x2ce5f99: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce5f90";
}
// XP2 pending 0x2ce5fa0
int32 GameCore::Lua::IUnitReligion::lChangeSpreadCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5fa0: mov    rsi,QWORD PTR [rip+0xe2cbb9]        # 3b12b60 <GameCore::Unit::Religion::ChangeSpreadCharges(int)+0xecead0>
    0x2ce5fa7: xor    edx,edx
    0x2ce5fa9: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce5fa0";
}
// XP2 pending 0x2ce5fb0
int32 GameCore::Lua::IUnitReligion::lGetReligiousHealCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5fb0: mov    rsi,QWORD PTR [rip+0xe260c9]        # 3b0c080 <GameCore::Unit::Religion::GetReligiousHealCharges() const+0x19cf0b0>
    0x2ce5fb7: xor    edx,edx
    0x2ce5fb9: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce5fb0";
}
// XP2 pending 0x2ce5fc0
int32 GameCore::Lua::IUnitReligion::lChangeReligiousHealCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5fc0: mov    rsi,QWORD PTR [rip+0xe3abd1]        # 3b20b98 <GameCore::Unit::Religion::ChangeReligiousHealCharges(int)+0xedca98>
    0x2ce5fc7: xor    edx,edx
    0x2ce5fc9: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce5fc0";
}
// XP2 pending 0x2ce5fd0
int32 GameCore::Lua::IUnitReligion::lGetNWDeferredCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5fd0: mov    rsi,QWORD PTR [rip+0xe34e49]        # 3b1ae20 <GameCore::Unit::Religion::GetNWDeferredCharges() const+0xf29f70>
    0x2ce5fd7: xor    edx,edx
    0x2ce5fd9: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce5fd0";
}
// XP2 pending 0x2ce5fe0
int32 GameCore::Lua::IUnitReligion::lChangeNWDeferredCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce5fe0: mov    rsi,QWORD PTR [rip+0xe22709]        # 3b086f0 <GameCore::Unit::Religion::ChangeNWDeferredCharges(int)+0x16e5a10>
    0x2ce5fe7: xor    edx,edx
    0x2ce5fe9: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce5fe0";
}
// XP2 pending 0x2ce5ff0
int32 GameCore::Lua::IUnitReligion::lGetInitiationYield(lua_State * L) {
    /* XP2 assembly
    0x2ce5ff0: mov    rsi,QWORD PTR [rip+0xe23511]        # 3b09508 <GameCore::Unit::Religion::GetInitiationYield() const+0xe231b8>
    0x2ce5ff7: xor    edx,edx
    0x2ce5ff9: jmp    1e0f210 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<GameCore::YieldTypes>(lua_State*, GameCore::YieldTypes (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce5ff0";
}
// XP2 pending 0x2ce6000
int32 GameCore::Lua::IUnitReligion::lSetInitiationYield(lua_State * L) {
    /* XP2 assembly
    0x2ce6000: mov    rsi,QWORD PTR [rip+0xe37af9]        # 3b1db00 <GameCore::Unit::Religion::SetInitiationYield(GameCore::YieldTypes)+0x16faf50>
    0x2ce6007: xor    edx,edx
    0x2ce6009: jmp    1f1ebb0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<GameCore::YieldTypes>(lua_State*, void (GameCore::Unit::Religion::*)(GameCore::YieldTypes))@plt>
    */
    throw "TODO: reconstruct 0x2ce6000";
}
// XP2 pending 0x2ce6010
int32 GameCore::Lua::IUnitReligion::lGetInitiationAmount(lua_State * L) {
    /* XP2 assembly
    0x2ce6010: mov    rsi,QWORD PTR [rip+0xe2a929]        # 3b10940 <GameCore::Unit::Religion::GetInitiationAmount() const+0xe2a570>
    0x2ce6017: xor    edx,edx
    0x2ce6019: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce6010";
}
// XP2 pending 0x2ce6020
int32 GameCore::Lua::IUnitReligion::lSetInitiationAmount(lua_State * L) {
    /* XP2 assembly
    0x2ce6020: mov    rsi,QWORD PTR [rip+0xe28701]        # 3b0e728 <GameCore::Unit::Religion::SetInitiationAmount(int)+0x16ebb68>
    0x2ce6027: xor    edx,edx
    0x2ce6029: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce6020";
}
// XP2 pending 0x2ce6030
int32 GameCore::Lua::IUnitReligion::lGetEvictPercent(lua_State * L) {
    /* XP2 assembly
    0x2ce6030: mov    rsi,QWORD PTR [rip+0xe25891]        # 3b0b8c8 <GameCore::Unit::Religion::GetEvictPercent() const+0x19cebd8>
    0x2ce6037: xor    edx,edx
    0x2ce6039: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce6030";
}
// XP2 pending 0x2ce6040
int32 GameCore::Lua::IUnitReligion::lSetEvictPercent(lua_State * L) {
    /* XP2 assembly
    0x2ce6040: mov    rsi,QWORD PTR [rip+0xe2b5f1]        # 3b11638 <GameCore::Unit::Religion::SetEvictPercent(int)+0xe2b258>
    0x2ce6047: xor    edx,edx
    0x2ce6049: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce6040";
}
// XP2 pending 0x2ce6050
int32 GameCore::Lua::IUnitReligion::lChangeEvictPercent(lua_State * L) {
    /* XP2 assembly
    0x2ce6050: mov    rsi,QWORD PTR [rip+0xe26499]        # 3b0c4f0 <GameCore::Unit::Religion::ChangeEvictPercent(int)+0x16e9cb0>
    0x2ce6057: xor    edx,edx
    0x2ce6059: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce6050";
}
// XP2 pending 0x2ce6060
int32 GameCore::Lua::IUnitReligion::lGetForeignSpreadModifier(lua_State * L) {
    /* XP2 assembly
    0x2ce6060: mov    rsi,QWORD PTR [rip+0xe38151]        # 3b1e1b8 <GameCore::Unit::Religion::GetForeignSpreadModifier() const+0xe37dc8>
    0x2ce6067: xor    edx,edx
    0x2ce6069: jmp    1e03a00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce6060";
}
// XP2 pending 0x2ce6070
int32 GameCore::Lua::IUnitReligion::lSetForeignSpreadModifier(lua_State * L) {
    /* XP2 assembly
    0x2ce6070: mov    rsi,QWORD PTR [rip+0xe22e99]        # 3b08f10 <GameCore::Unit::Religion::SetForeignSpreadModifier(int)+0xe22b10>
    0x2ce6077: xor    edx,edx
    0x2ce6079: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce6070";
}
// XP2 pending 0x2ce6080
int32 GameCore::Lua::IUnitReligion::lChangeForeignSpreadModifier(lua_State * L) {
    /* XP2 assembly
    0x2ce6080: mov    rsi,QWORD PTR [rip+0xe281d1]        # 3b0e258 <GameCore::Unit::Religion::ChangeForeignSpreadModifier(int)+0x16eb938>
    0x2ce6087: xor    edx,edx
    0x2ce6089: jmp    1f409b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Religion::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce6080";
}
// XP2 pending 0x2ce6090
int32 GameCore::Lua::IUnitReligion::lIsConvertsBarbarians(lua_State * L) {
    /* XP2 assembly
    0x2ce6090: mov    rsi,QWORD PTR [rip+0xe2b149]        # 3b111e0 <GameCore::Unit::Religion::IsConvertsBarbarians() const+0xe2ad80>
    0x2ce6097: xor    edx,edx
    0x2ce6099: jmp    1e9db30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce6090";
}
// XP2 pending 0x2ce60a0
int32 GameCore::Lua::IUnitReligion::lSetConvertsBarbarians(lua_State * L) {
    /* XP2 assembly
    0x2ce60a0: mov    rsi,QWORD PTR [rip+0xe29e81]        # 3b0ff28 <GameCore::Unit::Religion::SetConvertsBarbarians(bool)+0x16ed828>
    0x2ce60a7: xor    edx,edx
    0x2ce60a9: jmp    1eb90b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Unit::Religion::*)(bool))@plt>
    */
    throw "TODO: reconstruct 0x2ce60a0";
}
// XP2 pending 0x2ce60b0
int32 GameCore::Lua::IUnitReligion::lIsNoForeignSpread(lua_State * L) {
    /* XP2 assembly
    0x2ce60b0: mov    rsi,QWORD PTR [rip+0xe21c81]        # 3b07d38 <GameCore::Unit::Religion::IsNoForeignSpread() const+0x1a27428>
    0x2ce60b7: xor    edx,edx
    0x2ce60b9: jmp    1e9db30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce60b0";
}
// XP2 pending 0x2ce60c0
int32 GameCore::Lua::IUnitReligion::lSetNoForeignSpread(lua_State * L) {
    /* XP2 assembly
    0x2ce60c0: mov    rsi,QWORD PTR [rip+0xe22bc9]        # 3b08c90 <GameCore::Unit::Religion::SetNoForeignSpread(bool)+0x16e5f70>
    0x2ce60c7: xor    edx,edx
    0x2ce60c9: jmp    1eb90b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Unit::Religion::*)(bool))@plt>
    */
    throw "TODO: reconstruct 0x2ce60c0";
}
// XP2 pending 0x2ce60d0
int32 GameCore::Lua::IUnitReligion::lIsRelicUponDeath(lua_State * L) {
    /* XP2 assembly
    0x2ce60d0: mov    rsi,QWORD PTR [rip+0xe28dd9]        # 3b0eeb0 <GameCore::Unit::Religion::IsRelicUponDeath() const+0x122ea80>
    0x2ce60d7: xor    edx,edx
    0x2ce60d9: jmp    1ea6140 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<GameCore::RelicSource>(lua_State*, GameCore::RelicSource (GameCore::Unit::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce60d0";
}
// XP2 pending 0x2ce60e0
int32 GameCore::Lua::IUnitReligion::lSetRelicUponDeath(lua_State * L) {
    /* XP2 assembly
    0x2ce60e0: mov    rsi,QWORD PTR [rip+0xe39529]        # 3b1f610 <GameCore::Unit::Religion::SetRelicUponDeath(GameCore::RelicSource)+0x16fc590>
    0x2ce60e7: xor    edx,edx
    0x2ce60e9: jmp    1fb4fe0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::BasicLuaMethod<GameCore::RelicSource>(lua_State*, void (GameCore::Unit::Religion::*)(GameCore::RelicSource))@plt>
    */
    throw "TODO: reconstruct 0x2ce60e0";
}
#endif // XP2 scaffold
