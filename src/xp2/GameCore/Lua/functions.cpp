#include "xp2/GameCore/Lua/functions.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::Lua {

// XP2 pending 0x2cb2040
int GetFractalFlags(xp2::Type<"lua_State"> * L, int idx) {
    /* XP2 assembly
    0x2cb2040: push   rbp
    0x2cb2041: push   r15
    0x2cb2043: push   r14
    0x2cb2045: push   r13
    0x2cb2047: push   r12
    0x2cb2049: push   rbx
    0x2cb204a: push   rax
    0x2cb204b: mov    r15d,esi
    0x2cb204e: mov    r13,rdi
    0x2cb2051: mov    edx,0x5
    0x2cb2056: call   1f76280 <luaL_checktype(lua_State*, int, int)@plt>
    0x2cb205b: mov    rdi,r13
    0x2cb205e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb2063: mov    r14d,eax
    0x2cb2066: lea    rdx,[rip+0x2ccd67]        # 2f7edd4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0xb4>
    0x2cb206d: mov    rdi,r13
    0x2cb2070: mov    esi,r15d
    0x2cb2073: call   2cb2310 <GameCore::Lua::HasFlag(lua_State*, int, char const*)>
    0x2cb2078: movzx  r12d,al
    0x2cb207c: lea    rdx,[rip+0x2ccd5d]        # 2f7ede0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0xc0>
    0x2cb2083: mov    rdi,r13
    0x2cb2086: mov    esi,r15d
    0x2cb2089: call   2cb2310 <GameCore::Lua::HasFlag(lua_State*, int, char const*)>
    0x2cb208e: lea    ebp,[r12+0x2]
    0x2cb2093: test   al,al
    0x2cb2095: cmove  ebp,r12d
    0x2cb2099: lea    rdx,[rip+0x2ccd4c]        # 2f7edec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0xcc>
    0x2cb20a0: mov    rdi,r13
    0x2cb20a3: mov    esi,r15d
    0x2cb20a6: call   2cb2310 <GameCore::Lua::HasFlag(lua_State*, int, char const*)>
    0x2cb20ab: lea    ebx,[rbp+0x4]
    0x2cb20ae: test   al,al
    0x2cb20b0: cmove  ebx,ebp
    0x2cb20b3: lea    rdx,[rip+0x2ccd3f]        # 2f7edf9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0xd9>
    0x2cb20ba: mov    rdi,r13
    0x2cb20bd: mov    esi,r15d
    0x2cb20c0: call   2cb2310 <GameCore::Lua::HasFlag(lua_State*, int, char const*)>
    0x2cb20c5: lea    ebp,[rbx+0x8]
    0x2cb20c8: test   al,al
    0x2cb20ca: cmove  ebp,ebx
    0x2cb20cd: lea    rdx,[rip+0x2ccd30]        # 2f7ee04 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0xe4>
    0x2cb20d4: mov    rdi,r13
    0x2cb20d7: mov    esi,r15d
    0x2cb20da: call   2cb2310 <GameCore::Lua::HasFlag(lua_State*, int, char const*)>
    0x2cb20df: mov    ebx,ebp
    0x2cb20e1: or     ebx,0x10
    0x2cb20e4: test   al,al
    0x2cb20e6: cmove  ebx,ebp
    0x2cb20e9: lea    rdx,[rip+0x2ccd25]        # 2f7ee15 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0xf5>
    0x2cb20f0: mov    rdi,r13
    0x2cb20f3: mov    esi,r15d
    0x2cb20f6: call   2cb2310 <GameCore::Lua::HasFlag(lua_State*, int, char const*)>
    0x2cb20fb: mov    ebp,ebx
    0x2cb20fd: or     ebp,0x20
    0x2cb2100: test   al,al
    0x2cb2102: cmove  ebp,ebx
    0x2cb2105: mov    rdi,r13
    0x2cb2108: mov    esi,r14d
    0x2cb210b: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cb2110: mov    eax,ebp
    0x2cb2112: add    rsp,0x8
    0x2cb2116: pop    rbx
    0x2cb2117: pop    r12
    0x2cb2119: pop    r13
    0x2cb211b: pop    r14
    0x2cb211d: pop    r15
    0x2cb211f: pop    rbp
    0x2cb2120: ret
    */
    xp2::unimplemented(0x2cb2040);
}

// XP2 pending 0x2cb2310
bool HasFlag(xp2::Type<"lua_State"> * L, int idx, const char * flag) {
    /* XP2 assembly
    0x2cb2310: push   rbx
    0x2cb2311: mov    rbx,rdi
    0x2cb2314: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cb2319: mov    esi,0xffffffff
    0x2cb231e: mov    rdi,rbx
    0x2cb2321: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb2326: test   eax,eax
    0x2cb2328: sete   al
    0x2cb232b: pop    rbx
    0x2cb232c: ret
    */
    xp2::unimplemented(0x2cb2310);
}

// XP2 pending 0x2cb6e20
const GameCore::Game::Climate::ClimateDataModel & climate::GetSharedData(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2cb6e20: push   rbx
    0x2cb6e21: mov    rbx,rdi
    0x2cb6e24: call   1f19310 <GameCore::Scripting::Manager::GetInstance()@plt>
    0x2cb6e29: mov    rdi,rax
    0x2cb6e2c: mov    rsi,rbx
    0x2cb6e2f: call   1eef640 <GameCore::Scripting::Manager::IsGameCoreState(lua_State*) const@plt>
    0x2cb6e34: test   al,al
    0x2cb6e36: je     2cb6e47
    0x2cb6e38: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2cb6e3d: mov    rdi,rax
    0x2cb6e40: call   1f977c0 <GameCore::Game::Climate::Manager::GetClimateModel() const@plt>
    0x2cb6e45: pop    rbx
    0x2cb6e46: ret
    0x2cb6e47: call   1f40590 <GameCore::Cache::Game::Climate::Manager::Get()@plt>
    0x2cb6e4c: mov    rdi,rax
    0x2cb6e4f: call   1f5f1a0 <GameCore::Cache::Game::Climate::Manager::GetClimateModel() const@plt>
    0x2cb6e54: pop    rbx
    0x2cb6e55: ret
    */
    xp2::unimplemented(0x2cb6e20);
}

// XP2 pending 0x2cb6e60
void PushStorm(xp2::Type<"lua_State"> * L, const GameCore::Game::Climate::Storm * pkStorm) {
    /* XP2 assembly
    0x2cb6e60: push   rbp
    0x2cb6e61: push   r14
    0x2cb6e63: push   rbx
    0x2cb6e64: sub    rsp,0x90
    0x2cb6e6b: mov    rbx,rsi
    0x2cb6e6e: mov    rax,rdi
    0x2cb6e71: test   rbx,rbx
    0x2cb6e74: je     2cb6f8d
    0x2cb6e7a: lea    r14,[rsp+0x8]
    0x2cb6e7f: xor    edx,edx
    0x2cb6e81: mov    ecx,0x4
    0x2cb6e86: mov    rdi,r14
    0x2cb6e89: mov    rsi,rax
    0x2cb6e8c: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2cb6e91: mov    ebp,DWORD PTR [rbx]
    0x2cb6e93: lea    rdx,[rip+0x2c861d]        # 2f7f4b7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x4f7>
    0x2cb6e9a: lea    rdi,[rsp+0x78]
    0x2cb6e9f: mov    rsi,r14
    0x2cb6ea2: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb6ea7: lea    rdi,[rsp+0x78]
    0x2cb6eac: mov    esi,ebp
    0x2cb6eae: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb6eb3: lea    rdi,[rsp+0x78]
    0x2cb6eb8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb6ebd: mov    ebp,DWORD PTR [rbx+0x5c]
    0x2cb6ec0: lea    rdx,[rip+0x2ca72e]        # 2f815f5 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe35>
    0x2cb6ec7: lea    rdi,[rsp+0x60]
    0x2cb6ecc: lea    rsi,[rsp+0x8]
    0x2cb6ed1: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb6ed6: lea    rdi,[rsp+0x60]
    0x2cb6edb: mov    esi,ebp
    0x2cb6edd: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb6ee2: lea    rdi,[rsp+0x60]
    0x2cb6ee7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb6eec: mov    ebp,DWORD PTR [rbx+0x4]
    0x2cb6eef: lea    rdx,[rip+0x283167]        # 2f3a05d <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x47d>
    0x2cb6ef6: lea    rdi,[rsp+0x48]
    0x2cb6efb: lea    rsi,[rsp+0x8]
    0x2cb6f00: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb6f05: lea    rdi,[rsp+0x48]
    0x2cb6f0a: mov    esi,ebp
    0x2cb6f0c: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb6f11: lea    rdi,[rsp+0x48]
    0x2cb6f16: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb6f1b: mov    ebp,DWORD PTR [rbx+0xc]
    0x2cb6f1e: lea    rdx,[rip+0x2c859c]        # 2f7f4c1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x501>
    0x2cb6f25: lea    rdi,[rsp+0x30]
    0x2cb6f2a: lea    rsi,[rsp+0x8]
    0x2cb6f2f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb6f34: lea    rdi,[rsp+0x30]
    0x2cb6f39: mov    esi,ebp
    0x2cb6f3b: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb6f40: lea    rdi,[rsp+0x30]
    0x2cb6f45: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb6f4a: mov    ebx,DWORD PTR [rbx+0x10]
    0x2cb6f4d: lea    rdx,[rip+0x2c857d]        # 2f7f4d1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x511>
    0x2cb6f54: lea    rdi,[rsp+0x18]
    0x2cb6f59: lea    rsi,[rsp+0x8]
    0x2cb6f5e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb6f63: lea    rdi,[rsp+0x18]
    0x2cb6f68: mov    esi,ebx
    0x2cb6f6a: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb6f6f: lea    rdi,[rsp+0x18]
    0x2cb6f74: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb6f79: lea    rdi,[rsp+0x8]
    0x2cb6f7e: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2cb6f83: lea    rdi,[rsp+0x8]
    0x2cb6f88: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cb6f8d: add    rsp,0x90
    0x2cb6f94: pop    rbx
    0x2cb6f95: pop    r14
    0x2cb6f97: pop    rbp
    0x2cb6f98: ret
    0x2cb6f99: mov    rbx,rax
    0x2cb6f9c: lea    rdi,[rsp+0x18]
    0x2cb6fa1: jmp    2cb6fc9
    0x2cb6fa3: mov    rbx,rax
    0x2cb6fa6: lea    rdi,[rsp+0x30]
    0x2cb6fab: jmp    2cb6fc9
    0x2cb6fad: mov    rbx,rax
    0x2cb6fb0: lea    rdi,[rsp+0x48]
    0x2cb6fb5: jmp    2cb6fc9
    0x2cb6fb7: mov    rbx,rax
    0x2cb6fba: lea    rdi,[rsp+0x60]
    0x2cb6fbf: jmp    2cb6fc9
    0x2cb6fc1: mov    rbx,rax
    0x2cb6fc4: lea    rdi,[rsp+0x78]
    0x2cb6fc9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb6fce: jmp    2cb6fd3
    0x2cb6fd0: mov    rbx,rax
    0x2cb6fd3: lea    rdi,[rsp+0x8]
    0x2cb6fd8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cb6fdd: mov    rdi,rbx
    0x2cb6fe0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cb6e60);
}

// XP2 pending 0x2cb6ff0
void PushDrought(xp2::Type<"lua_State"> * L, const GameCore::Game::Climate::Drought * pkDrought) {
    /* XP2 assembly
    0x2cb6ff0: push   rbp
    0x2cb6ff1: push   r14
    0x2cb6ff3: push   rbx
    0x2cb6ff4: sub    rsp,0x70
    0x2cb6ff8: mov    rbx,rsi
    0x2cb6ffb: mov    rax,rdi
    0x2cb6ffe: test   rbx,rbx
    0x2cb7001: je     2cb70df
    0x2cb7007: mov    r14,rsp
    0x2cb700a: xor    edx,edx
    0x2cb700c: mov    ecx,0x4
    0x2cb7011: mov    rdi,r14
    0x2cb7014: mov    rsi,rax
    0x2cb7017: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2cb701c: mov    ebp,DWORD PTR [rbx]
    0x2cb701e: lea    rdx,[rip+0x2c84bd]        # 2f7f4e2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x522>
    0x2cb7025: lea    rdi,[rsp+0x58]
    0x2cb702a: mov    rsi,r14
    0x2cb702d: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb7032: lea    rdi,[rsp+0x58]
    0x2cb7037: mov    esi,ebp
    0x2cb7039: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb703e: lea    rdi,[rsp+0x58]
    0x2cb7043: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb7048: mov    ebp,DWORD PTR [rbx+0x3c]
    0x2cb704b: lea    rdx,[rip+0x2ca5a3]        # 2f815f5 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe35>
    0x2cb7052: lea    rdi,[rsp+0x40]
    0x2cb7057: mov    rsi,rsp
    0x2cb705a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb705f: lea    rdi,[rsp+0x40]
    0x2cb7064: mov    esi,ebp
    0x2cb7066: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb706b: lea    rdi,[rsp+0x40]
    0x2cb7070: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb7075: mov    ebp,DWORD PTR [rbx+0x4]
    0x2cb7078: lea    rdx,[rip+0x282fde]        # 2f3a05d <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x47d>
    0x2cb707f: lea    rdi,[rsp+0x28]
    0x2cb7084: mov    rsi,rsp
    0x2cb7087: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb708c: lea    rdi,[rsp+0x28]
    0x2cb7091: mov    esi,ebp
    0x2cb7093: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb7098: lea    rdi,[rsp+0x28]
    0x2cb709d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb70a2: mov    ebx,DWORD PTR [rbx+0x10]
    0x2cb70a5: lea    rdx,[rip+0x2c8415]        # 2f7f4c1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x501>
    0x2cb70ac: lea    rdi,[rsp+0x10]
    0x2cb70b1: mov    rsi,rsp
    0x2cb70b4: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb70b9: lea    rdi,[rsp+0x10]
    0x2cb70be: mov    esi,ebx
    0x2cb70c0: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb70c5: lea    rdi,[rsp+0x10]
    0x2cb70ca: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb70cf: mov    rdi,rsp
    0x2cb70d2: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2cb70d7: mov    rdi,rsp
    0x2cb70da: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cb70df: add    rsp,0x70
    0x2cb70e3: pop    rbx
    0x2cb70e4: pop    r14
    0x2cb70e6: pop    rbp
    0x2cb70e7: ret
    0x2cb70e8: mov    rbx,rax
    0x2cb70eb: lea    rdi,[rsp+0x10]
    0x2cb70f0: jmp    2cb710e
    0x2cb70f2: mov    rbx,rax
    0x2cb70f5: lea    rdi,[rsp+0x28]
    0x2cb70fa: jmp    2cb710e
    0x2cb70fc: mov    rbx,rax
    0x2cb70ff: lea    rdi,[rsp+0x40]
    0x2cb7104: jmp    2cb710e
    0x2cb7106: mov    rbx,rax
    0x2cb7109: lea    rdi,[rsp+0x58]
    0x2cb710e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb7113: jmp    2cb7118
    0x2cb7115: mov    rbx,rax
    0x2cb7118: mov    rdi,rsp
    0x2cb711b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cb7120: mov    rdi,rbx
    0x2cb7123: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cb6ff0);
}

// XP2 pending 0x2cb7130
void PushOneOff(xp2::Type<"lua_State"> * L, const GameCore::Game::Climate::OneOff * pkEvent) {
    /* XP2 assembly
    0x2cb7130: push   rbp
    0x2cb7131: push   r14
    0x2cb7133: push   rbx
    0x2cb7134: sub    rsp,0x90
    0x2cb713b: mov    rbx,rsi
    0x2cb713e: mov    rax,rdi
    0x2cb7141: test   rbx,rbx
    0x2cb7144: je     2cb726a
    0x2cb714a: lea    r14,[rsp+0x8]
    0x2cb714f: xor    edx,edx
    0x2cb7151: mov    ecx,0x4
    0x2cb7156: mov    rdi,r14
    0x2cb7159: mov    rsi,rax
    0x2cb715c: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2cb7161: mov    ebp,DWORD PTR [rbx]
    0x2cb7163: lea    rdx,[rip+0x2aa0b4]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2cb716a: lea    rdi,[rsp+0x78]
    0x2cb716f: mov    rsi,r14
    0x2cb7172: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb7177: lea    rdi,[rsp+0x78]
    0x2cb717c: mov    esi,ebp
    0x2cb717e: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb7183: lea    rdi,[rsp+0x78]
    0x2cb7188: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb718d: mov    ebp,DWORD PTR [rbx+0x30]
    0x2cb7190: lea    rdx,[rip+0x2ca45e]        # 2f815f5 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe35>
    0x2cb7197: lea    rdi,[rsp+0x60]
    0x2cb719c: lea    rsi,[rsp+0x8]
    0x2cb71a1: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb71a6: lea    rdi,[rsp+0x60]
    0x2cb71ab: mov    esi,ebp
    0x2cb71ad: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb71b2: lea    rdi,[rsp+0x60]
    0x2cb71b7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb71bc: mov    ebp,DWORD PTR [rbx+0x4]
    0x2cb71bf: lea    rdx,[rip+0x282e97]        # 2f3a05d <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x47d>
    0x2cb71c6: lea    rdi,[rsp+0x48]
    0x2cb71cb: lea    rsi,[rsp+0x8]
    0x2cb71d0: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb71d5: lea    rdi,[rsp+0x48]
    0x2cb71da: mov    esi,ebp
    0x2cb71dc: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb71e1: lea    rdi,[rsp+0x48]
    0x2cb71e6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb71eb: mov    ebp,DWORD PTR [rbx+0x8]
    0x2cb71ee: lea    rdx,[rip+0x2c82f9]        # 2f7f4ee <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x52e>
    0x2cb71f5: lea    rdi,[rsp+0x30]
    0x2cb71fa: lea    rsi,[rsp+0x8]
    0x2cb71ff: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb7204: lea    rdi,[rsp+0x30]
    0x2cb7209: mov    esi,ebp
    0x2cb720b: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cb7210: lea    rdi,[rsp+0x30]
    0x2cb7215: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb721a: add    rbx,0x38
    0x2cb721e: mov    rdi,rbx
    0x2cb7221: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cb7226: mov    rbx,rax
    0x2cb7229: lea    rdx,[rip+0x2aec7f]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x2cb7230: lea    rdi,[rsp+0x18]
    0x2cb7235: lea    rsi,[rsp+0x8]
    0x2cb723a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cb723f: lea    rdi,[rsp+0x18]
    0x2cb7244: mov    rsi,rbx
    0x2cb7247: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2cb724c: lea    rdi,[rsp+0x18]
    0x2cb7251: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb7256: lea    rdi,[rsp+0x8]
    0x2cb725b: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2cb7260: lea    rdi,[rsp+0x8]
    0x2cb7265: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cb726a: add    rsp,0x90
    0x2cb7271: pop    rbx
    0x2cb7272: pop    r14
    0x2cb7274: pop    rbp
    0x2cb7275: ret
    0x2cb7276: mov    rbx,rax
    0x2cb7279: lea    rdi,[rsp+0x18]
    0x2cb727e: jmp    2cb72a6
    0x2cb7280: mov    rbx,rax
    0x2cb7283: lea    rdi,[rsp+0x30]
    0x2cb7288: jmp    2cb72a6
    0x2cb728a: mov    rbx,rax
    0x2cb728d: lea    rdi,[rsp+0x48]
    0x2cb7292: jmp    2cb72a6
    0x2cb7294: mov    rbx,rax
    0x2cb7297: lea    rdi,[rsp+0x60]
    0x2cb729c: jmp    2cb72a6
    0x2cb729e: mov    rbx,rax
    0x2cb72a1: lea    rdi,[rsp+0x78]
    0x2cb72a6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cb72ab: jmp    2cb72b0
    0x2cb72ad: mov    rbx,rax
    0x2cb72b0: lea    rdi,[rsp+0x8]
    0x2cb72b5: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cb72ba: mov    rdi,rbx
    0x2cb72bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cb7130);
}

// XP2 pending 0x2cbe6c0
int PushEvent(xp2::Type<"lua_State"> * L, GameCore::Game::HistoricalEvent * pkEvent) {
    /* XP2 assembly
    0x2cbe6c0: push   rbp
    0x2cbe6c1: push   r14
    0x2cbe6c3: push   rbx
    0x2cbe6c4: sub    rsp,0x160
    0x2cbe6cb: mov    rbx,rsi
    0x2cbe6ce: mov    rsi,rdi
    0x2cbe6d1: xor    eax,eax
    0x2cbe6d3: test   rbx,rbx
    0x2cbe6d6: je     2cbe9dd
    0x2cbe6dc: cmp    BYTE PTR [rbx+0x40],0x0
    0x2cbe6e0: jne    2cbe9dd
    0x2cbe6e6: mov    r14,rsp
    0x2cbe6e9: xor    edx,edx
    0x2cbe6eb: mov    ecx,0x4
    0x2cbe6f0: mov    rdi,r14
    0x2cbe6f3: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2cbe6f8: mov    ebp,DWORD PTR [rbx]
    0x2cbe6fa: lea    rdx,[rip+0x2c1b5f]        # 2f80260 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0xd0>
    0x2cbe701: lea    rdi,[rsp+0x148]
    0x2cbe709: mov    rsi,r14
    0x2cbe70c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe711: lea    rdi,[rsp+0x148]
    0x2cbe719: mov    esi,ebp
    0x2cbe71b: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe720: lea    rdi,[rsp+0x148]
    0x2cbe728: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe72d: mov    ebp,DWORD PTR [rbx+0x4]
    0x2cbe730: lea    rdx,[rip+0x2de82f]        # 2f9cf66 <typeinfo name for GameCore::Map::River::Manager+0x2f6>
    0x2cbe737: lea    rdi,[rsp+0x130]
    0x2cbe73f: mov    rsi,rsp
    0x2cbe742: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe747: lea    rdi,[rsp+0x130]
    0x2cbe74f: mov    esi,ebp
    0x2cbe751: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe756: lea    rdi,[rsp+0x130]
    0x2cbe75e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe763: mov    ebp,DWORD PTR [rbx+0x8]
    0x2cbe766: lea    rdx,[rip+0x2de056]        # 2f9c7c3 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x473>
    0x2cbe76d: lea    rdi,[rsp+0x118]
    0x2cbe775: mov    rsi,rsp
    0x2cbe778: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe77d: lea    rdi,[rsp+0x118]
    0x2cbe785: mov    esi,ebp
    0x2cbe787: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe78c: lea    rdi,[rsp+0x118]
    0x2cbe794: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe799: mov    ebp,DWORD PTR [rbx+0xc]
    0x2cbe79c: lea    rdx,[rip+0x2c1ac9]        # 2f8026c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0xdc>
    0x2cbe7a3: lea    rdi,[rsp+0x100]
    0x2cbe7ab: mov    rsi,rsp
    0x2cbe7ae: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe7b3: lea    rdi,[rsp+0x100]
    0x2cbe7bb: mov    esi,ebp
    0x2cbe7bd: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe7c2: lea    rdi,[rsp+0x100]
    0x2cbe7ca: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe7cf: lea    rdi,[rbx+0x38]
    0x2cbe7d3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cbe7d8: mov    r14,rax
    0x2cbe7db: lea    rdx,[rip+0x2a76cd]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x2cbe7e2: lea    rdi,[rsp+0xe8]
    0x2cbe7ea: mov    rsi,rsp
    0x2cbe7ed: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe7f2: lea    rdi,[rsp+0xe8]
    0x2cbe7fa: mov    rsi,r14
    0x2cbe7fd: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2cbe802: lea    rdi,[rsp+0xe8]
    0x2cbe80a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe80f: mov    ebp,DWORD PTR [rbx+0x1c]
    0x2cbe812: lea    rdx,[rip+0x27b844]        # 2f3a05d <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x47d>
    0x2cbe819: lea    rdi,[rsp+0xd0]
    0x2cbe821: mov    rsi,rsp
    0x2cbe824: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe829: lea    rdi,[rsp+0xd0]
    0x2cbe831: mov    esi,ebp
    0x2cbe833: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe838: lea    rdi,[rsp+0xd0]
    0x2cbe840: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe845: mov    ebp,DWORD PTR [rbx+0x20]
    0x2cbe848: lea    rdx,[rip+0x24e6db]        # 2f0cf2a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0xda>
    0x2cbe84f: lea    rdi,[rsp+0xb8]
    0x2cbe857: mov    rsi,rsp
    0x2cbe85a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe85f: lea    rdi,[rsp+0xb8]
    0x2cbe867: mov    esi,ebp
    0x2cbe869: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe86e: lea    rdi,[rsp+0xb8]
    0x2cbe876: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe87b: mov    ebp,DWORD PTR [rbx+0x10]
    0x2cbe87e: lea    rdx,[rip+0x2c0c69]        # 2f7f4ee <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x52e>
    0x2cbe885: lea    rdi,[rsp+0xa0]
    0x2cbe88d: mov    rsi,rsp
    0x2cbe890: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe895: lea    rdi,[rsp+0xa0]
    0x2cbe89d: mov    esi,ebp
    0x2cbe89f: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe8a4: lea    rdi,[rsp+0xa0]
    0x2cbe8ac: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe8b1: mov    ebp,DWORD PTR [rbx+0x14]
    0x2cbe8b4: lea    rdx,[rip+0x2c0c06]        # 2f7f4c1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x501>
    0x2cbe8bb: lea    rdi,[rsp+0x88]
    0x2cbe8c3: mov    rsi,rsp
    0x2cbe8c6: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe8cb: lea    rdi,[rsp+0x88]
    0x2cbe8d3: mov    esi,ebp
    0x2cbe8d5: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe8da: lea    rdi,[rsp+0x88]
    0x2cbe8e2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe8e7: mov    ebp,DWORD PTR [rbx+0x18]
    0x2cbe8ea: lea    rdx,[rip+0x2c0be0]        # 2f7f4d1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x511>
    0x2cbe8f1: lea    rdi,[rsp+0x70]
    0x2cbe8f6: mov    rsi,rsp
    0x2cbe8f9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe8fe: lea    rdi,[rsp+0x70]
    0x2cbe903: mov    esi,ebp
    0x2cbe905: call   1e97d20 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::DirectionTypes>(GameCore::DirectionTypes)@plt>
    0x2cbe90a: lea    rdi,[rsp+0x70]
    0x2cbe90f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe914: mov    ebp,DWORD PTR [rbx+0x24]
    0x2cbe917: lea    rdx,[rip+0x278706]        # 2f37024 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x7e4>
    0x2cbe91e: lea    rdi,[rsp+0x58]
    0x2cbe923: mov    rsi,rsp
    0x2cbe926: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe92b: lea    rdi,[rsp+0x58]
    0x2cbe930: mov    esi,ebp
    0x2cbe932: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe937: lea    rdi,[rsp+0x58]
    0x2cbe93c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe941: mov    ebp,DWORD PTR [rbx+0x28]
    0x2cbe944: lea    rdx,[rip+0x2786d1]        # 2f3701c <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x7dc>
    0x2cbe94b: lea    rdi,[rsp+0x40]
    0x2cbe950: mov    rsi,rsp
    0x2cbe953: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe958: lea    rdi,[rsp+0x40]
    0x2cbe95d: mov    esi,ebp
    0x2cbe95f: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe964: lea    rdi,[rsp+0x40]
    0x2cbe969: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe96e: mov    ebp,DWORD PTR [rbx+0x2c]
    0x2cbe971: lea    rdx,[rip+0x22fed4]        # 2eee84c <typeinfo name for std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches> >+0x17c>
    0x2cbe978: lea    rdi,[rsp+0x28]
    0x2cbe97d: mov    rsi,rsp
    0x2cbe980: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe985: lea    rdi,[rsp+0x28]
    0x2cbe98a: mov    esi,ebp
    0x2cbe98c: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe991: lea    rdi,[rsp+0x28]
    0x2cbe996: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe99b: mov    ebx,DWORD PTR [rbx+0x30]
    0x2cbe99e: lea    rdx,[rip+0x278668]        # 2f3700d <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x7cd>
    0x2cbe9a5: lea    rdi,[rsp+0x10]
    0x2cbe9aa: mov    rsi,rsp
    0x2cbe9ad: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe9b2: lea    rdi,[rsp+0x10]
    0x2cbe9b7: mov    esi,ebx
    0x2cbe9b9: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cbe9be: lea    rdi,[rsp+0x10]
    0x2cbe9c3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe9c8: mov    rdi,rsp
    0x2cbe9cb: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2cbe9d0: mov    rdi,rsp
    0x2cbe9d3: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cbe9d8: mov    eax,0x1
    0x2cbe9dd: add    rsp,0x160
    0x2cbe9e4: pop    rbx
    0x2cbe9e5: pop    r14
    0x2cbe9e7: pop    rbp
    0x2cbe9e8: ret
    0x2cbe9e9: mov    rbx,rax
    0x2cbe9ec: lea    rdi,[rsp+0x10]
    0x2cbe9f1: jmp    2cbea97
    0x2cbe9f6: mov    rbx,rax
    0x2cbe9f9: lea    rdi,[rsp+0x28]
    0x2cbe9fe: jmp    2cbea97
    0x2cbea03: mov    rbx,rax
    0x2cbea06: lea    rdi,[rsp+0x40]
    0x2cbea0b: jmp    2cbea97
    0x2cbea10: mov    rbx,rax
    0x2cbea13: lea    rdi,[rsp+0x58]
    0x2cbea18: jmp    2cbea97
    0x2cbea1a: mov    rbx,rax
    0x2cbea1d: lea    rdi,[rsp+0x70]
    0x2cbea22: jmp    2cbea97
    0x2cbea24: mov    rbx,rax
    0x2cbea27: lea    rdi,[rsp+0x88]
    0x2cbea2f: jmp    2cbea97
    0x2cbea31: mov    rbx,rax
    0x2cbea34: lea    rdi,[rsp+0xa0]
    0x2cbea3c: jmp    2cbea97
    0x2cbea3e: mov    rbx,rax
    0x2cbea41: lea    rdi,[rsp+0xb8]
    0x2cbea49: jmp    2cbea97
    0x2cbea4b: mov    rbx,rax
    0x2cbea4e: lea    rdi,[rsp+0xd0]
    0x2cbea56: jmp    2cbea97
    0x2cbea58: mov    rbx,rax
    0x2cbea5b: lea    rdi,[rsp+0xe8]
    0x2cbea63: jmp    2cbea97
    0x2cbea65: mov    rbx,rax
    0x2cbea68: lea    rdi,[rsp+0x100]
    0x2cbea70: jmp    2cbea97
    0x2cbea72: mov    rbx,rax
    0x2cbea75: lea    rdi,[rsp+0x118]
    0x2cbea7d: jmp    2cbea97
    0x2cbea7f: mov    rbx,rax
    0x2cbea82: lea    rdi,[rsp+0x130]
    0x2cbea8a: jmp    2cbea97
    0x2cbea8c: mov    rbx,rax
    0x2cbea8f: lea    rdi,[rsp+0x148]
    0x2cbea97: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbea9c: jmp    2cbeaa1
    0x2cbea9e: mov    rbx,rax
    0x2cbeaa1: mov    rdi,rsp
    0x2cbeaa4: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cbeaa9: mov    rdi,rbx
    0x2cbeaac: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cbe6c0);
}

// XP2 pending 0x2cc6970
const GameCore::Map::Feature::IManager & GetSharedInterface(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2cc6970: push   rbx
    0x2cc6971: mov    rbx,rdi
    0x2cc6974: call   1f19310 <GameCore::Scripting::Manager::GetInstance()@plt>
    0x2cc6979: mov    rdi,rax
    0x2cc697c: mov    rsi,rbx
    0x2cc697f: call   1eef640 <GameCore::Scripting::Manager::IsGameCoreState(lua_State*) const@plt>
    0x2cc6984: test   al,al
    0x2cc6986: je     2cc698f
    0x2cc6988: call   1e983b0 <GameCore::Map::Feature::Manager::Edit()@plt>
    0x2cc698d: jmp    2cc6994
    0x2cc698f: call   1eec000 <GameCore::Cache::Map::Feature::Manager::Edit()@plt>
    0x2cc6994: add    rax,0x18
    0x2cc6998: pop    rbx
    0x2cc6999: ret
    */
    xp2::unimplemented(0x2cc6970);
}

// XP2 pending 0x2ccb9c0
const GameCore::Map::River::IRiverDataModel & river::GetSharedData(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2ccb9c0: push   rbx
    0x2ccb9c1: mov    rbx,rdi
    0x2ccb9c4: call   1f19310 <GameCore::Scripting::Manager::GetInstance()@plt>
    0x2ccb9c9: mov    rdi,rax
    0x2ccb9cc: mov    rsi,rbx
    0x2ccb9cf: call   1eef640 <GameCore::Scripting::Manager::IsGameCoreState(lua_State*) const@plt>
    0x2ccb9d4: test   al,al
    0x2ccb9d6: je     2ccb9e7
    0x2ccb9d8: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2ccb9dd: mov    rdi,rax
    0x2ccb9e0: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2ccb9e5: pop    rbx
    0x2ccb9e6: ret
    0x2ccb9e7: call   1e436b0 <GameCore::Cache::Map::River::Manager::Get()@plt>
    0x2ccb9ec: mov    rdi,rax
    0x2ccb9ef: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2ccb9f4: pop    rbx
    0x2ccb9f5: ret
    */
    xp2::unimplemented(0x2ccb9c0);
}

// XP2 pending 0x2ccba00
int GetCurrentGameTurn(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2ccba00: push   rbx
    0x2ccba01: mov    rbx,rdi
    0x2ccba04: call   1f19310 <GameCore::Scripting::Manager::GetInstance()@plt>
    0x2ccba09: mov    rdi,rax
    0x2ccba0c: mov    rsi,rbx
    0x2ccba0f: call   1eef640 <GameCore::Scripting::Manager::IsGameCoreState(lua_State*) const@plt>
    0x2ccba14: test   al,al
    0x2ccba16: je     2ccba26
    0x2ccba18: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2ccba1d: mov    rdi,rax
    0x2ccba20: pop    rbx
    0x2ccba21: jmp    1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2ccba26: call   1e35440 <GameCore::Cache::Game::GetInstance()@plt>
    0x2ccba2b: mov    rdi,rax
    0x2ccba2e: pop    rbx
    0x2ccba2f: jmp    1fb8fb0 <GameCore::Cache::Game::Instance::GetCurrentGameTurn() const@plt>
    */
    xp2::unimplemented(0x2ccba00);
}

// XP2 pending 0x2ccbd40
int PushRiverInfo(xp2::Type<"lua_State"> * L, unsigned int nWantRiver) {
    /* XP2 assembly
    0x2ccbd40: push   rbp
    0x2ccbd41: push   r15
    0x2ccbd43: push   r14
    0x2ccbd45: push   r13
    0x2ccbd47: push   r12
    0x2ccbd49: push   rbx
    0x2ccbd4a: sub    rsp,0x1a8
    0x2ccbd51: mov    ebp,esi
    0x2ccbd53: mov    r13,rdi
    0x2ccbd56: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccbd5b: mov    r14,rax
    0x2ccbd5e: mov    rax,QWORD PTR [r14]
    0x2ccbd61: mov    rdi,r14
    0x2ccbd64: call   QWORD PTR [rax+0x10]
    0x2ccbd67: mov    ebx,eax
    0x2ccbd69: lea    rdx,[rip+0x2b5484]        # 2f811f4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa34>
    0x2ccbd70: xor    r15d,r15d
    0x2ccbd73: mov    esi,0x2
    0x2ccbd78: xor    ecx,ecx
    0x2ccbd7a: mov    rdi,r13
    0x2ccbd7d: call   1e72ab0 <GameCore::Lua::Utility::AnyStringParamEquals(lua_State*, int, char const*, bool)@plt>
    0x2ccbd82: mov    r12d,eax
    0x2ccbd85: lea    rdx,[rip+0x248610]        # 2f1439c <typeinfo name for GameCore::Cache::Lua::IUnitManager+0x21c>
    0x2ccbd8c: mov    esi,0x2
    0x2ccbd91: xor    ecx,ecx
    0x2ccbd93: mov    rdi,r13
    0x2ccbd96: call   1e72ab0 <GameCore::Lua::Utility::AnyStringParamEquals(lua_State*, int, char const*, bool)@plt>
    0x2ccbd9b: mov    BYTE PTR [rsp+0xf],al
    0x2ccbd9f: lea    rdx,[rip+0x2b5454]        # 2f811fa <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa3a>
    0x2ccbda6: mov    esi,0x2
    0x2ccbdab: xor    ecx,ecx
    0x2ccbdad: mov    rdi,r13
    0x2ccbdb0: call   1e72ab0 <GameCore::Lua::Utility::AnyStringParamEquals(lua_State*, int, char const*, bool)@plt>
    0x2ccbdb5: cmp    ebx,ebp
    0x2ccbdb7: mov    ebx,ebp
    0x2ccbdb9: jbe    2ccc22b
    0x2ccbdbf: mov    BYTE PTR [rsp+0xe],al
    0x2ccbdc3: lea    rdi,[rsp+0x28]
    0x2ccbdc8: xor    edx,edx
    0x2ccbdca: mov    ecx,0x3
    0x2ccbdcf: mov    rsi,r13
    0x2ccbdd2: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2ccbdd7: mov    rax,QWORD PTR [r14]
    0x2ccbdda: mov    rdi,r14
    0x2ccbddd: mov    esi,ebx
    0x2ccbddf: call   QWORD PTR [rax+0x18]
    0x2ccbde2: mov    r15d,eax
    0x2ccbde5: mov    rax,QWORD PTR [r14]
    0x2ccbde8: lea    rdi,[rsp+0x128]
    0x2ccbdf0: mov    rsi,r14
    0x2ccbdf3: mov    edx,r15d
    0x2ccbdf6: call   QWORD PTR [rax+0x50]
    0x2ccbdf9: mov    rax,QWORD PTR [r14]
    0x2ccbdfc: mov    rdi,r14
    0x2ccbdff: mov    esi,ebx
    0x2ccbe01: call   QWORD PTR [rax+0x20]
    0x2ccbe04: mov    ebp,eax
    0x2ccbe06: lea    rdx,[rip+0x2bbdca]        # 2f87bd7 <GameSummaryRepository_CurrentVersion+0x567>
    0x2ccbe0d: lea    rdi,[rsp+0x100]
    0x2ccbe15: lea    rsi,[rsp+0x28]
    0x2ccbe1a: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ccbe1f: lea    rdi,[rsp+0x100]
    0x2ccbe27: mov    esi,ebp
    0x2ccbe29: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ccbe2e: lea    rdi,[rsp+0x100]
    0x2ccbe36: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccbe3b: lea    rdi,[rsp+0x128]
    0x2ccbe43: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ccbe48: mov    rbp,rax
    0x2ccbe4b: lea    rdx,[rip+0x29a05d]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x2ccbe52: lea    rdi,[rsp+0xe8]
    0x2ccbe5a: lea    rsi,[rsp+0x28]
    0x2ccbe5f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ccbe64: lea    rdi,[rsp+0xe8]
    0x2ccbe6c: mov    rsi,rbp
    0x2ccbe6f: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2ccbe74: lea    rdi,[rsp+0xe8]
    0x2ccbe7c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccbe81: lea    rdx,[rip+0x2afc20]        # 2f7baa8 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x238>
    0x2ccbe88: lea    rdi,[rsp+0xd0]
    0x2ccbe90: lea    rsi,[rsp+0x28]
    0x2ccbe95: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ccbe9a: lea    rdi,[rsp+0xd0]
    0x2ccbea2: mov    esi,r15d
    0x2ccbea5: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ccbeaa: lea    rdi,[rsp+0xd0]
    0x2ccbeb2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccbeb7: mov    rax,QWORD PTR [r14]
    0x2ccbeba: mov    rdi,r14
    0x2ccbebd: mov    esi,ebx
    0x2ccbebf: call   QWORD PTR [rax+0x60]
    0x2ccbec2: mov    rbp,rax
    0x2ccbec5: test   rbp,rbp
    0x2ccbec8: setne  al
    0x2ccbecb: and    r12b,al
    0x2ccbece: cmp    r12b,0x1
    0x2ccbed2: mov    DWORD PTR [rsp+0x24],ebx
    0x2ccbed6: jne    2ccc025
    0x2ccbedc: mov    rdi,rbp
    0x2ccbedf: call   1f177d0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::size() const@plt>
    0x2ccbee4: test   eax,eax
    0x2ccbee6: je     2ccc025
    0x2ccbeec: mov    rdi,rbp
    0x2ccbeef: call   1f177d0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::size() const@plt>
    0x2ccbef4: lea    rdi,[rsp+0x10]
    0x2ccbef9: xor    ecx,ecx
    0x2ccbefb: mov    rsi,r13
    0x2ccbefe: mov    edx,eax
    0x2ccbf00: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2ccbf05: mov    rdi,rbp
    0x2ccbf08: call   1e8b7b0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::begin() const@plt>
    0x2ccbf0d: mov    rbx,rax
    0x2ccbf10: mov    rdi,rbp
    0x2ccbf13: call   1f18220 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::end() const@plt>
    0x2ccbf18: mov    QWORD PTR [rsp+0x40],rax
    0x2ccbf1d: cmp    rbx,rax
    0x2ccbf20: je     2ccbfc6
    0x2ccbf26: mov    r12d,0x1
    0x2ccbf2c: lea    r15,[rsp+0x118]
    0x2ccbf34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ccbf40: lea    rdi,[rsp+0x38]
    0x2ccbf45: mov    rsi,rbx
    0x2ccbf48: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2ccbf4d: mov    edx,0x2
    0x2ccbf52: xor    ecx,ecx
    0x2ccbf54: mov    rdi,r15
    0x2ccbf57: mov    rsi,r13
    0x2ccbf5a: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2ccbf5f: mov    edx,DWORD PTR [rsp+0x38]
    0x2ccbf63: mov    esi,0x1
    0x2ccbf68: mov    rdi,r15
    0x2ccbf6b: call   1f0bcc0 <void Lua::Table::SetField<int>(int, int)@plt>
    0x2ccbf70: mov    edx,DWORD PTR [rsp+0x3c]
    0x2ccbf74: mov    esi,0x2
    0x2ccbf79: mov    rdi,r15
    0x2ccbf7c: call   1f0bcc0 <void Lua::Table::SetField<int>(int, int)@plt>
    0x2ccbf81: lea    rdi,[rsp+0x78]
    0x2ccbf86: mov    rsi,r15
    0x2ccbf89: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2ccbf8e: lea    rdi,[rsp+0x10]
    0x2ccbf93: mov    esi,r12d
    0x2ccbf96: lea    rbp,[rsp+0x78]
    0x2ccbf9b: mov    rdx,rbp
    0x2ccbf9e: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2ccbfa3: add    r12d,0x1
    0x2ccbfa7: mov    rdi,rbp
    0x2ccbfaa: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccbfaf: mov    rdi,r15
    0x2ccbfb2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccbfb7: add    rbx,0x8
    0x2ccbfbb: cmp    QWORD PTR [rsp+0x40],rbx
    0x2ccbfc0: jne    2ccbf40
    0x2ccbfc6: lea    rdi,[rsp+0x68]
    0x2ccbfcb: lea    rsi,[rsp+0x10]
    0x2ccbfd0: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2ccbfd5: lea    rdx,[rip+0x2b5212]        # 2f811ee <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa2e>
    0x2ccbfdc: lea    rdi,[rsp+0xb8]
    0x2ccbfe4: lea    rsi,[rsp+0x28]
    0x2ccbfe9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ccbfee: mov    ebx,DWORD PTR [rsp+0x24]
    0x2ccbff2: lea    rdi,[rsp+0xb8]
    0x2ccbffa: lea    rsi,[rsp+0x68]
    0x2ccbfff: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2ccc004: lea    rdi,[rsp+0xb8]
    0x2ccc00c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccc011: lea    rdi,[rsp+0x68]
    0x2ccc016: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccc01b: lea    rdi,[rsp+0x10]
    0x2ccc020: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccc025: mov    rax,QWORD PTR [r14]
    0x2ccc028: mov    rdi,r14
    0x2ccc02b: mov    esi,ebx
    0x2ccc02d: call   QWORD PTR [rax+0x68]
    0x2ccc030: mov    rbx,rax
    0x2ccc033: test   rbx,rbx
    0x2ccc036: setne  al
    0x2ccc039: mov    cl,BYTE PTR [rsp+0xf]
    0x2ccc03d: and    cl,al
    0x2ccc03f: cmp    cl,0x1
    0x2ccc042: jne    2ccc114
    0x2ccc048: mov    rdi,rbx
    0x2ccc04b: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2ccc050: test   eax,eax
    0x2ccc052: je     2ccc114
    0x2ccc058: mov    rdi,rbx
    0x2ccc05b: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2ccc060: lea    rdi,[rsp+0x10]
    0x2ccc065: xor    ecx,ecx
    0x2ccc067: mov    rsi,r13
    0x2ccc06a: mov    edx,eax
    0x2ccc06c: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2ccc071: mov    rdi,rbx
    0x2ccc074: call   1f1b550 <eastl::vector<int, eastl::allocator>::begin() const@plt>
    0x2ccc079: mov    rbp,rax
    0x2ccc07c: mov    rdi,rbx
    0x2ccc07f: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x2ccc084: mov    r15,rax
    0x2ccc087: cmp    rbp,r15
    0x2ccc08a: je     2ccc0b9
    0x2ccc08c: mov    ebx,0x1
    0x2ccc091: lea    r12,[rsp+0x10]
    0x2ccc096: cs nop WORD PTR [rax+rax*1+0x0]
    0x2ccc0a0: mov    edx,DWORD PTR [rbp+0x0]
    0x2ccc0a3: mov    rdi,r12
    0x2ccc0a6: mov    esi,ebx
    0x2ccc0a8: call   1f0bcc0 <void Lua::Table::SetField<int>(int, int)@plt>
    0x2ccc0ad: add    ebx,0x1
    0x2ccc0b0: add    rbp,0x4
    0x2ccc0b4: cmp    r15,rbp
    0x2ccc0b7: jne    2ccc0a0
    0x2ccc0b9: lea    rdi,[rsp+0x58]
    0x2ccc0be: lea    rsi,[rsp+0x10]
    0x2ccc0c3: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2ccc0c8: lea    rdx,[rip+0x2bf074]        # 2f8b143 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Map::CommandSetRevealed>+0x5d3>
    0x2ccc0cf: lea    rdi,[rsp+0xa0]
    0x2ccc0d7: lea    rsi,[rsp+0x28]
    0x2ccc0dc: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ccc0e1: lea    rdi,[rsp+0xa0]
    0x2ccc0e9: lea    rsi,[rsp+0x58]
    0x2ccc0ee: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2ccc0f3: lea    rdi,[rsp+0xa0]
    0x2ccc0fb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccc100: lea    rdi,[rsp+0x58]
    0x2ccc105: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccc10a: lea    rdi,[rsp+0x10]
    0x2ccc10f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccc114: mov    rax,QWORD PTR [r14]
    0x2ccc117: mov    rdi,r14
    0x2ccc11a: mov    esi,DWORD PTR [rsp+0x24]
    0x2ccc11e: call   QWORD PTR [rax+0x80]
    0x2ccc124: mov    rbx,rax
    0x2ccc127: test   rbx,rbx
    0x2ccc12a: setne  al
    0x2ccc12d: mov    cl,BYTE PTR [rsp+0xe]
    0x2ccc131: and    cl,al
    0x2ccc133: cmp    cl,0x1
    0x2ccc136: jne    2ccc204
    0x2ccc13c: mov    rdi,rbx
    0x2ccc13f: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2ccc144: test   eax,eax
    0x2ccc146: je     2ccc204
    0x2ccc14c: mov    rdi,rbx
    0x2ccc14f: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2ccc154: lea    rdi,[rsp+0x10]
    0x2ccc159: xor    ecx,ecx
    0x2ccc15b: mov    rsi,r13
    0x2ccc15e: mov    edx,eax
    0x2ccc160: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2ccc165: mov    rdi,rbx
    0x2ccc168: call   1f1b550 <eastl::vector<int, eastl::allocator>::begin() const@plt>
    0x2ccc16d: mov    rbp,rax
    0x2ccc170: mov    rdi,rbx
    0x2ccc173: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x2ccc178: mov    r14,rax
    0x2ccc17b: cmp    rbp,r14
    0x2ccc17e: je     2ccc1a9
    0x2ccc180: mov    ebx,0x1
    0x2ccc185: lea    r15,[rsp+0x10]
    0x2ccc18a: nop    WORD PTR [rax+rax*1+0x0]
    0x2ccc190: mov    edx,DWORD PTR [rbp+0x0]
    0x2ccc193: mov    rdi,r15
    0x2ccc196: mov    esi,ebx
    0x2ccc198: call   1f0bcc0 <void Lua::Table::SetField<int>(int, int)@plt>
    0x2ccc19d: add    ebx,0x1
    0x2ccc1a0: add    rbp,0x4
    0x2ccc1a4: cmp    r14,rbp
    0x2ccc1a7: jne    2ccc190
    0x2ccc1a9: lea    rdi,[rsp+0x48]
    0x2ccc1ae: lea    rsi,[rsp+0x10]
    0x2ccc1b3: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2ccc1b8: lea    rdx,[rip+0x2b4fea]        # 2f811a9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x9e9>
    0x2ccc1bf: lea    rdi,[rsp+0x88]
    0x2ccc1c7: lea    rsi,[rsp+0x28]
    0x2ccc1cc: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ccc1d1: lea    rdi,[rsp+0x88]
    0x2ccc1d9: lea    rsi,[rsp+0x48]
    0x2ccc1de: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2ccc1e3: lea    rdi,[rsp+0x88]
    0x2ccc1eb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccc1f0: lea    rdi,[rsp+0x48]
    0x2ccc1f5: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccc1fa: lea    rdi,[rsp+0x10]
    0x2ccc1ff: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccc204: lea    rdi,[rsp+0x28]
    0x2ccc209: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2ccc20e: lea    rdi,[rsp+0x128]
    0x2ccc216: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccc21b: lea    rdi,[rsp+0x28]
    0x2ccc220: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccc225: mov    r15d,0x1
    0x2ccc22b: mov    eax,r15d
    0x2ccc22e: add    rsp,0x1a8
    0x2ccc235: pop    rbx
    0x2ccc236: pop    r12
    0x2ccc238: pop    r13
    0x2ccc23a: pop    r14
    0x2ccc23c: pop    r15
    0x2ccc23e: pop    rbp
    0x2ccc23f: ret
    0x2ccc240: mov    rbx,rax
    0x2ccc243: lea    rdi,[rsp+0x88]
    0x2ccc24b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccc250: lea    rdi,[rsp+0x48]
    0x2ccc255: jmp    2ccc344
    0x2ccc25a: mov    rbx,rax
    0x2ccc25d: lea    rdi,[rsp+0x48]
    0x2ccc262: jmp    2ccc344
    0x2ccc267: mov    rbx,rax
    0x2ccc26a: jmp    2ccc349
    0x2ccc26f: mov    rbx,rax
    0x2ccc272: lea    rdi,[rsp+0xb8]
    0x2ccc27a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccc27f: jmp    2ccc284
    0x2ccc281: mov    rbx,rax
    0x2ccc284: lea    rdi,[rsp+0x68]
    0x2ccc289: jmp    2ccc344
    0x2ccc28e: mov    rbx,rax
    0x2ccc291: jmp    2ccc349
    0x2ccc296: mov    rbx,rax
    0x2ccc299: lea    rdi,[rsp+0xa0]
    0x2ccc2a1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccc2a6: lea    rdi,[rsp+0x58]
    0x2ccc2ab: jmp    2ccc344
    0x2ccc2b0: mov    rbx,rax
    0x2ccc2b3: lea    rdi,[rsp+0x58]
    0x2ccc2b8: jmp    2ccc344
    0x2ccc2bd: mov    rbx,rax
    0x2ccc2c0: jmp    2ccc349
    0x2ccc2c5: jmp    2ccc311
    0x2ccc2c7: jmp    2ccc311
    0x2ccc2c9: jmp    2ccc311
    0x2ccc2cb: jmp    2ccc311
    0x2ccc2cd: jmp    2ccc311
    0x2ccc2cf: jmp    2ccc311
    0x2ccc2d1: mov    rbx,rax
    0x2ccc2d4: lea    rdi,[rsp+0xd0]
    0x2ccc2dc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccc2e1: jmp    2ccc353
    0x2ccc2e3: mov    rbx,rax
    0x2ccc2e6: lea    rdi,[rsp+0xe8]
    0x2ccc2ee: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccc2f3: jmp    2ccc353
    0x2ccc2f5: mov    rbx,rax
    0x2ccc2f8: lea    rdi,[rsp+0x100]
    0x2ccc300: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ccc305: jmp    2ccc353
    0x2ccc307: mov    rbx,rax
    0x2ccc30a: jmp    2ccc360
    0x2ccc30c: mov    rbx,rax
    0x2ccc30f: jmp    2ccc360
    0x2ccc311: mov    rbx,rax
    0x2ccc314: jmp    2ccc353
    0x2ccc316: mov    rbx,rax
    0x2ccc319: lea    rdi,[rsp+0x78]
    0x2ccc31e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccc323: jmp    2ccc33c
    0x2ccc325: mov    rbx,rax
    0x2ccc328: jmp    2ccc349
    0x2ccc32a: mov    rbx,rax
    0x2ccc32d: jmp    2ccc349
    0x2ccc32f: mov    rbx,rax
    0x2ccc332: jmp    2ccc349
    0x2ccc334: mov    rbx,rax
    0x2ccc337: jmp    2ccc349
    0x2ccc339: mov    rbx,rax
    0x2ccc33c: lea    rdi,[rsp+0x118]
    0x2ccc344: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccc349: lea    rdi,[rsp+0x10]
    0x2ccc34e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccc353: lea    rdi,[rsp+0x128]
    0x2ccc35b: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccc360: lea    rdi,[rsp+0x28]
    0x2ccc365: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccc36a: mov    rdi,rbx
    0x2ccc36d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ccbd40);
}

// XP2 pending 0x2ccea00
const GameCore::Map::Terrain::CoastalLowlandDataModel & coastal_lowland::GetSharedData(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2ccea00: push   rbx
    0x2ccea01: mov    rbx,rdi
    0x2ccea04: call   1f19310 <GameCore::Scripting::Manager::GetInstance()@plt>
    0x2ccea09: mov    rdi,rax
    0x2ccea0c: mov    rsi,rbx
    0x2ccea0f: call   1eef640 <GameCore::Scripting::Manager::IsGameCoreState(lua_State*) const@plt>
    0x2ccea14: test   al,al
    0x2ccea16: je     2ccea27
    0x2ccea18: call   1f8bbc0 <GameCore::Map::Terrain::Manager::Get()@plt>
    0x2ccea1d: mov    rdi,rax
    0x2ccea20: call   1ec9c80 <GameCore::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2ccea25: pop    rbx
    0x2ccea26: ret
    0x2ccea27: call   1f458b0 <GameCore::Cache::Map::Terrain::Manager::Get()@plt>
    0x2ccea2c: mov    rdi,rax
    0x2ccea2f: call   1f21b60 <GameCore::Cache::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2ccea34: pop    rbx
    0x2ccea35: ret
    */
    xp2::unimplemented(0x2ccea00);
}

// XP2 pending 0x2cdeee0
const GameCore::Map::Player::Visibility::Instance * GetVisibilityInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2cdeee0: push   rbx
    0x2cdeee1: mov    ebx,edi
    0x2cdeee3: call   1f83ce0 <GameCore::Map::Player::Visibility::Manager::GetInstance()@plt>
    0x2cdeee8: mov    rdi,rax
    0x2cdeeeb: mov    esi,ebx
    0x2cdeeed: call   1ea8270 <GameCore::Map::Player::Visibility::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2cdeef2: cmp    ebx,0x3e8
    0x2cdeef8: je     2cdef02
    0x2cdeefa: test   al,al
    0x2cdeefc: jne    2cdef02
    0x2cdeefe: xor    eax,eax
    0x2cdef00: pop    rbx
    0x2cdef01: ret
    0x2cdef02: call   1f83ce0 <GameCore::Map::Player::Visibility::Manager::GetInstance()@plt>
    0x2cdef07: mov    rdi,rax
    0x2cdef0a: mov    esi,ebx
    0x2cdef0c: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2cdef11: pop    rbx
    0x2cdef12: ret
    */
    xp2::unimplemented(0x2cdeee0);
}

// XP2 pending 0x2ce0e40
bool GetOriginAndDestination(xp2::Type<"lua_State"> * L, int iFromIndex, GameCore::Player::CityID & kOrigin, GameCore::Player::CityID & kDestination) {
    /* XP2 assembly
    0x2ce0e40: push   rbp
    0x2ce0e41: push   r15
    0x2ce0e43: push   r14
    0x2ce0e45: push   rbx
    0x2ce0e46: push   rax
    0x2ce0e47: mov    r14,rdx
    0x2ce0e4a: mov    r15,rsi
    0x2ce0e4d: mov    rbx,rdi
    0x2ce0e50: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce0e55: cmp    eax,0x6
    0x2ce0e58: jl     2ce0eae
    0x2ce0e5a: mov    esi,0x2
    0x2ce0e5f: mov    rdi,rbx
    0x2ce0e62: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0e67: mov    ebp,eax
    0x2ce0e69: mov    esi,0x3
    0x2ce0e6e: mov    rdi,rbx
    0x2ce0e71: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0e76: mov    rdi,r15
    0x2ce0e79: mov    esi,ebp
    0x2ce0e7b: mov    edx,eax
    0x2ce0e7d: call   1e72800 <GameCore::Player::ComponentID::Set(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce0e82: mov    esi,0x4
    0x2ce0e87: mov    rdi,rbx
    0x2ce0e8a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0e8f: mov    ebp,eax
    0x2ce0e91: mov    esi,0x5
    0x2ce0e96: mov    rdi,rbx
    0x2ce0e99: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce0e9e: mov    rdi,r14
    0x2ce0ea1: mov    esi,ebp
    0x2ce0ea3: mov    edx,eax
    0x2ce0ea5: call   1e72800 <GameCore::Player::ComponentID::Set(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce0eaa: mov    al,0x1
    0x2ce0eac: jmp    2ce0eb0
    0x2ce0eae: xor    eax,eax
    0x2ce0eb0: add    rsp,0x8
    0x2ce0eb4: pop    rbx
    0x2ce0eb5: pop    r14
    0x2ce0eb7: pop    r15
    0x2ce0eb9: pop    rbp
    0x2ce0eba: ret
    */
    xp2::unimplemented(0x2ce0e40);
}

// XP2 pending 0x2ce0ec0
void PushVector(xp2::Type<"lua_State"> * L, const GameCore::FixedPointBufferVector & aVector) {
    /* XP2 assembly
    0x2ce0ec0: push   rbp
    0x2ce0ec1: push   r15
    0x2ce0ec3: push   r14
    0x2ce0ec5: push   r13
    0x2ce0ec7: push   r12
    0x2ce0ec9: push   rbx
    0x2ce0eca: push   rax
    0x2ce0ecb: mov    r15,rsi
    0x2ce0ece: mov    r14,rdi
    0x2ce0ed1: mov    rdi,r15
    0x2ce0ed4: call   1e65870 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::size() const@plt>
    0x2ce0ed9: xor    edx,edx
    0x2ce0edb: mov    rdi,r14
    0x2ce0ede: mov    esi,eax
    0x2ce0ee0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce0ee5: mov    rdi,r15
    0x2ce0ee8: call   1f9f100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::begin() const@plt>
    0x2ce0eed: mov    rbx,rax
    0x2ce0ef0: mov    rdi,r15
    0x2ce0ef3: call   1e2bda0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::end() const@plt>
    0x2ce0ef8: mov    r15,rax
    0x2ce0efb: cmp    rbx,r15
    0x2ce0efe: je     2ce0f4f
    0x2ce0f00: mov    r13d,0x1
    0x2ce0f06: mov    r12,rsp
    0x2ce0f09: nop    DWORD PTR [rax+0x0]
    0x2ce0f10: mov    rdi,r12
    0x2ce0f13: mov    rsi,rbx
    0x2ce0f16: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2ce0f1b: mov    rdi,r12
    0x2ce0f1e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce0f23: cvtss2sd xmm0,xmm0
    0x2ce0f27: mov    rdi,r14
    0x2ce0f2a: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce0f2f: lea    ebp,[r13+0x1]
    0x2ce0f33: mov    esi,0xfffffffe
    0x2ce0f38: mov    rdi,r14
    0x2ce0f3b: mov    edx,r13d
    0x2ce0f3e: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce0f43: add    rbx,0x4
    0x2ce0f47: mov    r13d,ebp
    0x2ce0f4a: cmp    r15,rbx
    0x2ce0f4d: jne    2ce0f10
    0x2ce0f4f: add    rsp,0x8
    0x2ce0f53: pop    rbx
    0x2ce0f54: pop    r12
    0x2ce0f56: pop    r13
    0x2ce0f58: pop    r14
    0x2ce0f5a: pop    r15
    0x2ce0f5c: pop    rbp
    0x2ce0f5d: ret
    */
    xp2::unimplemented(0x2ce0ec0);
}

// XP2 pending 0x2ce7070
void Push(xp2::Type<"lua_State"> * L, GameCore::Lua::TempUnitArray & kTempArray) {
    /* XP2 assembly
    0x2ce7070: push   rbp
    0x2ce7071: push   r15
    0x2ce7073: push   r14
    0x2ce7075: push   r12
    0x2ce7077: push   rbx
    0x2ce7078: mov    r14,rsi
    0x2ce707b: mov    r15,rdi
    0x2ce707e: mov    rdi,r14
    0x2ce7081: call   1fac0e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::size() const@plt>
    0x2ce7086: xor    edx,edx
    0x2ce7088: mov    rdi,r15
    0x2ce708b: mov    esi,eax
    0x2ce708d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce7092: mov    rdi,r14
    0x2ce7095: call   1ee41f0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::begin()@plt>
    0x2ce709a: mov    rbx,rax
    0x2ce709d: mov    rdi,r14
    0x2ce70a0: call   1f2d120 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::end()@plt>
    0x2ce70a5: cmp    rbx,rax
    0x2ce70a8: je     2ce70e4
    0x2ce70aa: mov    r12d,0x1
    0x2ce70b0: mov    rsi,QWORD PTR [rbx]
    0x2ce70b3: mov    rdi,r15
    0x2ce70b6: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2ce70bb: lea    ebp,[r12+0x1]
    0x2ce70c0: mov    esi,0xfffffffe
    0x2ce70c5: mov    rdi,r15
    0x2ce70c8: mov    edx,r12d
    0x2ce70cb: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce70d0: add    rbx,0x8
    0x2ce70d4: mov    rdi,r14
    0x2ce70d7: call   1f2d120 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance*, 8u, 1u, 51u> >::end()@plt>
    0x2ce70dc: mov    r12d,ebp
    0x2ce70df: cmp    rbx,rax
    0x2ce70e2: jne    2ce70b0
    0x2ce70e4: pop    rbx
    0x2ce70e5: pop    r12
    0x2ce70e7: pop    r14
    0x2ce70e9: pop    r15
    0x2ce70eb: pop    rbp
    0x2ce70ec: ret
    */
    xp2::unimplemented(0x2ce7070);
}

// XP2 pending 0x2d40190
GameCore::Player::CityID GetCityIDFromDistrict(xp2::Type<"lua_State"> * L, int iParamIndex, GameCore::DistrictTypes * peDistrictType) {
    /* XP2 assembly
    0x2d40190: push   rbp
    0x2d40191: push   r15
    0x2d40193: push   r14
    0x2d40195: push   r12
    0x2d40197: push   rbx
    0x2d40198: sub    rsp,0x10
    0x2d4019c: mov    r14,rdx
    0x2d4019f: mov    r12,rsi
    0x2d401a2: mov    r15,rdi
    0x2d401a5: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d401aa: mov    esi,0x2
    0x2d401af: xor    edx,edx
    0x2d401b1: mov    rdi,r12
    0x2d401b4: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2d401b9: mov    rbx,rax
    0x2d401bc: test   rbx,rbx
    0x2d401bf: je     2d401ee
    0x2d401c1: mov    rdi,rbx
    0x2d401c4: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2d401c9: mov    ebp,eax
    0x2d401cb: mov    rdi,rbx
    0x2d401ce: call   1f66ec0 <GameCore::District::Instance::GetCityID() const@plt>
    0x2d401d3: mov    rdi,r15
    0x2d401d6: mov    esi,ebp
    0x2d401d8: mov    edx,eax
    0x2d401da: call   1e72800 <GameCore::Player::ComponentID::Set(GameCore::PlayerTypes, unsigned int)@plt>
    0x2d401df: test   r14,r14
    0x2d401e2: je     2d40230
    0x2d401e4: mov    rdi,rbx
    0x2d401e7: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2d401ec: jmp    2d4022d
    0x2d401ee: mov    esi,0x2
    0x2d401f3: xor    edx,edx
    0x2d401f5: mov    rdi,r12
    0x2d401f8: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2d401fd: mov    rbx,rax
    0x2d40200: test   rbx,rbx
    0x2d40203: je     2d40230
    0x2d40205: lea    rbp,[rsp+0x8]
    0x2d4020a: mov    rdi,rbp
    0x2d4020d: mov    rsi,rbx
    0x2d40210: call   1e789a0 <GameCore::Cache::District::Instance::GetCityID() const@plt>
    0x2d40215: mov    rdi,r15
    0x2d40218: mov    rsi,rbp
    0x2d4021b: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2d40220: test   r14,r14
    0x2d40223: je     2d40230
    0x2d40225: mov    rdi,rbx
    0x2d40228: call   1fb88d0 <GameCore::Cache::District::Instance::GetType() const@plt>
    0x2d4022d: mov    DWORD PTR [r14],eax
    0x2d40230: mov    rax,r15
    0x2d40233: add    rsp,0x10
    0x2d40237: pop    rbx
    0x2d40238: pop    r12
    0x2d4023a: pop    r14
    0x2d4023c: pop    r15
    0x2d4023e: pop    rbp
    0x2d4023f: ret
    */
    xp2::unimplemented(0x2d40190);
}

// XP2 pending 0x2d450e0
void FillScratchMap(GameCore::Map::Instance * pkMap, int iMapHeight, int iMapWidth) {
    /* XP2 assembly
    0x2d450e0: push   rbp
    0x2d450e1: push   r15
    0x2d450e3: push   r14
    0x2d450e5: push   r13
    0x2d450e7: push   r12
    0x2d450e9: push   rbx
    0x2d450ea: push   rax
    0x2d450eb: mov    DWORD PTR [rsp+0x4],edx
    0x2d450ef: mov    r15d,esi
    0x2d450f2: mov    r14,rdi
    0x2d450f5: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2d450fa: mov    rbp,rax
    0x2d450fd: mov    rdi,rbp
    0x2d45100: call   1f11820 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::begin() const@plt>
    0x2d45105: mov    rbx,rax
    0x2d45108: mov    rdi,rbp
    0x2d4510b: call   1f32bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::end() const@plt>
    0x2d45110: mov    r13,rax
    0x2d45113: mov    r12d,0xffffffff
    0x2d45119: cmp    rbx,r13
    0x2d4511c: je     2d4515d
    0x2d4511e: lea    rbp,[rip+0x242ee4]        # 2f88009 <GameSummaryRepository_CurrentVersion+0x999>
    0x2d45125: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d45130: mov    rdi,QWORD PTR [rbx]
    0x2d45133: call   1f241c0 <GameCore::Definition::Terrain::GetTypeName() const@plt>
    0x2d45138: mov    rdi,rbp
    0x2d4513b: mov    rsi,rax
    0x2d4513e: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2d45143: test   eax,eax
    0x2d45145: je     2d45152
    0x2d45147: add    rbx,0x8
    0x2d4514b: cmp    r13,rbx
    0x2d4514e: jne    2d45130
    0x2d45150: jmp    2d4515d
    0x2d45152: mov    rdi,QWORD PTR [rbx]
    0x2d45155: call   1f59940 <GameCore::Definition::Terrain::GetTypeHash() const@plt>
    0x2d4515a: mov    r12d,eax
    0x2d4515d: mov    ecx,DWORD PTR [rsp+0x4]
    0x2d45161: mov    r13d,ecx
    0x2d45164: imul   r13d,r15d
    0x2d45168: test   r13d,r13d
    0x2d4516b: jle    2d451bd
    0x2d4516d: add    r15d,0xffffffff
    0x2d45171: xor    ebx,ebx
    0x2d45173: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d45180: mov    eax,ebx
    0x2d45182: cdq
    0x2d45183: idiv   ecx
    0x2d45185: mov    esi,r15d
    0x2d45188: sub    esi,eax
    0x2d4518a: imul   esi,ecx
    0x2d4518d: add    esi,edx
    0x2d4518f: mov    rax,QWORD PTR [r14]
    0x2d45192: mov    rdi,r14
    0x2d45195: call   QWORD PTR [rax+0x40]
    0x2d45198: mov    rbp,rax
    0x2d4519b: mov    rdi,r14
    0x2d4519e: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d451a3: mov    rdi,rax
    0x2d451a6: mov    rsi,rbp
    0x2d451a9: mov    edx,r12d
    0x2d451ac: call   1e7ef10 <GameCore::Map::Terrain::Builder::SetTerrainType(GameCore::Map::Plot::Instance*, GameCore::TerrainTypes)@plt>
    0x2d451b1: mov    ecx,DWORD PTR [rsp+0x4]
    0x2d451b5: add    ebx,0x1
    0x2d451b8: cmp    r13d,ebx
    0x2d451bb: jne    2d45180
    0x2d451bd: add    rsp,0x8
    0x2d451c1: pop    rbx
    0x2d451c2: pop    r12
    0x2d451c4: pop    r13
    0x2d451c6: pop    r14
    0x2d451c8: pop    r15
    0x2d451ca: pop    rbp
    0x2d451cb: ret
    */
    xp2::unimplemented(0x2d450e0);
}

// XP2 pending 0x2d451d0
void PlaceTileOnPlot(GameCore::Map::Instance * pkMap, GameCore::Map::Plot::Instance * pkPlot, int iLayerNum, int iLayerTileBase, int iGameCoreMagic, int iParam1, int iParam2) {
    /* XP2 assembly
    0x2d451d0: push   rbp
    0x2d451d1: push   r15
    0x2d451d3: push   r14
    0x2d451d5: push   r12
    0x2d451d7: push   rbx
    0x2d451d8: sub    rsp,0x40
    0x2d451dc: mov    ebp,r9d
    0x2d451df: mov    ebx,r8d
    0x2d451e2: mov    r12d,ecx
    0x2d451e5: mov    r14,rsi
    0x2d451e8: mov    r15,rdi
    0x2d451eb: cmp    edx,0x8
    0x2d451ee: ja     2d454ee
    0x2d451f4: mov    eax,edx
    0x2d451f6: lea    rcx,[rip+0x242a63]        # 2f87c60 <GameSummaryRepository_CurrentVersion+0x5f0>
    0x2d451fd: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2d45201: add    rax,rcx
    0x2d45204: jmp    rax
    0x2d45206: mov    rdi,r15
    0x2d45209: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d4520e: mov    rdi,rax
    0x2d45211: mov    rsi,r14
    0x2d45214: mov    edx,r12d
    0x2d45217: add    rsp,0x40
    0x2d4521b: pop    rbx
    0x2d4521c: pop    r12
    0x2d4521e: pop    r14
    0x2d45220: pop    r15
    0x2d45222: pop    rbp
    0x2d45223: jmp    1e7ef10 <GameCore::Map::Terrain::Builder::SetTerrainType(GameCore::Map::Plot::Instance*, GameCore::TerrainTypes)@plt>
    0x2d45228: mov    rdi,r15
    0x2d4522b: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d45230: mov    ecx,0xffffffff
    0x2d45235: mov    rdi,rax
    0x2d45238: mov    rsi,r14
    0x2d4523b: mov    edx,r12d
    0x2d4523e: call   1ed22c0 <GameCore::Map::Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes, GameCore::DirectionTypes)@plt>
    0x2d45243: jmp    2d454ee
    0x2d45248: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d4524d: mov    rbp,rax
    0x2d45250: lea    r15,[rsp+0x8]
    0x2d45255: mov    rdi,r15
    0x2d45258: mov    rsi,r14
    0x2d4525b: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d45260: mov    rdi,rbp
    0x2d45263: mov    esi,r12d
    0x2d45266: mov    edx,ebx
    0x2d45268: mov    rcx,r15
    0x2d4526b: call   1f571a0 <GameCore::WorldBuilder::Map::Manager::SetResource(GameCore::ResourceTypes, int, GameCore::PlotCoord const&)@plt>
    0x2d45270: jmp    2d454ee
    0x2d45275: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d4527a: mov    rbx,rax
    0x2d4527d: lea    r15,[rsp+0x8]
    0x2d45282: mov    rdi,r15
    0x2d45285: mov    rsi,r14
    0x2d45288: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d4528d: mov    rdi,rbx
    0x2d45290: mov    esi,r12d
    0x2d45293: mov    edx,ebp
    0x2d45295: mov    rcx,r15
    0x2d45298: call   1ee70f0 <GameCore::WorldBuilder::Map::Manager::SetImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2d4529d: jmp    2d454ee
    0x2d452a2: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d452a7: mov    rbx,rax
    0x2d452aa: lea    rbp,[rsp+0x8]
    0x2d452af: mov    rdi,rbp
    0x2d452b2: mov    rsi,r14
    0x2d452b5: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d452ba: mov    rdi,rbx
    0x2d452bd: mov    esi,r12d
    0x2d452c0: mov    rdx,rbp
    0x2d452c3: call   1f661c0 <GameCore::WorldBuilder::Map::Manager::SetContinent(GameCore::ContinentTypes, GameCore::PlotCoord const&)@plt>
    0x2d452c8: jmp    2d454ee
    0x2d452cd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d452d2: mov    rbp,rax
    0x2d452d5: mov    rdi,rbp
    0x2d452d8: call   1e1aa60 <GameCore::Player::Manager::Initialize()@plt>
    0x2d452dd: mov    rdi,rbp
    0x2d452e0: mov    esi,r12d
    0x2d452e3: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d452e8: mov    rbp,rax
    0x2d452eb: test   ebx,ebx
    0x2d452ed: je     2d4549d
    0x2d452f3: mov    rdi,rbp
    0x2d452f6: call   1e09e20 <GameCore::Player::Instance::EditStartingValues()@plt>
    0x2d452fb: mov    rbx,rax
    0x2d452fe: lea    r15,[rsp+0x8]
    0x2d45303: mov    rdi,r15
    0x2d45306: mov    rsi,r14
    0x2d45309: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d4530e: mov    rdi,rbx
    0x2d45311: mov    rsi,rbp
    0x2d45314: mov    rdx,r15
    0x2d45317: call   1fb5db0 <GameCore::Player::StartingValues::SetLocation(GameCore::Player::Instance&, GameCore::PlotCoord const&)@plt>
    0x2d4531c: jmp    2d454ee
    0x2d45321: lea    rbx,[rsp+0x8]
    0x2d45326: mov    rdi,rbx
    0x2d45329: mov    rsi,r14
    0x2d4532c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d45331: mov    rdi,rbx
    0x2d45334: call   1f68720 <GameCore::City::CManager::EditDistrictAt(GameCore::PlotCoord const&)@plt>
    0x2d45339: test   rax,rax
    0x2d4533c: je     2d454ee
    0x2d45342: mov    rdi,rax
    0x2d45345: call   1e5bee0 <GameCore::District::Instance::EditCity()@plt>
    0x2d4534a: test   rax,rax
    0x2d4534d: je     2d454ee
    0x2d45353: mov    rdi,rax
    0x2d45356: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2d4535b: mov    rbx,rax
    0x2d4535e: lea    rbp,[rsp+0x8]
    0x2d45363: mov    rdi,rbp
    0x2d45366: mov    rsi,r14
    0x2d45369: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d4536e: mov    rdi,rbx
    0x2d45371: mov    esi,r12d
    0x2d45374: mov    rdx,rbp
    0x2d45377: call   1e93d10 <GameCore::City::Buildings::SetBuildingLocation(GameCore::BuildingTypes, GameCore::PlotCoord const&)@plt>
    0x2d4537c: jmp    2d454ee
    0x2d45381: mov    rdi,r15
    0x2d45384: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2d45389: mov    rdi,rax
    0x2d4538c: mov    rsi,r14
    0x2d4538f: mov    edx,r12d
    0x2d45392: mov    ecx,ebp
    0x2d45394: call   1e5f6e0 <GameCore::Map::Improvement::Builder::SetDistrictType(GameCore::Map::Plot::Instance*, GameCore::DistrictTypes, GameCore::PlayerTypes)@plt>
    0x2d45399: test   al,al
    0x2d4539b: je     2d454ee
    0x2d453a1: lea    rbx,[rsp+0x8]
    0x2d453a6: mov    rdi,rbx
    0x2d453a9: mov    rsi,r14
    0x2d453ac: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d453b1: mov    rdi,rbx
    0x2d453b4: call   1f68720 <GameCore::City::CManager::EditDistrictAt(GameCore::PlotCoord const&)@plt>
    0x2d453b9: mov    rbp,rax
    0x2d453bc: test   rbp,rbp
    0x2d453bf: je     2d454ee
    0x2d453c5: mov    esi,0x1
    0x2d453ca: mov    edx,0x1
    0x2d453cf: mov    rdi,rbp
    0x2d453d2: call   1e513d0 <GameCore::City::Manager::SetComplete(GameCore::District::Instance*, bool, bool)@plt>
    0x2d453d7: mov    rdi,rbp
    0x2d453da: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x2d453df: mov    rbx,rax
    0x2d453e2: test   rbx,rbx
    0x2d453e5: je     2d45456
    0x2d453e7: mov    rdi,rbp
    0x2d453ea: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x2d453ef: mov    r12d,0x64
    0x2d453f5: test   al,al
    0x2d453f7: jne    2d45419
    0x2d453f9: mov    rdi,rbx
    0x2d453fc: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2d45401: mov    rbx,rax
    0x2d45404: mov    rdi,rbp
    0x2d45407: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2d4540c: mov    rdi,rbx
    0x2d4540f: mov    esi,eax
    0x2d45411: call   1f8a160 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes) const@plt>
    0x2d45416: mov    r12d,eax
    0x2d45419: lea    rdi,[rsp+0x30]
    0x2d4541e: mov    esi,0xc3183902
    0x2d45423: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d45428: lea    rbx,[rsp+0x8]
    0x2d4542d: mov    rdi,rbx
    0x2d45430: mov    rsi,rbp
    0x2d45433: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2d45438: mov    rdi,rbp
    0x2d4543b: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2d45440: mov    rdi,QWORD PTR [rsp+0x30]
    0x2d45445: xor    r8d,r8d
    0x2d45448: mov    rsi,rbx
    0x2d4544b: mov    rdx,rax
    0x2d4544e: mov    ecx,r12d
    0x2d45451: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2d45456: mov    rdi,r15
    0x2d45459: call   1f6b730 <GameCore::Map::Instance::GetCityPlots()@plt>
    0x2d4545e: mov    rdi,rax
    0x2d45461: mov    rsi,r14
    0x2d45464: call   1ef7f20 <GameCore::Map::CityPlots::SetValidDomains(GameCore::Map::Plot::Instance*)@plt>
    0x2d45469: jmp    2d454ee
    0x2d4546e: call   1f03df0 <GameCore::WorldBuilder::Map::Manager::GetInstance()@plt>
    0x2d45473: mov    rbp,rax
    0x2d45476: lea    r15,[rsp+0x8]
    0x2d4547b: mov    rdi,r15
    0x2d4547e: mov    rsi,r14
    0x2d45481: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d45486: mov    esi,0x1
    0x2d4548b: xor    r8d,r8d
    0x2d4548e: mov    rdi,rbp
    0x2d45491: mov    rdx,r15
    0x2d45494: mov    ecx,ebx
    0x2d45496: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d4549b: jmp    2d454ee
    0x2d4549d: lea    rdi,[rsp+0x8]
    0x2d454a2: call   1e4db30 <GameCore::City::InitializationParameters::InitializationParameters()@plt>
    0x2d454a7: lea    rdi,[rsp+0x28]
    0x2d454ac: call   1e24240 <GameCore::City::Placement::Parameters::Parameters()@plt>
    0x2d454b1: lea    rdi,[rsp+0x38]
    0x2d454b6: mov    rsi,r14
    0x2d454b9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d454be: mov    rax,QWORD PTR [rsp+0x38]
    0x2d454c3: mov    QWORD PTR [rsp+0x28],rax
    0x2d454c8: mov    rdi,rbp
    0x2d454cb: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2d454d0: lea    rsi,[rsp+0x8]
    0x2d454d5: lea    rdx,[rsp+0x28]
    0x2d454da: xor    ecx,ecx
    0x2d454dc: mov    rdi,rax
    0x2d454df: call   1e2a5a0 <GameCore::Player::Cities::Create(GameCore::City::InitializationParameters const&, GameCore::City::Placement::Parameters const&, bool)@plt>
    0x2d454e4: lea    rdi,[rsp+0x8]
    0x2d454e9: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d454ee: add    rsp,0x40
    0x2d454f2: pop    rbx
    0x2d454f3: pop    r12
    0x2d454f5: pop    r14
    0x2d454f7: pop    r15
    0x2d454f9: pop    rbp
    0x2d454fa: ret
    0x2d454fb: jmp    2d454ff
    0x2d454fd: jmp    2d454ff
    0x2d454ff: mov    rbx,rax
    0x2d45502: lea    rdi,[rsp+0x8]
    0x2d45507: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d4550c: mov    rdi,rbx
    0x2d4550f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d451d0);
}

// XP2 pending 0x2d48270
void PushScopedInstanceTypeName(xp2::Type<"lua_State"> * L, int index) {
    /* XP2 assembly
    0x2d48270: push   rbp
    0x2d48271: push   rbx
    0x2d48272: push   rax
    0x2d48273: mov    ebp,esi
    0x2d48275: mov    rbx,rdi
    0x2d48278: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2d4827d: cmp    eax,0x5
    0x2d48280: jne    2d48299
    0x2d48282: lea    rdx,[rip+0x22d39b]        # 2f75624 <Serialization::CurrentVersion+0x15c>
    0x2d48289: mov    rdi,rbx
    0x2d4828c: mov    esi,ebp
    0x2d4828e: add    rsp,0x8
    0x2d48292: pop    rbx
    0x2d48293: pop    rbp
    0x2d48294: jmp    1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2d48299: mov    rdi,rbx
    0x2d4829c: add    rsp,0x8
    0x2d482a0: pop    rbx
    0x2d482a1: pop    rbp
    0x2d482a2: jmp    1eea980 <lua_pushnil(lua_State*)@plt>
    */
    xp2::unimplemented(0x2d48270);
}

// XP2 pending 0x2d482b0
bool CheckScopedInstanceType(xp2::Type<"lua_State"> * L, int index, const char * szType) {
    /* XP2 assembly
    0x2d482b0: push   rbp
    0x2d482b1: push   r14
    0x2d482b3: push   rbx
    0x2d482b4: mov    r14,rdx
    0x2d482b7: mov    rbx,rdi
    0x2d482ba: call   1f1fe10 <GameCore::Lua::PushScopedInstanceTypeName(lua_State*, int)@plt>
    0x2d482bf: mov    esi,0xffffffff
    0x2d482c4: mov    rdi,rbx
    0x2d482c7: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2d482cc: test   eax,eax
    0x2d482ce: je     2d482f0
    0x2d482d0: mov    esi,0xffffffff
    0x2d482d5: mov    rdi,rbx
    0x2d482d8: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d482dd: mov    rdi,rax
    0x2d482e0: mov    rsi,r14
    0x2d482e3: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d482e8: test   eax,eax
    0x2d482ea: sete   bpl
    0x2d482ee: jmp    2d482f2
    0x2d482f0: xor    ebp,ebp
    0x2d482f2: mov    esi,0x1
    0x2d482f7: mov    rdi,rbx
    0x2d482fa: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d482ff: mov    eax,ebp
    0x2d48301: pop    rbx
    0x2d48302: pop    r14
    0x2d48304: pop    rbp
    0x2d48305: ret
    */
    xp2::unimplemented(0x2d482b0);
}

} // namespace xp2::GameCore::Lua
