#include "xp2/GameCore/Lua/MethodWrapper.hpp"

namespace xp2::GameCore::Lua {

// XP2 pending 0x276e4e0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x276e4e0: push   rbp
    0x276e4e1: push   r15
    0x276e4e3: push   r14
    0x276e4e5: push   r12
    0x276e4e7: push   rbx
    0x276e4e8: mov    r12,rdx
    0x276e4eb: mov    rbx,rsi
    0x276e4ee: mov    r14,rdi
    0x276e4f1: call   1ebd9c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetStartingArgIndex()@plt>
    0x276e4f6: mov    r15d,eax
    0x276e4f9: mov    esi,0x1
    0x276e4fe: mov    edx,0x1
    0x276e503: mov    rdi,r14
    0x276e506: call   1e83770 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x276e50b: mov    rbp,rax
    0x276e50e: add    rbp,r12
    0x276e511: test   bl,0x1
    0x276e514: je     276e51f
    0x276e516: mov    rax,QWORD PTR [rbp+0x0]
    0x276e51a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x276e51f: mov    rdi,r14
    0x276e522: mov    esi,r15d
    0x276e525: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x276e52a: mov    rdi,rbp
    0x276e52d: mov    esi,eax
    0x276e52f: call   rbx
    0x276e531: mov    rdi,r14
    0x276e534: mov    esi,eax
    0x276e536: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x276e53b: mov    eax,0x1
    0x276e540: pop    rbx
    0x276e541: pop    r12
    0x276e543: pop    r14
    0x276e545: pop    r15
    0x276e547: pop    rbp
    0x276e548: ret
    */
    xp2::unimplemented(0x276e4e0);
}

// XP2 pending 0x276e650
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::AI::DiplomaticThreat (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"GameCore::AI::DiplomaticThreat, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x276e650: push   rbp
    0x276e651: push   r15
    0x276e653: push   r14
    0x276e655: push   r12
    0x276e657: push   rbx
    0x276e658: mov    r12,rdx
    0x276e65b: mov    rbx,rsi
    0x276e65e: mov    r14,rdi
    0x276e661: call   1ebd9c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetStartingArgIndex()@plt>
    0x276e666: mov    r15d,eax
    0x276e669: mov    esi,0x1
    0x276e66e: mov    edx,0x1
    0x276e673: mov    rdi,r14
    0x276e676: call   1e83770 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x276e67b: mov    rbp,rax
    0x276e67e: add    rbp,r12
    0x276e681: test   bl,0x1
    0x276e684: je     276e68f
    0x276e686: mov    rax,QWORD PTR [rbp+0x0]
    0x276e68a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x276e68f: mov    rdi,r14
    0x276e692: mov    esi,r15d
    0x276e695: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x276e69a: mov    rdi,rbp
    0x276e69d: mov    esi,eax
    0x276e69f: call   rbx
    0x276e6a1: mov    rdi,r14
    0x276e6a4: mov    esi,eax
    0x276e6a6: call   1f10bb0 <void GameCore::Lua::Args::pushValue<GameCore::AI::DiplomaticThreat>(lua_State*, GameCore::AI::DiplomaticThreat)@plt>
    0x276e6ab: mov    eax,0x1
    0x276e6b0: pop    rbx
    0x276e6b1: pop    r12
    0x276e6b3: pop    r14
    0x276e6b5: pop    r15
    0x276e6b7: pop    rbp
    0x276e6b8: ret
    */
    xp2::unimplemented(0x276e650);
}

// XP2 pending 0x276e6d0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::AI::DiplomaticTrust (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"GameCore::AI::DiplomaticTrust, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x276e6d0: push   rbp
    0x276e6d1: push   r15
    0x276e6d3: push   r14
    0x276e6d5: push   r12
    0x276e6d7: push   rbx
    0x276e6d8: mov    r12,rdx
    0x276e6db: mov    rbx,rsi
    0x276e6de: mov    r14,rdi
    0x276e6e1: call   1ebd9c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetStartingArgIndex()@plt>
    0x276e6e6: mov    r15d,eax
    0x276e6e9: mov    esi,0x1
    0x276e6ee: mov    edx,0x1
    0x276e6f3: mov    rdi,r14
    0x276e6f6: call   1e83770 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x276e6fb: mov    rbp,rax
    0x276e6fe: add    rbp,r12
    0x276e701: test   bl,0x1
    0x276e704: je     276e70f
    0x276e706: mov    rax,QWORD PTR [rbp+0x0]
    0x276e70a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x276e70f: mov    rdi,r14
    0x276e712: mov    esi,r15d
    0x276e715: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x276e71a: mov    rdi,rbp
    0x276e71d: mov    esi,eax
    0x276e71f: call   rbx
    0x276e721: mov    rdi,r14
    0x276e724: mov    esi,eax
    0x276e726: call   1eead60 <void GameCore::Lua::Args::pushValue<GameCore::AI::DiplomaticTrust>(lua_State*, GameCore::AI::DiplomaticTrust)@plt>
    0x276e72b: mov    eax,0x1
    0x276e730: pop    rbx
    0x276e731: pop    r12
    0x276e733: pop    r14
    0x276e735: pop    r15
    0x276e737: pop    rbp
    0x276e738: ret
    */
    xp2::unimplemented(0x276e6d0);
}

// XP2 pending 0x276e750
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"const char *, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x276e750: push   rbp
    0x276e751: push   r15
    0x276e753: push   r14
    0x276e755: push   r12
    0x276e757: push   rbx
    0x276e758: mov    r12,rdx
    0x276e75b: mov    rbx,rsi
    0x276e75e: mov    r14,rdi
    0x276e761: call   1ebd9c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetStartingArgIndex()@plt>
    0x276e766: mov    r15d,eax
    0x276e769: mov    esi,0x1
    0x276e76e: mov    edx,0x1
    0x276e773: mov    rdi,r14
    0x276e776: call   1e83770 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x276e77b: mov    rbp,rax
    0x276e77e: add    rbp,r12
    0x276e781: test   bl,0x1
    0x276e784: je     276e78f
    0x276e786: mov    rax,QWORD PTR [rbp+0x0]
    0x276e78a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x276e78f: mov    rdi,r14
    0x276e792: mov    esi,r15d
    0x276e795: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x276e79a: mov    rdi,rbp
    0x276e79d: mov    esi,eax
    0x276e79f: call   rbx
    0x276e7a1: mov    rdi,r14
    0x276e7a4: mov    rsi,rax
    0x276e7a7: call   1f02ae0 <void GameCore::Lua::Args::pushValue<char const*>(lua_State*, char const*)@plt>
    0x276e7ac: mov    eax,0x1
    0x276e7b1: pop    rbx
    0x276e7b2: pop    r12
    0x276e7b4: pop    r14
    0x276e7b6: pop    r15
    0x276e7b8: pop    rbp
    0x276e7b9: ret
    */
    xp2::unimplemented(0x276e750);
}

// XP2 pending 0x276fa10
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Barbarian::Manager::*)(int, int) const"> func, xp2::Specialization<"int, int, int">) {
    /* XP2 assembly
    0x276fa10: push   rbp
    0x276fa11: push   r15
    0x276fa13: push   r14
    0x276fa15: push   r12
    0x276fa17: push   rbx
    0x276fa18: mov    r12,rdx
    0x276fa1b: mov    r14,rsi
    0x276fa1e: mov    r15,rdi
    0x276fa21: call   1f7ef00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x276fa26: mov    ebp,eax
    0x276fa28: mov    esi,0x1
    0x276fa2d: mov    edx,0x1
    0x276fa32: mov    rdi,r15
    0x276fa35: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276fa3a: mov    rbx,rax
    0x276fa3d: add    rbx,r12
    0x276fa40: test   r14b,0x1
    0x276fa44: je     276fa4e
    0x276fa46: mov    rax,QWORD PTR [rbx]
    0x276fa49: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x276fa4e: mov    rdi,r15
    0x276fa51: mov    esi,ebp
    0x276fa53: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x276fa58: mov    r12d,eax
    0x276fa5b: add    ebp,0x1
    0x276fa5e: mov    rdi,r15
    0x276fa61: mov    esi,ebp
    0x276fa63: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x276fa68: mov    rdi,rbx
    0x276fa6b: mov    esi,r12d
    0x276fa6e: mov    edx,eax
    0x276fa70: call   r14
    0x276fa73: mov    rdi,r15
    0x276fa76: mov    esi,eax
    0x276fa78: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x276fa7d: mov    eax,0x1
    0x276fa82: pop    rbx
    0x276fa83: pop    r12
    0x276fa85: pop    r14
    0x276fa87: pop    r15
    0x276fa89: pop    rbp
    0x276fa8a: ret
    */
    xp2::unimplemented(0x276fa10);
}

// XP2 pending 0x276fab0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BarbarianTribeTypes (GameCore::Cache::Barbarian::Manager::*)(int) const"> func, xp2::Specialization<"GameCore::BarbarianTribeTypes, int">) {
    /* XP2 assembly
    0x276fab0: push   rbp
    0x276fab1: push   r15
    0x276fab3: push   r14
    0x276fab5: push   r12
    0x276fab7: push   rbx
    0x276fab8: mov    r12,rdx
    0x276fabb: mov    rbx,rsi
    0x276fabe: mov    r14,rdi
    0x276fac1: call   1f7ef00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x276fac6: mov    r15d,eax
    0x276fac9: mov    esi,0x1
    0x276face: mov    edx,0x1
    0x276fad3: mov    rdi,r14
    0x276fad6: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276fadb: mov    rbp,rax
    0x276fade: add    rbp,r12
    0x276fae1: test   bl,0x1
    0x276fae4: je     276faef
    0x276fae6: mov    rax,QWORD PTR [rbp+0x0]
    0x276faea: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x276faef: mov    rdi,r14
    0x276faf2: mov    esi,r15d
    0x276faf5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x276fafa: mov    rdi,rbp
    0x276fafd: mov    esi,eax
    0x276faff: call   rbx
    0x276fb01: mov    rdi,r14
    0x276fb04: mov    esi,eax
    0x276fb06: call   1e72be0 <void GameCore::Lua::Args::pushValue<GameCore::BarbarianTribeTypes>(lua_State*, GameCore::BarbarianTribeTypes)@plt>
    0x276fb0b: mov    eax,0x1
    0x276fb10: pop    rbx
    0x276fb11: pop    r12
    0x276fb13: pop    r14
    0x276fb15: pop    r15
    0x276fb17: pop    rbp
    0x276fb18: ret
    */
    xp2::unimplemented(0x276fab0);
}

// XP2 pending 0x276fb30
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BarbarianNameTypes (GameCore::Cache::Barbarian::Manager::*)(int) const"> func, xp2::Specialization<"GameCore::BarbarianNameTypes, int">) {
    /* XP2 assembly
    0x276fb30: push   rbp
    0x276fb31: push   r15
    0x276fb33: push   r14
    0x276fb35: push   r12
    0x276fb37: push   rbx
    0x276fb38: mov    r12,rdx
    0x276fb3b: mov    rbx,rsi
    0x276fb3e: mov    r14,rdi
    0x276fb41: call   1f7ef00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x276fb46: mov    r15d,eax
    0x276fb49: mov    esi,0x1
    0x276fb4e: mov    edx,0x1
    0x276fb53: mov    rdi,r14
    0x276fb56: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276fb5b: mov    rbp,rax
    0x276fb5e: add    rbp,r12
    0x276fb61: test   bl,0x1
    0x276fb64: je     276fb6f
    0x276fb66: mov    rax,QWORD PTR [rbp+0x0]
    0x276fb6a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x276fb6f: mov    rdi,r14
    0x276fb72: mov    esi,r15d
    0x276fb75: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x276fb7a: mov    rdi,rbp
    0x276fb7d: mov    esi,eax
    0x276fb7f: call   rbx
    0x276fb81: mov    rdi,r14
    0x276fb84: mov    esi,eax
    0x276fb86: call   1e976f0 <void GameCore::Lua::Args::pushValue<GameCore::BarbarianNameTypes>(lua_State*, GameCore::BarbarianNameTypes)@plt>
    0x276fb8b: mov    eax,0x1
    0x276fb90: pop    rbx
    0x276fb91: pop    r12
    0x276fb93: pop    r14
    0x276fb95: pop    r15
    0x276fb97: pop    rbp
    0x276fb98: ret
    */
    xp2::unimplemented(0x276fb30);
}

// XP2 pending 0x276fbb0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Barbarian::Manager::*)(int) const"> func, xp2::Specialization<"int, int">) {
    /* XP2 assembly
    0x276fbb0: push   rbp
    0x276fbb1: push   r15
    0x276fbb3: push   r14
    0x276fbb5: push   r12
    0x276fbb7: push   rbx
    0x276fbb8: mov    r12,rdx
    0x276fbbb: mov    rbx,rsi
    0x276fbbe: mov    r14,rdi
    0x276fbc1: call   1f7ef00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x276fbc6: mov    r15d,eax
    0x276fbc9: mov    esi,0x1
    0x276fbce: mov    edx,0x1
    0x276fbd3: mov    rdi,r14
    0x276fbd6: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276fbdb: mov    rbp,rax
    0x276fbde: add    rbp,r12
    0x276fbe1: test   bl,0x1
    0x276fbe4: je     276fbef
    0x276fbe6: mov    rax,QWORD PTR [rbp+0x0]
    0x276fbea: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x276fbef: mov    rdi,r14
    0x276fbf2: mov    esi,r15d
    0x276fbf5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x276fbfa: mov    rdi,rbp
    0x276fbfd: mov    esi,eax
    0x276fbff: call   rbx
    0x276fc01: mov    rdi,r14
    0x276fc04: mov    esi,eax
    0x276fc06: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x276fc0b: mov    eax,0x1
    0x276fc10: pop    rbx
    0x276fc11: pop    r12
    0x276fc13: pop    r14
    0x276fc15: pop    r15
    0x276fc17: pop    rbp
    0x276fc18: ret
    */
    xp2::unimplemented(0x276fbb0);
}

// XP2 pending 0x276fc20
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Barbarian::Manager::*)(int, GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, int, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x276fc20: push   rbp
    0x276fc21: push   r15
    0x276fc23: push   r14
    0x276fc25: push   r12
    0x276fc27: push   rbx
    0x276fc28: mov    r12,rdx
    0x276fc2b: mov    r14,rsi
    0x276fc2e: mov    r15,rdi
    0x276fc31: call   1f7ef00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x276fc36: mov    ebp,eax
    0x276fc38: mov    esi,0x1
    0x276fc3d: mov    edx,0x1
    0x276fc42: mov    rdi,r15
    0x276fc45: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276fc4a: mov    rbx,rax
    0x276fc4d: add    rbx,r12
    0x276fc50: test   r14b,0x1
    0x276fc54: je     276fc5e
    0x276fc56: mov    rax,QWORD PTR [rbx]
    0x276fc59: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x276fc5e: mov    rdi,r15
    0x276fc61: mov    esi,ebp
    0x276fc63: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x276fc68: mov    r12d,eax
    0x276fc6b: add    ebp,0x1
    0x276fc6e: mov    rdi,r15
    0x276fc71: mov    esi,ebp
    0x276fc73: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x276fc78: mov    rdi,rbx
    0x276fc7b: mov    esi,r12d
    0x276fc7e: mov    edx,eax
    0x276fc80: call   r14
    0x276fc83: mov    rdi,r15
    0x276fc86: mov    esi,eax
    0x276fc88: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x276fc8d: mov    eax,0x1
    0x276fc92: pop    rbx
    0x276fc93: pop    r12
    0x276fc95: pop    r14
    0x276fc97: pop    r15
    0x276fc99: pop    rbp
    0x276fc9a: ret
    */
    xp2::unimplemented(0x276fc20);
}

// XP2 pending 0x276fca0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Barbarian::Manager::*)(int) const"> func, xp2::Specialization<"GameCore::PlayerTypes, int">) {
    /* XP2 assembly
    0x276fca0: push   rbp
    0x276fca1: push   r15
    0x276fca3: push   r14
    0x276fca5: push   r12
    0x276fca7: push   rbx
    0x276fca8: mov    r12,rdx
    0x276fcab: mov    rbx,rsi
    0x276fcae: mov    r14,rdi
    0x276fcb1: call   1f7ef00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x276fcb6: mov    r15d,eax
    0x276fcb9: mov    esi,0x1
    0x276fcbe: mov    edx,0x1
    0x276fcc3: mov    rdi,r14
    0x276fcc6: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276fccb: mov    rbp,rax
    0x276fcce: add    rbp,r12
    0x276fcd1: test   bl,0x1
    0x276fcd4: je     276fcdf
    0x276fcd6: mov    rax,QWORD PTR [rbp+0x0]
    0x276fcda: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x276fcdf: mov    rdi,r14
    0x276fce2: mov    esi,r15d
    0x276fce5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x276fcea: mov    rdi,rbp
    0x276fced: mov    esi,eax
    0x276fcef: call   rbx
    0x276fcf1: mov    rdi,r14
    0x276fcf4: mov    esi,eax
    0x276fcf6: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x276fcfb: mov    eax,0x1
    0x276fd00: pop    rbx
    0x276fd01: pop    r12
    0x276fd03: pop    r14
    0x276fd05: pop    r15
    0x276fd07: pop    rbp
    0x276fd08: ret
    */
    xp2::unimplemented(0x276fca0);
}

// XP2 pending 0x276fd20
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Barbarian::Manager::*)(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, int, GameCore::PlayerTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x276fd20: push   rbp
    0x276fd21: push   r15
    0x276fd23: push   r14
    0x276fd25: push   r13
    0x276fd27: push   r12
    0x276fd29: push   rbx
    0x276fd2a: push   rax
    0x276fd2b: mov    r13,rdx
    0x276fd2e: mov    r14,rsi
    0x276fd31: mov    r15,rdi
    0x276fd34: call   1f7ef00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x276fd39: mov    ebx,eax
    0x276fd3b: mov    esi,0x1
    0x276fd40: mov    edx,0x1
    0x276fd45: mov    rdi,r15
    0x276fd48: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276fd4d: mov    r12,rax
    0x276fd50: add    r12,r13
    0x276fd53: test   r14b,0x1
    0x276fd57: je     276fd62
    0x276fd59: mov    rax,QWORD PTR [r12]
    0x276fd5d: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x276fd62: mov    rdi,r15
    0x276fd65: mov    esi,ebx
    0x276fd67: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x276fd6c: mov    r13d,eax
    0x276fd6f: lea    esi,[rbx+0x1]
    0x276fd72: mov    rdi,r15
    0x276fd75: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x276fd7a: mov    ebp,eax
    0x276fd7c: add    ebx,0x2
    0x276fd7f: mov    rdi,r15
    0x276fd82: mov    esi,ebx
    0x276fd84: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x276fd89: mov    rdi,r12
    0x276fd8c: mov    esi,r13d
    0x276fd8f: mov    edx,ebp
    0x276fd91: mov    ecx,eax
    0x276fd93: call   r14
    0x276fd96: mov    rdi,r15
    0x276fd99: mov    esi,eax
    0x276fd9b: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x276fda0: mov    eax,0x1
    0x276fda5: add    rsp,0x8
    0x276fda9: pop    rbx
    0x276fdaa: pop    r12
    0x276fdac: pop    r13
    0x276fdae: pop    r14
    0x276fdb0: pop    r15
    0x276fdb2: pop    rbp
    0x276fdb3: ret
    */
    xp2::unimplemented(0x276fd20);
}

// XP2 pending 0x276fdc0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Barbarian::Manager::*)(GameCore::UnitTypes) const"> func, xp2::Specialization<"bool, GameCore::UnitTypes">) {
    /* XP2 assembly
    0x276fdc0: push   rbp
    0x276fdc1: push   r15
    0x276fdc3: push   r14
    0x276fdc5: push   r12
    0x276fdc7: push   rbx
    0x276fdc8: mov    r12,rdx
    0x276fdcb: mov    rbx,rsi
    0x276fdce: mov    r14,rdi
    0x276fdd1: call   1f7ef00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetStartingArgIndex()@plt>
    0x276fdd6: mov    r15d,eax
    0x276fdd9: mov    esi,0x1
    0x276fdde: mov    edx,0x1
    0x276fde3: mov    rdi,r14
    0x276fde6: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276fdeb: mov    rbp,rax
    0x276fdee: add    rbp,r12
    0x276fdf1: test   bl,0x1
    0x276fdf4: je     276fdff
    0x276fdf6: mov    rax,QWORD PTR [rbp+0x0]
    0x276fdfa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x276fdff: mov    rdi,r14
    0x276fe02: mov    esi,r15d
    0x276fe05: call   1f4b720 <GameCore::UnitTypes GameCore::Lua::Args::toValue<GameCore::UnitTypes>(lua_State*, int)@plt>
    0x276fe0a: mov    rdi,rbp
    0x276fe0d: mov    esi,eax
    0x276fe0f: call   rbx
    0x276fe11: movzx  esi,al
    0x276fe14: mov    rdi,r14
    0x276fe17: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x276fe1c: mov    eax,0x1
    0x276fe21: pop    rbx
    0x276fe22: pop    r12
    0x276fe24: pop    r14
    0x276fe26: pop    r15
    0x276fe28: pop    rbp
    0x276fe29: ret
    */
    xp2::unimplemented(0x276fdc0);
}

// XP2 pending 0x2773970
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Instance::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2773970: push   r15
    0x2773972: push   r14
    0x2773974: push   rbx
    0x2773975: mov    r15,rdx
    0x2773978: mov    rbx,rsi
    0x277397b: mov    r14,rdi
    0x277397e: mov    esi,0x1
    0x2773983: mov    edx,0x1
    0x2773988: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x277398d: add    rax,r15
    0x2773990: test   bl,0x1
    0x2773993: je     277399d
    0x2773995: mov    rcx,QWORD PTR [rax]
    0x2773998: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277399d: mov    rdi,rax
    0x27739a0: call   rbx
    0x27739a2: mov    rdi,r14
    0x27739a5: mov    esi,eax
    0x27739a7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27739ac: mov    eax,0x1
    0x27739b1: pop    rbx
    0x27739b2: pop    r14
    0x27739b4: pop    r15
    0x27739b6: ret
    */
    xp2::unimplemented(0x2773970);
}

// XP2 pending 0x27739e0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Cache::City::Instance::*)() const"> func, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x27739e0: push   r15
    0x27739e2: push   r14
    0x27739e4: push   rbx
    0x27739e5: mov    r15,rdx
    0x27739e8: mov    rbx,rsi
    0x27739eb: mov    r14,rdi
    0x27739ee: mov    esi,0x1
    0x27739f3: mov    edx,0x1
    0x27739f8: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27739fd: add    rax,r15
    0x2773a00: test   bl,0x1
    0x2773a03: je     2773a0d
    0x2773a05: mov    rcx,QWORD PTR [rax]
    0x2773a08: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2773a0d: mov    rdi,rax
    0x2773a10: call   rbx
    0x2773a12: mov    rdi,r14
    0x2773a15: mov    esi,eax
    0x2773a17: call   1f72420 <void GameCore::Lua::Args::pushValue<unsigned int>(lua_State*, unsigned int)@plt>
    0x2773a1c: mov    eax,0x1
    0x2773a21: pop    rbx
    0x2773a22: pop    r14
    0x2773a24: pop    r15
    0x2773a26: ret
    */
    xp2::unimplemented(0x27739e0);
}

// XP2 pending 0x2773a50
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::City::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2773a50: push   r15
    0x2773a52: push   r14
    0x2773a54: push   rbx
    0x2773a55: mov    r15,rdx
    0x2773a58: mov    rbx,rsi
    0x2773a5b: mov    r14,rdi
    0x2773a5e: mov    esi,0x1
    0x2773a63: mov    edx,0x1
    0x2773a68: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2773a6d: add    rax,r15
    0x2773a70: test   bl,0x1
    0x2773a73: je     2773a7d
    0x2773a75: mov    rcx,QWORD PTR [rax]
    0x2773a78: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2773a7d: mov    rdi,rax
    0x2773a80: call   rbx
    0x2773a82: mov    rdi,r14
    0x2773a85: mov    esi,eax
    0x2773a87: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x2773a8c: mov    eax,0x1
    0x2773a91: pop    rbx
    0x2773a92: pop    r14
    0x2773a94: pop    r15
    0x2773a96: ret
    */
    xp2::unimplemented(0x2773a50);
}

// XP2 pending 0x2773ad0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Instance::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2773ad0: push   r15
    0x2773ad2: push   r14
    0x2773ad4: push   rbx
    0x2773ad5: mov    r15,rdx
    0x2773ad8: mov    rbx,rsi
    0x2773adb: mov    r14,rdi
    0x2773ade: mov    esi,0x1
    0x2773ae3: mov    edx,0x1
    0x2773ae8: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2773aed: add    rax,r15
    0x2773af0: test   bl,0x1
    0x2773af3: je     2773afd
    0x2773af5: mov    rcx,QWORD PTR [rax]
    0x2773af8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2773afd: mov    rdi,rax
    0x2773b00: call   rbx
    0x2773b02: movzx  esi,al
    0x2773b05: mov    rdi,r14
    0x2773b08: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2773b0d: mov    eax,0x1
    0x2773b12: pop    rbx
    0x2773b13: pop    r14
    0x2773b15: pop    r15
    0x2773b17: ret
    */
    xp2::unimplemented(0x2773ad0);
}

// XP2 pending 0x2776220
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"bool, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2776220: push   rbp
    0x2776221: push   r15
    0x2776223: push   r14
    0x2776225: push   r12
    0x2776227: push   rbx
    0x2776228: mov    r12,rdx
    0x277622b: mov    rbx,rsi
    0x277622e: mov    r14,rdi
    0x2776231: call   1fb4f30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetStartingArgIndex()@plt>
    0x2776236: mov    r15d,eax
    0x2776239: mov    esi,0x1
    0x277623e: mov    edx,0x1
    0x2776243: mov    rdi,r14
    0x2776246: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x277624b: mov    rbp,rax
    0x277624e: add    rbp,r12
    0x2776251: test   bl,0x1
    0x2776254: je     277625f
    0x2776256: mov    rax,QWORD PTR [rbp+0x0]
    0x277625a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x277625f: mov    rdi,r14
    0x2776262: mov    esi,r15d
    0x2776265: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x277626a: mov    rdi,rbp
    0x277626d: mov    esi,eax
    0x277626f: call   rbx
    0x2776271: movzx  esi,al
    0x2776274: mov    rdi,r14
    0x2776277: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x277627c: mov    eax,0x1
    0x2776281: pop    rbx
    0x2776282: pop    r12
    0x2776284: pop    r14
    0x2776286: pop    r15
    0x2776288: pop    rbp
    0x2776289: ret
    */
    xp2::unimplemented(0x2776220);
}

// XP2 pending 0x27762b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x27762b0: push   rbp
    0x27762b1: push   r15
    0x27762b3: push   r14
    0x27762b5: push   r12
    0x27762b7: push   rbx
    0x27762b8: mov    r12,rdx
    0x27762bb: mov    rbx,rsi
    0x27762be: mov    r14,rdi
    0x27762c1: call   1fb4f30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetStartingArgIndex()@plt>
    0x27762c6: mov    r15d,eax
    0x27762c9: mov    esi,0x1
    0x27762ce: mov    edx,0x1
    0x27762d3: mov    rdi,r14
    0x27762d6: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x27762db: mov    rbp,rax
    0x27762de: add    rbp,r12
    0x27762e1: test   bl,0x1
    0x27762e4: je     27762ef
    0x27762e6: mov    rax,QWORD PTR [rbp+0x0]
    0x27762ea: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27762ef: mov    rdi,r14
    0x27762f2: mov    esi,r15d
    0x27762f5: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x27762fa: mov    rdi,rbp
    0x27762fd: mov    esi,eax
    0x27762ff: call   rbx
    0x2776301: mov    rdi,r14
    0x2776304: mov    esi,eax
    0x2776306: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x277630b: mov    eax,0x1
    0x2776310: pop    rbx
    0x2776311: pop    r12
    0x2776313: pop    r14
    0x2776315: pop    r15
    0x2776317: pop    rbp
    0x2776318: ret
    */
    xp2::unimplemented(0x27762b0);
}

// XP2 pending 0x2776320
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatWorkListIndex (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes, int) const"> func, xp2::Specialization<"GameCore::GreatWorkListIndex, GameCore::BuildingTypes, int">) {
    /* XP2 assembly
    0x2776320: push   rbp
    0x2776321: push   r15
    0x2776323: push   r14
    0x2776325: push   r12
    0x2776327: push   rbx
    0x2776328: mov    r12,rdx
    0x277632b: mov    r14,rsi
    0x277632e: mov    r15,rdi
    0x2776331: call   1fb4f30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetStartingArgIndex()@plt>
    0x2776336: mov    ebp,eax
    0x2776338: mov    esi,0x1
    0x277633d: mov    edx,0x1
    0x2776342: mov    rdi,r15
    0x2776345: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x277634a: mov    rbx,rax
    0x277634d: add    rbx,r12
    0x2776350: test   r14b,0x1
    0x2776354: je     277635e
    0x2776356: mov    rax,QWORD PTR [rbx]
    0x2776359: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x277635e: mov    rdi,r15
    0x2776361: mov    esi,ebp
    0x2776363: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x2776368: mov    r12d,eax
    0x277636b: add    ebp,0x1
    0x277636e: mov    rdi,r15
    0x2776371: mov    esi,ebp
    0x2776373: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2776378: mov    rdi,rbx
    0x277637b: mov    esi,r12d
    0x277637e: mov    edx,eax
    0x2776380: call   r14
    0x2776383: mov    rdi,r15
    0x2776386: mov    esi,eax
    0x2776388: call   1f02a00 <void GameCore::Lua::Args::pushValue<GameCore::GreatWorkListIndex>(lua_State*, GameCore::GreatWorkListIndex)@plt>
    0x277638d: mov    eax,0x1
    0x2776392: pop    rbx
    0x2776393: pop    r12
    0x2776395: pop    r14
    0x2776397: pop    r15
    0x2776399: pop    rbp
    0x277639a: ret
    */
    xp2::unimplemented(0x2776320);
}

// XP2 pending 0x27763b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatWorkSlotTypes (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes, int) const"> func, xp2::Specialization<"GameCore::GreatWorkSlotTypes, GameCore::BuildingTypes, int">) {
    /* XP2 assembly
    0x27763b0: push   rbp
    0x27763b1: push   r15
    0x27763b3: push   r14
    0x27763b5: push   r12
    0x27763b7: push   rbx
    0x27763b8: mov    r12,rdx
    0x27763bb: mov    r14,rsi
    0x27763be: mov    r15,rdi
    0x27763c1: call   1fb4f30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetStartingArgIndex()@plt>
    0x27763c6: mov    ebp,eax
    0x27763c8: mov    esi,0x1
    0x27763cd: mov    edx,0x1
    0x27763d2: mov    rdi,r15
    0x27763d5: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x27763da: mov    rbx,rax
    0x27763dd: add    rbx,r12
    0x27763e0: test   r14b,0x1
    0x27763e4: je     27763ee
    0x27763e6: mov    rax,QWORD PTR [rbx]
    0x27763e9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27763ee: mov    rdi,r15
    0x27763f1: mov    esi,ebp
    0x27763f3: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x27763f8: mov    r12d,eax
    0x27763fb: add    ebp,0x1
    0x27763fe: mov    rdi,r15
    0x2776401: mov    esi,ebp
    0x2776403: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2776408: mov    rdi,rbx
    0x277640b: mov    esi,r12d
    0x277640e: mov    edx,eax
    0x2776410: call   r14
    0x2776413: mov    rdi,r15
    0x2776416: mov    esi,eax
    0x2776418: call   1eb5590 <void GameCore::Lua::Args::pushValue<GameCore::GreatWorkSlotTypes>(lua_State*, GameCore::GreatWorkSlotTypes)@plt>
    0x277641d: mov    eax,0x1
    0x2776422: pop    rbx
    0x2776423: pop    r12
    0x2776425: pop    r14
    0x2776427: pop    r15
    0x2776429: pop    rbp
    0x277642a: ret
    */
    xp2::unimplemented(0x27763b0);
}

// XP2 pending 0x2776440
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatWorkTypes (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const"> func, xp2::Specialization<"GameCore::GreatWorkTypes, GameCore::GreatWorkListIndex">) {
    /* XP2 assembly
    0x2776440: push   rbp
    0x2776441: push   r15
    0x2776443: push   r14
    0x2776445: push   r12
    0x2776447: push   rbx
    0x2776448: mov    r12,rdx
    0x277644b: mov    rbx,rsi
    0x277644e: mov    r14,rdi
    0x2776451: call   1fb4f30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetStartingArgIndex()@plt>
    0x2776456: mov    r15d,eax
    0x2776459: mov    esi,0x1
    0x277645e: mov    edx,0x1
    0x2776463: mov    rdi,r14
    0x2776466: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x277646b: mov    rbp,rax
    0x277646e: add    rbp,r12
    0x2776471: test   bl,0x1
    0x2776474: je     277647f
    0x2776476: mov    rax,QWORD PTR [rbp+0x0]
    0x277647a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x277647f: mov    rdi,r14
    0x2776482: mov    esi,r15d
    0x2776485: call   1e5cb70 <GameCore::GreatWorkListIndex GameCore::Lua::Args::toValue<GameCore::GreatWorkListIndex>(lua_State*, int)@plt>
    0x277648a: mov    rdi,rbp
    0x277648d: mov    esi,eax
    0x277648f: call   rbx
    0x2776491: mov    rdi,r14
    0x2776494: mov    esi,eax
    0x2776496: call   1f4e4d0 <void GameCore::Lua::Args::pushValue<GameCore::GreatWorkTypes>(lua_State*, GameCore::GreatWorkTypes)@plt>
    0x277649b: mov    eax,0x1
    0x27764a0: pop    rbx
    0x27764a1: pop    r12
    0x27764a3: pop    r14
    0x27764a5: pop    r15
    0x27764a7: pop    rbp
    0x27764a8: ret
    */
    xp2::unimplemented(0x2776440);
}

// XP2 pending 0x27764d0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::GreatWorkListIndex">) {
    /* XP2 assembly
    0x27764d0: push   rbp
    0x27764d1: push   r15
    0x27764d3: push   r14
    0x27764d5: push   r12
    0x27764d7: push   rbx
    0x27764d8: mov    r12,rdx
    0x27764db: mov    rbx,rsi
    0x27764de: mov    r14,rdi
    0x27764e1: call   1fb4f30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetStartingArgIndex()@plt>
    0x27764e6: mov    r15d,eax
    0x27764e9: mov    esi,0x1
    0x27764ee: mov    edx,0x1
    0x27764f3: mov    rdi,r14
    0x27764f6: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x27764fb: mov    rbp,rax
    0x27764fe: add    rbp,r12
    0x2776501: test   bl,0x1
    0x2776504: je     277650f
    0x2776506: mov    rax,QWORD PTR [rbp+0x0]
    0x277650a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x277650f: mov    rdi,r14
    0x2776512: mov    esi,r15d
    0x2776515: call   1e5cb70 <GameCore::GreatWorkListIndex GameCore::Lua::Args::toValue<GameCore::GreatWorkListIndex>(lua_State*, int)@plt>
    0x277651a: mov    rdi,rbp
    0x277651d: mov    esi,eax
    0x277651f: call   rbx
    0x2776521: mov    rdi,r14
    0x2776524: mov    esi,eax
    0x2776526: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x277652b: mov    eax,0x1
    0x2776530: pop    rbx
    0x2776531: pop    r12
    0x2776533: pop    r14
    0x2776535: pop    r15
    0x2776537: pop    rbp
    0x2776538: ret
    */
    xp2::unimplemented(0x27764d0);
}

// XP2 pending 0x2776540
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const"> func, xp2::Specialization<"int, GameCore::GreatWorkListIndex">) {
    /* XP2 assembly
    0x2776540: push   rbp
    0x2776541: push   r15
    0x2776543: push   r14
    0x2776545: push   r12
    0x2776547: push   rbx
    0x2776548: mov    r12,rdx
    0x277654b: mov    rbx,rsi
    0x277654e: mov    r14,rdi
    0x2776551: call   1fb4f30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetStartingArgIndex()@plt>
    0x2776556: mov    r15d,eax
    0x2776559: mov    esi,0x1
    0x277655e: mov    edx,0x1
    0x2776563: mov    rdi,r14
    0x2776566: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x277656b: mov    rbp,rax
    0x277656e: add    rbp,r12
    0x2776571: test   bl,0x1
    0x2776574: je     277657f
    0x2776576: mov    rax,QWORD PTR [rbp+0x0]
    0x277657a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x277657f: mov    rdi,r14
    0x2776582: mov    esi,r15d
    0x2776585: call   1e5cb70 <GameCore::GreatWorkListIndex GameCore::Lua::Args::toValue<GameCore::GreatWorkListIndex>(lua_State*, int)@plt>
    0x277658a: mov    rdi,rbp
    0x277658d: mov    esi,eax
    0x277658f: call   rbx
    0x2776591: mov    rdi,r14
    0x2776594: mov    esi,eax
    0x2776596: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x277659b: mov    eax,0x1
    0x27765a0: pop    rbx
    0x27765a1: pop    r12
    0x27765a3: pop    r14
    0x27765a5: pop    r15
    0x27765a7: pop    rbp
    0x27765a8: ret
    */
    xp2::unimplemented(0x2776540);
}

// XP2 pending 0x27765b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const"> func, xp2::Specialization<"const char *, GameCore::GreatWorkListIndex">) {
    /* XP2 assembly
    0x27765b0: push   rbp
    0x27765b1: push   r15
    0x27765b3: push   r14
    0x27765b5: push   r12
    0x27765b7: push   rbx
    0x27765b8: mov    r12,rdx
    0x27765bb: mov    rbx,rsi
    0x27765be: mov    r14,rdi
    0x27765c1: call   1fb4f30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetStartingArgIndex()@plt>
    0x27765c6: mov    r15d,eax
    0x27765c9: mov    esi,0x1
    0x27765ce: mov    edx,0x1
    0x27765d3: mov    rdi,r14
    0x27765d6: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x27765db: mov    rbp,rax
    0x27765de: add    rbp,r12
    0x27765e1: test   bl,0x1
    0x27765e4: je     27765ef
    0x27765e6: mov    rax,QWORD PTR [rbp+0x0]
    0x27765ea: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27765ef: mov    rdi,r14
    0x27765f2: mov    esi,r15d
    0x27765f5: call   1e5cb70 <GameCore::GreatWorkListIndex GameCore::Lua::Args::toValue<GameCore::GreatWorkListIndex>(lua_State*, int)@plt>
    0x27765fa: mov    rdi,rbp
    0x27765fd: mov    esi,eax
    0x27765ff: call   rbx
    0x2776601: mov    rdi,r14
    0x2776604: mov    rsi,rax
    0x2776607: call   1f02ae0 <void GameCore::Lua::Args::pushValue<char const*>(lua_State*, char const*)@plt>
    0x277660c: mov    eax,0x1
    0x2776611: pop    rbx
    0x2776612: pop    r12
    0x2776614: pop    r14
    0x2776616: pop    r15
    0x2776618: pop    rbp
    0x2776619: ret
    */
    xp2::unimplemented(0x27765b0);
}

// XP2 pending 0x2776620
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Buildings::*)(GameCore::YieldTypes, GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::YieldTypes, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2776620: push   rbp
    0x2776621: push   r15
    0x2776623: push   r14
    0x2776625: push   r12
    0x2776627: push   rbx
    0x2776628: mov    r12,rdx
    0x277662b: mov    r14,rsi
    0x277662e: mov    r15,rdi
    0x2776631: call   1fb4f30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetStartingArgIndex()@plt>
    0x2776636: mov    ebp,eax
    0x2776638: mov    esi,0x1
    0x277663d: mov    edx,0x1
    0x2776642: mov    rdi,r15
    0x2776645: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x277664a: mov    rbx,rax
    0x277664d: add    rbx,r12
    0x2776650: test   r14b,0x1
    0x2776654: je     277665e
    0x2776656: mov    rax,QWORD PTR [rbx]
    0x2776659: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x277665e: mov    rdi,r15
    0x2776661: mov    esi,ebp
    0x2776663: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x2776668: mov    r12d,eax
    0x277666b: add    ebp,0x1
    0x277666e: mov    rdi,r15
    0x2776671: mov    esi,ebp
    0x2776673: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x2776678: mov    rdi,rbx
    0x277667b: mov    esi,r12d
    0x277667e: mov    edx,eax
    0x2776680: call   r14
    0x2776683: mov    rdi,r15
    0x2776686: mov    esi,eax
    0x2776688: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x277668d: mov    eax,0x1
    0x2776692: pop    rbx
    0x2776693: pop    r12
    0x2776695: pop    r14
    0x2776697: pop    r15
    0x2776699: pop    rbp
    0x277669a: ret
    */
    xp2::unimplemented(0x2776620);
}

// XP2 pending 0x27766b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Buildings::*)(bool, GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, bool, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x27766b0: push   rbp
    0x27766b1: push   r15
    0x27766b3: push   r14
    0x27766b5: push   r12
    0x27766b7: push   rbx
    0x27766b8: mov    r12,rdx
    0x27766bb: mov    r14,rsi
    0x27766be: mov    r15,rdi
    0x27766c1: call   1fb4f30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetStartingArgIndex()@plt>
    0x27766c6: mov    ebp,eax
    0x27766c8: mov    esi,0x1
    0x27766cd: mov    edx,0x1
    0x27766d2: mov    rdi,r15
    0x27766d5: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x27766da: mov    rbx,rax
    0x27766dd: add    rbx,r12
    0x27766e0: test   r14b,0x1
    0x27766e4: je     27766ee
    0x27766e6: mov    rax,QWORD PTR [rbx]
    0x27766e9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27766ee: mov    rdi,r15
    0x27766f1: mov    esi,ebp
    0x27766f3: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x27766f8: mov    r12d,eax
    0x27766fb: add    ebp,0x1
    0x27766fe: mov    rdi,r15
    0x2776701: mov    esi,ebp
    0x2776703: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x2776708: movzx  esi,r12b
    0x277670c: mov    rdi,rbx
    0x277670f: mov    edx,eax
    0x2776711: call   r14
    0x2776714: mov    rdi,r15
    0x2776717: mov    esi,eax
    0x2776719: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x277671e: mov    eax,0x1
    0x2776723: pop    rbx
    0x2776724: pop    r12
    0x2776726: pop    r14
    0x2776728: pop    r15
    0x277672a: pop    rbp
    0x277672b: ret
    */
    xp2::unimplemented(0x27766b0);
}

// XP2 pending 0x2776a10
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Citizens::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"bool, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2776a10: push   rbp
    0x2776a11: push   r15
    0x2776a13: push   r14
    0x2776a15: push   r12
    0x2776a17: push   rbx
    0x2776a18: mov    r12,rdx
    0x2776a1b: mov    rbx,rsi
    0x2776a1e: mov    r14,rdi
    0x2776a21: call   1e81d50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::GetStartingArgIndex()@plt>
    0x2776a26: mov    r15d,eax
    0x2776a29: mov    esi,0x1
    0x2776a2e: mov    edx,0x1
    0x2776a33: mov    rdi,r14
    0x2776a36: call   1f33e60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::GetInstance(lua_State*, int, bool)@plt>
    0x2776a3b: mov    rbp,rax
    0x2776a3e: add    rbp,r12
    0x2776a41: test   bl,0x1
    0x2776a44: je     2776a4f
    0x2776a46: mov    rax,QWORD PTR [rbp+0x0]
    0x2776a4a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2776a4f: mov    rdi,r14
    0x2776a52: mov    esi,r15d
    0x2776a55: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x2776a5a: mov    rdi,rbp
    0x2776a5d: mov    esi,eax
    0x2776a5f: call   rbx
    0x2776a61: movzx  esi,al
    0x2776a64: mov    rdi,r14
    0x2776a67: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2776a6c: mov    eax,0x1
    0x2776a71: pop    rbx
    0x2776a72: pop    r12
    0x2776a74: pop    r14
    0x2776a76: pop    r15
    0x2776a78: pop    rbp
    0x2776a79: ret
    */
    xp2::unimplemented(0x2776a10);
}

// XP2 pending 0x2779890
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x2779890: push   r15
    0x2779892: push   r14
    0x2779894: push   rbx
    0x2779895: sub    rsp,0x10
    0x2779899: mov    r15,rdx
    0x277989c: mov    rbx,rsi
    0x277989f: mov    r14,rdi
    0x27798a2: mov    esi,0x1
    0x27798a7: mov    edx,0x1
    0x27798ac: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x27798b1: add    rax,r15
    0x27798b4: test   bl,0x1
    0x27798b7: je     27798c1
    0x27798b9: mov    rcx,QWORD PTR [rax]
    0x27798bc: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27798c1: lea    r15,[rsp+0x8]
    0x27798c6: mov    rdi,r15
    0x27798c9: mov    rsi,rax
    0x27798cc: call   rbx
    0x27798ce: mov    rdi,r14
    0x27798d1: mov    rsi,r15
    0x27798d4: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27798d9: mov    eax,0x1
    0x27798de: add    rsp,0x10
    0x27798e2: pop    rbx
    0x27798e3: pop    r14
    0x27798e5: pop    r15
    0x27798e7: ret
    */
    xp2::unimplemented(0x2779890);
}

// XP2 pending 0x2779950
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2779950: push   r15
    0x2779952: push   r14
    0x2779954: push   rbx
    0x2779955: mov    r15,rdx
    0x2779958: mov    rbx,rsi
    0x277995b: mov    r14,rdi
    0x277995e: mov    esi,0x1
    0x2779963: mov    edx,0x1
    0x2779968: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x277996d: add    rax,r15
    0x2779970: test   bl,0x1
    0x2779973: je     277997d
    0x2779975: mov    rcx,QWORD PTR [rax]
    0x2779978: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277997d: mov    rdi,rax
    0x2779980: call   rbx
    0x2779982: mov    rdi,r14
    0x2779985: mov    esi,eax
    0x2779987: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x277998c: mov    eax,0x1
    0x2779991: pop    rbx
    0x2779992: pop    r14
    0x2779994: pop    r15
    0x2779996: ret
    */
    xp2::unimplemented(0x2779950);
}

// XP2 pending 0x27799b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"GameCore::IdentityConversionOutcome (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"const GameCore::IdentityConversionOutcome">) {
    /* XP2 assembly
    0x27799b0: push   r15
    0x27799b2: push   r14
    0x27799b4: push   rbx
    0x27799b5: mov    r15,rdx
    0x27799b8: mov    rbx,rsi
    0x27799bb: mov    r14,rdi
    0x27799be: mov    esi,0x1
    0x27799c3: mov    edx,0x1
    0x27799c8: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x27799cd: add    rax,r15
    0x27799d0: test   bl,0x1
    0x27799d3: je     27799dd
    0x27799d5: mov    rcx,QWORD PTR [rax]
    0x27799d8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27799dd: mov    rdi,rax
    0x27799e0: call   rbx
    0x27799e2: mov    rdi,r14
    0x27799e5: mov    esi,eax
    0x27799e7: call   1dfe9c0 <void GameCore::Lua::Args::pushValue<GameCore::IdentityConversionOutcome const>(lua_State*, GameCore::IdentityConversionOutcome const)@plt>
    0x27799ec: mov    eax,0x1
    0x27799f1: pop    rbx
    0x27799f2: pop    r14
    0x27799f4: pop    r15
    0x27799f6: ret
    */
    xp2::unimplemented(0x27799b0);
}

// XP2 pending 0x2779a10
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"int (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"const int">) {
    /* XP2 assembly
    0x2779a10: push   r15
    0x2779a12: push   r14
    0x2779a14: push   rbx
    0x2779a15: mov    r15,rdx
    0x2779a18: mov    rbx,rsi
    0x2779a1b: mov    r14,rdi
    0x2779a1e: mov    esi,0x1
    0x2779a23: mov    edx,0x1
    0x2779a28: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x2779a2d: add    rax,r15
    0x2779a30: test   bl,0x1
    0x2779a33: je     2779a3d
    0x2779a35: mov    rcx,QWORD PTR [rax]
    0x2779a38: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2779a3d: mov    rdi,rax
    0x2779a40: call   rbx
    0x2779a42: mov    rdi,r14
    0x2779a45: mov    esi,eax
    0x2779a47: call   1ea7470 <void GameCore::Lua::Args::pushValue<int const>(lua_State*, int const)@plt>
    0x2779a4c: mov    eax,0x1
    0x2779a51: pop    rbx
    0x2779a52: pop    r14
    0x2779a54: pop    r15
    0x2779a56: ret
    */
    xp2::unimplemented(0x2779a10);
}

// XP2 pending 0x2779a80
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2779a80: push   r15
    0x2779a82: push   r14
    0x2779a84: push   rbx
    0x2779a85: mov    r15,rdx
    0x2779a88: mov    rbx,rsi
    0x2779a8b: mov    r14,rdi
    0x2779a8e: mov    esi,0x1
    0x2779a93: mov    edx,0x1
    0x2779a98: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x2779a9d: add    rax,r15
    0x2779aa0: test   bl,0x1
    0x2779aa3: je     2779aad
    0x2779aa5: mov    rcx,QWORD PTR [rax]
    0x2779aa8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2779aad: mov    rdi,rax
    0x2779ab0: call   rbx
    0x2779ab2: movzx  esi,al
    0x2779ab5: mov    rdi,r14
    0x2779ab8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2779abd: mov    eax,0x1
    0x2779ac2: pop    rbx
    0x2779ac3: pop    r14
    0x2779ac5: pop    r15
    0x2779ac7: ret
    */
    xp2::unimplemented(0x2779a80);
}

// XP2 pending 0x2779ad0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::LoyaltyLevels (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"GameCore::LoyaltyLevels">) {
    /* XP2 assembly
    0x2779ad0: push   r15
    0x2779ad2: push   r14
    0x2779ad4: push   rbx
    0x2779ad5: mov    r15,rdx
    0x2779ad8: mov    rbx,rsi
    0x2779adb: mov    r14,rdi
    0x2779ade: mov    esi,0x1
    0x2779ae3: mov    edx,0x1
    0x2779ae8: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x2779aed: add    rax,r15
    0x2779af0: test   bl,0x1
    0x2779af3: je     2779afd
    0x2779af5: mov    rcx,QWORD PTR [rax]
    0x2779af8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2779afd: mov    rdi,rax
    0x2779b00: call   rbx
    0x2779b02: mov    rdi,r14
    0x2779b05: mov    esi,eax
    0x2779b07: call   1e2b450 <void GameCore::Lua::Args::pushValue<GameCore::LoyaltyLevels>(lua_State*, GameCore::LoyaltyLevels)@plt>
    0x2779b0c: mov    eax,0x1
    0x2779b11: pop    rbx
    0x2779b12: pop    r14
    0x2779b14: pop    r15
    0x2779b16: ret
    */
    xp2::unimplemented(0x2779ad0);
}

// XP2 pending 0x2779fc0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Culture::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2779fc0: push   r15
    0x2779fc2: push   r14
    0x2779fc4: push   rbx
    0x2779fc5: mov    r15,rdx
    0x2779fc8: mov    rbx,rsi
    0x2779fcb: mov    r14,rdi
    0x2779fce: mov    esi,0x1
    0x2779fd3: mov    edx,0x1
    0x2779fd8: call   1ef81b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2779fdd: add    rax,r15
    0x2779fe0: test   bl,0x1
    0x2779fe3: je     2779fed
    0x2779fe5: mov    rcx,QWORD PTR [rax]
    0x2779fe8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2779fed: mov    rdi,rax
    0x2779ff0: call   rbx
    0x2779ff2: mov    rdi,r14
    0x2779ff5: mov    esi,eax
    0x2779ff7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2779ffc: mov    eax,0x1
    0x277a001: pop    rbx
    0x277a002: pop    r14
    0x277a004: pop    r15
    0x277a006: ret
    */
    xp2::unimplemented(0x2779fc0);
}

// XP2 pending 0x277a010
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::Culture::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x277a010: push   r15
    0x277a012: push   r14
    0x277a014: push   rbx
    0x277a015: sub    rsp,0x10
    0x277a019: mov    r15,rdx
    0x277a01c: mov    rbx,rsi
    0x277a01f: mov    r14,rdi
    0x277a022: mov    esi,0x1
    0x277a027: mov    edx,0x1
    0x277a02c: call   1ef81b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x277a031: add    rax,r15
    0x277a034: test   bl,0x1
    0x277a037: je     277a041
    0x277a039: mov    rcx,QWORD PTR [rax]
    0x277a03c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277a041: lea    r15,[rsp+0x8]
    0x277a046: mov    rdi,r15
    0x277a049: mov    rsi,rax
    0x277a04c: call   rbx
    0x277a04e: mov    rdi,r14
    0x277a051: mov    rsi,r15
    0x277a054: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x277a059: mov    eax,0x1
    0x277a05e: add    rsp,0x10
    0x277a062: pop    rbx
    0x277a063: pop    r14
    0x277a065: pop    r15
    0x277a067: ret
    */
    xp2::unimplemented(0x277a010);
}

// XP2 pending 0x277a9a0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Districts::*)(GameCore::DistrictTypes, bool, bool) const"> func, xp2::Specialization<"bool, GameCore::DistrictTypes, bool, bool">) {
    /* XP2 assembly
    0x277a9a0: push   rbp
    0x277a9a1: push   r15
    0x277a9a3: push   r14
    0x277a9a5: push   r13
    0x277a9a7: push   r12
    0x277a9a9: push   rbx
    0x277a9aa: push   rax
    0x277a9ab: mov    r13,rdx
    0x277a9ae: mov    r14,rsi
    0x277a9b1: mov    r15,rdi
    0x277a9b4: call   1f5d8a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetStartingArgIndex()@plt>
    0x277a9b9: mov    ebx,eax
    0x277a9bb: mov    esi,0x1
    0x277a9c0: mov    edx,0x1
    0x277a9c5: mov    rdi,r15
    0x277a9c8: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a9cd: mov    r12,rax
    0x277a9d0: add    r12,r13
    0x277a9d3: test   r14b,0x1
    0x277a9d7: je     277a9e2
    0x277a9d9: mov    rax,QWORD PTR [r12]
    0x277a9dd: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x277a9e2: mov    rdi,r15
    0x277a9e5: mov    esi,ebx
    0x277a9e7: call   1e661f0 <GameCore::DistrictTypes GameCore::Lua::Args::toValue<GameCore::DistrictTypes>(lua_State*, int)@plt>
    0x277a9ec: mov    ebp,eax
    0x277a9ee: lea    esi,[rbx+0x1]
    0x277a9f1: mov    rdi,r15
    0x277a9f4: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x277a9f9: mov    r13d,eax
    0x277a9fc: add    ebx,0x2
    0x277a9ff: mov    rdi,r15
    0x277aa02: mov    esi,ebx
    0x277aa04: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x277aa09: movzx  edx,r13b
    0x277aa0d: movzx  ecx,al
    0x277aa10: mov    rdi,r12
    0x277aa13: mov    esi,ebp
    0x277aa15: call   r14
    0x277aa18: movzx  esi,al
    0x277aa1b: mov    rdi,r15
    0x277aa1e: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x277aa23: mov    eax,0x1
    0x277aa28: add    rsp,0x8
    0x277aa2c: pop    rbx
    0x277aa2d: pop    r12
    0x277aa2f: pop    r13
    0x277aa31: pop    r14
    0x277aa33: pop    r15
    0x277aa35: pop    rbp
    0x277aa36: ret
    */
    xp2::unimplemented(0x277a9a0);
}

// XP2 pending 0x277aa60
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Districts::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x277aa60: push   r15
    0x277aa62: push   r14
    0x277aa64: push   rbx
    0x277aa65: mov    r15,rdx
    0x277aa68: mov    rbx,rsi
    0x277aa6b: mov    r14,rdi
    0x277aa6e: mov    esi,0x1
    0x277aa73: mov    edx,0x1
    0x277aa78: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277aa7d: add    rax,r15
    0x277aa80: test   bl,0x1
    0x277aa83: je     277aa8d
    0x277aa85: mov    rcx,QWORD PTR [rax]
    0x277aa88: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277aa8d: mov    rdi,rax
    0x277aa90: call   rbx
    0x277aa92: mov    rdi,r14
    0x277aa95: mov    esi,eax
    0x277aa97: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x277aa9c: mov    eax,0x1
    0x277aaa1: pop    rbx
    0x277aaa2: pop    r14
    0x277aaa4: pop    r15
    0x277aaa6: ret
    */
    xp2::unimplemented(0x277aa60);
}

// XP2 pending 0x277aab0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Districts::*)(GameCore::DistrictTypes) const"> func, xp2::Specialization<"bool, GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x277aab0: push   rbp
    0x277aab1: push   r15
    0x277aab3: push   r14
    0x277aab5: push   r12
    0x277aab7: push   rbx
    0x277aab8: mov    r12,rdx
    0x277aabb: mov    rbx,rsi
    0x277aabe: mov    r14,rdi
    0x277aac1: call   1f5d8a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetStartingArgIndex()@plt>
    0x277aac6: mov    r15d,eax
    0x277aac9: mov    esi,0x1
    0x277aace: mov    edx,0x1
    0x277aad3: mov    rdi,r14
    0x277aad6: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277aadb: mov    rbp,rax
    0x277aade: add    rbp,r12
    0x277aae1: test   bl,0x1
    0x277aae4: je     277aaef
    0x277aae6: mov    rax,QWORD PTR [rbp+0x0]
    0x277aaea: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x277aaef: mov    rdi,r14
    0x277aaf2: mov    esi,r15d
    0x277aaf5: call   1e661f0 <GameCore::DistrictTypes GameCore::Lua::Args::toValue<GameCore::DistrictTypes>(lua_State*, int)@plt>
    0x277aafa: mov    rdi,rbp
    0x277aafd: mov    esi,eax
    0x277aaff: call   rbx
    0x277ab01: movzx  esi,al
    0x277ab04: mov    rdi,r14
    0x277ab07: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x277ab0c: mov    eax,0x1
    0x277ab11: pop    rbx
    0x277ab12: pop    r12
    0x277ab14: pop    r14
    0x277ab16: pop    r15
    0x277ab18: pop    rbp
    0x277ab19: ret
    */
    xp2::unimplemented(0x277aab0);
}

// XP2 pending 0x277ab20
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Districts::*)(bool, bool, bool, bool) const"> func, xp2::Specialization<"int, bool, bool, bool, bool">) {
    /* XP2 assembly
    0x277ab20: push   rbp
    0x277ab21: push   r15
    0x277ab23: push   r14
    0x277ab25: push   r13
    0x277ab27: push   r12
    0x277ab29: push   rbx
    0x277ab2a: push   rax
    0x277ab2b: mov    r13,rdx
    0x277ab2e: mov    r14,rsi
    0x277ab31: mov    r12,rdi
    0x277ab34: call   1f5d8a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetStartingArgIndex()@plt>
    0x277ab39: mov    ebx,eax
    0x277ab3b: mov    esi,0x1
    0x277ab40: mov    edx,0x1
    0x277ab45: mov    rdi,r12
    0x277ab48: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277ab4d: mov    r15,rax
    0x277ab50: add    r15,r13
    0x277ab53: test   r14b,0x1
    0x277ab57: je     277ab61
    0x277ab59: mov    rax,QWORD PTR [r15]
    0x277ab5c: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x277ab61: mov    rdi,r12
    0x277ab64: mov    esi,ebx
    0x277ab66: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x277ab6b: mov    BYTE PTR [rsp+0x7],al
    0x277ab6f: lea    esi,[rbx+0x1]
    0x277ab72: mov    rdi,r12
    0x277ab75: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x277ab7a: mov    r13d,eax
    0x277ab7d: lea    esi,[rbx+0x2]
    0x277ab80: mov    rdi,r12
    0x277ab83: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x277ab88: mov    ebp,eax
    0x277ab8a: add    ebx,0x3
    0x277ab8d: mov    rdi,r12
    0x277ab90: mov    esi,ebx
    0x277ab92: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x277ab97: movzx  esi,BYTE PTR [rsp+0x7]
    0x277ab9c: movzx  edx,r13b
    0x277aba0: movzx  ecx,bpl
    0x277aba4: movzx  r8d,al
    0x277aba8: mov    rdi,r15
    0x277abab: call   r14
    0x277abae: mov    rdi,r12
    0x277abb1: mov    esi,eax
    0x277abb3: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x277abb8: mov    eax,0x1
    0x277abbd: add    rsp,0x8
    0x277abc1: pop    rbx
    0x277abc2: pop    r12
    0x277abc4: pop    r13
    0x277abc6: pop    r14
    0x277abc8: pop    r15
    0x277abca: pop    rbp
    0x277abcb: ret
    */
    xp2::unimplemented(0x277ab20);
}

// XP2 pending 0x277bb00
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Growth::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x277bb00: push   r15
    0x277bb02: push   r14
    0x277bb04: push   rbx
    0x277bb05: mov    r15,rdx
    0x277bb08: mov    rbx,rsi
    0x277bb0b: mov    r14,rdi
    0x277bb0e: mov    esi,0x1
    0x277bb13: mov    edx,0x1
    0x277bb18: call   1e5f870 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::GetInstance(lua_State*, int, bool)@plt>
    0x277bb1d: add    rax,r15
    0x277bb20: test   bl,0x1
    0x277bb23: je     277bb2d
    0x277bb25: mov    rcx,QWORD PTR [rax]
    0x277bb28: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277bb2d: mov    rdi,rax
    0x277bb30: call   rbx
    0x277bb32: mov    rdi,r14
    0x277bb35: mov    esi,eax
    0x277bb37: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x277bb3c: mov    eax,0x1
    0x277bb41: pop    rbx
    0x277bb42: pop    r14
    0x277bb44: pop    r15
    0x277bb46: ret
    */
    xp2::unimplemented(0x277bb00);
}

// XP2 pending 0x277bb50
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::Growth::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x277bb50: push   r15
    0x277bb52: push   r14
    0x277bb54: push   rbx
    0x277bb55: sub    rsp,0x10
    0x277bb59: mov    r15,rdx
    0x277bb5c: mov    rbx,rsi
    0x277bb5f: mov    r14,rdi
    0x277bb62: mov    esi,0x1
    0x277bb67: mov    edx,0x1
    0x277bb6c: call   1e5f870 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::GetInstance(lua_State*, int, bool)@plt>
    0x277bb71: add    rax,r15
    0x277bb74: test   bl,0x1
    0x277bb77: je     277bb81
    0x277bb79: mov    rcx,QWORD PTR [rax]
    0x277bb7c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277bb81: lea    r15,[rsp+0x8]
    0x277bb86: mov    rdi,r15
    0x277bb89: mov    rsi,rax
    0x277bb8c: call   rbx
    0x277bb8e: mov    rdi,r14
    0x277bb91: mov    rsi,r15
    0x277bb94: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x277bb99: mov    eax,0x1
    0x277bb9e: add    rsp,0x10
    0x277bba2: pop    rbx
    0x277bba3: pop    r14
    0x277bba5: pop    r15
    0x277bba7: ret
    */
    xp2::unimplemented(0x277bb50);
}

// XP2 pending 0x277bbb0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HappinessTypes (GameCore::Cache::City::Growth::*)() const"> func, xp2::Specialization<"GameCore::HappinessTypes">) {
    /* XP2 assembly
    0x277bbb0: push   r15
    0x277bbb2: push   r14
    0x277bbb4: push   rbx
    0x277bbb5: mov    r15,rdx
    0x277bbb8: mov    rbx,rsi
    0x277bbbb: mov    r14,rdi
    0x277bbbe: mov    esi,0x1
    0x277bbc3: mov    edx,0x1
    0x277bbc8: call   1e5f870 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::GetInstance(lua_State*, int, bool)@plt>
    0x277bbcd: add    rax,r15
    0x277bbd0: test   bl,0x1
    0x277bbd3: je     277bbdd
    0x277bbd5: mov    rcx,QWORD PTR [rax]
    0x277bbd8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277bbdd: mov    rdi,rax
    0x277bbe0: call   rbx
    0x277bbe2: mov    rdi,r14
    0x277bbe5: mov    esi,eax
    0x277bbe7: call   1e099f0 <void GameCore::Lua::Args::pushValue<GameCore::HappinessTypes>(lua_State*, GameCore::HappinessTypes)@plt>
    0x277bbec: mov    eax,0x1
    0x277bbf1: pop    rbx
    0x277bbf2: pop    r14
    0x277bbf4: pop    r15
    0x277bbf6: ret
    */
    xp2::unimplemented(0x277bbb0);
}

// XP2 pending 0x277ebf0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::Power::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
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
    xp2::unimplemented(0x277ebf0);
}

// XP2 pending 0x277ed00
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Power::*)() const"> func, xp2::Specialization<"bool">) {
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
    xp2::unimplemented(0x277ed00);
}

// XP2 pending 0x277f620
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::Cache::City::Religion::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x277f620: push   r15
    0x277f622: push   r14
    0x277f624: push   rbx
    0x277f625: mov    r15,rdx
    0x277f628: mov    rbx,rsi
    0x277f62b: mov    r14,rdi
    0x277f62e: mov    esi,0x1
    0x277f633: mov    edx,0x1
    0x277f638: call   1e33910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x277f63d: add    rax,r15
    0x277f640: test   bl,0x1
    0x277f643: je     277f64d
    0x277f645: mov    rcx,QWORD PTR [rax]
    0x277f648: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277f64d: mov    rdi,rax
    0x277f650: call   rbx
    0x277f652: mov    rdi,r14
    0x277f655: mov    esi,eax
    0x277f657: call   1e67de0 <void GameCore::Lua::Args::pushValue<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes)@plt>
    0x277f65c: mov    eax,0x1
    0x277f661: pop    rbx
    0x277f662: pop    r14
    0x277f664: pop    r15
    0x277f666: ret
    */
    xp2::unimplemented(0x277f620);
}

// XP2 pending 0x277f680
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BeliefTypes (GameCore::Cache::City::Religion::*)() const"> func, xp2::Specialization<"GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x277f680: push   r15
    0x277f682: push   r14
    0x277f684: push   rbx
    0x277f685: mov    r15,rdx
    0x277f688: mov    rbx,rsi
    0x277f68b: mov    r14,rdi
    0x277f68e: mov    esi,0x1
    0x277f693: mov    edx,0x1
    0x277f698: call   1e33910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x277f69d: add    rax,r15
    0x277f6a0: test   bl,0x1
    0x277f6a3: je     277f6ad
    0x277f6a5: mov    rcx,QWORD PTR [rax]
    0x277f6a8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277f6ad: mov    rdi,rax
    0x277f6b0: call   rbx
    0x277f6b2: mov    rdi,r14
    0x277f6b5: mov    esi,eax
    0x277f6b7: call   1f551f0 <void GameCore::Lua::Args::pushValue<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes)@plt>
    0x277f6bc: mov    eax,0x1
    0x277f6c1: pop    rbx
    0x277f6c2: pop    r14
    0x277f6c4: pop    r15
    0x277f6c6: ret
    */
    xp2::unimplemented(0x277f680);
}

// XP2 pending 0x277f6e0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::Religion::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x277f6e0: push   r15
    0x277f6e2: push   r14
    0x277f6e4: push   rbx
    0x277f6e5: sub    rsp,0x10
    0x277f6e9: mov    r15,rdx
    0x277f6ec: mov    rbx,rsi
    0x277f6ef: mov    r14,rdi
    0x277f6f2: mov    esi,0x1
    0x277f6f7: mov    edx,0x1
    0x277f6fc: call   1e33910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x277f701: add    rax,r15
    0x277f704: test   bl,0x1
    0x277f707: je     277f711
    0x277f709: mov    rcx,QWORD PTR [rax]
    0x277f70c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277f711: lea    r15,[rsp+0x8]
    0x277f716: mov    rdi,r15
    0x277f719: mov    rsi,rax
    0x277f71c: call   rbx
    0x277f71e: mov    rdi,r14
    0x277f721: mov    rsi,r15
    0x277f724: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x277f729: mov    eax,0x1
    0x277f72e: add    rsp,0x10
    0x277f732: pop    rbx
    0x277f733: pop    r14
    0x277f735: pop    r15
    0x277f737: ret
    */
    xp2::unimplemented(0x277f6e0);
}

// XP2 pending 0x277f740
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::Religion::*)(GameCore::ReligionTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x277f740: push   rbp
    0x277f741: push   r15
    0x277f743: push   r14
    0x277f745: push   r12
    0x277f747: push   rbx
    0x277f748: sub    rsp,0x10
    0x277f74c: mov    r12,rdx
    0x277f74f: mov    rbx,rsi
    0x277f752: mov    r14,rdi
    0x277f755: call   1f7ed10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::GetStartingArgIndex()@plt>
    0x277f75a: mov    r15d,eax
    0x277f75d: mov    esi,0x1
    0x277f762: mov    edx,0x1
    0x277f767: mov    rdi,r14
    0x277f76a: call   1e33910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x277f76f: mov    rbp,rax
    0x277f772: add    rbp,r12
    0x277f775: test   bl,0x1
    0x277f778: je     277f783
    0x277f77a: mov    rax,QWORD PTR [rbp+0x0]
    0x277f77e: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x277f783: mov    rdi,r14
    0x277f786: mov    esi,r15d
    0x277f789: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x277f78e: lea    r15,[rsp+0x8]
    0x277f793: mov    rdi,r15
    0x277f796: mov    rsi,rbp
    0x277f799: mov    edx,eax
    0x277f79b: call   rbx
    0x277f79d: mov    rdi,r14
    0x277f7a0: mov    rsi,r15
    0x277f7a3: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x277f7a8: mov    eax,0x1
    0x277f7ad: add    rsp,0x10
    0x277f7b1: pop    rbx
    0x277f7b2: pop    r12
    0x277f7b4: pop    r14
    0x277f7b6: pop    r15
    0x277f7b8: pop    rbp
    0x277f7b9: ret
    */
    xp2::unimplemented(0x277f740);
}

// XP2 pending 0x277f7e0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Religion::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x277f7e0: push   r15
    0x277f7e2: push   r14
    0x277f7e4: push   rbx
    0x277f7e5: mov    r15,rdx
    0x277f7e8: mov    rbx,rsi
    0x277f7eb: mov    r14,rdi
    0x277f7ee: mov    esi,0x1
    0x277f7f3: mov    edx,0x1
    0x277f7f8: call   1e33910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x277f7fd: add    rax,r15
    0x277f800: test   bl,0x1
    0x277f803: je     277f80d
    0x277f805: mov    rcx,QWORD PTR [rax]
    0x277f808: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x277f80d: mov    rdi,rax
    0x277f810: call   rbx
    0x277f812: mov    rdi,r14
    0x277f815: mov    esi,eax
    0x277f817: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x277f81c: mov    eax,0x1
    0x277f821: pop    rbx
    0x277f822: pop    r14
    0x277f824: pop    r15
    0x277f826: ret
    */
    xp2::unimplemented(0x277f7e0);
}

// XP2 pending 0x277ffd0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Trade::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x277ffd0: push   rbp
    0x277ffd1: push   r15
    0x277ffd3: push   r14
    0x277ffd5: push   r12
    0x277ffd7: push   rbx
    0x277ffd8: mov    r12,rdx
    0x277ffdb: mov    rbx,rsi
    0x277ffde: mov    r14,rdi
    0x277ffe1: call   1e5ef20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::GetStartingArgIndex()@plt>
    0x277ffe6: mov    r15d,eax
    0x277ffe9: mov    esi,0x1
    0x277ffee: mov    edx,0x1
    0x277fff3: mov    rdi,r14
    0x277fff6: call   1f83390 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x277fffb: mov    rbp,rax
    0x277fffe: add    rbp,r12
    0x2780001: test   bl,0x1
    0x2780004: je     278000f
    0x2780006: mov    rax,QWORD PTR [rbp+0x0]
    0x278000a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x278000f: mov    rdi,r14
    0x2780012: mov    esi,r15d
    0x2780015: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278001a: mov    rdi,rbp
    0x278001d: mov    esi,eax
    0x278001f: call   rbx
    0x2780021: movzx  esi,al
    0x2780024: mov    rdi,r14
    0x2780027: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x278002c: mov    eax,0x1
    0x2780031: pop    rbx
    0x2780032: pop    r12
    0x2780034: pop    r14
    0x2780036: pop    r15
    0x2780038: pop    rbp
    0x2780039: ret
    */
    xp2::unimplemented(0x277ffd0);
}

// XP2 pending 0x2781fa0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2781fa0: push   r15
    0x2781fa2: push   r14
    0x2781fa4: push   rbx
    0x2781fa5: mov    r15,rdx
    0x2781fa8: mov    rbx,rsi
    0x2781fab: mov    r14,rdi
    0x2781fae: mov    esi,0x1
    0x2781fb3: mov    edx,0x1
    0x2781fb8: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2781fbd: add    rax,r15
    0x2781fc0: test   bl,0x1
    0x2781fc3: je     2781fcd
    0x2781fc5: mov    rcx,QWORD PTR [rax]
    0x2781fc8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2781fcd: mov    rdi,rax
    0x2781fd0: call   rbx
    0x2781fd2: mov    rdi,r14
    0x2781fd5: mov    esi,eax
    0x2781fd7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2781fdc: mov    eax,0x1
    0x2781fe1: pop    rbx
    0x2781fe2: pop    r14
    0x2781fe4: pop    r15
    0x2781fe6: ret
    */
    xp2::unimplemented(0x2781fa0);
}

// XP2 pending 0x2782010
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x2782010: push   r15
    0x2782012: push   r14
    0x2782014: push   rbx
    0x2782015: mov    r15,rdx
    0x2782018: mov    rbx,rsi
    0x278201b: mov    r14,rdi
    0x278201e: mov    esi,0x1
    0x2782023: mov    edx,0x1
    0x2782028: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x278202d: add    rax,r15
    0x2782030: test   bl,0x1
    0x2782033: je     278203d
    0x2782035: mov    rcx,QWORD PTR [rax]
    0x2782038: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x278203d: mov    rdi,rax
    0x2782040: call   rbx
    0x2782042: mov    rdi,r14
    0x2782045: mov    esi,eax
    0x2782047: call   1f72420 <void GameCore::Lua::Args::pushValue<unsigned int>(lua_State*, unsigned int)@plt>
    0x278204c: mov    eax,0x1
    0x2782051: pop    rbx
    0x2782052: pop    r14
    0x2782054: pop    r15
    0x2782056: ret
    */
    xp2::unimplemented(0x2782010);
}

// XP2 pending 0x2782060
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2782060: push   r15
    0x2782062: push   r14
    0x2782064: push   rbx
    0x2782065: mov    r15,rdx
    0x2782068: mov    rbx,rsi
    0x278206b: mov    r14,rdi
    0x278206e: mov    esi,0x1
    0x2782073: mov    edx,0x1
    0x2782078: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x278207d: add    rax,r15
    0x2782080: test   bl,0x1
    0x2782083: je     278208d
    0x2782085: mov    rcx,QWORD PTR [rax]
    0x2782088: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x278208d: mov    rdi,rax
    0x2782090: call   rbx
    0x2782092: movzx  esi,al
    0x2782095: mov    rdi,r14
    0x2782098: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x278209d: mov    eax,0x1
    0x27820a2: pop    rbx
    0x27820a3: pop    r14
    0x27820a5: pop    r15
    0x27820a7: ret
    */
    xp2::unimplemented(0x2782060);
}

// XP2 pending 0x27820b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27820b0: push   r15
    0x27820b2: push   r14
    0x27820b4: push   rbx
    0x27820b5: mov    r15,rdx
    0x27820b8: mov    rbx,rsi
    0x27820bb: mov    r14,rdi
    0x27820be: mov    esi,0x1
    0x27820c3: mov    edx,0x1
    0x27820c8: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27820cd: add    rax,r15
    0x27820d0: test   bl,0x1
    0x27820d3: je     27820dd
    0x27820d5: mov    rcx,QWORD PTR [rax]
    0x27820d8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27820dd: mov    rdi,rax
    0x27820e0: call   rbx
    0x27820e2: mov    rdi,r14
    0x27820e5: mov    esi,eax
    0x27820e7: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x27820ec: mov    eax,0x1
    0x27820f1: pop    rbx
    0x27820f2: pop    r14
    0x27820f4: pop    r15
    0x27820f6: ret
    */
    xp2::unimplemented(0x27820b0);
}

// XP2 pending 0x2782100
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::DistrictTypes (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x2782100: push   r15
    0x2782102: push   r14
    0x2782104: push   rbx
    0x2782105: mov    r15,rdx
    0x2782108: mov    rbx,rsi
    0x278210b: mov    r14,rdi
    0x278210e: mov    esi,0x1
    0x2782113: mov    edx,0x1
    0x2782118: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x278211d: add    rax,r15
    0x2782120: test   bl,0x1
    0x2782123: je     278212d
    0x2782125: mov    rcx,QWORD PTR [rax]
    0x2782128: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x278212d: mov    rdi,rax
    0x2782130: call   rbx
    0x2782132: mov    rdi,r14
    0x2782135: mov    esi,eax
    0x2782137: call   1fadfc0 <void GameCore::Lua::Args::pushValue<GameCore::DistrictTypes>(lua_State*, GameCore::DistrictTypes)@plt>
    0x278213c: mov    eax,0x1
    0x2782141: pop    rbx
    0x2782142: pop    r14
    0x2782144: pop    r15
    0x2782146: ret
    */
    xp2::unimplemented(0x2782100);
}

// XP2 pending 0x2782160
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::District::Instance::*)(GameCore::DefenseTypes) const"> func, xp2::Specialization<"int, GameCore::DefenseTypes">) {
    /* XP2 assembly
    0x2782160: push   rbp
    0x2782161: push   r15
    0x2782163: push   r14
    0x2782165: push   r12
    0x2782167: push   rbx
    0x2782168: mov    r12,rdx
    0x278216b: mov    rbx,rsi
    0x278216e: mov    r14,rdi
    0x2782171: call   1e7ef70 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetStartingArgIndex()@plt>
    0x2782176: mov    r15d,eax
    0x2782179: mov    esi,0x1
    0x278217e: mov    edx,0x1
    0x2782183: mov    rdi,r14
    0x2782186: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x278218b: mov    rbp,rax
    0x278218e: add    rbp,r12
    0x2782191: test   bl,0x1
    0x2782194: je     278219f
    0x2782196: mov    rax,QWORD PTR [rbp+0x0]
    0x278219a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x278219f: mov    rdi,r14
    0x27821a2: mov    esi,r15d
    0x27821a5: call   1f5e400 <GameCore::DefenseTypes GameCore::Lua::Args::toValue<GameCore::DefenseTypes>(lua_State*, int)@plt>
    0x27821aa: mov    rdi,rbp
    0x27821ad: mov    esi,eax
    0x27821af: call   rbx
    0x27821b1: mov    rdi,r14
    0x27821b4: mov    esi,eax
    0x27821b6: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27821bb: mov    eax,0x1
    0x27821c0: pop    rbx
    0x27821c1: pop    r12
    0x27821c3: pop    r14
    0x27821c5: pop    r15
    0x27821c7: pop    rbp
    0x27821c8: ret
    */
    xp2::unimplemented(0x2782160);
}

// XP2 pending 0x27821f0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x27821f0: push   r15
    0x27821f2: push   r14
    0x27821f4: push   rbx
    0x27821f5: sub    rsp,0x10
    0x27821f9: mov    r15,rdx
    0x27821fc: mov    rbx,rsi
    0x27821ff: mov    r14,rdi
    0x2782202: mov    esi,0x1
    0x2782207: mov    edx,0x1
    0x278220c: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2782211: add    rax,r15
    0x2782214: test   bl,0x1
    0x2782217: je     2782221
    0x2782219: mov    rcx,QWORD PTR [rax]
    0x278221c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2782221: lea    r15,[rsp+0x8]
    0x2782226: mov    rdi,r15
    0x2782229: mov    rsi,rax
    0x278222c: call   rbx
    0x278222e: mov    rdi,r14
    0x2782231: mov    rsi,r15
    0x2782234: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2782239: mov    eax,0x1
    0x278223e: add    rsp,0x10
    0x2782242: pop    rbx
    0x2782243: pop    r14
    0x2782245: pop    r15
    0x2782247: ret
    */
    xp2::unimplemented(0x27821f0);
}

// XP2 pending 0x2782250
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::District::Instance::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2782250: push   rbp
    0x2782251: push   r15
    0x2782253: push   r14
    0x2782255: push   r12
    0x2782257: push   rbx
    0x2782258: sub    rsp,0x10
    0x278225c: mov    r12,rdx
    0x278225f: mov    rbx,rsi
    0x2782262: mov    r14,rdi
    0x2782265: call   1e7ef70 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetStartingArgIndex()@plt>
    0x278226a: mov    r15d,eax
    0x278226d: mov    esi,0x1
    0x2782272: mov    edx,0x1
    0x2782277: mov    rdi,r14
    0x278227a: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x278227f: mov    rbp,rax
    0x2782282: add    rbp,r12
    0x2782285: test   bl,0x1
    0x2782288: je     2782293
    0x278228a: mov    rax,QWORD PTR [rbp+0x0]
    0x278228e: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2782293: mov    rdi,r14
    0x2782296: mov    esi,r15d
    0x2782299: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x278229e: lea    r15,[rsp+0x8]
    0x27822a3: mov    rdi,r15
    0x27822a6: mov    rsi,rbp
    0x27822a9: mov    edx,eax
    0x27822ab: call   rbx
    0x27822ad: mov    rdi,r14
    0x27822b0: mov    rsi,r15
    0x27822b3: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27822b8: mov    eax,0x1
    0x27822bd: add    rsp,0x10
    0x27822c1: pop    rbx
    0x27822c2: pop    r12
    0x27822c4: pop    r14
    0x27822c6: pop    r15
    0x27822c8: pop    rbp
    0x27822c9: ret
    */
    xp2::unimplemented(0x2782250);
}

// XP2 pending 0x278ace0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::Instance::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x278ace0: push   r15
    0x278ace2: push   r14
    0x278ace4: push   rbx
    0x278ace5: mov    r15,rdx
    0x278ace8: mov    rbx,rsi
    0x278aceb: mov    r14,rdi
    0x278acee: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x278acf3: add    rax,r15
    0x278acf6: test   bl,0x1
    0x278acf9: je     278ad03
    0x278acfb: mov    rcx,QWORD PTR [rax]
    0x278acfe: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x278ad03: mov    rdi,rax
    0x278ad06: call   rbx
    0x278ad08: mov    rdi,r14
    0x278ad0b: mov    esi,eax
    0x278ad0d: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x278ad12: mov    eax,0x1
    0x278ad17: pop    rbx
    0x278ad18: pop    r14
    0x278ad1a: pop    r15
    0x278ad1c: ret
    */
    xp2::unimplemented(0x278ace0);
}

// XP2 pending 0x278ad40
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Game::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x278ad40: push   r15
    0x278ad42: push   r14
    0x278ad44: push   rbx
    0x278ad45: mov    r15,rdx
    0x278ad48: mov    rbx,rsi
    0x278ad4b: mov    r14,rdi
    0x278ad4e: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x278ad53: add    rax,r15
    0x278ad56: test   bl,0x1
    0x278ad59: je     278ad63
    0x278ad5b: mov    rcx,QWORD PTR [rax]
    0x278ad5e: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x278ad63: mov    rdi,rax
    0x278ad66: call   rbx
    0x278ad68: mov    rdi,r14
    0x278ad6b: mov    esi,eax
    0x278ad6d: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x278ad72: mov    eax,0x1
    0x278ad77: pop    rbx
    0x278ad78: pop    r14
    0x278ad7a: pop    r15
    0x278ad7c: ret
    */
    xp2::unimplemented(0x278ad40);
}

// XP2 pending 0x278ad80
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Instance::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x278ad80: push   rbp
    0x278ad81: push   r15
    0x278ad83: push   r14
    0x278ad85: push   r12
    0x278ad87: push   rbx
    0x278ad88: mov    r12,rdx
    0x278ad8b: mov    rbx,rsi
    0x278ad8e: mov    r14,rdi
    0x278ad91: call   1f88c40 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::GetStartingArgIndex()@plt>
    0x278ad96: mov    r15d,eax
    0x278ad99: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x278ad9e: mov    rbp,rax
    0x278ada1: add    rbp,r12
    0x278ada4: test   bl,0x1
    0x278ada7: je     278adb2
    0x278ada9: mov    rax,QWORD PTR [rbp+0x0]
    0x278adad: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x278adb2: mov    rdi,r14
    0x278adb5: mov    esi,r15d
    0x278adb8: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278adbd: mov    rdi,rbp
    0x278adc0: mov    esi,eax
    0x278adc2: call   rbx
    0x278adc4: movzx  esi,al
    0x278adc7: mov    rdi,r14
    0x278adca: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x278adcf: mov    eax,0x1
    0x278add4: pop    rbx
    0x278add5: pop    r12
    0x278add7: pop    r14
    0x278add9: pop    r15
    0x278addb: pop    rbp
    0x278addc: ret
    */
    xp2::unimplemented(0x278ad80);
}

// XP2 pending 0x278adf0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Instance::*)(GameCore::PlayerTypes)"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x278adf0: push   rbp
    0x278adf1: push   r15
    0x278adf3: push   r14
    0x278adf5: push   r12
    0x278adf7: push   rbx
    0x278adf8: mov    r12,rdx
    0x278adfb: mov    rbx,rsi
    0x278adfe: mov    r14,rdi
    0x278ae01: call   1f88c40 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::GetStartingArgIndex()@plt>
    0x278ae06: mov    r15d,eax
    0x278ae09: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x278ae0e: mov    rbp,rax
    0x278ae11: add    rbp,r12
    0x278ae14: test   bl,0x1
    0x278ae17: je     278ae22
    0x278ae19: mov    rax,QWORD PTR [rbp+0x0]
    0x278ae1d: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x278ae22: mov    rdi,r14
    0x278ae25: mov    esi,r15d
    0x278ae28: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278ae2d: mov    rdi,rbp
    0x278ae30: mov    esi,eax
    0x278ae32: call   rbx
    0x278ae34: movzx  esi,al
    0x278ae37: mov    rdi,r14
    0x278ae3a: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x278ae3f: mov    eax,0x1
    0x278ae44: pop    rbx
    0x278ae45: pop    r12
    0x278ae47: pop    r14
    0x278ae49: pop    r15
    0x278ae4b: pop    rbp
    0x278ae4c: ret
    */
    xp2::unimplemented(0x278adf0);
}

// XP2 pending 0x278ae50
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TurnPhaseTypes (GameCore::Cache::Game::Instance::*)() const"> func, xp2::Specialization<"GameCore::TurnPhaseTypes">) {
    /* XP2 assembly
    0x278ae50: push   r15
    0x278ae52: push   r14
    0x278ae54: push   rbx
    0x278ae55: mov    r15,rdx
    0x278ae58: mov    rbx,rsi
    0x278ae5b: mov    r14,rdi
    0x278ae5e: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x278ae63: add    rax,r15
    0x278ae66: test   bl,0x1
    0x278ae69: je     278ae73
    0x278ae6b: mov    rcx,QWORD PTR [rax]
    0x278ae6e: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x278ae73: mov    rdi,rax
    0x278ae76: call   rbx
    0x278ae78: mov    rdi,r14
    0x278ae7b: mov    esi,eax
    0x278ae7d: call   1f66770 <void GameCore::Lua::Args::pushValue<GameCore::TurnPhaseTypes>(lua_State*, GameCore::TurnPhaseTypes)@plt>
    0x278ae82: mov    eax,0x1
    0x278ae87: pop    rbx
    0x278ae88: pop    r14
    0x278ae8a: pop    r15
    0x278ae8c: ret
    */
    xp2::unimplemented(0x278ae50);
}

// XP2 pending 0x278aea0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Cache::Game::Instance::*)() const"> func, xp2::Specialization<"const char *">) {
    /* XP2 assembly
    0x278aea0: push   r15
    0x278aea2: push   r14
    0x278aea4: push   rbx
    0x278aea5: mov    r15,rdx
    0x278aea8: mov    rbx,rsi
    0x278aeab: mov    r14,rdi
    0x278aeae: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x278aeb3: add    rax,r15
    0x278aeb6: test   bl,0x1
    0x278aeb9: je     278aec3
    0x278aebb: mov    rcx,QWORD PTR [rax]
    0x278aebe: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x278aec3: mov    rdi,rax
    0x278aec6: call   rbx
    0x278aec8: mov    rdi,r14
    0x278aecb: mov    rsi,rax
    0x278aece: call   1f02ae0 <void GameCore::Lua::Args::pushValue<char const*>(lua_State*, char const*)@plt>
    0x278aed3: mov    eax,0x1
    0x278aed8: pop    rbx
    0x278aed9: pop    r14
    0x278aedb: pop    r15
    0x278aedd: ret
    */
    xp2::unimplemented(0x278aea0);
}

// XP2 pending 0x278aee0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TurnSegmentTypes (GameCore::Cache::Game::Instance::*)() const"> func, xp2::Specialization<"GameCore::TurnSegmentTypes">) {
    /* XP2 assembly
    0x278aee0: push   r15
    0x278aee2: push   r14
    0x278aee4: push   rbx
    0x278aee5: mov    r15,rdx
    0x278aee8: mov    rbx,rsi
    0x278aeeb: mov    r14,rdi
    0x278aeee: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x278aef3: add    rax,r15
    0x278aef6: test   bl,0x1
    0x278aef9: je     278af03
    0x278aefb: mov    rcx,QWORD PTR [rax]
    0x278aefe: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x278af03: mov    rdi,rax
    0x278af06: call   rbx
    0x278af08: mov    rdi,r14
    0x278af0b: mov    esi,eax
    0x278af0d: call   1e85b10 <void GameCore::Lua::Args::pushValue<GameCore::TurnSegmentTypes>(lua_State*, GameCore::TurnSegmentTypes)@plt>
    0x278af12: mov    eax,0x1
    0x278af17: pop    rbx
    0x278af18: pop    r14
    0x278af1a: pop    r15
    0x278af1c: ret
    */
    xp2::unimplemented(0x278aee0);
}

// XP2 pending 0x278af30
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatWorkTypes (GameCore::Cache::Game::Instance::*)(GameCore::GreatWorkListIndex) const"> func, xp2::Specialization<"GameCore::GreatWorkTypes, GameCore::GreatWorkListIndex">) {
    /* XP2 assembly
    0x278af30: push   rbp
    0x278af31: push   r15
    0x278af33: push   r14
    0x278af35: push   r12
    0x278af37: push   rbx
    0x278af38: mov    r12,rdx
    0x278af3b: mov    rbx,rsi
    0x278af3e: mov    r14,rdi
    0x278af41: call   1f88c40 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::GetStartingArgIndex()@plt>
    0x278af46: mov    r15d,eax
    0x278af49: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x278af4e: mov    rbp,rax
    0x278af51: add    rbp,r12
    0x278af54: test   bl,0x1
    0x278af57: je     278af62
    0x278af59: mov    rax,QWORD PTR [rbp+0x0]
    0x278af5d: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x278af62: mov    rdi,r14
    0x278af65: mov    esi,r15d
    0x278af68: call   1e5cb70 <GameCore::GreatWorkListIndex GameCore::Lua::Args::toValue<GameCore::GreatWorkListIndex>(lua_State*, int)@plt>
    0x278af6d: mov    rdi,rbp
    0x278af70: mov    esi,eax
    0x278af72: call   rbx
    0x278af74: mov    rdi,r14
    0x278af77: mov    esi,eax
    0x278af79: call   1f4e4d0 <void GameCore::Lua::Args::pushValue<GameCore::GreatWorkTypes>(lua_State*, GameCore::GreatWorkTypes)@plt>
    0x278af7e: mov    eax,0x1
    0x278af83: pop    rbx
    0x278af84: pop    r12
    0x278af86: pop    r14
    0x278af88: pop    r15
    0x278af8a: pop    rbp
    0x278af8b: ret
    */
    xp2::unimplemented(0x278af30);
}

// XP2 pending 0x278c470
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes, GameCore::ResourceTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::ResourceTypes">) {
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
    xp2::unimplemented(0x278c470);
}

// XP2 pending 0x278c510
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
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
    xp2::unimplemented(0x278c510);
}

// XP2 pending 0x278e9e0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::EraTypes (GameCore::Cache::Game::Eras::*)() const"> func, xp2::Specialization<"GameCore::EraTypes">) {
    /* XP2 assembly
    0x278e9e0: push   r15
    0x278e9e2: push   r14
    0x278e9e4: push   rbx
    0x278e9e5: mov    r15,rdx
    0x278e9e8: mov    rbx,rsi
    0x278e9eb: mov    r14,rdi
    0x278e9ee: mov    esi,0x1
    0x278e9f3: mov    edx,0x1
    0x278e9f8: call   1f6a8e0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x278e9fd: add    rax,r15
    0x278ea00: test   bl,0x1
    0x278ea03: je     278ea0d
    0x278ea05: mov    rcx,QWORD PTR [rax]
    0x278ea08: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x278ea0d: mov    rdi,rax
    0x278ea10: call   rbx
    0x278ea12: mov    rdi,r14
    0x278ea15: mov    esi,eax
    0x278ea17: call   1f54df0 <void GameCore::Lua::Args::pushValue<GameCore::EraTypes>(lua_State*, GameCore::EraTypes)@plt>
    0x278ea1c: mov    eax,0x1
    0x278ea21: pop    rbx
    0x278ea22: pop    r14
    0x278ea24: pop    r15
    0x278ea26: ret
    */
    xp2::unimplemented(0x278e9e0);
}

// XP2 pending 0x278ea40
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::Eras::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x278ea40: push   r15
    0x278ea42: push   r14
    0x278ea44: push   rbx
    0x278ea45: mov    r15,rdx
    0x278ea48: mov    rbx,rsi
    0x278ea4b: mov    r14,rdi
    0x278ea4e: mov    esi,0x1
    0x278ea53: mov    edx,0x1
    0x278ea58: call   1f6a8e0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x278ea5d: add    rax,r15
    0x278ea60: test   bl,0x1
    0x278ea63: je     278ea6d
    0x278ea65: mov    rcx,QWORD PTR [rax]
    0x278ea68: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x278ea6d: mov    rdi,rax
    0x278ea70: call   rbx
    0x278ea72: mov    rdi,r14
    0x278ea75: mov    esi,eax
    0x278ea77: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x278ea7c: mov    eax,0x1
    0x278ea81: pop    rbx
    0x278ea82: pop    r14
    0x278ea84: pop    r15
    0x278ea86: ret
    */
    xp2::unimplemented(0x278ea40);
}

// XP2 pending 0x278ea90
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x278ea90: push   rbp
    0x278ea91: push   r15
    0x278ea93: push   r14
    0x278ea95: push   r12
    0x278ea97: push   rbx
    0x278ea98: mov    r12,rdx
    0x278ea9b: mov    rbx,rsi
    0x278ea9e: mov    r14,rdi
    0x278eaa1: call   1e3d500 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetStartingArgIndex()@plt>
    0x278eaa6: mov    r15d,eax
    0x278eaa9: mov    esi,0x1
    0x278eaae: mov    edx,0x1
    0x278eab3: mov    rdi,r14
    0x278eab6: call   1f6a8e0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x278eabb: mov    rbp,rax
    0x278eabe: add    rbp,r12
    0x278eac1: test   bl,0x1
    0x278eac4: je     278eacf
    0x278eac6: mov    rax,QWORD PTR [rbp+0x0]
    0x278eaca: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x278eacf: mov    rdi,r14
    0x278ead2: mov    esi,r15d
    0x278ead5: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278eada: mov    rdi,rbp
    0x278eadd: mov    esi,eax
    0x278eadf: call   rbx
    0x278eae1: movzx  esi,al
    0x278eae4: mov    rdi,r14
    0x278eae7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x278eaec: mov    eax,0x1
    0x278eaf1: pop    rbx
    0x278eaf2: pop    r12
    0x278eaf4: pop    r14
    0x278eaf6: pop    r15
    0x278eaf8: pop    rbp
    0x278eaf9: ret
    */
    xp2::unimplemented(0x278ea90);
}

// XP2 pending 0x278eb10
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x278eb10: push   rbp
    0x278eb11: push   r15
    0x278eb13: push   r14
    0x278eb15: push   r12
    0x278eb17: push   rbx
    0x278eb18: mov    r12,rdx
    0x278eb1b: mov    rbx,rsi
    0x278eb1e: mov    r14,rdi
    0x278eb21: call   1e3d500 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetStartingArgIndex()@plt>
    0x278eb26: mov    r15d,eax
    0x278eb29: mov    esi,0x1
    0x278eb2e: mov    edx,0x1
    0x278eb33: mov    rdi,r14
    0x278eb36: call   1f6a8e0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x278eb3b: mov    rbp,rax
    0x278eb3e: add    rbp,r12
    0x278eb41: test   bl,0x1
    0x278eb44: je     278eb4f
    0x278eb46: mov    rax,QWORD PTR [rbp+0x0]
    0x278eb4a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x278eb4f: mov    rdi,r14
    0x278eb52: mov    esi,r15d
    0x278eb55: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278eb5a: mov    rdi,rbp
    0x278eb5d: mov    esi,eax
    0x278eb5f: call   rbx
    0x278eb61: mov    rdi,r14
    0x278eb64: mov    esi,eax
    0x278eb66: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x278eb6b: mov    eax,0x1
    0x278eb70: pop    rbx
    0x278eb71: pop    r12
    0x278eb73: pop    r14
    0x278eb75: pop    r15
    0x278eb77: pop    rbp
    0x278eb78: ret
    */
    xp2::unimplemented(0x278eb10);
}

// XP2 pending 0x2786a60
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::Fallout::Manager::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x2786a60);
}

// XP2 pending 0x278f880
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x278f880: push   rbp
    0x278f881: push   r15
    0x278f883: push   r14
    0x278f885: push   r12
    0x278f887: push   rbx
    0x278f888: mov    r12,rdx
    0x278f88b: mov    r14,rsi
    0x278f88e: mov    r15,rdi
    0x278f891: call   1f8e490 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetStartingArgIndex()@plt>
    0x278f896: mov    ebp,eax
    0x278f898: mov    esi,0x1
    0x278f89d: mov    edx,0x1
    0x278f8a2: mov    rdi,r15
    0x278f8a5: call   1e902b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x278f8aa: mov    rbx,rax
    0x278f8ad: add    rbx,r12
    0x278f8b0: test   r14b,0x1
    0x278f8b4: je     278f8be
    0x278f8b6: mov    rax,QWORD PTR [rbx]
    0x278f8b9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x278f8be: mov    rdi,r15
    0x278f8c1: mov    esi,ebp
    0x278f8c3: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278f8c8: mov    r12d,eax
    0x278f8cb: add    ebp,0x1
    0x278f8ce: mov    rdi,r15
    0x278f8d1: mov    esi,ebp
    0x278f8d3: call   1f994a0 <GameCore::GreatPersonIndividualTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonIndividualTypes>(lua_State*, int)@plt>
    0x278f8d8: mov    rdi,rbx
    0x278f8db: mov    esi,r12d
    0x278f8de: mov    edx,eax
    0x278f8e0: call   r14
    0x278f8e3: mov    rdi,r15
    0x278f8e6: mov    esi,eax
    0x278f8e8: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x278f8ed: mov    eax,0x1
    0x278f8f2: pop    rbx
    0x278f8f3: pop    r12
    0x278f8f5: pop    r14
    0x278f8f7: pop    r15
    0x278f8f9: pop    rbp
    0x278f8fa: ret
    */
    xp2::unimplemented(0x278f880);
}

// XP2 pending 0x278f920
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x278f920: push   rbp
    0x278f921: push   r15
    0x278f923: push   r14
    0x278f925: push   r12
    0x278f927: push   rbx
    0x278f928: mov    r12,rdx
    0x278f92b: mov    r14,rsi
    0x278f92e: mov    r15,rdi
    0x278f931: call   1f8e490 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetStartingArgIndex()@plt>
    0x278f936: mov    ebp,eax
    0x278f938: mov    esi,0x1
    0x278f93d: mov    edx,0x1
    0x278f942: mov    rdi,r15
    0x278f945: call   1e902b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x278f94a: mov    rbx,rax
    0x278f94d: add    rbx,r12
    0x278f950: test   r14b,0x1
    0x278f954: je     278f95e
    0x278f956: mov    rax,QWORD PTR [rbx]
    0x278f959: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x278f95e: mov    rdi,r15
    0x278f961: mov    esi,ebp
    0x278f963: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278f968: mov    r12d,eax
    0x278f96b: add    ebp,0x1
    0x278f96e: mov    rdi,r15
    0x278f971: mov    esi,ebp
    0x278f973: call   1f994a0 <GameCore::GreatPersonIndividualTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonIndividualTypes>(lua_State*, int)@plt>
    0x278f978: mov    rdi,rbx
    0x278f97b: mov    esi,r12d
    0x278f97e: mov    edx,eax
    0x278f980: call   r14
    0x278f983: movzx  esi,al
    0x278f986: mov    rdi,r15
    0x278f989: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x278f98e: mov    eax,0x1
    0x278f993: pop    rbx
    0x278f994: pop    r12
    0x278f996: pop    r14
    0x278f998: pop    r15
    0x278f99a: pop    rbp
    0x278f99b: ret
    */
    xp2::unimplemented(0x278f920);
}

// XP2 pending 0x278f9a0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x278f9a0: push   rbp
    0x278f9a1: push   r15
    0x278f9a3: push   r14
    0x278f9a5: push   r13
    0x278f9a7: push   r12
    0x278f9a9: push   rbx
    0x278f9aa: push   rax
    0x278f9ab: mov    r13,rdx
    0x278f9ae: mov    r14,rsi
    0x278f9b1: mov    r15,rdi
    0x278f9b4: call   1f8e490 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetStartingArgIndex()@plt>
    0x278f9b9: mov    ebx,eax
    0x278f9bb: mov    esi,0x1
    0x278f9c0: mov    edx,0x1
    0x278f9c5: mov    rdi,r15
    0x278f9c8: call   1e902b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x278f9cd: mov    r12,rax
    0x278f9d0: add    r12,r13
    0x278f9d3: test   r14b,0x1
    0x278f9d7: je     278f9e2
    0x278f9d9: mov    rax,QWORD PTR [r12]
    0x278f9dd: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x278f9e2: mov    rdi,r15
    0x278f9e5: mov    esi,ebx
    0x278f9e7: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278f9ec: mov    r13d,eax
    0x278f9ef: lea    esi,[rbx+0x1]
    0x278f9f2: mov    rdi,r15
    0x278f9f5: call   1f994a0 <GameCore::GreatPersonIndividualTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonIndividualTypes>(lua_State*, int)@plt>
    0x278f9fa: mov    ebp,eax
    0x278f9fc: add    ebx,0x2
    0x278f9ff: mov    rdi,r15
    0x278fa02: mov    esi,ebx
    0x278fa04: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x278fa09: mov    rdi,r12
    0x278fa0c: mov    esi,r13d
    0x278fa0f: mov    edx,ebp
    0x278fa11: mov    ecx,eax
    0x278fa13: call   r14
    0x278fa16: mov    rdi,r15
    0x278fa19: mov    esi,eax
    0x278fa1b: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x278fa20: mov    eax,0x1
    0x278fa25: add    rsp,0x8
    0x278fa29: pop    rbx
    0x278fa2a: pop    r12
    0x278fa2c: pop    r13
    0x278fa2e: pop    r14
    0x278fa30: pop    r15
    0x278fa32: pop    rbp
    0x278fa33: ret
    */
    xp2::unimplemented(0x278f9a0);
}

// XP2 pending 0x278fa40
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x278fa40: push   rbp
    0x278fa41: push   r15
    0x278fa43: push   r14
    0x278fa45: push   r13
    0x278fa47: push   r12
    0x278fa49: push   rbx
    0x278fa4a: push   rax
    0x278fa4b: mov    r13,rdx
    0x278fa4e: mov    r14,rsi
    0x278fa51: mov    r15,rdi
    0x278fa54: call   1f8e490 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetStartingArgIndex()@plt>
    0x278fa59: mov    ebx,eax
    0x278fa5b: mov    esi,0x1
    0x278fa60: mov    edx,0x1
    0x278fa65: mov    rdi,r15
    0x278fa68: call   1e902b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x278fa6d: mov    r12,rax
    0x278fa70: add    r12,r13
    0x278fa73: test   r14b,0x1
    0x278fa77: je     278fa82
    0x278fa79: mov    rax,QWORD PTR [r12]
    0x278fa7d: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x278fa82: mov    rdi,r15
    0x278fa85: mov    esi,ebx
    0x278fa87: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278fa8c: mov    r13d,eax
    0x278fa8f: lea    esi,[rbx+0x1]
    0x278fa92: mov    rdi,r15
    0x278fa95: call   1f994a0 <GameCore::GreatPersonIndividualTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonIndividualTypes>(lua_State*, int)@plt>
    0x278fa9a: mov    ebp,eax
    0x278fa9c: add    ebx,0x2
    0x278fa9f: mov    rdi,r15
    0x278faa2: mov    esi,ebx
    0x278faa4: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x278faa9: mov    rdi,r12
    0x278faac: mov    esi,r13d
    0x278faaf: mov    edx,ebp
    0x278fab1: mov    ecx,eax
    0x278fab3: call   r14
    0x278fab6: movzx  esi,al
    0x278fab9: mov    rdi,r15
    0x278fabc: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x278fac1: mov    eax,0x1
    0x278fac6: add    rsp,0x8
    0x278faca: pop    rbx
    0x278facb: pop    r12
    0x278facd: pop    r13
    0x278facf: pop    r14
    0x278fad1: pop    r15
    0x278fad3: pop    rbp
    0x278fad4: ret
    */
    xp2::unimplemented(0x278fa40);
}

// XP2 pending 0x278fec0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HeroClassTypes (GameCore::Cache::Game::HeroesManager::*)(GameCore::UnitTypes) const"> func, xp2::Specialization<"GameCore::HeroClassTypes, GameCore::UnitTypes">) {
    /* XP2 assembly
    0x278fec0: push   rbp
    0x278fec1: push   r15
    0x278fec3: push   r14
    0x278fec5: push   r12
    0x278fec7: push   rbx
    0x278fec8: mov    r12,rdx
    0x278fecb: mov    rbx,rsi
    0x278fece: mov    r14,rdi
    0x278fed1: call   1e84e90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetStartingArgIndex()@plt>
    0x278fed6: mov    r15d,eax
    0x278fed9: mov    esi,0x1
    0x278fede: mov    edx,0x1
    0x278fee3: mov    rdi,r14
    0x278fee6: call   1f20bd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetInstance(lua_State*, int, bool)@plt>
    0x278feeb: mov    rbp,rax
    0x278feee: add    rbp,r12
    0x278fef1: test   bl,0x1
    0x278fef4: je     278feff
    0x278fef6: mov    rax,QWORD PTR [rbp+0x0]
    0x278fefa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x278feff: mov    rdi,r14
    0x278ff02: mov    esi,r15d
    0x278ff05: call   1f4b720 <GameCore::UnitTypes GameCore::Lua::Args::toValue<GameCore::UnitTypes>(lua_State*, int)@plt>
    0x278ff0a: mov    rdi,rbp
    0x278ff0d: mov    esi,eax
    0x278ff0f: call   rbx
    0x278ff11: mov    rdi,r14
    0x278ff14: mov    esi,eax
    0x278ff16: call   1e59660 <void GameCore::Lua::Args::pushValue<GameCore::HeroClassTypes>(lua_State*, GameCore::HeroClassTypes)@plt>
    0x278ff1b: mov    eax,0x1
    0x278ff20: pop    rbx
    0x278ff21: pop    r12
    0x278ff23: pop    r14
    0x278ff25: pop    r15
    0x278ff27: pop    rbp
    0x278ff28: ret
    */
    xp2::unimplemented(0x278fec0);
}

// XP2 pending 0x278ff50
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::HeroClassTypes)"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::HeroClassTypes">) {
    /* XP2 assembly
    0x278ff50: push   rbp
    0x278ff51: push   r15
    0x278ff53: push   r14
    0x278ff55: push   r12
    0x278ff57: push   rbx
    0x278ff58: mov    r12,rdx
    0x278ff5b: mov    r14,rsi
    0x278ff5e: mov    r15,rdi
    0x278ff61: call   1e84e90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetStartingArgIndex()@plt>
    0x278ff66: mov    ebp,eax
    0x278ff68: mov    esi,0x1
    0x278ff6d: mov    edx,0x1
    0x278ff72: mov    rdi,r15
    0x278ff75: call   1f20bd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetInstance(lua_State*, int, bool)@plt>
    0x278ff7a: mov    rbx,rax
    0x278ff7d: add    rbx,r12
    0x278ff80: test   r14b,0x1
    0x278ff84: je     278ff8e
    0x278ff86: mov    rax,QWORD PTR [rbx]
    0x278ff89: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x278ff8e: mov    rdi,r15
    0x278ff91: mov    esi,ebp
    0x278ff93: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x278ff98: mov    r12d,eax
    0x278ff9b: add    ebp,0x1
    0x278ff9e: mov    rdi,r15
    0x278ffa1: mov    esi,ebp
    0x278ffa3: call   1f96390 <GameCore::HeroClassTypes GameCore::Lua::Args::toValue<GameCore::HeroClassTypes>(lua_State*, int)@plt>
    0x278ffa8: mov    rdi,rbx
    0x278ffab: mov    esi,r12d
    0x278ffae: mov    edx,eax
    0x278ffb0: call   r14
    0x278ffb3: movzx  esi,al
    0x278ffb6: mov    rdi,r15
    0x278ffb9: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x278ffbe: mov    eax,0x1
    0x278ffc3: pop    rbx
    0x278ffc4: pop    r12
    0x278ffc6: pop    r14
    0x278ffc8: pop    r15
    0x278ffca: pop    rbp
    0x278ffcb: ret
    */
    xp2::unimplemented(0x278ff50);
}

// XP2 pending 0x278ffe0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Game::HeroesManager::*)(GameCore::HeroClassTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::HeroClassTypes">) {
    /* XP2 assembly
    0x278ffe0: push   rbp
    0x278ffe1: push   r15
    0x278ffe3: push   r14
    0x278ffe5: push   r12
    0x278ffe7: push   rbx
    0x278ffe8: mov    r12,rdx
    0x278ffeb: mov    rbx,rsi
    0x278ffee: mov    r14,rdi
    0x278fff1: call   1e84e90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetStartingArgIndex()@plt>
    0x278fff6: mov    r15d,eax
    0x278fff9: mov    esi,0x1
    0x278fffe: mov    edx,0x1
    0x2790003: mov    rdi,r14
    0x2790006: call   1f20bd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::GetInstance(lua_State*, int, bool)@plt>
    0x279000b: mov    rbp,rax
    0x279000e: add    rbp,r12
    0x2790011: test   bl,0x1
    0x2790014: je     279001f
    0x2790016: mov    rax,QWORD PTR [rbp+0x0]
    0x279001a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x279001f: mov    rdi,r14
    0x2790022: mov    esi,r15d
    0x2790025: call   1f96390 <GameCore::HeroClassTypes GameCore::Lua::Args::toValue<GameCore::HeroClassTypes>(lua_State*, int)@plt>
    0x279002a: mov    rdi,rbp
    0x279002d: mov    esi,eax
    0x279002f: call   rbx
    0x2790031: mov    rdi,r14
    0x2790034: mov    esi,eax
    0x2790036: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x279003b: mov    eax,0x1
    0x2790040: pop    rbx
    0x2790041: pop    r12
    0x2790043: pop    r14
    0x2790045: pop    r15
    0x2790047: pop    rbp
    0x2790048: ret
    */
    xp2::unimplemented(0x278ffe0);
}

// XP2 pending 0x2792af0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::MomentTypes (GameCore::Cache::Game::History::Manager::*)(int) const"> func, xp2::Specialization<"GameCore::MomentTypes, int">) {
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
    xp2::unimplemented(0x2792af0);
}

// XP2 pending 0x2792b80
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::History::Manager::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x2792b80);
}

// XP2 pending 0x2796710
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Religion::*)(GameCore::ReligionTypes) const"> func, xp2::Specialization<"bool, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2796710: push   rbp
    0x2796711: push   r15
    0x2796713: push   r14
    0x2796715: push   r12
    0x2796717: push   rbx
    0x2796718: mov    r12,rdx
    0x279671b: mov    rbx,rsi
    0x279671e: mov    r14,rdi
    0x2796721: call   1e46bc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetStartingArgIndex()@plt>
    0x2796726: mov    r15d,eax
    0x2796729: mov    esi,0x1
    0x279672e: mov    edx,0x1
    0x2796733: mov    rdi,r14
    0x2796736: call   1e9c7e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x279673b: mov    rbp,rax
    0x279673e: add    rbp,r12
    0x2796741: test   bl,0x1
    0x2796744: je     279674f
    0x2796746: mov    rax,QWORD PTR [rbp+0x0]
    0x279674a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x279674f: mov    rdi,r14
    0x2796752: mov    esi,r15d
    0x2796755: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x279675a: mov    rdi,rbp
    0x279675d: mov    esi,eax
    0x279675f: call   rbx
    0x2796761: movzx  esi,al
    0x2796764: mov    rdi,r14
    0x2796767: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x279676c: mov    eax,0x1
    0x2796771: pop    rbx
    0x2796772: pop    r12
    0x2796774: pop    r14
    0x2796776: pop    r15
    0x2796778: pop    rbp
    0x2796779: ret
    */
    xp2::unimplemented(0x2796710);
}

// XP2 pending 0x2796790
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Religion::*)(GameCore::ReligionTypes, GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::ReligionTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2796790: push   rbp
    0x2796791: push   r15
    0x2796793: push   r14
    0x2796795: push   r12
    0x2796797: push   rbx
    0x2796798: mov    r12,rdx
    0x279679b: mov    r14,rsi
    0x279679e: mov    r15,rdi
    0x27967a1: call   1e46bc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetStartingArgIndex()@plt>
    0x27967a6: mov    ebp,eax
    0x27967a8: mov    esi,0x1
    0x27967ad: mov    edx,0x1
    0x27967b2: mov    rdi,r15
    0x27967b5: call   1e9c7e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27967ba: mov    rbx,rax
    0x27967bd: add    rbx,r12
    0x27967c0: test   r14b,0x1
    0x27967c4: je     27967ce
    0x27967c6: mov    rax,QWORD PTR [rbx]
    0x27967c9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27967ce: mov    rdi,r15
    0x27967d1: mov    esi,ebp
    0x27967d3: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x27967d8: mov    r12d,eax
    0x27967db: add    ebp,0x1
    0x27967de: mov    rdi,r15
    0x27967e1: mov    esi,ebp
    0x27967e3: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27967e8: mov    rdi,rbx
    0x27967eb: mov    esi,r12d
    0x27967ee: mov    edx,eax
    0x27967f0: call   r14
    0x27967f3: movzx  esi,al
    0x27967f6: mov    rdi,r15
    0x27967f9: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27967fe: mov    eax,0x1
    0x2796803: pop    rbx
    0x2796804: pop    r12
    0x2796806: pop    r14
    0x2796808: pop    r15
    0x279680a: pop    rbp
    0x279680b: ret
    */
    xp2::unimplemented(0x2796790);
}

// XP2 pending 0x2796810
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes) const"> func, xp2::Specialization<"bool, GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x2796810: push   rbp
    0x2796811: push   r15
    0x2796813: push   r14
    0x2796815: push   r12
    0x2796817: push   rbx
    0x2796818: mov    r12,rdx
    0x279681b: mov    rbx,rsi
    0x279681e: mov    r14,rdi
    0x2796821: call   1e46bc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetStartingArgIndex()@plt>
    0x2796826: mov    r15d,eax
    0x2796829: mov    esi,0x1
    0x279682e: mov    edx,0x1
    0x2796833: mov    rdi,r14
    0x2796836: call   1e9c7e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x279683b: mov    rbp,rax
    0x279683e: add    rbp,r12
    0x2796841: test   bl,0x1
    0x2796844: je     279684f
    0x2796846: mov    rax,QWORD PTR [rbp+0x0]
    0x279684a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x279684f: mov    rdi,r14
    0x2796852: mov    esi,r15d
    0x2796855: call   1e049a0 <GameCore::BeliefTypes GameCore::Lua::Args::toValue<GameCore::BeliefTypes>(lua_State*, int)@plt>
    0x279685a: mov    rdi,rbp
    0x279685d: mov    esi,eax
    0x279685f: call   rbx
    0x2796861: movzx  esi,al
    0x2796864: mov    rdi,r14
    0x2796867: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x279686c: mov    eax,0x1
    0x2796871: pop    rbx
    0x2796872: pop    r12
    0x2796874: pop    r14
    0x2796876: pop    r15
    0x2796878: pop    rbp
    0x2796879: ret
    */
    xp2::unimplemented(0x2796810);
}

// XP2 pending 0x2796890
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const"> func, xp2::Specialization<"bool, GameCore::BeliefTypes, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2796890: push   rbp
    0x2796891: push   r15
    0x2796893: push   r14
    0x2796895: push   r12
    0x2796897: push   rbx
    0x2796898: mov    r12,rdx
    0x279689b: mov    r14,rsi
    0x279689e: mov    r15,rdi
    0x27968a1: call   1e46bc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetStartingArgIndex()@plt>
    0x27968a6: mov    ebp,eax
    0x27968a8: mov    esi,0x1
    0x27968ad: mov    edx,0x1
    0x27968b2: mov    rdi,r15
    0x27968b5: call   1e9c7e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27968ba: mov    rbx,rax
    0x27968bd: add    rbx,r12
    0x27968c0: test   r14b,0x1
    0x27968c4: je     27968ce
    0x27968c6: mov    rax,QWORD PTR [rbx]
    0x27968c9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27968ce: mov    rdi,r15
    0x27968d1: mov    esi,ebp
    0x27968d3: call   1e049a0 <GameCore::BeliefTypes GameCore::Lua::Args::toValue<GameCore::BeliefTypes>(lua_State*, int)@plt>
    0x27968d8: mov    r12d,eax
    0x27968db: add    ebp,0x1
    0x27968de: mov    rdi,r15
    0x27968e1: mov    esi,ebp
    0x27968e3: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x27968e8: mov    rdi,rbx
    0x27968eb: mov    esi,r12d
    0x27968ee: mov    edx,eax
    0x27968f0: call   r14
    0x27968f3: movzx  esi,al
    0x27968f6: mov    rdi,r15
    0x27968f9: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27968fe: mov    eax,0x1
    0x2796903: pop    rbx
    0x2796904: pop    r12
    0x2796906: pop    r14
    0x2796908: pop    r15
    0x279690a: pop    rbp
    0x279690b: ret
    */
    xp2::unimplemented(0x2796890);
}

// XP2 pending 0x2796910
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::Religion::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2796910: push   r15
    0x2796912: push   r14
    0x2796914: push   rbx
    0x2796915: mov    r15,rdx
    0x2796918: mov    rbx,rsi
    0x279691b: mov    r14,rdi
    0x279691e: mov    esi,0x1
    0x2796923: mov    edx,0x1
    0x2796928: call   1e9c7e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x279692d: add    rax,r15
    0x2796930: test   bl,0x1
    0x2796933: je     279693d
    0x2796935: mov    rcx,QWORD PTR [rax]
    0x2796938: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x279693d: mov    rdi,rax
    0x2796940: call   rbx
    0x2796942: mov    rdi,r14
    0x2796945: mov    esi,eax
    0x2796947: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x279694c: mov    eax,0x1
    0x2796951: pop    rbx
    0x2796952: pop    r14
    0x2796954: pop    r15
    0x2796956: ret
    */
    xp2::unimplemented(0x2796910);
}

// XP2 pending 0x27974a0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Governor::Instance::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x27974a0: push   r15
    0x27974a2: push   r14
    0x27974a4: push   rbx
    0x27974a5: mov    r15,rdx
    0x27974a8: mov    rbx,rsi
    0x27974ab: mov    r14,rdi
    0x27974ae: mov    esi,0x1
    0x27974b3: mov    edx,0x1
    0x27974b8: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27974bd: add    rax,r15
    0x27974c0: test   bl,0x1
    0x27974c3: je     27974cd
    0x27974c5: mov    rcx,QWORD PTR [rax]
    0x27974c8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27974cd: mov    rdi,rax
    0x27974d0: call   rbx
    0x27974d2: mov    rdi,r14
    0x27974d5: mov    esi,eax
    0x27974d7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27974dc: mov    eax,0x1
    0x27974e1: pop    rbx
    0x27974e2: pop    r14
    0x27974e4: pop    r15
    0x27974e6: ret
    */
    xp2::unimplemented(0x27974a0);
}

// XP2 pending 0x2797500
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Governor::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2797500: push   r15
    0x2797502: push   r14
    0x2797504: push   rbx
    0x2797505: mov    r15,rdx
    0x2797508: mov    rbx,rsi
    0x279750b: mov    r14,rdi
    0x279750e: mov    esi,0x1
    0x2797513: mov    edx,0x1
    0x2797518: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x279751d: add    rax,r15
    0x2797520: test   bl,0x1
    0x2797523: je     279752d
    0x2797525: mov    rcx,QWORD PTR [rax]
    0x2797528: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x279752d: mov    rdi,rax
    0x2797530: call   rbx
    0x2797532: mov    rdi,r14
    0x2797535: mov    esi,eax
    0x2797537: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x279753c: mov    eax,0x1
    0x2797541: pop    rbx
    0x2797542: pop    r14
    0x2797544: pop    r15
    0x2797546: ret
    */
    xp2::unimplemented(0x2797500);
}

// XP2 pending 0x2797560
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Cache::Governor::Instance::*)() const"> func, xp2::Specialization<"const char *">) {
    /* XP2 assembly
    0x2797560: push   r15
    0x2797562: push   r14
    0x2797564: push   rbx
    0x2797565: mov    r15,rdx
    0x2797568: mov    rbx,rsi
    0x279756b: mov    r14,rdi
    0x279756e: mov    esi,0x1
    0x2797573: mov    edx,0x1
    0x2797578: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x279757d: add    rax,r15
    0x2797580: test   bl,0x1
    0x2797583: je     279758d
    0x2797585: mov    rcx,QWORD PTR [rax]
    0x2797588: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x279758d: mov    rdi,rax
    0x2797590: call   rbx
    0x2797592: mov    rdi,r14
    0x2797595: mov    rsi,rax
    0x2797598: call   1f02ae0 <void GameCore::Lua::Args::pushValue<char const*>(lua_State*, char const*)@plt>
    0x279759d: mov    eax,0x1
    0x27975a2: pop    rbx
    0x27975a3: pop    r14
    0x27975a5: pop    r15
    0x27975a7: ret
    */
    xp2::unimplemented(0x2797560);
}

// XP2 pending 0x27975c0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GovernorTypes (GameCore::Cache::Governor::Instance::*)() const"> func, xp2::Specialization<"GameCore::GovernorTypes">) {
    /* XP2 assembly
    0x27975c0: push   r15
    0x27975c2: push   r14
    0x27975c4: push   rbx
    0x27975c5: mov    r15,rdx
    0x27975c8: mov    rbx,rsi
    0x27975cb: mov    r14,rdi
    0x27975ce: mov    esi,0x1
    0x27975d3: mov    edx,0x1
    0x27975d8: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27975dd: add    rax,r15
    0x27975e0: test   bl,0x1
    0x27975e3: je     27975ed
    0x27975e5: mov    rcx,QWORD PTR [rax]
    0x27975e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27975ed: mov    rdi,rax
    0x27975f0: call   rbx
    0x27975f2: mov    rdi,r14
    0x27975f5: mov    esi,eax
    0x27975f7: call   1f11650 <void GameCore::Lua::Args::pushValue<GameCore::GovernorTypes>(lua_State*, GameCore::GovernorTypes)@plt>
    0x27975fc: mov    eax,0x1
    0x2797601: pop    rbx
    0x2797602: pop    r14
    0x2797604: pop    r15
    0x2797606: ret
    */
    xp2::unimplemented(0x27975c0);
}

// XP2 pending 0x2797650
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Governor::Instance::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2797650: push   r15
    0x2797652: push   r14
    0x2797654: push   rbx
    0x2797655: mov    r15,rdx
    0x2797658: mov    rbx,rsi
    0x279765b: mov    r14,rdi
    0x279765e: mov    esi,0x1
    0x2797663: mov    edx,0x1
    0x2797668: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x279766d: add    rax,r15
    0x2797670: test   bl,0x1
    0x2797673: je     279767d
    0x2797675: mov    rcx,QWORD PTR [rax]
    0x2797678: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x279767d: mov    rdi,rax
    0x2797680: call   rbx
    0x2797682: movzx  esi,al
    0x2797685: mov    rdi,r14
    0x2797688: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x279768d: mov    eax,0x1
    0x2797692: pop    rbx
    0x2797693: pop    r14
    0x2797695: pop    r15
    0x2797697: ret
    */
    xp2::unimplemented(0x2797650);
}

// XP2 pending 0x27996c0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Map::Instance::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x27996c0: push   r15
    0x27996c2: push   r14
    0x27996c4: push   rbx
    0x27996c5: mov    r15,rdx
    0x27996c8: mov    rbx,rsi
    0x27996cb: mov    r14,rdi
    0x27996ce: call   1f648a0 <GameCore::Cache::Lua::IMap::GetInstance(lua_State*, int)@plt>
    0x27996d3: add    rax,r15
    0x27996d6: test   bl,0x1
    0x27996d9: je     27996e3
    0x27996db: mov    rcx,QWORD PTR [rax]
    0x27996de: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27996e3: mov    rdi,rax
    0x27996e6: call   rbx
    0x27996e8: mov    rdi,r14
    0x27996eb: mov    esi,eax
    0x27996ed: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27996f2: mov    eax,0x1
    0x27996f7: pop    rbx
    0x27996f8: pop    r14
    0x27996fa: pop    r15
    0x27996fc: ret
    */
    xp2::unimplemented(0x27996c0);
}

// XP2 pending 0x27a10c0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x27a10c0: push   r15
    0x27a10c2: push   r14
    0x27a10c4: push   rbx
    0x27a10c5: sub    rsp,0x10
    0x27a10c9: mov    r15,rdx
    0x27a10cc: mov    rbx,rsi
    0x27a10cf: mov    r14,rdi
    0x27a10d2: mov    esi,0x1
    0x27a10d7: mov    edx,0x1
    0x27a10dc: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a10e1: add    rax,r15
    0x27a10e4: test   bl,0x1
    0x27a10e7: je     27a10f1
    0x27a10e9: mov    rcx,QWORD PTR [rax]
    0x27a10ec: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a10f1: lea    r15,[rsp+0x8]
    0x27a10f6: mov    rdi,r15
    0x27a10f9: mov    rsi,rax
    0x27a10fc: call   rbx
    0x27a10fe: mov    rdi,r14
    0x27a1101: mov    rsi,r15
    0x27a1104: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27a1109: mov    eax,0x1
    0x27a110e: add    rsp,0x10
    0x27a1112: pop    rbx
    0x27a1113: pop    r14
    0x27a1115: pop    r15
    0x27a1117: ret
    */
    xp2::unimplemented(0x27a10c0);
}

// XP2 pending 0x27a1120
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"std::__1::basic_string<char>">) {
    /* XP2 assembly
    0x27a1120: push   r15
    0x27a1122: push   r14
    0x27a1124: push   rbx
    0x27a1125: sub    rsp,0x20
    0x27a1129: mov    r15,rdx
    0x27a112c: mov    rbx,rsi
    0x27a112f: mov    r14,rdi
    0x27a1132: mov    esi,0x1
    0x27a1137: mov    edx,0x1
    0x27a113c: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a1141: add    rax,r15
    0x27a1144: test   bl,0x1
    0x27a1147: je     27a1151
    0x27a1149: mov    rcx,QWORD PTR [rax]
    0x27a114c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a1151: lea    r15,[rsp+0x8]
    0x27a1156: mov    rdi,r15
    0x27a1159: mov    rsi,rax
    0x27a115c: call   rbx
    0x27a115e: mov    rdi,r14
    0x27a1161: mov    rsi,r15
    0x27a1164: call   1e80160 <void GameCore::Lua::Args::pushValue<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >)@plt>
    0x27a1169: lea    rdi,[rsp+0x8]
    0x27a116e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27a1173: mov    eax,0x1
    0x27a1178: add    rsp,0x20
    0x27a117c: pop    rbx
    0x27a117d: pop    r14
    0x27a117f: pop    r15
    0x27a1181: ret
    0x27a1182: mov    rbx,rax
    0x27a1185: lea    rdi,[rsp+0x8]
    0x27a118a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27a118f: mov    rdi,rbx
    0x27a1192: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a1120);
}

// XP2 pending 0x27a11c0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x27a11c0: push   r15
    0x27a11c2: push   r14
    0x27a11c4: push   rbx
    0x27a11c5: mov    r15,rdx
    0x27a11c8: mov    rbx,rsi
    0x27a11cb: mov    r14,rdi
    0x27a11ce: mov    esi,0x1
    0x27a11d3: mov    edx,0x1
    0x27a11d8: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a11dd: add    rax,r15
    0x27a11e0: test   bl,0x1
    0x27a11e3: je     27a11ed
    0x27a11e5: mov    rcx,QWORD PTR [rax]
    0x27a11e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a11ed: mov    rdi,rax
    0x27a11f0: call   rbx
    0x27a11f2: mov    rdi,r14
    0x27a11f5: mov    esi,eax
    0x27a11f7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a11fc: mov    eax,0x1
    0x27a1201: pop    rbx
    0x27a1202: pop    r14
    0x27a1204: pop    r15
    0x27a1206: ret
    */
    xp2::unimplemented(0x27a11c0);
}

// XP2 pending 0x27a1210
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27a1210: push   rbp
    0x27a1211: push   r15
    0x27a1213: push   r14
    0x27a1215: push   r12
    0x27a1217: push   rbx
    0x27a1218: mov    r12,rdx
    0x27a121b: mov    rbx,rsi
    0x27a121e: mov    r14,rdi
    0x27a1221: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x27a1226: mov    r15d,eax
    0x27a1229: mov    esi,0x1
    0x27a122e: mov    edx,0x1
    0x27a1233: mov    rdi,r14
    0x27a1236: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a123b: mov    rbp,rax
    0x27a123e: add    rbp,r12
    0x27a1241: test   bl,0x1
    0x27a1244: je     27a124f
    0x27a1246: mov    rax,QWORD PTR [rbp+0x0]
    0x27a124a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a124f: mov    rdi,r14
    0x27a1252: mov    esi,r15d
    0x27a1255: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a125a: mov    rdi,rbp
    0x27a125d: mov    esi,eax
    0x27a125f: call   rbx
    0x27a1261: mov    rdi,r14
    0x27a1264: mov    esi,eax
    0x27a1266: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a126b: mov    eax,0x1
    0x27a1270: pop    rbx
    0x27a1271: pop    r12
    0x27a1273: pop    r14
    0x27a1275: pop    r15
    0x27a1277: pop    rbp
    0x27a1278: ret
    */
    xp2::unimplemented(0x27a1210);
}

// XP2 pending 0x27a1290
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x27a1290: push   r15
    0x27a1292: push   r14
    0x27a1294: push   rbx
    0x27a1295: mov    r15,rdx
    0x27a1298: mov    rbx,rsi
    0x27a129b: mov    r14,rdi
    0x27a129e: mov    esi,0x1
    0x27a12a3: mov    edx,0x1
    0x27a12a8: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a12ad: add    rax,r15
    0x27a12b0: test   bl,0x1
    0x27a12b3: je     27a12bd
    0x27a12b5: mov    rcx,QWORD PTR [rax]
    0x27a12b8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a12bd: mov    rdi,rax
    0x27a12c0: call   rbx
    0x27a12c2: movzx  esi,al
    0x27a12c5: mov    rdi,r14
    0x27a12c8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a12cd: mov    eax,0x1
    0x27a12d2: pop    rbx
    0x27a12d3: pop    r14
    0x27a12d5: pop    r15
    0x27a12d7: ret
    */
    xp2::unimplemented(0x27a1290);
}

// XP2 pending 0x27a12f0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentTypes) const"> func, xp2::Specialization<"int, GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x27a12f0: push   rbp
    0x27a12f1: push   r15
    0x27a12f3: push   r14
    0x27a12f5: push   r12
    0x27a12f7: push   rbx
    0x27a12f8: mov    r12,rdx
    0x27a12fb: mov    rbx,rsi
    0x27a12fe: mov    r14,rdi
    0x27a1301: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x27a1306: mov    r15d,eax
    0x27a1309: mov    esi,0x1
    0x27a130e: mov    edx,0x1
    0x27a1313: mov    rdi,r14
    0x27a1316: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a131b: mov    rbp,rax
    0x27a131e: add    rbp,r12
    0x27a1321: test   bl,0x1
    0x27a1324: je     27a132f
    0x27a1326: mov    rax,QWORD PTR [rbp+0x0]
    0x27a132a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a132f: mov    rdi,r14
    0x27a1332: mov    esi,r15d
    0x27a1335: call   1f04020 <GameCore::GovernmentTypes GameCore::Lua::Args::toValue<GameCore::GovernmentTypes>(lua_State*, int)@plt>
    0x27a133a: mov    rdi,rbp
    0x27a133d: mov    esi,eax
    0x27a133f: call   rbx
    0x27a1341: mov    rdi,r14
    0x27a1344: mov    esi,eax
    0x27a1346: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a134b: mov    eax,0x1
    0x27a1350: pop    rbx
    0x27a1351: pop    r12
    0x27a1353: pop    r14
    0x27a1355: pop    r15
    0x27a1357: pop    rbp
    0x27a1358: ret
    */
    xp2::unimplemented(0x27a12f0);
}

// XP2 pending 0x27a1370
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const"> func, xp2::Specialization<"bool, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x27a1370: push   rbp
    0x27a1371: push   r15
    0x27a1373: push   r14
    0x27a1375: push   r12
    0x27a1377: push   rbx
    0x27a1378: mov    r12,rdx
    0x27a137b: mov    rbx,rsi
    0x27a137e: mov    r14,rdi
    0x27a1381: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x27a1386: mov    r15d,eax
    0x27a1389: mov    esi,0x1
    0x27a138e: mov    edx,0x1
    0x27a1393: mov    rdi,r14
    0x27a1396: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a139b: mov    rbp,rax
    0x27a139e: add    rbp,r12
    0x27a13a1: test   bl,0x1
    0x27a13a4: je     27a13af
    0x27a13a6: mov    rax,QWORD PTR [rbp+0x0]
    0x27a13aa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a13af: mov    rdi,r14
    0x27a13b2: mov    esi,r15d
    0x27a13b5: call   1e805a0 <GameCore::CivicTypes GameCore::Lua::Args::toValue<GameCore::CivicTypes>(lua_State*, int)@plt>
    0x27a13ba: mov    rdi,rbp
    0x27a13bd: mov    esi,eax
    0x27a13bf: call   rbx
    0x27a13c1: movzx  esi,al
    0x27a13c4: mov    rdi,r14
    0x27a13c7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a13cc: mov    eax,0x1
    0x27a13d1: pop    rbx
    0x27a13d2: pop    r12
    0x27a13d4: pop    r14
    0x27a13d6: pop    r15
    0x27a13d8: pop    rbp
    0x27a13d9: ret
    */
    xp2::unimplemented(0x27a1370);
}

// XP2 pending 0x27a13f0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x27a13f0: push   rbp
    0x27a13f1: push   r15
    0x27a13f3: push   r14
    0x27a13f5: push   r12
    0x27a13f7: push   rbx
    0x27a13f8: sub    rsp,0x10
    0x27a13fc: mov    r12,rdx
    0x27a13ff: mov    rbx,rsi
    0x27a1402: mov    r14,rdi
    0x27a1405: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x27a140a: mov    r15d,eax
    0x27a140d: mov    esi,0x1
    0x27a1412: mov    edx,0x1
    0x27a1417: mov    rdi,r14
    0x27a141a: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a141f: mov    rbp,rax
    0x27a1422: add    rbp,r12
    0x27a1425: test   bl,0x1
    0x27a1428: je     27a1433
    0x27a142a: mov    rax,QWORD PTR [rbp+0x0]
    0x27a142e: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a1433: mov    rdi,r14
    0x27a1436: mov    esi,r15d
    0x27a1439: call   1e805a0 <GameCore::CivicTypes GameCore::Lua::Args::toValue<GameCore::CivicTypes>(lua_State*, int)@plt>
    0x27a143e: lea    r15,[rsp+0x8]
    0x27a1443: mov    rdi,r15
    0x27a1446: mov    rsi,rbp
    0x27a1449: mov    edx,eax
    0x27a144b: call   rbx
    0x27a144d: mov    rdi,r14
    0x27a1450: mov    rsi,r15
    0x27a1453: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27a1458: mov    eax,0x1
    0x27a145d: add    rsp,0x10
    0x27a1461: pop    rbx
    0x27a1462: pop    r12
    0x27a1464: pop    r14
    0x27a1466: pop    r15
    0x27a1468: pop    rbp
    0x27a1469: ret
    */
    xp2::unimplemented(0x27a13f0);
}

// XP2 pending 0x27a14c0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const"> func, xp2::Specialization<"int, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x27a14c0: push   rbp
    0x27a14c1: push   r15
    0x27a14c3: push   r14
    0x27a14c5: push   r12
    0x27a14c7: push   rbx
    0x27a14c8: mov    r12,rdx
    0x27a14cb: mov    rbx,rsi
    0x27a14ce: mov    r14,rdi
    0x27a14d1: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x27a14d6: mov    r15d,eax
    0x27a14d9: mov    esi,0x1
    0x27a14de: mov    edx,0x1
    0x27a14e3: mov    rdi,r14
    0x27a14e6: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a14eb: mov    rbp,rax
    0x27a14ee: add    rbp,r12
    0x27a14f1: test   bl,0x1
    0x27a14f4: je     27a14ff
    0x27a14f6: mov    rax,QWORD PTR [rbp+0x0]
    0x27a14fa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a14ff: mov    rdi,r14
    0x27a1502: mov    esi,r15d
    0x27a1505: call   1e805a0 <GameCore::CivicTypes GameCore::Lua::Args::toValue<GameCore::CivicTypes>(lua_State*, int)@plt>
    0x27a150a: mov    rdi,rbp
    0x27a150d: mov    esi,eax
    0x27a150f: call   rbx
    0x27a1511: mov    rdi,r14
    0x27a1514: mov    esi,eax
    0x27a1516: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a151b: mov    eax,0x1
    0x27a1520: pop    rbx
    0x27a1521: pop    r12
    0x27a1523: pop    r14
    0x27a1525: pop    r15
    0x27a1527: pop    rbp
    0x27a1528: ret
    */
    xp2::unimplemented(0x27a14c0);
}

// XP2 pending 0x27a1570
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Culture::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"bool, GameCore::TechTypes">) {
    /* XP2 assembly
    0x27a1570: push   rbp
    0x27a1571: push   r15
    0x27a1573: push   r14
    0x27a1575: push   r12
    0x27a1577: push   rbx
    0x27a1578: mov    r12,rdx
    0x27a157b: mov    rbx,rsi
    0x27a157e: mov    r14,rdi
    0x27a1581: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x27a1586: mov    r15d,eax
    0x27a1589: mov    esi,0x1
    0x27a158e: mov    edx,0x1
    0x27a1593: mov    rdi,r14
    0x27a1596: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a159b: mov    rbp,rax
    0x27a159e: add    rbp,r12
    0x27a15a1: test   bl,0x1
    0x27a15a4: je     27a15af
    0x27a15a6: mov    rax,QWORD PTR [rbp+0x0]
    0x27a15aa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a15af: mov    rdi,r14
    0x27a15b2: mov    esi,r15d
    0x27a15b5: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x27a15ba: mov    rdi,rbp
    0x27a15bd: mov    esi,eax
    0x27a15bf: call   rbx
    0x27a15c1: movzx  esi,al
    0x27a15c4: mov    rdi,r14
    0x27a15c7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a15cc: mov    eax,0x1
    0x27a15d1: pop    rbx
    0x27a15d2: pop    r12
    0x27a15d4: pop    r14
    0x27a15d6: pop    r15
    0x27a15d8: pop    rbp
    0x27a15d9: ret
    */
    xp2::unimplemented(0x27a1570);
}

// XP2 pending 0x27a1630
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::CivicTypes (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"GameCore::CivicTypes">) {
    /* XP2 assembly
    0x27a1630: push   r15
    0x27a1632: push   r14
    0x27a1634: push   rbx
    0x27a1635: mov    r15,rdx
    0x27a1638: mov    rbx,rsi
    0x27a163b: mov    r14,rdi
    0x27a163e: mov    esi,0x1
    0x27a1643: mov    edx,0x1
    0x27a1648: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a164d: add    rax,r15
    0x27a1650: test   bl,0x1
    0x27a1653: je     27a165d
    0x27a1655: mov    rcx,QWORD PTR [rax]
    0x27a1658: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a165d: mov    rdi,rax
    0x27a1660: call   rbx
    0x27a1662: mov    rdi,r14
    0x27a1665: mov    esi,eax
    0x27a1667: call   1eb2730 <void GameCore::Lua::Args::pushValue<GameCore::CivicTypes>(lua_State*, GameCore::CivicTypes)@plt>
    0x27a166c: mov    eax,0x1
    0x27a1671: pop    rbx
    0x27a1672: pop    r14
    0x27a1674: pop    r15
    0x27a1676: ret
    */
    xp2::unimplemented(0x27a1630);
}

// XP2 pending 0x27a1690
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Cache::Player::Culture::*)(bool)"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x27a1690: push   rbp
    0x27a1691: push   r15
    0x27a1693: push   r14
    0x27a1695: push   r12
    0x27a1697: push   rbx
    0x27a1698: mov    r12,rdx
    0x27a169b: mov    rbx,rsi
    0x27a169e: mov    r14,rdi
    0x27a16a1: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x27a16a6: mov    r15d,eax
    0x27a16a9: mov    esi,0x1
    0x27a16ae: mov    edx,0x1
    0x27a16b3: mov    rdi,r14
    0x27a16b6: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a16bb: mov    rbp,rax
    0x27a16be: add    rbp,r12
    0x27a16c1: test   bl,0x1
    0x27a16c4: je     27a16cf
    0x27a16c6: mov    rax,QWORD PTR [rbp+0x0]
    0x27a16ca: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a16cf: mov    rdi,r14
    0x27a16d2: mov    esi,r15d
    0x27a16d5: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x27a16da: movzx  esi,al
    0x27a16dd: mov    rdi,rbp
    0x27a16e0: call   rbx
    0x27a16e2: xor    eax,eax
    0x27a16e4: pop    rbx
    0x27a16e5: pop    r12
    0x27a16e7: pop    r14
    0x27a16e9: pop    r15
    0x27a16eb: pop    rbp
    0x27a16ec: ret
    */
    xp2::unimplemented(0x27a1690);
}

// XP2 pending 0x27a16f0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const"> func, xp2::Specialization<"int, GameCore::GovernmentBonusTypes">) {
    /* XP2 assembly
    0x27a16f0: push   rbp
    0x27a16f1: push   r15
    0x27a16f3: push   r14
    0x27a16f5: push   r12
    0x27a16f7: push   rbx
    0x27a16f8: mov    r12,rdx
    0x27a16fb: mov    rbx,rsi
    0x27a16fe: mov    r14,rdi
    0x27a1701: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x27a1706: mov    r15d,eax
    0x27a1709: mov    esi,0x1
    0x27a170e: mov    edx,0x1
    0x27a1713: mov    rdi,r14
    0x27a1716: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a171b: mov    rbp,rax
    0x27a171e: add    rbp,r12
    0x27a1721: test   bl,0x1
    0x27a1724: je     27a172f
    0x27a1726: mov    rax,QWORD PTR [rbp+0x0]
    0x27a172a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a172f: mov    rdi,r14
    0x27a1732: mov    esi,r15d
    0x27a1735: call   1e8a3a0 <GameCore::GovernmentBonusTypes GameCore::Lua::Args::toValue<GameCore::GovernmentBonusTypes>(lua_State*, int)@plt>
    0x27a173a: mov    rdi,rbp
    0x27a173d: mov    esi,eax
    0x27a173f: call   rbx
    0x27a1741: mov    rdi,r14
    0x27a1744: mov    esi,eax
    0x27a1746: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a174b: mov    eax,0x1
    0x27a1750: pop    rbx
    0x27a1751: pop    r12
    0x27a1753: pop    r14
    0x27a1755: pop    r15
    0x27a1757: pop    rbp
    0x27a1758: ret
    */
    xp2::unimplemented(0x27a16f0);
}

// XP2 pending 0x27a1770
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(int) const"> func, xp2::Specialization<"int, int">) {
    /* XP2 assembly
    0x27a1770: push   rbp
    0x27a1771: push   r15
    0x27a1773: push   r14
    0x27a1775: push   r12
    0x27a1777: push   rbx
    0x27a1778: mov    r12,rdx
    0x27a177b: mov    rbx,rsi
    0x27a177e: mov    r14,rdi
    0x27a1781: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x27a1786: mov    r15d,eax
    0x27a1789: mov    esi,0x1
    0x27a178e: mov    edx,0x1
    0x27a1793: mov    rdi,r14
    0x27a1796: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a179b: mov    rbp,rax
    0x27a179e: add    rbp,r12
    0x27a17a1: test   bl,0x1
    0x27a17a4: je     27a17af
    0x27a17a6: mov    rax,QWORD PTR [rbp+0x0]
    0x27a17aa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a17af: mov    rdi,r14
    0x27a17b2: mov    esi,r15d
    0x27a17b5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x27a17ba: mov    rdi,rbp
    0x27a17bd: mov    esi,eax
    0x27a17bf: call   rbx
    0x27a17c1: mov    rdi,r14
    0x27a17c4: mov    esi,eax
    0x27a17c6: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a17cb: mov    eax,0x1
    0x27a17d0: pop    rbx
    0x27a17d1: pop    r12
    0x27a17d3: pop    r14
    0x27a17d5: pop    r15
    0x27a17d7: pop    rbp
    0x27a17d8: ret
    */
    xp2::unimplemented(0x27a1770);
}

// XP2 pending 0x27a17e0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Culture::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27a17e0: push   rbp
    0x27a17e1: push   r15
    0x27a17e3: push   r14
    0x27a17e5: push   r12
    0x27a17e7: push   rbx
    0x27a17e8: mov    r12,rdx
    0x27a17eb: mov    rbx,rsi
    0x27a17ee: mov    r14,rdi
    0x27a17f1: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x27a17f6: mov    r15d,eax
    0x27a17f9: mov    esi,0x1
    0x27a17fe: mov    edx,0x1
    0x27a1803: mov    rdi,r14
    0x27a1806: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a180b: mov    rbp,rax
    0x27a180e: add    rbp,r12
    0x27a1811: test   bl,0x1
    0x27a1814: je     27a181f
    0x27a1816: mov    rax,QWORD PTR [rbp+0x0]
    0x27a181a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a181f: mov    rdi,r14
    0x27a1822: mov    esi,r15d
    0x27a1825: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a182a: mov    rdi,rbp
    0x27a182d: mov    esi,eax
    0x27a182f: call   rbx
    0x27a1831: movzx  esi,al
    0x27a1834: mov    rdi,r14
    0x27a1837: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a183c: mov    eax,0x1
    0x27a1841: pop    rbx
    0x27a1842: pop    r12
    0x27a1844: pop    r14
    0x27a1846: pop    r15
    0x27a1848: pop    rbp
    0x27a1849: ret
    */
    xp2::unimplemented(0x27a17e0);
}

// XP2 pending 0x27a1850
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BuildingTypes (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x27a1850: push   r15
    0x27a1852: push   r14
    0x27a1854: push   rbx
    0x27a1855: mov    r15,rdx
    0x27a1858: mov    rbx,rsi
    0x27a185b: mov    r14,rdi
    0x27a185e: mov    esi,0x1
    0x27a1863: mov    edx,0x1
    0x27a1868: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x27a186d: add    rax,r15
    0x27a1870: test   bl,0x1
    0x27a1873: je     27a187d
    0x27a1875: mov    rcx,QWORD PTR [rax]
    0x27a1878: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a187d: mov    rdi,rax
    0x27a1880: call   rbx
    0x27a1882: mov    rdi,r14
    0x27a1885: mov    esi,eax
    0x27a1887: call   1e5b6f0 <void GameCore::Lua::Args::pushValue<GameCore::BuildingTypes>(lua_State*, GameCore::BuildingTypes)@plt>
    0x27a188c: mov    eax,0x1
    0x27a1891: pop    rbx
    0x27a1892: pop    r14
    0x27a1894: pop    r15
    0x27a1896: ret
    */
    xp2::unimplemented(0x27a1850);
}

// XP2 pending 0x280f250
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x280f250: push   rbp
    0x280f251: push   r15
    0x280f253: push   r14
    0x280f255: push   r12
    0x280f257: push   rbx
    0x280f258: mov    r12,rdx
    0x280f25b: mov    rbx,rsi
    0x280f25e: mov    r14,rdi
    0x280f261: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x280f266: mov    r15d,eax
    0x280f269: mov    esi,0x1
    0x280f26e: mov    edx,0x1
    0x280f273: mov    rdi,r14
    0x280f276: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x280f27b: mov    rbp,rax
    0x280f27e: add    rbp,r12
    0x280f281: test   bl,0x1
    0x280f284: je     280f28f
    0x280f286: mov    rax,QWORD PTR [rbp+0x0]
    0x280f28a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x280f28f: mov    rdi,r14
    0x280f292: mov    esi,r15d
    0x280f295: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x280f29a: mov    rdi,rbp
    0x280f29d: mov    esi,eax
    0x280f29f: call   rbx
    0x280f2a1: mov    rdi,r14
    0x280f2a4: mov    esi,eax
    0x280f2a6: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x280f2ab: mov    eax,0x1
    0x280f2b0: pop    rbx
    0x280f2b1: pop    r12
    0x280f2b3: pop    r14
    0x280f2b5: pop    r15
    0x280f2b7: pop    rbp
    0x280f2b8: ret
    */
    xp2::unimplemented(0x280f250);
}

// XP2 pending 0x2813820
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Culture::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"bool, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2813820: push   rbp
    0x2813821: push   r15
    0x2813823: push   r14
    0x2813825: push   r12
    0x2813827: push   rbx
    0x2813828: mov    r12,rdx
    0x281382b: mov    rbx,rsi
    0x281382e: mov    r14,rdi
    0x2813831: call   1f9e8b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetStartingArgIndex()@plt>
    0x2813836: mov    r15d,eax
    0x2813839: mov    esi,0x1
    0x281383e: mov    edx,0x1
    0x2813843: mov    rdi,r14
    0x2813846: call   1e39510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x281384b: mov    rbp,rax
    0x281384e: add    rbp,r12
    0x2813851: test   bl,0x1
    0x2813854: je     281385f
    0x2813856: mov    rax,QWORD PTR [rbp+0x0]
    0x281385a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x281385f: mov    rdi,r14
    0x2813862: mov    esi,r15d
    0x2813865: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x281386a: mov    rdi,rbp
    0x281386d: mov    esi,eax
    0x281386f: call   rbx
    0x2813871: movzx  esi,al
    0x2813874: mov    rdi,r14
    0x2813877: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x281387c: mov    eax,0x1
    0x2813881: pop    rbx
    0x2813882: pop    r12
    0x2813884: pop    r14
    0x2813886: pop    r15
    0x2813888: pop    rbp
    0x2813889: ret
    */
    xp2::unimplemented(0x2813820);
}

// XP2 pending 0x27a30b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Diplomacy::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x27a30b0: push   r15
    0x27a30b2: push   r14
    0x27a30b4: push   rbx
    0x27a30b5: mov    r15,rdx
    0x27a30b8: mov    rbx,rsi
    0x27a30bb: mov    r14,rdi
    0x27a30be: mov    esi,0x1
    0x27a30c3: mov    edx,0x1
    0x27a30c8: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a30cd: add    rax,r15
    0x27a30d0: test   bl,0x1
    0x27a30d3: je     27a30dd
    0x27a30d5: mov    rcx,QWORD PTR [rax]
    0x27a30d8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a30dd: mov    rdi,rax
    0x27a30e0: call   rbx
    0x27a30e2: movzx  esi,al
    0x27a30e5: mov    rdi,r14
    0x27a30e8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a30ed: mov    eax,0x1
    0x27a30f2: pop    rbx
    0x27a30f3: pop    r14
    0x27a30f5: pop    r15
    0x27a30f7: ret
    */
    xp2::unimplemented(0x27a30b0);
}

// XP2 pending 0x27a3100
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27a3100: push   rbp
    0x27a3101: push   r15
    0x27a3103: push   r14
    0x27a3105: push   r12
    0x27a3107: push   rbx
    0x27a3108: mov    r12,rdx
    0x27a310b: mov    rbx,rsi
    0x27a310e: mov    r14,rdi
    0x27a3111: call   1e736e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x27a3116: mov    r15d,eax
    0x27a3119: mov    esi,0x1
    0x27a311e: mov    edx,0x1
    0x27a3123: mov    rdi,r14
    0x27a3126: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a312b: mov    rbp,rax
    0x27a312e: add    rbp,r12
    0x27a3131: test   bl,0x1
    0x27a3134: je     27a313f
    0x27a3136: mov    rax,QWORD PTR [rbp+0x0]
    0x27a313a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a313f: mov    rdi,r14
    0x27a3142: mov    esi,r15d
    0x27a3145: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a314a: mov    rdi,rbp
    0x27a314d: mov    esi,eax
    0x27a314f: call   rbx
    0x27a3151: movzx  esi,al
    0x27a3154: mov    rdi,r14
    0x27a3157: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a315c: mov    eax,0x1
    0x27a3161: pop    rbx
    0x27a3162: pop    r12
    0x27a3164: pop    r14
    0x27a3166: pop    r15
    0x27a3168: pop    rbp
    0x27a3169: ret
    */
    xp2::unimplemented(0x27a3100);
}

// XP2 pending 0x27a3180
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27a3180: push   rbp
    0x27a3181: push   r15
    0x27a3183: push   r14
    0x27a3185: push   r12
    0x27a3187: push   rbx
    0x27a3188: mov    r12,rdx
    0x27a318b: mov    rbx,rsi
    0x27a318e: mov    r14,rdi
    0x27a3191: call   1e736e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x27a3196: mov    r15d,eax
    0x27a3199: mov    esi,0x1
    0x27a319e: mov    edx,0x1
    0x27a31a3: mov    rdi,r14
    0x27a31a6: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a31ab: mov    rbp,rax
    0x27a31ae: add    rbp,r12
    0x27a31b1: test   bl,0x1
    0x27a31b4: je     27a31bf
    0x27a31b6: mov    rax,QWORD PTR [rbp+0x0]
    0x27a31ba: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a31bf: mov    rdi,r14
    0x27a31c2: mov    esi,r15d
    0x27a31c5: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a31ca: mov    rdi,rbp
    0x27a31cd: mov    esi,eax
    0x27a31cf: call   rbx
    0x27a31d1: mov    rdi,r14
    0x27a31d4: mov    esi,eax
    0x27a31d6: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a31db: mov    eax,0x1
    0x27a31e0: pop    rbx
    0x27a31e1: pop    r12
    0x27a31e3: pop    r14
    0x27a31e5: pop    r15
    0x27a31e7: pop    rbp
    0x27a31e8: ret
    */
    xp2::unimplemented(0x27a3180);
}

// XP2 pending 0x27a31f0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Diplomacy::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x27a31f0: push   r15
    0x27a31f2: push   r14
    0x27a31f4: push   rbx
    0x27a31f5: mov    r15,rdx
    0x27a31f8: mov    rbx,rsi
    0x27a31fb: mov    r14,rdi
    0x27a31fe: mov    esi,0x1
    0x27a3203: mov    edx,0x1
    0x27a3208: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a320d: add    rax,r15
    0x27a3210: test   bl,0x1
    0x27a3213: je     27a321d
    0x27a3215: mov    rcx,QWORD PTR [rax]
    0x27a3218: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a321d: mov    rdi,rax
    0x27a3220: call   rbx
    0x27a3222: mov    rdi,r14
    0x27a3225: mov    esi,eax
    0x27a3227: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a322c: mov    eax,0x1
    0x27a3231: pop    rbx
    0x27a3232: pop    r14
    0x27a3234: pop    r15
    0x27a3236: ret
    */
    xp2::unimplemented(0x27a31f0);
}

// XP2 pending 0x27a3240
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::DiplomaticVisibilityTypes (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27a3240: push   rbp
    0x27a3241: push   r15
    0x27a3243: push   r14
    0x27a3245: push   r12
    0x27a3247: push   rbx
    0x27a3248: mov    r12,rdx
    0x27a324b: mov    rbx,rsi
    0x27a324e: mov    r14,rdi
    0x27a3251: call   1e736e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x27a3256: mov    r15d,eax
    0x27a3259: mov    esi,0x1
    0x27a325e: mov    edx,0x1
    0x27a3263: mov    rdi,r14
    0x27a3266: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a326b: mov    rbp,rax
    0x27a326e: add    rbp,r12
    0x27a3271: test   bl,0x1
    0x27a3274: je     27a327f
    0x27a3276: mov    rax,QWORD PTR [rbp+0x0]
    0x27a327a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a327f: mov    rdi,r14
    0x27a3282: mov    esi,r15d
    0x27a3285: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a328a: mov    rdi,rbp
    0x27a328d: mov    esi,eax
    0x27a328f: call   rbx
    0x27a3291: mov    rdi,r14
    0x27a3294: mov    esi,eax
    0x27a3296: call   1f57c40 <void GameCore::Lua::Args::pushValue<GameCore::DiplomaticVisibilityTypes>(lua_State*, GameCore::DiplomaticVisibilityTypes)@plt>
    0x27a329b: mov    eax,0x1
    0x27a32a0: pop    rbx
    0x27a32a1: pop    r12
    0x27a32a3: pop    r14
    0x27a32a5: pop    r15
    0x27a32a7: pop    rbp
    0x27a32a8: ret
    */
    xp2::unimplemented(0x27a3240);
}

// XP2 pending 0x27a32c0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources)"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources">) {
    /* XP2 assembly
    0x27a32c0: push   rbp
    0x27a32c1: push   r15
    0x27a32c3: push   r14
    0x27a32c5: push   r12
    0x27a32c7: push   rbx
    0x27a32c8: mov    r12,rdx
    0x27a32cb: mov    r14,rsi
    0x27a32ce: mov    r15,rdi
    0x27a32d1: call   1e736e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x27a32d6: mov    ebp,eax
    0x27a32d8: mov    esi,0x1
    0x27a32dd: mov    edx,0x1
    0x27a32e2: mov    rdi,r15
    0x27a32e5: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a32ea: mov    rbx,rax
    0x27a32ed: add    rbx,r12
    0x27a32f0: test   r14b,0x1
    0x27a32f4: je     27a32fe
    0x27a32f6: mov    rax,QWORD PTR [rbx]
    0x27a32f9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27a32fe: mov    rdi,r15
    0x27a3301: mov    esi,ebp
    0x27a3303: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a3308: mov    r12d,eax
    0x27a330b: add    ebp,0x1
    0x27a330e: mov    rdi,r15
    0x27a3311: mov    esi,ebp
    0x27a3313: call   1e96fc0 <GameCore::DiplomaticVisibilitySources GameCore::Lua::Args::toValue<GameCore::DiplomaticVisibilitySources>(lua_State*, int)@plt>
    0x27a3318: mov    rdi,rbx
    0x27a331b: mov    esi,r12d
    0x27a331e: mov    edx,eax
    0x27a3320: call   r14
    0x27a3323: movzx  esi,al
    0x27a3326: mov    rdi,r15
    0x27a3329: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a332e: mov    eax,0x1
    0x27a3333: pop    rbx
    0x27a3334: pop    r12
    0x27a3336: pop    r14
    0x27a3338: pop    r15
    0x27a333a: pop    rbp
    0x27a333b: ret
    */
    xp2::unimplemented(0x27a32c0);
}

// XP2 pending 0x27a3350
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27a3350: push   rbp
    0x27a3351: push   r15
    0x27a3353: push   r14
    0x27a3355: push   r12
    0x27a3357: push   rbx
    0x27a3358: mov    r12,rdx
    0x27a335b: mov    r14,rsi
    0x27a335e: mov    r15,rdi
    0x27a3361: call   1e736e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x27a3366: mov    ebp,eax
    0x27a3368: mov    esi,0x1
    0x27a336d: mov    edx,0x1
    0x27a3372: mov    rdi,r15
    0x27a3375: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a337a: mov    rbx,rax
    0x27a337d: add    rbx,r12
    0x27a3380: test   r14b,0x1
    0x27a3384: je     27a338e
    0x27a3386: mov    rax,QWORD PTR [rbx]
    0x27a3389: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27a338e: mov    rdi,r15
    0x27a3391: mov    esi,ebp
    0x27a3393: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a3398: mov    r12d,eax
    0x27a339b: add    ebp,0x1
    0x27a339e: mov    rdi,r15
    0x27a33a1: mov    esi,ebp
    0x27a33a3: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a33a8: mov    rdi,rbx
    0x27a33ab: mov    esi,r12d
    0x27a33ae: mov    edx,eax
    0x27a33b0: call   r14
    0x27a33b3: movzx  esi,al
    0x27a33b6: mov    rdi,r15
    0x27a33b9: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a33be: mov    eax,0x1
    0x27a33c3: pop    rbx
    0x27a33c4: pop    r12
    0x27a33c6: pop    r14
    0x27a33c8: pop    r15
    0x27a33ca: pop    rbp
    0x27a33cb: ret
    */
    xp2::unimplemented(0x27a3350);
}

// XP2 pending 0x27a33d0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Cache::Player::Diplomacy::*)()"> func, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x27a33d0: push   r15
    0x27a33d2: push   r14
    0x27a33d4: push   rbx
    0x27a33d5: mov    r15,rdx
    0x27a33d8: mov    rbx,rsi
    0x27a33db: mov    r14,rdi
    0x27a33de: mov    esi,0x1
    0x27a33e3: mov    edx,0x1
    0x27a33e8: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a33ed: add    rax,r15
    0x27a33f0: test   bl,0x1
    0x27a33f3: je     27a33fd
    0x27a33f5: mov    rcx,QWORD PTR [rax]
    0x27a33f8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a33fd: mov    rdi,rax
    0x27a3400: call   rbx
    0x27a3402: mov    rdi,r14
    0x27a3405: mov    esi,eax
    0x27a3407: call   1f72420 <void GameCore::Lua::Args::pushValue<unsigned int>(lua_State*, unsigned int)@plt>
    0x27a340c: mov    eax,0x1
    0x27a3411: pop    rbx
    0x27a3412: pop    r14
    0x27a3414: pop    r15
    0x27a3416: ret
    */
    xp2::unimplemented(0x27a33d0);
}

// XP2 pending 0x27a3420
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TechTypes (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes)"> func, xp2::Specialization<"GameCore::TechTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27a3420: push   rbp
    0x27a3421: push   r15
    0x27a3423: push   r14
    0x27a3425: push   r12
    0x27a3427: push   rbx
    0x27a3428: mov    r12,rdx
    0x27a342b: mov    rbx,rsi
    0x27a342e: mov    r14,rdi
    0x27a3431: call   1e736e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x27a3436: mov    r15d,eax
    0x27a3439: mov    esi,0x1
    0x27a343e: mov    edx,0x1
    0x27a3443: mov    rdi,r14
    0x27a3446: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a344b: mov    rbp,rax
    0x27a344e: add    rbp,r12
    0x27a3451: test   bl,0x1
    0x27a3454: je     27a345f
    0x27a3456: mov    rax,QWORD PTR [rbp+0x0]
    0x27a345a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a345f: mov    rdi,r14
    0x27a3462: mov    esi,r15d
    0x27a3465: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a346a: mov    rdi,rbp
    0x27a346d: mov    esi,eax
    0x27a346f: call   rbx
    0x27a3471: mov    rdi,r14
    0x27a3474: mov    esi,eax
    0x27a3476: call   1e2dc70 <void GameCore::Lua::Args::pushValue<GameCore::TechTypes>(lua_State*, GameCore::TechTypes)@plt>
    0x27a347b: mov    eax,0x1
    0x27a3480: pop    rbx
    0x27a3481: pop    r12
    0x27a3483: pop    r14
    0x27a3485: pop    r15
    0x27a3487: pop    rbp
    0x27a3488: ret
    */
    xp2::unimplemented(0x27a3420);
}

// XP2 pending 0x27a34a0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::TechTypes)"> func, xp2::Specialization<"int, GameCore::PlayerTypes, GameCore::TechTypes">) {
    /* XP2 assembly
    0x27a34a0: push   rbp
    0x27a34a1: push   r15
    0x27a34a3: push   r14
    0x27a34a5: push   r12
    0x27a34a7: push   rbx
    0x27a34a8: mov    r12,rdx
    0x27a34ab: mov    r14,rsi
    0x27a34ae: mov    r15,rdi
    0x27a34b1: call   1e736e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x27a34b6: mov    ebp,eax
    0x27a34b8: mov    esi,0x1
    0x27a34bd: mov    edx,0x1
    0x27a34c2: mov    rdi,r15
    0x27a34c5: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a34ca: mov    rbx,rax
    0x27a34cd: add    rbx,r12
    0x27a34d0: test   r14b,0x1
    0x27a34d4: je     27a34de
    0x27a34d6: mov    rax,QWORD PTR [rbx]
    0x27a34d9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x27a34de: mov    rdi,r15
    0x27a34e1: mov    esi,ebp
    0x27a34e3: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a34e8: mov    r12d,eax
    0x27a34eb: add    ebp,0x1
    0x27a34ee: mov    rdi,r15
    0x27a34f1: mov    esi,ebp
    0x27a34f3: call   1f14a30 <GameCore::TechTypes GameCore::Lua::Args::toValue<GameCore::TechTypes>(lua_State*, int)@plt>
    0x27a34f8: mov    rdi,rbx
    0x27a34fb: mov    esi,r12d
    0x27a34fe: mov    edx,eax
    0x27a3500: call   r14
    0x27a3503: mov    rdi,r15
    0x27a3506: mov    esi,eax
    0x27a3508: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a350d: mov    eax,0x1
    0x27a3512: pop    rbx
    0x27a3513: pop    r12
    0x27a3515: pop    r14
    0x27a3517: pop    r15
    0x27a3519: pop    rbp
    0x27a351a: ret
    */
    xp2::unimplemented(0x27a34a0);
}

// XP2 pending 0x27a4890
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Governors::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x27a4890: push   r15
    0x27a4892: push   r14
    0x27a4894: push   rbx
    0x27a4895: mov    r15,rdx
    0x27a4898: mov    rbx,rsi
    0x27a489b: mov    r14,rdi
    0x27a489e: mov    esi,0x1
    0x27a48a3: mov    edx,0x1
    0x27a48a8: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a48ad: add    rax,r15
    0x27a48b0: test   bl,0x1
    0x27a48b3: je     27a48bd
    0x27a48b5: mov    rcx,QWORD PTR [rax]
    0x27a48b8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a48bd: mov    rdi,rax
    0x27a48c0: call   rbx
    0x27a48c2: mov    rdi,r14
    0x27a48c5: mov    esi,eax
    0x27a48c7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a48cc: mov    eax,0x1
    0x27a48d1: pop    rbx
    0x27a48d2: pop    r14
    0x27a48d4: pop    r15
    0x27a48d6: ret
    */
    xp2::unimplemented(0x27a4890);
}

// XP2 pending 0x27a48f0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Governors::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x27a48f0: push   r15
    0x27a48f2: push   r14
    0x27a48f4: push   rbx
    0x27a48f5: mov    r15,rdx
    0x27a48f8: mov    rbx,rsi
    0x27a48fb: mov    r14,rdi
    0x27a48fe: mov    esi,0x1
    0x27a4903: mov    edx,0x1
    0x27a4908: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a490d: add    rax,r15
    0x27a4910: test   bl,0x1
    0x27a4913: je     27a491d
    0x27a4915: mov    rcx,QWORD PTR [rax]
    0x27a4918: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a491d: mov    rdi,rax
    0x27a4920: call   rbx
    0x27a4922: movzx  esi,al
    0x27a4925: mov    rdi,r14
    0x27a4928: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a492d: mov    eax,0x1
    0x27a4932: pop    rbx
    0x27a4933: pop    r14
    0x27a4935: pop    r15
    0x27a4937: ret
    */
    xp2::unimplemented(0x27a48f0);
}

// XP2 pending 0x27a4970
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"int (GameCore::Cache::Player::Governors::*)() const"> func, xp2::Specialization<"const int">) {
    /* XP2 assembly
    0x27a4970: push   r15
    0x27a4972: push   r14
    0x27a4974: push   rbx
    0x27a4975: mov    r15,rdx
    0x27a4978: mov    rbx,rsi
    0x27a497b: mov    r14,rdi
    0x27a497e: mov    esi,0x1
    0x27a4983: mov    edx,0x1
    0x27a4988: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a498d: add    rax,r15
    0x27a4990: test   bl,0x1
    0x27a4993: je     27a499d
    0x27a4995: mov    rcx,QWORD PTR [rax]
    0x27a4998: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a499d: mov    rdi,rax
    0x27a49a0: call   rbx
    0x27a49a2: mov    rdi,r14
    0x27a49a5: mov    esi,eax
    0x27a49a7: call   1ea7470 <void GameCore::Lua::Args::pushValue<int const>(lua_State*, int const)@plt>
    0x27a49ac: mov    eax,0x1
    0x27a49b1: pop    rbx
    0x27a49b2: pop    r14
    0x27a49b4: pop    r15
    0x27a49b6: ret
    */
    xp2::unimplemented(0x27a4970);
}

// XP2 pending 0x27a49d0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Cache::Player::Governors::*)(bool)"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x27a49d0: push   rbp
    0x27a49d1: push   r15
    0x27a49d3: push   r14
    0x27a49d5: push   r12
    0x27a49d7: push   rbx
    0x27a49d8: mov    r12,rdx
    0x27a49db: mov    rbx,rsi
    0x27a49de: mov    r14,rdi
    0x27a49e1: call   1ea2120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetStartingArgIndex()@plt>
    0x27a49e6: mov    r15d,eax
    0x27a49e9: mov    esi,0x1
    0x27a49ee: mov    edx,0x1
    0x27a49f3: mov    rdi,r14
    0x27a49f6: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a49fb: mov    rbp,rax
    0x27a49fe: add    rbp,r12
    0x27a4a01: test   bl,0x1
    0x27a4a04: je     27a4a0f
    0x27a4a06: mov    rax,QWORD PTR [rbp+0x0]
    0x27a4a0a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a4a0f: mov    rdi,r14
    0x27a4a12: mov    esi,r15d
    0x27a4a15: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x27a4a1a: movzx  esi,al
    0x27a4a1d: mov    rdi,rbp
    0x27a4a20: call   rbx
    0x27a4a22: xor    eax,eax
    0x27a4a24: pop    rbx
    0x27a4a25: pop    r12
    0x27a4a27: pop    r14
    0x27a4a29: pop    r15
    0x27a4a2b: pop    rbp
    0x27a4a2c: ret
    */
    xp2::unimplemented(0x27a49d0);
}

// XP2 pending 0x27a4a40
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HashID (GameCore::Cache::Player::Governors::*)() const"> func, xp2::Specialization<"GameCore::HashID">) {
    /* XP2 assembly
    0x27a4a40: push   r15
    0x27a4a42: push   r14
    0x27a4a44: push   rbx
    0x27a4a45: mov    r15,rdx
    0x27a4a48: mov    rbx,rsi
    0x27a4a4b: mov    r14,rdi
    0x27a4a4e: mov    esi,0x1
    0x27a4a53: mov    edx,0x1
    0x27a4a58: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4a5d: add    rax,r15
    0x27a4a60: test   bl,0x1
    0x27a4a63: je     27a4a6d
    0x27a4a65: mov    rcx,QWORD PTR [rax]
    0x27a4a68: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a4a6d: mov    rdi,rax
    0x27a4a70: call   rbx
    0x27a4a72: mov    rdi,r14
    0x27a4a75: mov    esi,eax
    0x27a4a77: call   1e94360 <void GameCore::Lua::Args::pushValue<GameCore::HashID>(lua_State*, GameCore::HashID)@plt>
    0x27a4a7c: mov    eax,0x1
    0x27a4a81: pop    rbx
    0x27a4a82: pop    r14
    0x27a4a84: pop    r15
    0x27a4a86: ret
    */
    xp2::unimplemented(0x27a4a40);
}

// XP2 pending 0x27a4ac0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Governors::*)(GameCore::HashID) const"> func, xp2::Specialization<"bool, GameCore::HashID">) {
    /* XP2 assembly
    0x27a4ac0: push   rbp
    0x27a4ac1: push   r15
    0x27a4ac3: push   r14
    0x27a4ac5: push   r12
    0x27a4ac7: push   rbx
    0x27a4ac8: mov    r12,rdx
    0x27a4acb: mov    rbx,rsi
    0x27a4ace: mov    r14,rdi
    0x27a4ad1: call   1ea2120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetStartingArgIndex()@plt>
    0x27a4ad6: mov    r15d,eax
    0x27a4ad9: mov    esi,0x1
    0x27a4ade: mov    edx,0x1
    0x27a4ae3: mov    rdi,r14
    0x27a4ae6: call   1e0b600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4aeb: mov    rbp,rax
    0x27a4aee: add    rbp,r12
    0x27a4af1: test   bl,0x1
    0x27a4af4: je     27a4aff
    0x27a4af6: mov    rax,QWORD PTR [rbp+0x0]
    0x27a4afa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a4aff: mov    rdi,r14
    0x27a4b02: mov    esi,r15d
    0x27a4b05: call   1e52ea0 <GameCore::HashID GameCore::Lua::Args::toValue<GameCore::HashID>(lua_State*, int)@plt>
    0x27a4b0a: mov    rdi,rbp
    0x27a4b0d: mov    esi,eax
    0x27a4b0f: call   rbx
    0x27a4b11: movzx  esi,al
    0x27a4b14: mov    rdi,r14
    0x27a4b17: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a4b1c: mov    eax,0x1
    0x27a4b21: pop    rbx
    0x27a4b22: pop    r12
    0x27a4b24: pop    r14
    0x27a4b26: pop    r15
    0x27a4b28: pop    rbp
    0x27a4b29: ret
    */
    xp2::unimplemented(0x27a4ac0);
}

// XP2 pending 0x27a4cf0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::GreatPersonClassTypes">) {
    /* XP2 assembly
    0x27a4cf0: push   rbp
    0x27a4cf1: push   r15
    0x27a4cf3: push   r14
    0x27a4cf5: push   r12
    0x27a4cf7: push   rbx
    0x27a4cf8: sub    rsp,0x10
    0x27a4cfc: mov    r12,rdx
    0x27a4cff: mov    rbx,rsi
    0x27a4d02: mov    r14,rdi
    0x27a4d05: call   1e096c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::GetStartingArgIndex()@plt>
    0x27a4d0a: mov    r15d,eax
    0x27a4d0d: mov    esi,0x1
    0x27a4d12: mov    edx,0x1
    0x27a4d17: mov    rdi,r14
    0x27a4d1a: call   1f1e660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::GetInstance(lua_State*, int, bool)@plt>
    0x27a4d1f: mov    rbp,rax
    0x27a4d22: add    rbp,r12
    0x27a4d25: test   bl,0x1
    0x27a4d28: je     27a4d33
    0x27a4d2a: mov    rax,QWORD PTR [rbp+0x0]
    0x27a4d2e: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a4d33: mov    rdi,r14
    0x27a4d36: mov    esi,r15d
    0x27a4d39: call   1e3d5e0 <GameCore::GreatPersonClassTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonClassTypes>(lua_State*, int)@plt>
    0x27a4d3e: lea    r15,[rsp+0x8]
    0x27a4d43: mov    rdi,r15
    0x27a4d46: mov    rsi,rbp
    0x27a4d49: mov    edx,eax
    0x27a4d4b: call   rbx
    0x27a4d4d: mov    rdi,r14
    0x27a4d50: mov    rsi,r15
    0x27a4d53: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27a4d58: mov    eax,0x1
    0x27a4d5d: add    rsp,0x10
    0x27a4d61: pop    rbx
    0x27a4d62: pop    r12
    0x27a4d64: pop    r14
    0x27a4d66: pop    r15
    0x27a4d68: pop    rbp
    0x27a4d69: ret
    */
    xp2::unimplemented(0x27a4cf0);
}

// XP2 pending 0x280f660
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::GreatPeoplePoints::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"bool, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x280f660: push   rbp
    0x280f661: push   r15
    0x280f663: push   r14
    0x280f665: push   r12
    0x280f667: push   rbx
    0x280f668: mov    r12,rdx
    0x280f66b: mov    rbx,rsi
    0x280f66e: mov    r14,rdi
    0x280f671: call   1e096c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::GetStartingArgIndex()@plt>
    0x280f676: mov    r15d,eax
    0x280f679: mov    esi,0x1
    0x280f67e: mov    edx,0x1
    0x280f683: mov    rdi,r14
    0x280f686: call   1f1e660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::GetInstance(lua_State*, int, bool)@plt>
    0x280f68b: mov    rbp,rax
    0x280f68e: add    rbp,r12
    0x280f691: test   bl,0x1
    0x280f694: je     280f69f
    0x280f696: mov    rax,QWORD PTR [rbp+0x0]
    0x280f69a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x280f69f: mov    rdi,r14
    0x280f6a2: mov    esi,r15d
    0x280f6a5: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x280f6aa: mov    rdi,rbp
    0x280f6ad: mov    esi,eax
    0x280f6af: call   rbx
    0x280f6b1: movzx  esi,al
    0x280f6b4: mov    rdi,r14
    0x280f6b7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x280f6bc: mov    eax,0x1
    0x280f6c1: pop    rbx
    0x280f6c2: pop    r12
    0x280f6c4: pop    r14
    0x280f6c6: pop    r15
    0x280f6c8: pop    rbp
    0x280f6c9: ret
    */
    xp2::unimplemented(0x280f660);
}

// XP2 pending 0x27a55c0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Influence::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x27a55c0: push   r15
    0x27a55c2: push   r14
    0x27a55c4: push   rbx
    0x27a55c5: mov    r15,rdx
    0x27a55c8: mov    rbx,rsi
    0x27a55cb: mov    r14,rdi
    0x27a55ce: mov    esi,0x1
    0x27a55d3: mov    edx,0x1
    0x27a55d8: call   1e39900 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x27a55dd: add    rax,r15
    0x27a55e0: test   bl,0x1
    0x27a55e3: je     27a55ed
    0x27a55e5: mov    rcx,QWORD PTR [rax]
    0x27a55e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a55ed: mov    rdi,rax
    0x27a55f0: call   rbx
    0x27a55f2: movzx  esi,al
    0x27a55f5: mov    rdi,r14
    0x27a55f8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a55fd: mov    eax,0x1
    0x27a5602: pop    rbx
    0x27a5603: pop    r14
    0x27a5605: pop    r15
    0x27a5607: ret
    */
    xp2::unimplemented(0x27a55c0);
}

// XP2 pending 0x27a56f0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27a56f0: push   rbp
    0x27a56f1: push   r15
    0x27a56f3: push   r14
    0x27a56f5: push   r12
    0x27a56f7: push   rbx
    0x27a56f8: mov    r12,rdx
    0x27a56fb: mov    rbx,rsi
    0x27a56fe: mov    r14,rdi
    0x27a5701: call   1f78120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetStartingArgIndex()@plt>
    0x27a5706: mov    r15d,eax
    0x27a5709: mov    esi,0x1
    0x27a570e: mov    edx,0x1
    0x27a5713: mov    rdi,r14
    0x27a5716: call   1e39900 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x27a571b: mov    rbp,rax
    0x27a571e: add    rbp,r12
    0x27a5721: test   bl,0x1
    0x27a5724: je     27a572f
    0x27a5726: mov    rax,QWORD PTR [rbp+0x0]
    0x27a572a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a572f: mov    rdi,r14
    0x27a5732: mov    esi,r15d
    0x27a5735: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a573a: mov    rdi,rbp
    0x27a573d: mov    esi,eax
    0x27a573f: call   rbx
    0x27a5741: movzx  esi,al
    0x27a5744: mov    rdi,r14
    0x27a5747: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a574c: mov    eax,0x1
    0x27a5751: pop    rbx
    0x27a5752: pop    r12
    0x27a5754: pop    r14
    0x27a5756: pop    r15
    0x27a5758: pop    rbp
    0x27a5759: ret
    */
    xp2::unimplemented(0x27a56f0);
}

// XP2 pending 0x27a5770
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Influence::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x27a5770: push   r15
    0x27a5772: push   r14
    0x27a5774: push   rbx
    0x27a5775: sub    rsp,0x10
    0x27a5779: mov    r15,rdx
    0x27a577c: mov    rbx,rsi
    0x27a577f: mov    r14,rdi
    0x27a5782: mov    esi,0x1
    0x27a5787: mov    edx,0x1
    0x27a578c: call   1e39900 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x27a5791: add    rax,r15
    0x27a5794: test   bl,0x1
    0x27a5797: je     27a57a1
    0x27a5799: mov    rcx,QWORD PTR [rax]
    0x27a579c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a57a1: lea    r15,[rsp+0x8]
    0x27a57a6: mov    rdi,r15
    0x27a57a9: mov    rsi,rax
    0x27a57ac: call   rbx
    0x27a57ae: mov    rdi,r14
    0x27a57b1: mov    rsi,r15
    0x27a57b4: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27a57b9: mov    eax,0x1
    0x27a57be: add    rsp,0x10
    0x27a57c2: pop    rbx
    0x27a57c3: pop    r14
    0x27a57c5: pop    r15
    0x27a57c7: ret
    */
    xp2::unimplemented(0x27a5770);
}

// XP2 pending 0x27a57d0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Influence::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x27a57d0: push   r15
    0x27a57d2: push   r14
    0x27a57d4: push   rbx
    0x27a57d5: mov    r15,rdx
    0x27a57d8: mov    rbx,rsi
    0x27a57db: mov    r14,rdi
    0x27a57de: mov    esi,0x1
    0x27a57e3: mov    edx,0x1
    0x27a57e8: call   1e39900 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x27a57ed: add    rax,r15
    0x27a57f0: test   bl,0x1
    0x27a57f3: je     27a57fd
    0x27a57f5: mov    rcx,QWORD PTR [rax]
    0x27a57f8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a57fd: mov    rdi,rax
    0x27a5800: call   rbx
    0x27a5802: mov    rdi,r14
    0x27a5805: mov    esi,eax
    0x27a5807: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a580c: mov    eax,0x1
    0x27a5811: pop    rbx
    0x27a5812: pop    r14
    0x27a5814: pop    r15
    0x27a5816: ret
    */
    xp2::unimplemented(0x27a57d0);
}

// XP2 pending 0x27a5820
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27a5820: push   rbp
    0x27a5821: push   r15
    0x27a5823: push   r14
    0x27a5825: push   r12
    0x27a5827: push   rbx
    0x27a5828: mov    r12,rdx
    0x27a582b: mov    rbx,rsi
    0x27a582e: mov    r14,rdi
    0x27a5831: call   1f78120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetStartingArgIndex()@plt>
    0x27a5836: mov    r15d,eax
    0x27a5839: mov    esi,0x1
    0x27a583e: mov    edx,0x1
    0x27a5843: mov    rdi,r14
    0x27a5846: call   1e39900 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x27a584b: mov    rbp,rax
    0x27a584e: add    rbp,r12
    0x27a5851: test   bl,0x1
    0x27a5854: je     27a585f
    0x27a5856: mov    rax,QWORD PTR [rbp+0x0]
    0x27a585a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a585f: mov    rdi,r14
    0x27a5862: mov    esi,r15d
    0x27a5865: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x27a586a: mov    rdi,rbp
    0x27a586d: mov    esi,eax
    0x27a586f: call   rbx
    0x27a5871: mov    rdi,r14
    0x27a5874: mov    esi,eax
    0x27a5876: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a587b: mov    eax,0x1
    0x27a5880: pop    rbx
    0x27a5881: pop    r12
    0x27a5883: pop    r14
    0x27a5885: pop    r15
    0x27a5887: pop    rbp
    0x27a5888: ret
    */
    xp2::unimplemented(0x27a5820);
}

// XP2 pending 0x27a5890
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Cache::Player::Influence::*)(bool)"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x27a5890: push   rbp
    0x27a5891: push   r15
    0x27a5893: push   r14
    0x27a5895: push   r12
    0x27a5897: push   rbx
    0x27a5898: mov    r12,rdx
    0x27a589b: mov    rbx,rsi
    0x27a589e: mov    r14,rdi
    0x27a58a1: call   1f78120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetStartingArgIndex()@plt>
    0x27a58a6: mov    r15d,eax
    0x27a58a9: mov    esi,0x1
    0x27a58ae: mov    edx,0x1
    0x27a58b3: mov    rdi,r14
    0x27a58b6: call   1e39900 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x27a58bb: mov    rbp,rax
    0x27a58be: add    rbp,r12
    0x27a58c1: test   bl,0x1
    0x27a58c4: je     27a58cf
    0x27a58c6: mov    rax,QWORD PTR [rbp+0x0]
    0x27a58ca: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a58cf: mov    rdi,r14
    0x27a58d2: mov    esi,r15d
    0x27a58d5: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x27a58da: movzx  esi,al
    0x27a58dd: mov    rdi,rbp
    0x27a58e0: call   rbx
    0x27a58e2: xor    eax,eax
    0x27a58e4: pop    rbx
    0x27a58e5: pop    r12
    0x27a58e7: pop    r14
    0x27a58e9: pop    r15
    0x27a58eb: pop    rbp
    0x27a58ec: ret
    */
    xp2::unimplemented(0x27a5890);
}

// XP2 pending 0x27a58f0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Player::Influence::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27a58f0: push   r15
    0x27a58f2: push   r14
    0x27a58f4: push   rbx
    0x27a58f5: mov    r15,rdx
    0x27a58f8: mov    rbx,rsi
    0x27a58fb: mov    r14,rdi
    0x27a58fe: mov    esi,0x1
    0x27a5903: mov    edx,0x1
    0x27a5908: call   1e39900 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x27a590d: add    rax,r15
    0x27a5910: test   bl,0x1
    0x27a5913: je     27a591d
    0x27a5915: mov    rcx,QWORD PTR [rax]
    0x27a5918: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a591d: mov    rdi,rax
    0x27a5920: call   rbx
    0x27a5922: mov    rdi,r14
    0x27a5925: mov    esi,eax
    0x27a5927: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x27a592c: mov    eax,0x1
    0x27a5931: pop    rbx
    0x27a5932: pop    r14
    0x27a5934: pop    r15
    0x27a5936: ret
    */
    xp2::unimplemented(0x27a58f0);
}

// XP2 pending 0x27a6520
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Manager::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x27a6520);
}

// XP2 pending 0x27a65b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Manager::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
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
    xp2::unimplemented(0x27a65b0);
}

// XP2 pending 0x27a6bd0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x27a6bd0: push   r15
    0x27a6bd2: push   r14
    0x27a6bd4: push   rbx
    0x27a6bd5: sub    rsp,0x10
    0x27a6bd9: mov    r15,rdx
    0x27a6bdc: mov    rbx,rsi
    0x27a6bdf: mov    r14,rdi
    0x27a6be2: mov    esi,0x1
    0x27a6be7: mov    edx,0x1
    0x27a6bec: call   1e21c80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27a6bf1: add    rax,r15
    0x27a6bf4: test   bl,0x1
    0x27a6bf7: je     27a6c01
    0x27a6bf9: mov    rcx,QWORD PTR [rax]
    0x27a6bfc: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a6c01: lea    r15,[rsp+0x8]
    0x27a6c06: mov    rdi,r15
    0x27a6c09: mov    rsi,rax
    0x27a6c0c: call   rbx
    0x27a6c0e: mov    rdi,r14
    0x27a6c11: mov    rsi,r15
    0x27a6c14: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27a6c19: mov    eax,0x1
    0x27a6c1e: add    rsp,0x10
    0x27a6c22: pop    rbx
    0x27a6c23: pop    r14
    0x27a6c25: pop    r15
    0x27a6c27: ret
    */
    xp2::unimplemented(0x27a6bd0);
}

// XP2 pending 0x27a6c30
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"std::__1::basic_string<char>">) {
    /* XP2 assembly
    0x27a6c30: push   r15
    0x27a6c32: push   r14
    0x27a6c34: push   rbx
    0x27a6c35: sub    rsp,0x20
    0x27a6c39: mov    r15,rdx
    0x27a6c3c: mov    rbx,rsi
    0x27a6c3f: mov    r14,rdi
    0x27a6c42: mov    esi,0x1
    0x27a6c47: mov    edx,0x1
    0x27a6c4c: call   1e21c80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27a6c51: add    rax,r15
    0x27a6c54: test   bl,0x1
    0x27a6c57: je     27a6c61
    0x27a6c59: mov    rcx,QWORD PTR [rax]
    0x27a6c5c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a6c61: lea    r15,[rsp+0x8]
    0x27a6c66: mov    rdi,r15
    0x27a6c69: mov    rsi,rax
    0x27a6c6c: call   rbx
    0x27a6c6e: mov    rdi,r14
    0x27a6c71: mov    rsi,r15
    0x27a6c74: call   1e80160 <void GameCore::Lua::Args::pushValue<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >)@plt>
    0x27a6c79: lea    rdi,[rsp+0x8]
    0x27a6c7e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27a6c83: mov    eax,0x1
    0x27a6c88: add    rsp,0x20
    0x27a6c8c: pop    rbx
    0x27a6c8d: pop    r14
    0x27a6c8f: pop    r15
    0x27a6c91: ret
    0x27a6c92: mov    rbx,rax
    0x27a6c95: lea    rdi,[rsp+0x8]
    0x27a6c9a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27a6c9f: mov    rdi,rbx
    0x27a6ca2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a6c30);
}

// XP2 pending 0x27a6cb0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x27a6cb0: push   r15
    0x27a6cb2: push   r14
    0x27a6cb4: push   rbx
    0x27a6cb5: mov    r15,rdx
    0x27a6cb8: mov    rbx,rsi
    0x27a6cbb: mov    r14,rdi
    0x27a6cbe: mov    esi,0x1
    0x27a6cc3: mov    edx,0x1
    0x27a6cc8: call   1e21c80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27a6ccd: add    rax,r15
    0x27a6cd0: test   bl,0x1
    0x27a6cd3: je     27a6cdd
    0x27a6cd5: mov    rcx,QWORD PTR [rax]
    0x27a6cd8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a6cdd: mov    rdi,rax
    0x27a6ce0: call   rbx
    0x27a6ce2: mov    rdi,r14
    0x27a6ce5: mov    esi,eax
    0x27a6ce7: call   1e67de0 <void GameCore::Lua::Args::pushValue<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes)@plt>
    0x27a6cec: mov    eax,0x1
    0x27a6cf1: pop    rbx
    0x27a6cf2: pop    r14
    0x27a6cf4: pop    r15
    0x27a6cf6: ret
    */
    xp2::unimplemented(0x27a6cb0);
}

// XP2 pending 0x27a6d00
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BeliefTypes (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x27a6d00: push   r15
    0x27a6d02: push   r14
    0x27a6d04: push   rbx
    0x27a6d05: mov    r15,rdx
    0x27a6d08: mov    rbx,rsi
    0x27a6d0b: mov    r14,rdi
    0x27a6d0e: mov    esi,0x1
    0x27a6d13: mov    edx,0x1
    0x27a6d18: call   1e21c80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27a6d1d: add    rax,r15
    0x27a6d20: test   bl,0x1
    0x27a6d23: je     27a6d2d
    0x27a6d25: mov    rcx,QWORD PTR [rax]
    0x27a6d28: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a6d2d: mov    rdi,rax
    0x27a6d30: call   rbx
    0x27a6d32: mov    rdi,r14
    0x27a6d35: mov    esi,eax
    0x27a6d37: call   1f551f0 <void GameCore::Lua::Args::pushValue<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes)@plt>
    0x27a6d3c: mov    eax,0x1
    0x27a6d41: pop    rbx
    0x27a6d42: pop    r14
    0x27a6d44: pop    r15
    0x27a6d46: ret
    */
    xp2::unimplemented(0x27a6d00);
}

// XP2 pending 0x27a6d50
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x27a6d50: push   r15
    0x27a6d52: push   r14
    0x27a6d54: push   rbx
    0x27a6d55: mov    r15,rdx
    0x27a6d58: mov    rbx,rsi
    0x27a6d5b: mov    r14,rdi
    0x27a6d5e: mov    esi,0x1
    0x27a6d63: mov    edx,0x1
    0x27a6d68: call   1e21c80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27a6d6d: add    rax,r15
    0x27a6d70: test   bl,0x1
    0x27a6d73: je     27a6d7d
    0x27a6d75: mov    rcx,QWORD PTR [rax]
    0x27a6d78: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a6d7d: mov    rdi,rax
    0x27a6d80: call   rbx
    0x27a6d82: movzx  esi,al
    0x27a6d85: mov    rdi,r14
    0x27a6d88: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27a6d8d: mov    eax,0x1
    0x27a6d92: pop    rbx
    0x27a6d93: pop    r14
    0x27a6d95: pop    r15
    0x27a6d97: ret
    */
    xp2::unimplemented(0x27a6d50);
}

// XP2 pending 0x27a6da0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x27a6da0: push   r15
    0x27a6da2: push   r14
    0x27a6da4: push   rbx
    0x27a6da5: mov    r15,rdx
    0x27a6da8: mov    rbx,rsi
    0x27a6dab: mov    r14,rdi
    0x27a6dae: mov    esi,0x1
    0x27a6db3: mov    edx,0x1
    0x27a6db8: call   1e21c80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x27a6dbd: add    rax,r15
    0x27a6dc0: test   bl,0x1
    0x27a6dc3: je     27a6dcd
    0x27a6dc5: mov    rcx,QWORD PTR [rax]
    0x27a6dc8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a6dcd: mov    rdi,rax
    0x27a6dd0: call   rbx
    0x27a6dd2: mov    rdi,r14
    0x27a6dd5: mov    esi,eax
    0x27a6dd7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a6ddc: mov    eax,0x1
    0x27a6de1: pop    rbx
    0x27a6de2: pop    r14
    0x27a6de4: pop    r15
    0x27a6de6: ret
    */
    xp2::unimplemented(0x27a6da0);
}

// XP2 pending 0x27a7a40
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Resources::*)(GameCore::ResourceTypes) const"> func, xp2::Specialization<"bool, GameCore::ResourceTypes">) {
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
    xp2::unimplemented(0x27a7a40);
}

// XP2 pending 0x27a7ed0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Stats::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x27a7ed0);
}

// XP2 pending 0x27a8000
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Stats::*)(GameCore::ProjectTypes) const"> func, xp2::Specialization<"int, GameCore::ProjectTypes">) {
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
    xp2::unimplemented(0x27a8000);
}

// XP2 pending 0x27a8090
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Stats::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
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
    xp2::unimplemented(0x27a8090);
}

// XP2 pending 0x27a80f0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Stats::*)() const"> func, xp2::Specialization<"std::__1::basic_string<char>">) {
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
    xp2::unimplemented(0x27a80f0);
}

// XP2 pending 0x27a8170
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Stats::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::BuildingTypes">) {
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
    xp2::unimplemented(0x27a8170);
}

// XP2 pending 0x28142c0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Stats::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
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
    xp2::unimplemented(0x28142c0);
}

// XP2 pending 0x27a8b80
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Techs::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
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
    xp2::unimplemented(0x27a8b80);
}

// XP2 pending 0x27a8c00
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Techs::*)() const"> func, xp2::Specialization<"std::__1::basic_string<char>">) {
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
    xp2::unimplemented(0x27a8c00);
}

// XP2 pending 0x27a8c80
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"bool, GameCore::TechTypes">) {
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
    xp2::unimplemented(0x27a8c80);
}

// XP2 pending 0x27a8d00
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TechTypes (GameCore::Cache::Player::Techs::*)() const"> func, xp2::Specialization<"GameCore::TechTypes">) {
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
    xp2::unimplemented(0x27a8d00);
}

// XP2 pending 0x27a8d60
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"int, GameCore::TechTypes">) {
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
    xp2::unimplemented(0x27a8d60);
}

// XP2 pending 0x27a8dd0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::TechTypes">) {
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
    xp2::unimplemented(0x27a8dd0);
}

// XP2 pending 0x27a9140
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Trade::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x27a9140: push   r15
    0x27a9142: push   r14
    0x27a9144: push   rbx
    0x27a9145: mov    r15,rdx
    0x27a9148: mov    rbx,rsi
    0x27a914b: mov    r14,rdi
    0x27a914e: mov    esi,0x1
    0x27a9153: mov    edx,0x1
    0x27a9158: call   1e0d050 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x27a915d: add    rax,r15
    0x27a9160: test   bl,0x1
    0x27a9163: je     27a916d
    0x27a9165: mov    rcx,QWORD PTR [rax]
    0x27a9168: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27a916d: mov    rdi,rax
    0x27a9170: call   rbx
    0x27a9172: mov    rdi,r14
    0x27a9175: mov    esi,eax
    0x27a9177: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27a917c: mov    eax,0x1
    0x27a9181: pop    rbx
    0x27a9182: pop    r14
    0x27a9184: pop    r15
    0x27a9186: ret
    */
    xp2::unimplemented(0x27a9140);
}

// XP2 pending 0x27a9270
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Trade::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x27a9270: push   rbp
    0x27a9271: push   r15
    0x27a9273: push   r14
    0x27a9275: push   r12
    0x27a9277: push   rbx
    0x27a9278: sub    rsp,0x10
    0x27a927c: mov    r12,rdx
    0x27a927f: mov    rbx,rsi
    0x27a9282: mov    r14,rdi
    0x27a9285: call   1f028e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::GetStartingArgIndex()@plt>
    0x27a928a: mov    r15d,eax
    0x27a928d: mov    esi,0x1
    0x27a9292: mov    edx,0x1
    0x27a9297: mov    rdi,r14
    0x27a929a: call   1e0d050 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x27a929f: mov    rbp,rax
    0x27a92a2: add    rbp,r12
    0x27a92a5: test   bl,0x1
    0x27a92a8: je     27a92b3
    0x27a92aa: mov    rax,QWORD PTR [rbp+0x0]
    0x27a92ae: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x27a92b3: mov    rdi,r14
    0x27a92b6: mov    esi,r15d
    0x27a92b9: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x27a92be: lea    r15,[rsp+0x8]
    0x27a92c3: mov    rdi,r15
    0x27a92c6: mov    rsi,rbp
    0x27a92c9: mov    edx,eax
    0x27a92cb: call   rbx
    0x27a92cd: mov    rdi,r14
    0x27a92d0: mov    rsi,r15
    0x27a92d3: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27a92d8: mov    eax,0x1
    0x27a92dd: add    rsp,0x10
    0x27a92e1: pop    rbx
    0x27a92e2: pop    r12
    0x27a92e4: pop    r14
    0x27a92e6: pop    r15
    0x27a92e8: pop    rbp
    0x27a92e9: ret
    */
    xp2::unimplemented(0x27a9270);
}

// XP2 pending 0x27a97b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Treasury::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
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
    xp2::unimplemented(0x27a97b0);
}

// XP2 pending 0x27a9810
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Treasury::*)() const"> func, xp2::Specialization<"std::__1::basic_string<char>">) {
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
    xp2::unimplemented(0x27a9810);
}

// XP2 pending 0x27a9890
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Treasury::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x27a9890);
}

// XP2 pending 0x27ab280
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes">) {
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
    xp2::unimplemented(0x27ab280);
}

// XP2 pending 0x27ac8b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes">) {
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
    xp2::unimplemented(0x27ac8b0);
}

// XP2 pending 0x27ac980
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes">) {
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
    xp2::unimplemented(0x27ac980);
}

// XP2 pending 0x27aca50
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes">) {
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
    xp2::unimplemented(0x27aca50);
}

// XP2 pending 0x27acb30
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes">) {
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
    xp2::unimplemented(0x27acb30);
}

// XP2 pending 0x27acc00
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::YieldTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::YieldTypes">) {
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
    xp2::unimplemented(0x27acc00);
}

// XP2 pending 0x27aef40
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x27aef40: push   r15
    0x27aef42: push   r14
    0x27aef44: push   rbx
    0x27aef45: mov    r15,rdx
    0x27aef48: mov    rbx,rsi
    0x27aef4b: mov    r14,rdi
    0x27aef4e: mov    esi,0x1
    0x27aef53: mov    edx,0x1
    0x27aef58: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27aef5d: add    rax,r15
    0x27aef60: test   bl,0x1
    0x27aef63: je     27aef6d
    0x27aef65: mov    rcx,QWORD PTR [rax]
    0x27aef68: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27aef6d: mov    rdi,rax
    0x27aef70: call   rbx
    0x27aef72: mov    rdi,r14
    0x27aef75: mov    esi,eax
    0x27aef77: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27aef7c: mov    eax,0x1
    0x27aef81: pop    rbx
    0x27aef82: pop    r14
    0x27aef84: pop    r15
    0x27aef86: ret
    */
    xp2::unimplemented(0x27aef40);
}

// XP2 pending 0x27aefb0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x27aefb0: push   r15
    0x27aefb2: push   r14
    0x27aefb4: push   rbx
    0x27aefb5: mov    r15,rdx
    0x27aefb8: mov    rbx,rsi
    0x27aefbb: mov    r14,rdi
    0x27aefbe: mov    esi,0x1
    0x27aefc3: mov    edx,0x1
    0x27aefc8: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27aefcd: add    rax,r15
    0x27aefd0: test   bl,0x1
    0x27aefd3: je     27aefdd
    0x27aefd5: mov    rcx,QWORD PTR [rax]
    0x27aefd8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27aefdd: mov    rdi,rax
    0x27aefe0: call   rbx
    0x27aefe2: mov    rdi,r14
    0x27aefe5: mov    esi,eax
    0x27aefe7: call   1f72420 <void GameCore::Lua::Args::pushValue<unsigned int>(lua_State*, unsigned int)@plt>
    0x27aefec: mov    eax,0x1
    0x27aeff1: pop    rbx
    0x27aeff2: pop    r14
    0x27aeff4: pop    r15
    0x27aeff6: ret
    */
    xp2::unimplemented(0x27aefb0);
}

// XP2 pending 0x27af000
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x27af000: push   r15
    0x27af002: push   r14
    0x27af004: push   rbx
    0x27af005: mov    r15,rdx
    0x27af008: mov    rbx,rsi
    0x27af00b: mov    r14,rdi
    0x27af00e: mov    esi,0x1
    0x27af013: mov    edx,0x1
    0x27af018: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27af01d: add    rax,r15
    0x27af020: test   bl,0x1
    0x27af023: je     27af02d
    0x27af025: mov    rcx,QWORD PTR [rax]
    0x27af028: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27af02d: mov    rdi,rax
    0x27af030: call   rbx
    0x27af032: mov    rdi,r14
    0x27af035: mov    esi,eax
    0x27af037: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x27af03c: mov    eax,0x1
    0x27af041: pop    rbx
    0x27af042: pop    r14
    0x27af044: pop    r15
    0x27af046: ret
    */
    xp2::unimplemented(0x27af000);
}

// XP2 pending 0x27af050
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::UnitTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::UnitTypes">) {
    /* XP2 assembly
    0x27af050: push   r15
    0x27af052: push   r14
    0x27af054: push   rbx
    0x27af055: mov    r15,rdx
    0x27af058: mov    rbx,rsi
    0x27af05b: mov    r14,rdi
    0x27af05e: mov    esi,0x1
    0x27af063: mov    edx,0x1
    0x27af068: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27af06d: add    rax,r15
    0x27af070: test   bl,0x1
    0x27af073: je     27af07d
    0x27af075: mov    rcx,QWORD PTR [rax]
    0x27af078: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27af07d: mov    rdi,rax
    0x27af080: call   rbx
    0x27af082: mov    rdi,r14
    0x27af085: mov    esi,eax
    0x27af087: call   1e36ca0 <void GameCore::Lua::Args::pushValue<GameCore::UnitTypes>(lua_State*, GameCore::UnitTypes)@plt>
    0x27af08c: mov    eax,0x1
    0x27af091: pop    rbx
    0x27af092: pop    r14
    0x27af094: pop    r15
    0x27af096: ret
    */
    xp2::unimplemented(0x27af050);
}

// XP2 pending 0x27af0d0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x27af0d0: push   r15
    0x27af0d2: push   r14
    0x27af0d4: push   rbx
    0x27af0d5: mov    r15,rdx
    0x27af0d8: mov    rbx,rsi
    0x27af0db: mov    r14,rdi
    0x27af0de: mov    esi,0x1
    0x27af0e3: mov    edx,0x1
    0x27af0e8: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27af0ed: add    rax,r15
    0x27af0f0: test   bl,0x1
    0x27af0f3: je     27af0fd
    0x27af0f5: mov    rcx,QWORD PTR [rax]
    0x27af0f8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27af0fd: mov    rdi,rax
    0x27af100: call   rbx
    0x27af102: movzx  esi,al
    0x27af105: mov    rdi,r14
    0x27af108: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27af10d: mov    eax,0x1
    0x27af112: pop    rbx
    0x27af113: pop    r14
    0x27af115: pop    r15
    0x27af117: ret
    */
    xp2::unimplemented(0x27af0d0);
}

// XP2 pending 0x27af270
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x27af270: push   r15
    0x27af272: push   r14
    0x27af274: push   rbx
    0x27af275: sub    rsp,0x10
    0x27af279: mov    r15,rdx
    0x27af27c: mov    rbx,rsi
    0x27af27f: mov    r14,rdi
    0x27af282: mov    esi,0x1
    0x27af287: mov    edx,0x1
    0x27af28c: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27af291: add    rax,r15
    0x27af294: test   bl,0x1
    0x27af297: je     27af2a1
    0x27af299: mov    rcx,QWORD PTR [rax]
    0x27af29c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27af2a1: lea    r15,[rsp+0x8]
    0x27af2a6: mov    rdi,r15
    0x27af2a9: mov    rsi,rax
    0x27af2ac: call   rbx
    0x27af2ae: mov    rdi,r14
    0x27af2b1: mov    rsi,r15
    0x27af2b4: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x27af2b9: mov    eax,0x1
    0x27af2be: add    rsp,0x10
    0x27af2c2: pop    rbx
    0x27af2c3: pop    r14
    0x27af2c5: pop    r15
    0x27af2c7: ret
    */
    xp2::unimplemented(0x27af270);
}

// XP2 pending 0x27af3c0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x27af3c0: push   r15
    0x27af3c2: push   r14
    0x27af3c4: push   rbx
    0x27af3c5: mov    r15,rdx
    0x27af3c8: mov    rbx,rsi
    0x27af3cb: mov    r14,rdi
    0x27af3ce: mov    esi,0x1
    0x27af3d3: mov    edx,0x1
    0x27af3d8: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27af3dd: add    rax,r15
    0x27af3e0: test   bl,0x1
    0x27af3e3: je     27af3ed
    0x27af3e5: mov    rcx,QWORD PTR [rax]
    0x27af3e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27af3ed: mov    rdi,rax
    0x27af3f0: call   rbx
    0x27af3f2: mov    rdi,r14
    0x27af3f5: mov    esi,eax
    0x27af3f7: call   1e67de0 <void GameCore::Lua::Args::pushValue<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes)@plt>
    0x27af3fc: mov    eax,0x1
    0x27af401: pop    rbx
    0x27af402: pop    r14
    0x27af404: pop    r15
    0x27af406: ret
    */
    xp2::unimplemented(0x27af3c0);
}

// XP2 pending 0x27af430
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HeroClassTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::HeroClassTypes">) {
    /* XP2 assembly
    0x27af430: push   r15
    0x27af432: push   r14
    0x27af434: push   rbx
    0x27af435: mov    r15,rdx
    0x27af438: mov    rbx,rsi
    0x27af43b: mov    r14,rdi
    0x27af43e: mov    esi,0x1
    0x27af443: mov    edx,0x1
    0x27af448: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27af44d: add    rax,r15
    0x27af450: test   bl,0x1
    0x27af453: je     27af45d
    0x27af455: mov    rcx,QWORD PTR [rax]
    0x27af458: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27af45d: mov    rdi,rax
    0x27af460: call   rbx
    0x27af462: mov    rdi,r14
    0x27af465: mov    esi,eax
    0x27af467: call   1e59660 <void GameCore::Lua::Args::pushValue<GameCore::HeroClassTypes>(lua_State*, GameCore::HeroClassTypes)@plt>
    0x27af46c: mov    eax,0x1
    0x27af471: pop    rbx
    0x27af472: pop    r14
    0x27af474: pop    r15
    0x27af476: ret
    */
    xp2::unimplemented(0x27af430);
}

// XP2 pending 0x27af480
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"const char *">) {
    /* XP2 assembly
    0x27af480: push   r15
    0x27af482: push   r14
    0x27af484: push   rbx
    0x27af485: mov    r15,rdx
    0x27af488: mov    rbx,rsi
    0x27af48b: mov    r14,rdi
    0x27af48e: mov    esi,0x1
    0x27af493: mov    edx,0x1
    0x27af498: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27af49d: add    rax,r15
    0x27af4a0: test   bl,0x1
    0x27af4a3: je     27af4ad
    0x27af4a5: mov    rcx,QWORD PTR [rax]
    0x27af4a8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27af4ad: mov    rdi,rax
    0x27af4b0: call   rbx
    0x27af4b2: mov    rdi,r14
    0x27af4b5: mov    rsi,rax
    0x27af4b8: call   1f02ae0 <void GameCore::Lua::Args::pushValue<char const*>(lua_State*, char const*)@plt>
    0x27af4bd: mov    eax,0x1
    0x27af4c2: pop    rbx
    0x27af4c3: pop    r14
    0x27af4c5: pop    r15
    0x27af4c7: ret
    */
    xp2::unimplemented(0x27af480);
}

// XP2 pending 0x27af4e0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::MilitaryFormationTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::MilitaryFormationTypes">) {
    /* XP2 assembly
    0x27af4e0: push   r15
    0x27af4e2: push   r14
    0x27af4e4: push   rbx
    0x27af4e5: mov    r15,rdx
    0x27af4e8: mov    rbx,rsi
    0x27af4eb: mov    r14,rdi
    0x27af4ee: mov    esi,0x1
    0x27af4f3: mov    edx,0x1
    0x27af4f8: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27af4fd: add    rax,r15
    0x27af500: test   bl,0x1
    0x27af503: je     27af50d
    0x27af505: mov    rcx,QWORD PTR [rax]
    0x27af508: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27af50d: mov    rdi,rax
    0x27af510: call   rbx
    0x27af512: mov    rdi,r14
    0x27af515: mov    esi,eax
    0x27af517: call   1e89550 <void GameCore::Lua::Args::pushValue<GameCore::MilitaryFormationTypes>(lua_State*, GameCore::MilitaryFormationTypes)@plt>
    0x27af51c: mov    eax,0x1
    0x27af521: pop    rbx
    0x27af522: pop    r14
    0x27af524: pop    r15
    0x27af526: ret
    */
    xp2::unimplemented(0x27af4e0);
}

// XP2 pending 0x27af550
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::FormationClassTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::FormationClassTypes">) {
    /* XP2 assembly
    0x27af550: push   r15
    0x27af552: push   r14
    0x27af554: push   rbx
    0x27af555: mov    r15,rdx
    0x27af558: mov    rbx,rsi
    0x27af55b: mov    r14,rdi
    0x27af55e: mov    esi,0x1
    0x27af563: mov    edx,0x1
    0x27af568: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27af56d: add    rax,r15
    0x27af570: test   bl,0x1
    0x27af573: je     27af57d
    0x27af575: mov    rcx,QWORD PTR [rax]
    0x27af578: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27af57d: mov    rdi,rax
    0x27af580: call   rbx
    0x27af582: mov    rdi,r14
    0x27af585: mov    esi,eax
    0x27af587: call   1f29be0 <void GameCore::Lua::Args::pushValue<GameCore::FormationClassTypes>(lua_State*, GameCore::FormationClassTypes)@plt>
    0x27af58c: mov    eax,0x1
    0x27af591: pop    rbx
    0x27af592: pop    r14
    0x27af594: pop    r15
    0x27af596: ret
    */
    xp2::unimplemented(0x27af550);
}

// XP2 pending 0x27af5f0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::UnitOperationTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::UnitOperationTypes">) {
    /* XP2 assembly
    0x27af5f0: push   r15
    0x27af5f2: push   r14
    0x27af5f4: push   rbx
    0x27af5f5: mov    r15,rdx
    0x27af5f8: mov    rbx,rsi
    0x27af5fb: mov    r14,rdi
    0x27af5fe: mov    esi,0x1
    0x27af603: mov    edx,0x1
    0x27af608: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27af60d: add    rax,r15
    0x27af610: test   bl,0x1
    0x27af613: je     27af61d
    0x27af615: mov    rcx,QWORD PTR [rax]
    0x27af618: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27af61d: mov    rdi,rax
    0x27af620: call   rbx
    0x27af622: mov    rdi,r14
    0x27af625: mov    esi,eax
    0x27af627: call   1e34ba0 <void GameCore::Lua::Args::pushValue<GameCore::UnitOperationTypes>(lua_State*, GameCore::UnitOperationTypes)@plt>
    0x27af62c: mov    eax,0x1
    0x27af631: pop    rbx
    0x27af632: pop    r14
    0x27af634: pop    r15
    0x27af636: ret
    */
    xp2::unimplemented(0x27af5f0);
}

// XP2 pending 0x27b0350
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Unit::Archaeology::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x27b0350: push   r15
    0x27b0352: push   r14
    0x27b0354: push   rbx
    0x27b0355: mov    r15,rdx
    0x27b0358: mov    rbx,rsi
    0x27b035b: mov    r14,rdi
    0x27b035e: mov    esi,0x1
    0x27b0363: mov    edx,0x1
    0x27b0368: call   1e13510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::GetInstance(lua_State*, int, bool)@plt>
    0x27b036d: add    rax,r15
    0x27b0370: test   bl,0x1
    0x27b0373: je     27b037d
    0x27b0375: mov    rcx,QWORD PTR [rax]
    0x27b0378: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27b037d: mov    rdi,rax
    0x27b0380: call   rbx
    0x27b0382: mov    rdi,r14
    0x27b0385: mov    esi,eax
    0x27b0387: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27b038c: mov    eax,0x1
    0x27b0391: pop    rbx
    0x27b0392: pop    r14
    0x27b0394: pop    r15
    0x27b0396: ret
    */
    xp2::unimplemented(0x27b0350);
}

// XP2 pending 0x27b03b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatWorkListIndex (GameCore::Cache::Unit::Archaeology::*)() const"> func, xp2::Specialization<"GameCore::GreatWorkListIndex">) {
    /* XP2 assembly
    0x27b03b0: push   r15
    0x27b03b2: push   r14
    0x27b03b4: push   rbx
    0x27b03b5: mov    r15,rdx
    0x27b03b8: mov    rbx,rsi
    0x27b03bb: mov    r14,rdi
    0x27b03be: mov    esi,0x1
    0x27b03c3: mov    edx,0x1
    0x27b03c8: call   1e13510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::GetInstance(lua_State*, int, bool)@plt>
    0x27b03cd: add    rax,r15
    0x27b03d0: test   bl,0x1
    0x27b03d3: je     27b03dd
    0x27b03d5: mov    rcx,QWORD PTR [rax]
    0x27b03d8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27b03dd: mov    rdi,rax
    0x27b03e0: call   rbx
    0x27b03e2: mov    rdi,r14
    0x27b03e5: mov    esi,eax
    0x27b03e7: call   1f02a00 <void GameCore::Lua::Args::pushValue<GameCore::GreatWorkListIndex>(lua_State*, GameCore::GreatWorkListIndex)@plt>
    0x27b03ec: mov    eax,0x1
    0x27b03f1: pop    rbx
    0x27b03f2: pop    r14
    0x27b03f4: pop    r15
    0x27b03f6: ret
    */
    xp2::unimplemented(0x27b03b0);
}

// XP2 pending 0x27b0410
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Cache::Unit::Archaeology::*)() const"> func, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x27b0410: push   r15
    0x27b0412: push   r14
    0x27b0414: push   rbx
    0x27b0415: mov    r15,rdx
    0x27b0418: mov    rbx,rsi
    0x27b041b: mov    r14,rdi
    0x27b041e: mov    esi,0x1
    0x27b0423: mov    edx,0x1
    0x27b0428: call   1e13510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::GetInstance(lua_State*, int, bool)@plt>
    0x27b042d: add    rax,r15
    0x27b0430: test   bl,0x1
    0x27b0433: je     27b043d
    0x27b0435: mov    rcx,QWORD PTR [rax]
    0x27b0438: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27b043d: mov    rdi,rax
    0x27b0440: call   rbx
    0x27b0442: mov    rdi,r14
    0x27b0445: mov    esi,eax
    0x27b0447: call   1f72420 <void GameCore::Lua::Args::pushValue<unsigned int>(lua_State*, unsigned int)@plt>
    0x27b044c: mov    eax,0x1
    0x27b0451: pop    rbx
    0x27b0452: pop    r14
    0x27b0454: pop    r15
    0x27b0456: ret
    */
    xp2::unimplemented(0x27b0410);
}

// XP2 pending 0x27b0470
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BuildingTypes (GameCore::Cache::Unit::Archaeology::*)() const"> func, xp2::Specialization<"GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x27b0470: push   r15
    0x27b0472: push   r14
    0x27b0474: push   rbx
    0x27b0475: mov    r15,rdx
    0x27b0478: mov    rbx,rsi
    0x27b047b: mov    r14,rdi
    0x27b047e: mov    esi,0x1
    0x27b0483: mov    edx,0x1
    0x27b0488: call   1e13510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::GetInstance(lua_State*, int, bool)@plt>
    0x27b048d: add    rax,r15
    0x27b0490: test   bl,0x1
    0x27b0493: je     27b049d
    0x27b0495: mov    rcx,QWORD PTR [rax]
    0x27b0498: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27b049d: mov    rdi,rax
    0x27b04a0: call   rbx
    0x27b04a2: mov    rdi,r14
    0x27b04a5: mov    esi,eax
    0x27b04a7: call   1e5b6f0 <void GameCore::Lua::Args::pushValue<GameCore::BuildingTypes>(lua_State*, GameCore::BuildingTypes)@plt>
    0x27b04ac: mov    eax,0x1
    0x27b04b1: pop    rbx
    0x27b04b2: pop    r14
    0x27b04b4: pop    r15
    0x27b04b6: ret
    */
    xp2::unimplemented(0x27b0470);
}

// XP2 pending 0x27b10b0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x27b10b0: push   r15
    0x27b10b2: push   r14
    0x27b10b4: push   rbx
    0x27b10b5: mov    r15,rdx
    0x27b10b8: mov    rbx,rsi
    0x27b10bb: mov    r14,rdi
    0x27b10be: mov    esi,0x1
    0x27b10c3: mov    edx,0x1
    0x27b10c8: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b10cd: add    rax,r15
    0x27b10d0: test   bl,0x1
    0x27b10d3: je     27b10dd
    0x27b10d5: mov    rcx,QWORD PTR [rax]
    0x27b10d8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27b10dd: mov    rdi,rax
    0x27b10e0: call   rbx
    0x27b10e2: movzx  esi,al
    0x27b10e5: mov    rdi,r14
    0x27b10e8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x27b10ed: mov    eax,0x1
    0x27b10f2: pop    rbx
    0x27b10f3: pop    r14
    0x27b10f5: pop    r15
    0x27b10f7: ret
    */
    xp2::unimplemented(0x27b10b0);
}

// XP2 pending 0x27b1100
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatPersonIndividualTypes (GameCore::Cache::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x27b1100: push   r15
    0x27b1102: push   r14
    0x27b1104: push   rbx
    0x27b1105: mov    r15,rdx
    0x27b1108: mov    rbx,rsi
    0x27b110b: mov    r14,rdi
    0x27b110e: mov    esi,0x1
    0x27b1113: mov    edx,0x1
    0x27b1118: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b111d: add    rax,r15
    0x27b1120: test   bl,0x1
    0x27b1123: je     27b112d
    0x27b1125: mov    rcx,QWORD PTR [rax]
    0x27b1128: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27b112d: mov    rdi,rax
    0x27b1130: call   rbx
    0x27b1132: mov    rdi,r14
    0x27b1135: mov    esi,eax
    0x27b1137: call   1ef8380 <void GameCore::Lua::Args::pushValue<GameCore::GreatPersonIndividualTypes>(lua_State*, GameCore::GreatPersonIndividualTypes)@plt>
    0x27b113c: mov    eax,0x1
    0x27b1141: pop    rbx
    0x27b1142: pop    r14
    0x27b1144: pop    r15
    0x27b1146: ret
    */
    xp2::unimplemented(0x27b1100);
}

// XP2 pending 0x27b1160
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatPersonClassTypes (GameCore::Cache::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"GameCore::GreatPersonClassTypes">) {
    /* XP2 assembly
    0x27b1160: push   r15
    0x27b1162: push   r14
    0x27b1164: push   rbx
    0x27b1165: mov    r15,rdx
    0x27b1168: mov    rbx,rsi
    0x27b116b: mov    r14,rdi
    0x27b116e: mov    esi,0x1
    0x27b1173: mov    edx,0x1
    0x27b1178: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b117d: add    rax,r15
    0x27b1180: test   bl,0x1
    0x27b1183: je     27b118d
    0x27b1185: mov    rcx,QWORD PTR [rax]
    0x27b1188: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27b118d: mov    rdi,rax
    0x27b1190: call   rbx
    0x27b1192: mov    rdi,r14
    0x27b1195: mov    esi,eax
    0x27b1197: call   1e920b0 <void GameCore::Lua::Args::pushValue<GameCore::GreatPersonClassTypes>(lua_State*, GameCore::GreatPersonClassTypes)@plt>
    0x27b119c: mov    eax,0x1
    0x27b11a1: pop    rbx
    0x27b11a2: pop    r14
    0x27b11a4: pop    r15
    0x27b11a6: ret
    */
    xp2::unimplemented(0x27b1160);
}

// XP2 pending 0x27b11c0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x27b11c0: push   r15
    0x27b11c2: push   r14
    0x27b11c4: push   rbx
    0x27b11c5: mov    r15,rdx
    0x27b11c8: mov    rbx,rsi
    0x27b11cb: mov    r14,rdi
    0x27b11ce: mov    esi,0x1
    0x27b11d3: mov    edx,0x1
    0x27b11d8: call   1fb7010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x27b11dd: add    rax,r15
    0x27b11e0: test   bl,0x1
    0x27b11e3: je     27b11ed
    0x27b11e5: mov    rcx,QWORD PTR [rax]
    0x27b11e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x27b11ed: mov    rdi,rax
    0x27b11f0: call   rbx
    0x27b11f2: mov    rdi,r14
    0x27b11f5: mov    esi,eax
    0x27b11f7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x27b11fc: mov    eax,0x1
    0x27b1201: pop    rbx
    0x27b1202: pop    r14
    0x27b1204: pop    r15
    0x27b1206: ret
    */
    xp2::unimplemented(0x27b11c0);
}

// XP2 pending 0x27b4850
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Unit::RockBand::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x27b4850);
}

// XP2 pending 0x27b48a0
int32_t MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Unit::RockBand::*)() const"> func, xp2::Specialization<"bool">) {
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
    xp2::unimplemented(0x27b48a0);
}

// XP2 pending 0x2c9f790
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int)"> func, xp2::Specialization<"GameCore::PlayerTypes, int">) {
    /* XP2 assembly
    0x2c9f790: push   rbp
    0x2c9f791: push   r15
    0x2c9f793: push   r14
    0x2c9f795: push   r12
    0x2c9f797: push   rbx
    0x2c9f798: mov    r12,rdx
    0x2c9f79b: mov    r14,rsi
    0x2c9f79e: mov    r15,rdi
    0x2c9f7a1: call   1e82320 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetStartingArgIndex()@plt>
    0x2c9f7a6: mov    ebp,eax
    0x2c9f7a8: mov    esi,0x1
    0x2c9f7ad: mov    edx,0x1
    0x2c9f7b2: mov    rdi,r15
    0x2c9f7b5: call   1e96e40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9f7ba: mov    rbx,rax
    0x2c9f7bd: add    rbx,r12
    0x2c9f7c0: test   r14b,0x1
    0x2c9f7c4: je     2c9f7ce
    0x2c9f7c6: mov    rax,QWORD PTR [rbx]
    0x2c9f7c9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2c9f7ce: mov    rdi,r15
    0x2c9f7d1: mov    esi,ebp
    0x2c9f7d3: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2c9f7d8: mov    r12d,eax
    0x2c9f7db: add    ebp,0x1
    0x2c9f7de: mov    rdi,r15
    0x2c9f7e1: mov    esi,ebp
    0x2c9f7e3: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2c9f7e8: mov    rdi,rbx
    0x2c9f7eb: mov    esi,r12d
    0x2c9f7ee: mov    edx,eax
    0x2c9f7f0: call   r14
    0x2c9f7f3: xor    eax,eax
    0x2c9f7f5: pop    rbx
    0x2c9f7f6: pop    r12
    0x2c9f7f8: pop    r14
    0x2c9f7fa: pop    r15
    0x2c9f7fc: pop    rbp
    0x2c9f7fd: ret
    */
    xp2::unimplemented(0x2c9f790);
}

// XP2 pending 0x2c9f810
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2c9f810: push   rbp
    0x2c9f811: push   r15
    0x2c9f813: push   r14
    0x2c9f815: push   r12
    0x2c9f817: push   rbx
    0x2c9f818: mov    r12,rdx
    0x2c9f81b: mov    rbx,rsi
    0x2c9f81e: mov    r14,rdi
    0x2c9f821: call   1e82320 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetStartingArgIndex()@plt>
    0x2c9f826: mov    r15d,eax
    0x2c9f829: mov    esi,0x1
    0x2c9f82e: mov    edx,0x1
    0x2c9f833: mov    rdi,r14
    0x2c9f836: call   1e96e40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9f83b: mov    rbp,rax
    0x2c9f83e: add    rbp,r12
    0x2c9f841: test   bl,0x1
    0x2c9f844: je     2c9f84f
    0x2c9f846: mov    rax,QWORD PTR [rbp+0x0]
    0x2c9f84a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2c9f84f: mov    rdi,r14
    0x2c9f852: mov    esi,r15d
    0x2c9f855: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2c9f85a: mov    rdi,rbp
    0x2c9f85d: mov    esi,eax
    0x2c9f85f: call   rbx
    0x2c9f861: mov    rdi,r14
    0x2c9f864: mov    esi,eax
    0x2c9f866: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2c9f86b: mov    eax,0x1
    0x2c9f870: pop    rbx
    0x2c9f871: pop    r12
    0x2c9f873: pop    r14
    0x2c9f875: pop    r15
    0x2c9f877: pop    rbp
    0x2c9f878: ret
    */
    xp2::unimplemented(0x2c9f810);
}

// XP2 pending 0x2c9f880
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"const char *, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2c9f880: push   rbp
    0x2c9f881: push   r15
    0x2c9f883: push   r14
    0x2c9f885: push   r12
    0x2c9f887: push   rbx
    0x2c9f888: mov    r12,rdx
    0x2c9f88b: mov    rbx,rsi
    0x2c9f88e: mov    r14,rdi
    0x2c9f891: call   1e82320 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetStartingArgIndex()@plt>
    0x2c9f896: mov    r15d,eax
    0x2c9f899: mov    esi,0x1
    0x2c9f89e: mov    edx,0x1
    0x2c9f8a3: mov    rdi,r14
    0x2c9f8a6: call   1e96e40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9f8ab: mov    rbp,rax
    0x2c9f8ae: add    rbp,r12
    0x2c9f8b1: test   bl,0x1
    0x2c9f8b4: je     2c9f8bf
    0x2c9f8b6: mov    rax,QWORD PTR [rbp+0x0]
    0x2c9f8ba: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2c9f8bf: mov    rdi,r14
    0x2c9f8c2: mov    esi,r15d
    0x2c9f8c5: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2c9f8ca: mov    rdi,rbp
    0x2c9f8cd: mov    esi,eax
    0x2c9f8cf: call   rbx
    0x2c9f8d1: mov    rdi,r14
    0x2c9f8d4: mov    rsi,rax
    0x2c9f8d7: call   1f02ae0 <void GameCore::Lua::Args::pushValue<char const*>(lua_State*, char const*)@plt>
    0x2c9f8dc: mov    eax,0x1
    0x2c9f8e1: pop    rbx
    0x2c9f8e2: pop    r12
    0x2c9f8e4: pop    r14
    0x2c9f8e6: pop    r15
    0x2c9f8e8: pop    rbp
    0x2c9f8e9: ret
    */
    xp2::unimplemented(0x2c9f880);
}

// XP2 pending 0x2c9f8f0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::AI::Diplomatic::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2c9f8f0: push   r15
    0x2c9f8f2: push   r14
    0x2c9f8f4: push   rbx
    0x2c9f8f5: mov    r15,rdx
    0x2c9f8f8: mov    rbx,rsi
    0x2c9f8fb: mov    r14,rdi
    0x2c9f8fe: mov    esi,0x1
    0x2c9f903: mov    edx,0x1
    0x2c9f908: call   1e96e40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9f90d: add    rax,r15
    0x2c9f910: test   bl,0x1
    0x2c9f913: je     2c9f91d
    0x2c9f915: mov    rcx,QWORD PTR [rax]
    0x2c9f918: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2c9f91d: mov    rdi,rax
    0x2c9f920: call   rbx
    0x2c9f922: movzx  esi,al
    0x2c9f925: mov    rdi,r14
    0x2c9f928: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2c9f92d: mov    eax,0x1
    0x2c9f932: pop    rbx
    0x2c9f933: pop    r14
    0x2c9f935: pop    r15
    0x2c9f937: ret
    */
    xp2::unimplemented(0x2c9f8f0);
}

// XP2 pending 0x2c9f940
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Diplomatic::*)(bool)"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2c9f940: push   rbp
    0x2c9f941: push   r15
    0x2c9f943: push   r14
    0x2c9f945: push   r12
    0x2c9f947: push   rbx
    0x2c9f948: mov    r12,rdx
    0x2c9f94b: mov    rbx,rsi
    0x2c9f94e: mov    r14,rdi
    0x2c9f951: call   1e82320 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetStartingArgIndex()@plt>
    0x2c9f956: mov    r15d,eax
    0x2c9f959: mov    esi,0x1
    0x2c9f95e: mov    edx,0x1
    0x2c9f963: mov    rdi,r14
    0x2c9f966: call   1e96e40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9f96b: mov    rbp,rax
    0x2c9f96e: add    rbp,r12
    0x2c9f971: test   bl,0x1
    0x2c9f974: je     2c9f97f
    0x2c9f976: mov    rax,QWORD PTR [rbp+0x0]
    0x2c9f97a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2c9f97f: mov    rdi,r14
    0x2c9f982: mov    esi,r15d
    0x2c9f985: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2c9f98a: movzx  esi,al
    0x2c9f98d: mov    rdi,rbp
    0x2c9f990: call   rbx
    0x2c9f992: xor    eax,eax
    0x2c9f994: pop    rbx
    0x2c9f995: pop    r12
    0x2c9f997: pop    r14
    0x2c9f999: pop    r15
    0x2c9f99b: pop    rbp
    0x2c9f99c: ret
    */
    xp2::unimplemented(0x2c9f940);
}

// XP2 pending 0x2c9fc70
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::AI::Military::*)(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS">) {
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
    xp2::unimplemented(0x2c9fc70);
}

// XP2 pending 0x2c9fe30
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(GameCore::PlayerTypes, bool)"> func, xp2::Specialization<"GameCore::PlayerTypes, bool">) {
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
    xp2::unimplemented(0x2c9fe30);
}

// XP2 pending 0x2c9fea0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(bool)"> func, xp2::Specialization<"bool">) {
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
    xp2::unimplemented(0x2c9fea0);
}

// XP2 pending 0x2c9ff70
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::AI::Military::*)() const"> func, xp2::Specialization<"bool">) {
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
    xp2::unimplemented(0x2c9ff70);
}

// XP2 pending 0x2c9ffc0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(GameCore::PlayerTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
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
    xp2::unimplemented(0x2c9ffc0);
}

// XP2 pending 0x2ca0020
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::AI::Military::*)(const char *, GameCore::PlayerTypes, int, int)"> func, xp2::Specialization<"unsigned int, const char *, GameCore::PlayerTypes, int, int">) {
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
    xp2::unimplemented(0x2ca0020);
}

// XP2 pending 0x2ca00e0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::AI::Military::*)(const char *, GameCore::PlayerTypes)"> func, xp2::Specialization<"unsigned int, const char *, GameCore::PlayerTypes">) {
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
    xp2::unimplemented(0x2ca00e0);
}

// XP2 pending 0x2ca0160
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(unsigned int, int, int)"> func, xp2::Specialization<"unsigned int, int, int">) {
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
    xp2::unimplemented(0x2ca0160);
}

// XP2 pending 0x2ca0200
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(unsigned int)"> func, xp2::Specialization<"unsigned int">) {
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
    xp2::unimplemented(0x2ca0200);
}

// XP2 pending 0x2ca0260
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(unsigned int, unsigned int)"> func, xp2::Specialization<"unsigned int, unsigned int">) {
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
    xp2::unimplemented(0x2ca0260);
}

// XP2 pending 0x2ca02d0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)()"> func) {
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
    xp2::unimplemented(0x2ca02d0);
}

// XP2 pending 0x2ca0380
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IAiReligious, GameCore::AI::Religious">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Religious::*)(GameCore::ReligionTypes)"> func, xp2::Specialization<"GameCore::ReligionTypes">) {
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
    xp2::unimplemented(0x2ca0380);
}

// XP2 pending 0x2ca0910
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Barbarian::Manager::*)(GameCore::BarbarianTribeTypes, int)"> func, xp2::Specialization<"int, GameCore::BarbarianTribeTypes, int">) {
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
    xp2::unimplemented(0x2ca0910);
}

// XP2 pending 0x2ca0aa0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Barbarian::Manager::*)(GameCore::BarbarianNameTypes, int)"> func, xp2::Specialization<"int, GameCore::BarbarianNameTypes, int">) {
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
    xp2::unimplemented(0x2ca0aa0);
}

// XP2 pending 0x2ca0b30
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Barbarian::Manager::*)(int, const char *, int, int, int)"> func, xp2::Specialization<"bool, int, const char *, int, int, int">) {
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
    xp2::unimplemented(0x2ca0b30);
}

// XP2 pending 0x2ca0c00
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Barbarian::Manager::*)(int, const char *, GameCore::PlayerTypes, unsigned int)"> func, xp2::Specialization<"bool, int, const char *, GameCore::PlayerTypes, unsigned int">) {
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
    xp2::unimplemented(0x2ca0c00);
}

// XP2 pending 0x2ca2f60
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICity, GameCore::City::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Instance::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2ca2f60: push   r15
    0x2ca2f62: push   r14
    0x2ca2f64: push   rbx
    0x2ca2f65: mov    r15,rdx
    0x2ca2f68: mov    rbx,rsi
    0x2ca2f6b: mov    r14,rdi
    0x2ca2f6e: mov    esi,0x1
    0x2ca2f73: mov    edx,0x1
    0x2ca2f78: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca2f7d: add    rax,r15
    0x2ca2f80: test   bl,0x1
    0x2ca2f83: je     2ca2f8d
    0x2ca2f85: mov    rcx,QWORD PTR [rax]
    0x2ca2f88: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ca2f8d: mov    rdi,rax
    0x2ca2f90: call   rbx
    0x2ca2f92: mov    rdi,r14
    0x2ca2f95: mov    esi,eax
    0x2ca2f97: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ca2f9c: mov    eax,0x1
    0x2ca2fa1: pop    rbx
    0x2ca2fa2: pop    r14
    0x2ca2fa4: pop    r15
    0x2ca2fa6: ret
    */
    xp2::unimplemented(0x2ca2f60);
}

// XP2 pending 0x2ca2fb0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICity, GameCore::City::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::City::Instance::*)(int)"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2ca2fb0: push   rbp
    0x2ca2fb1: push   r15
    0x2ca2fb3: push   r14
    0x2ca2fb5: push   r12
    0x2ca2fb7: push   rbx
    0x2ca2fb8: mov    r12,rdx
    0x2ca2fbb: mov    rbx,rsi
    0x2ca2fbe: mov    r14,rdi
    0x2ca2fc1: call   1ecfb30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetStartingArgIndex()@plt>
    0x2ca2fc6: mov    r15d,eax
    0x2ca2fc9: mov    esi,0x1
    0x2ca2fce: mov    edx,0x1
    0x2ca2fd3: mov    rdi,r14
    0x2ca2fd6: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca2fdb: mov    rbp,rax
    0x2ca2fde: add    rbp,r12
    0x2ca2fe1: test   bl,0x1
    0x2ca2fe4: je     2ca2fef
    0x2ca2fe6: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca2fea: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca2fef: mov    rdi,r14
    0x2ca2ff2: mov    esi,r15d
    0x2ca2ff5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca2ffa: mov    rdi,rbp
    0x2ca2ffd: mov    esi,eax
    0x2ca2fff: call   rbx
    0x2ca3001: xor    eax,eax
    0x2ca3003: pop    rbx
    0x2ca3004: pop    r12
    0x2ca3006: pop    r14
    0x2ca3008: pop    r15
    0x2ca300a: pop    rbp
    0x2ca300b: ret
    */
    xp2::unimplemented(0x2ca2fb0);
}

// XP2 pending 0x2ca3020
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICity, GameCore::City::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::City::Instance::*)(const char *)"> func, xp2::Specialization<"const char *">) {
    /* XP2 assembly
    0x2ca3020: push   rbp
    0x2ca3021: push   r15
    0x2ca3023: push   r14
    0x2ca3025: push   r12
    0x2ca3027: push   rbx
    0x2ca3028: mov    r12,rdx
    0x2ca302b: mov    rbx,rsi
    0x2ca302e: mov    r14,rdi
    0x2ca3031: call   1ecfb30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetStartingArgIndex()@plt>
    0x2ca3036: mov    r15d,eax
    0x2ca3039: mov    esi,0x1
    0x2ca303e: mov    edx,0x1
    0x2ca3043: mov    rdi,r14
    0x2ca3046: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca304b: mov    rbp,rax
    0x2ca304e: add    rbp,r12
    0x2ca3051: test   bl,0x1
    0x2ca3054: je     2ca305f
    0x2ca3056: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca305a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca305f: mov    rdi,r14
    0x2ca3062: mov    esi,r15d
    0x2ca3065: call   1f3ad30 <char const* GameCore::Lua::Args::toValue<char const*>(lua_State*, int)@plt>
    0x2ca306a: mov    rdi,rbp
    0x2ca306d: mov    rsi,rax
    0x2ca3070: call   rbx
    0x2ca3072: xor    eax,eax
    0x2ca3074: pop    rbx
    0x2ca3075: pop    r12
    0x2ca3077: pop    r14
    0x2ca3079: pop    r15
    0x2ca307b: pop    rbp
    0x2ca307c: ret
    */
    xp2::unimplemented(0x2ca3020);
}

// XP2 pending 0x2ca4240
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityBuildings, GameCore::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"bool, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2ca4240: push   rbp
    0x2ca4241: push   r15
    0x2ca4243: push   r14
    0x2ca4245: push   r12
    0x2ca4247: push   rbx
    0x2ca4248: mov    r12,rdx
    0x2ca424b: mov    rbx,rsi
    0x2ca424e: mov    r14,rdi
    0x2ca4251: call   1e2c180 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetStartingArgIndex()@plt>
    0x2ca4256: mov    r15d,eax
    0x2ca4259: mov    esi,0x1
    0x2ca425e: mov    edx,0x1
    0x2ca4263: mov    rdi,r14
    0x2ca4266: call   1efa230 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca426b: mov    rbp,rax
    0x2ca426e: add    rbp,r12
    0x2ca4271: test   bl,0x1
    0x2ca4274: je     2ca427f
    0x2ca4276: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca427a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca427f: mov    rdi,r14
    0x2ca4282: mov    esi,r15d
    0x2ca4285: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x2ca428a: mov    rdi,rbp
    0x2ca428d: mov    esi,eax
    0x2ca428f: call   rbx
    0x2ca4291: movzx  esi,al
    0x2ca4294: mov    rdi,r14
    0x2ca4297: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ca429c: mov    eax,0x1
    0x2ca42a1: pop    rbx
    0x2ca42a2: pop    r12
    0x2ca42a4: pop    r14
    0x2ca42a6: pop    r15
    0x2ca42a8: pop    rbp
    0x2ca42a9: ret
    */
    xp2::unimplemented(0x2ca4240);
}

// XP2 pending 0x2ca42c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityBuildings, GameCore::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2ca42c0: push   rbp
    0x2ca42c1: push   r15
    0x2ca42c3: push   r14
    0x2ca42c5: push   r12
    0x2ca42c7: push   rbx
    0x2ca42c8: mov    r12,rdx
    0x2ca42cb: mov    rbx,rsi
    0x2ca42ce: mov    r14,rdi
    0x2ca42d1: call   1e2c180 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetStartingArgIndex()@plt>
    0x2ca42d6: mov    r15d,eax
    0x2ca42d9: mov    esi,0x1
    0x2ca42de: mov    edx,0x1
    0x2ca42e3: mov    rdi,r14
    0x2ca42e6: call   1efa230 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca42eb: mov    rbp,rax
    0x2ca42ee: add    rbp,r12
    0x2ca42f1: test   bl,0x1
    0x2ca42f4: je     2ca42ff
    0x2ca42f6: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca42fa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca42ff: mov    rdi,r14
    0x2ca4302: mov    esi,r15d
    0x2ca4305: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x2ca430a: mov    rdi,rbp
    0x2ca430d: mov    esi,eax
    0x2ca430f: call   rbx
    0x2ca4311: mov    rdi,r14
    0x2ca4314: mov    esi,eax
    0x2ca4316: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ca431b: mov    eax,0x1
    0x2ca4320: pop    rbx
    0x2ca4321: pop    r12
    0x2ca4323: pop    r14
    0x2ca4325: pop    r15
    0x2ca4327: pop    rbp
    0x2ca4328: ret
    */
    xp2::unimplemented(0x2ca42c0);
}

// XP2 pending 0x2ca4330
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityBuildings, GameCore::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::City::Buildings::*)(GameCore::BuildingTypes)"> func, xp2::Specialization<"GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2ca4330: push   rbp
    0x2ca4331: push   r15
    0x2ca4333: push   r14
    0x2ca4335: push   r12
    0x2ca4337: push   rbx
    0x2ca4338: mov    r12,rdx
    0x2ca433b: mov    rbx,rsi
    0x2ca433e: mov    r14,rdi
    0x2ca4341: call   1e2c180 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetStartingArgIndex()@plt>
    0x2ca4346: mov    r15d,eax
    0x2ca4349: mov    esi,0x1
    0x2ca434e: mov    edx,0x1
    0x2ca4353: mov    rdi,r14
    0x2ca4356: call   1efa230 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca435b: mov    rbp,rax
    0x2ca435e: add    rbp,r12
    0x2ca4361: test   bl,0x1
    0x2ca4364: je     2ca436f
    0x2ca4366: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca436a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca436f: mov    rdi,r14
    0x2ca4372: mov    esi,r15d
    0x2ca4375: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x2ca437a: mov    rdi,rbp
    0x2ca437d: mov    esi,eax
    0x2ca437f: call   rbx
    0x2ca4381: xor    eax,eax
    0x2ca4383: pop    rbx
    0x2ca4384: pop    r12
    0x2ca4386: pop    r14
    0x2ca4388: pop    r15
    0x2ca438a: pop    rbp
    0x2ca438b: ret
    */
    xp2::unimplemented(0x2ca4330);
}

// XP2 pending 0x2ca4390
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityBuildings, GameCore::City::Buildings">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::City::Buildings::*)(GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes)"> func, xp2::Specialization<"GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2ca4390: push   rbp
    0x2ca4391: push   r15
    0x2ca4393: push   r14
    0x2ca4395: push   r13
    0x2ca4397: push   r12
    0x2ca4399: push   rbx
    0x2ca439a: push   rax
    0x2ca439b: mov    r13,rdx
    0x2ca439e: mov    r14,rsi
    0x2ca43a1: mov    r15,rdi
    0x2ca43a4: call   1e2c180 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetStartingArgIndex()@plt>
    0x2ca43a9: mov    ebx,eax
    0x2ca43ab: mov    esi,0x1
    0x2ca43b0: mov    edx,0x1
    0x2ca43b5: mov    rdi,r15
    0x2ca43b8: call   1efa230 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca43bd: mov    r12,rax
    0x2ca43c0: add    r12,r13
    0x2ca43c3: test   r14b,0x1
    0x2ca43c7: je     2ca43d2
    0x2ca43c9: mov    rax,QWORD PTR [r12]
    0x2ca43cd: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca43d2: mov    rdi,r15
    0x2ca43d5: mov    esi,ebx
    0x2ca43d7: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x2ca43dc: mov    DWORD PTR [rsp+0x4],eax
    0x2ca43e0: lea    esi,[rbx+0x1]
    0x2ca43e3: mov    rdi,r15
    0x2ca43e6: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca43eb: mov    r13d,eax
    0x2ca43ee: lea    esi,[rbx+0x2]
    0x2ca43f1: mov    rdi,r15
    0x2ca43f4: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca43f9: mov    ebp,eax
    0x2ca43fb: add    ebx,0x3
    0x2ca43fe: mov    rdi,r15
    0x2ca4401: mov    esi,ebx
    0x2ca4403: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2ca4408: movzx  edx,r13b
    0x2ca440c: movzx  ecx,bpl
    0x2ca4410: mov    rdi,r12
    0x2ca4413: mov    esi,DWORD PTR [rsp+0x4]
    0x2ca4417: mov    r8d,eax
    0x2ca441a: call   r14
    0x2ca441d: xor    eax,eax
    0x2ca441f: add    rsp,0x8
    0x2ca4423: pop    rbx
    0x2ca4424: pop    r12
    0x2ca4426: pop    r13
    0x2ca4428: pop    r14
    0x2ca442a: pop    r15
    0x2ca442c: pop    rbp
    0x2ca442d: ret
    */
    xp2::unimplemented(0x2ca4390);
}

// XP2 pending 0x2ca4550
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityCitizens, GameCore::City::Citizens">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::City::Citizens::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"bool, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2ca4550: push   rbp
    0x2ca4551: push   r15
    0x2ca4553: push   r14
    0x2ca4555: push   r12
    0x2ca4557: push   rbx
    0x2ca4558: mov    r12,rdx
    0x2ca455b: mov    rbx,rsi
    0x2ca455e: mov    r14,rdi
    0x2ca4561: call   1f9f630 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::GetStartingArgIndex()@plt>
    0x2ca4566: mov    r15d,eax
    0x2ca4569: mov    esi,0x1
    0x2ca456e: mov    edx,0x1
    0x2ca4573: mov    rdi,r14
    0x2ca4576: call   1ef5780 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca457b: mov    rbp,rax
    0x2ca457e: add    rbp,r12
    0x2ca4581: test   bl,0x1
    0x2ca4584: je     2ca458f
    0x2ca4586: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca458a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca458f: mov    rdi,r14
    0x2ca4592: mov    esi,r15d
    0x2ca4595: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x2ca459a: mov    rdi,rbp
    0x2ca459d: mov    esi,eax
    0x2ca459f: call   rbx
    0x2ca45a1: movzx  esi,al
    0x2ca45a4: mov    rdi,r14
    0x2ca45a7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ca45ac: mov    eax,0x1
    0x2ca45b1: pop    rbx
    0x2ca45b2: pop    r12
    0x2ca45b4: pop    r14
    0x2ca45b6: pop    r15
    0x2ca45b8: pop    rbp
    0x2ca45b9: ret
    */
    xp2::unimplemented(0x2ca4550);
}

// XP2 pending 0x2ca46b0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityCitizens, GameCore::City::Citizens">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::City::Citizens::*)(GameCore::YieldTypes, bool)"> func, xp2::Specialization<"GameCore::YieldTypes, bool">) {
    /* XP2 assembly
    0x2ca46b0: push   rbp
    0x2ca46b1: push   r15
    0x2ca46b3: push   r14
    0x2ca46b5: push   r12
    0x2ca46b7: push   rbx
    0x2ca46b8: mov    r12,rdx
    0x2ca46bb: mov    r14,rsi
    0x2ca46be: mov    r15,rdi
    0x2ca46c1: call   1f9f630 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::GetStartingArgIndex()@plt>
    0x2ca46c6: mov    ebp,eax
    0x2ca46c8: mov    esi,0x1
    0x2ca46cd: mov    edx,0x1
    0x2ca46d2: mov    rdi,r15
    0x2ca46d5: call   1ef5780 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca46da: mov    rbx,rax
    0x2ca46dd: add    rbx,r12
    0x2ca46e0: test   r14b,0x1
    0x2ca46e4: je     2ca46ee
    0x2ca46e6: mov    rax,QWORD PTR [rbx]
    0x2ca46e9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca46ee: mov    rdi,r15
    0x2ca46f1: mov    esi,ebp
    0x2ca46f3: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x2ca46f8: mov    r12d,eax
    0x2ca46fb: add    ebp,0x1
    0x2ca46fe: mov    rdi,r15
    0x2ca4701: mov    esi,ebp
    0x2ca4703: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca4708: movzx  edx,al
    0x2ca470b: mov    rdi,rbx
    0x2ca470e: mov    esi,r12d
    0x2ca4711: call   r14
    0x2ca4714: xor    eax,eax
    0x2ca4716: pop    rbx
    0x2ca4717: pop    r12
    0x2ca4719: pop    r14
    0x2ca471b: pop    r15
    0x2ca471d: pop    rbp
    0x2ca471e: ret
    */
    xp2::unimplemented(0x2ca46b0);
}

// XP2 pending 0x2ca5020
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityDistricts, GameCore::City::Districts">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Districts::*)(GameCore::DistrictTypes) const"> func, xp2::Specialization<"int, GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x2ca5020: push   rbp
    0x2ca5021: push   r15
    0x2ca5023: push   r14
    0x2ca5025: push   r12
    0x2ca5027: push   rbx
    0x2ca5028: mov    r12,rdx
    0x2ca502b: mov    rbx,rsi
    0x2ca502e: mov    r14,rdi
    0x2ca5031: call   1e47780 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetStartingArgIndex()@plt>
    0x2ca5036: mov    r15d,eax
    0x2ca5039: mov    esi,0x1
    0x2ca503e: mov    edx,0x1
    0x2ca5043: mov    rdi,r14
    0x2ca5046: call   1e8efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca504b: mov    rbp,rax
    0x2ca504e: add    rbp,r12
    0x2ca5051: test   bl,0x1
    0x2ca5054: je     2ca505f
    0x2ca5056: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca505a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca505f: mov    rdi,r14
    0x2ca5062: mov    esi,r15d
    0x2ca5065: call   1e661f0 <GameCore::DistrictTypes GameCore::Lua::Args::toValue<GameCore::DistrictTypes>(lua_State*, int)@plt>
    0x2ca506a: mov    rdi,rbp
    0x2ca506d: mov    esi,eax
    0x2ca506f: call   rbx
    0x2ca5071: mov    rdi,r14
    0x2ca5074: mov    esi,eax
    0x2ca5076: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ca507b: mov    eax,0x1
    0x2ca5080: pop    rbx
    0x2ca5081: pop    r12
    0x2ca5083: pop    r14
    0x2ca5085: pop    r15
    0x2ca5087: pop    rbp
    0x2ca5088: ret
    */
    xp2::unimplemented(0x2ca5020);
}

// XP2 pending 0x2ca50a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityDistricts, GameCore::City::Districts">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Districts::*)(bool, bool, bool, bool, bool) const"> func, xp2::Specialization<"int, bool, bool, bool, bool, bool">) {
    /* XP2 assembly
    0x2ca50a0: push   rbp
    0x2ca50a1: push   r15
    0x2ca50a3: push   r14
    0x2ca50a5: push   r13
    0x2ca50a7: push   r12
    0x2ca50a9: push   rbx
    0x2ca50aa: sub    rsp,0x18
    0x2ca50ae: mov    r13,rdx
    0x2ca50b1: mov    rbp,rsi
    0x2ca50b4: mov    r12,rdi
    0x2ca50b7: call   1e47780 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetStartingArgIndex()@plt>
    0x2ca50bc: mov    ebx,eax
    0x2ca50be: mov    esi,0x1
    0x2ca50c3: mov    edx,0x1
    0x2ca50c8: mov    rdi,r12
    0x2ca50cb: call   1e8efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca50d0: mov    r15,rax
    0x2ca50d3: add    r15,r13
    0x2ca50d6: test   bpl,0x1
    0x2ca50da: je     2ca50e4
    0x2ca50dc: mov    rax,QWORD PTR [r15]
    0x2ca50df: mov    rbp,QWORD PTR [rax+rbp*1-0x1]
    0x2ca50e4: mov    QWORD PTR [rsp+0x10],rbp
    0x2ca50e9: mov    rdi,r12
    0x2ca50ec: mov    esi,ebx
    0x2ca50ee: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca50f3: mov    BYTE PTR [rsp+0xf],al
    0x2ca50f7: lea    esi,[rbx+0x1]
    0x2ca50fa: mov    rdi,r12
    0x2ca50fd: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca5102: mov    r13d,eax
    0x2ca5105: lea    esi,[rbx+0x2]
    0x2ca5108: mov    rdi,r12
    0x2ca510b: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca5110: mov    ebp,eax
    0x2ca5112: lea    esi,[rbx+0x3]
    0x2ca5115: mov    rdi,r12
    0x2ca5118: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca511d: mov    r14d,eax
    0x2ca5120: add    ebx,0x4
    0x2ca5123: mov    rdi,r12
    0x2ca5126: mov    esi,ebx
    0x2ca5128: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca512d: movzx  esi,BYTE PTR [rsp+0xf]
    0x2ca5132: movzx  edx,r13b
    0x2ca5136: movzx  ecx,bpl
    0x2ca513a: movzx  r8d,r14b
    0x2ca513e: movzx  r9d,al
    0x2ca5142: mov    rdi,r15
    0x2ca5145: call   QWORD PTR [rsp+0x10]
    0x2ca5149: mov    rdi,r12
    0x2ca514c: mov    esi,eax
    0x2ca514e: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ca5153: mov    eax,0x1
    0x2ca5158: add    rsp,0x18
    0x2ca515c: pop    rbx
    0x2ca515d: pop    r12
    0x2ca515f: pop    r13
    0x2ca5161: pop    r14
    0x2ca5163: pop    r15
    0x2ca5165: pop    rbp
    0x2ca5166: ret
    */
    xp2::unimplemented(0x2ca50a0);
}

// XP2 pending 0x2ca5170
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityDistricts, GameCore::City::Districts">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Districts::*)(GameCore::DistrictTypes, bool, bool) const"> func, xp2::Specialization<"int, GameCore::DistrictTypes, bool, bool">) {
    /* XP2 assembly
    0x2ca5170: push   rbp
    0x2ca5171: push   r15
    0x2ca5173: push   r14
    0x2ca5175: push   r13
    0x2ca5177: push   r12
    0x2ca5179: push   rbx
    0x2ca517a: push   rax
    0x2ca517b: mov    r13,rdx
    0x2ca517e: mov    r14,rsi
    0x2ca5181: mov    r15,rdi
    0x2ca5184: call   1e47780 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetStartingArgIndex()@plt>
    0x2ca5189: mov    ebx,eax
    0x2ca518b: mov    esi,0x1
    0x2ca5190: mov    edx,0x1
    0x2ca5195: mov    rdi,r15
    0x2ca5198: call   1e8efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca519d: mov    r12,rax
    0x2ca51a0: add    r12,r13
    0x2ca51a3: test   r14b,0x1
    0x2ca51a7: je     2ca51b2
    0x2ca51a9: mov    rax,QWORD PTR [r12]
    0x2ca51ad: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca51b2: mov    rdi,r15
    0x2ca51b5: mov    esi,ebx
    0x2ca51b7: call   1e661f0 <GameCore::DistrictTypes GameCore::Lua::Args::toValue<GameCore::DistrictTypes>(lua_State*, int)@plt>
    0x2ca51bc: mov    ebp,eax
    0x2ca51be: lea    esi,[rbx+0x1]
    0x2ca51c1: mov    rdi,r15
    0x2ca51c4: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca51c9: mov    r13d,eax
    0x2ca51cc: add    ebx,0x2
    0x2ca51cf: mov    rdi,r15
    0x2ca51d2: mov    esi,ebx
    0x2ca51d4: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca51d9: movzx  edx,r13b
    0x2ca51dd: movzx  ecx,al
    0x2ca51e0: mov    rdi,r12
    0x2ca51e3: mov    esi,ebp
    0x2ca51e5: call   r14
    0x2ca51e8: mov    rdi,r15
    0x2ca51eb: mov    esi,eax
    0x2ca51ed: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ca51f2: mov    eax,0x1
    0x2ca51f7: add    rsp,0x8
    0x2ca51fb: pop    rbx
    0x2ca51fc: pop    r12
    0x2ca51fe: pop    r13
    0x2ca5200: pop    r14
    0x2ca5202: pop    r15
    0x2ca5204: pop    rbp
    0x2ca5205: ret
    */
    xp2::unimplemented(0x2ca5170);
}

// XP2 pending 0x2ca5210
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityDistricts, GameCore::City::Districts">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::City::Districts::*)(GameCore::DistrictTypes, bool, bool) const"> func, xp2::Specialization<"bool, GameCore::DistrictTypes, bool, bool">) {
    /* XP2 assembly
    0x2ca5210: push   rbp
    0x2ca5211: push   r15
    0x2ca5213: push   r14
    0x2ca5215: push   r13
    0x2ca5217: push   r12
    0x2ca5219: push   rbx
    0x2ca521a: push   rax
    0x2ca521b: mov    r13,rdx
    0x2ca521e: mov    r14,rsi
    0x2ca5221: mov    r15,rdi
    0x2ca5224: call   1e47780 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetStartingArgIndex()@plt>
    0x2ca5229: mov    ebx,eax
    0x2ca522b: mov    esi,0x1
    0x2ca5230: mov    edx,0x1
    0x2ca5235: mov    rdi,r15
    0x2ca5238: call   1e8efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca523d: mov    r12,rax
    0x2ca5240: add    r12,r13
    0x2ca5243: test   r14b,0x1
    0x2ca5247: je     2ca5252
    0x2ca5249: mov    rax,QWORD PTR [r12]
    0x2ca524d: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2ca5252: mov    rdi,r15
    0x2ca5255: mov    esi,ebx
    0x2ca5257: call   1e661f0 <GameCore::DistrictTypes GameCore::Lua::Args::toValue<GameCore::DistrictTypes>(lua_State*, int)@plt>
    0x2ca525c: mov    ebp,eax
    0x2ca525e: lea    esi,[rbx+0x1]
    0x2ca5261: mov    rdi,r15
    0x2ca5264: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca5269: mov    r13d,eax
    0x2ca526c: add    ebx,0x2
    0x2ca526f: mov    rdi,r15
    0x2ca5272: mov    esi,ebx
    0x2ca5274: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ca5279: movzx  edx,r13b
    0x2ca527d: movzx  ecx,al
    0x2ca5280: mov    rdi,r12
    0x2ca5283: mov    esi,ebp
    0x2ca5285: call   r14
    0x2ca5288: movzx  esi,al
    0x2ca528b: mov    rdi,r15
    0x2ca528e: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ca5293: mov    eax,0x1
    0x2ca5298: add    rsp,0x8
    0x2ca529c: pop    rbx
    0x2ca529d: pop    r12
    0x2ca529f: pop    r13
    0x2ca52a1: pop    r14
    0x2ca52a3: pop    r15
    0x2ca52a5: pop    rbp
    0x2ca52a6: ret
    */
    xp2::unimplemented(0x2ca5210);
}

// XP2 pending 0x2ca5600
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityGrowth, GameCore::City::Growth">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Growth::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2ca5600: push   r15
    0x2ca5602: push   r14
    0x2ca5604: push   rbx
    0x2ca5605: mov    r15,rdx
    0x2ca5608: mov    rbx,rsi
    0x2ca560b: mov    r14,rdi
    0x2ca560e: mov    esi,0x1
    0x2ca5613: mov    edx,0x1
    0x2ca5618: call   1f7dee0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca561d: add    rax,r15
    0x2ca5620: test   bl,0x1
    0x2ca5623: je     2ca562d
    0x2ca5625: mov    rcx,QWORD PTR [rax]
    0x2ca5628: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ca562d: mov    rdi,rax
    0x2ca5630: call   rbx
    0x2ca5632: mov    rdi,r14
    0x2ca5635: mov    esi,eax
    0x2ca5637: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ca563c: mov    eax,0x1
    0x2ca5641: pop    rbx
    0x2ca5642: pop    r14
    0x2ca5644: pop    r15
    0x2ca5646: ret
    */
    xp2::unimplemented(0x2ca5600);
}

// XP2 pending 0x2ca5730
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityGrowth, GameCore::City::Growth">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::City::Growth::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x2ca5730: push   r15
    0x2ca5732: push   r14
    0x2ca5734: push   rbx
    0x2ca5735: sub    rsp,0x10
    0x2ca5739: mov    r15,rdx
    0x2ca573c: mov    rbx,rsi
    0x2ca573f: mov    r14,rdi
    0x2ca5742: mov    esi,0x1
    0x2ca5747: mov    edx,0x1
    0x2ca574c: call   1f7dee0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca5751: add    rax,r15
    0x2ca5754: test   bl,0x1
    0x2ca5757: je     2ca5761
    0x2ca5759: mov    rcx,QWORD PTR [rax]
    0x2ca575c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ca5761: lea    r15,[rsp+0x8]
    0x2ca5766: mov    rdi,r15
    0x2ca5769: mov    rsi,rax
    0x2ca576c: call   rbx
    0x2ca576e: mov    rdi,r14
    0x2ca5771: mov    rsi,r15
    0x2ca5774: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2ca5779: mov    eax,0x1
    0x2ca577e: add    rsp,0x10
    0x2ca5782: pop    rbx
    0x2ca5783: pop    r14
    0x2ca5785: pop    r15
    0x2ca5787: ret
    */
    xp2::unimplemented(0x2ca5730);
}

// XP2 pending 0x2ca5790
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityGrowth, GameCore::City::Growth">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HappinessTypes (GameCore::City::Growth::*)() const"> func, xp2::Specialization<"GameCore::HappinessTypes">) {
    /* XP2 assembly
    0x2ca5790: push   r15
    0x2ca5792: push   r14
    0x2ca5794: push   rbx
    0x2ca5795: mov    r15,rdx
    0x2ca5798: mov    rbx,rsi
    0x2ca579b: mov    r14,rdi
    0x2ca579e: mov    esi,0x1
    0x2ca57a3: mov    edx,0x1
    0x2ca57a8: call   1f7dee0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca57ad: add    rax,r15
    0x2ca57b0: test   bl,0x1
    0x2ca57b3: je     2ca57bd
    0x2ca57b5: mov    rcx,QWORD PTR [rax]
    0x2ca57b8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ca57bd: mov    rdi,rax
    0x2ca57c0: call   rbx
    0x2ca57c2: mov    rdi,r14
    0x2ca57c5: mov    esi,eax
    0x2ca57c7: call   1e099f0 <void GameCore::Lua::Args::pushValue<GameCore::HappinessTypes>(lua_State*, GameCore::HappinessTypes)@plt>
    0x2ca57cc: mov    eax,0x1
    0x2ca57d1: pop    rbx
    0x2ca57d2: pop    r14
    0x2ca57d4: pop    r15
    0x2ca57d6: ret
    */
    xp2::unimplemented(0x2ca5790);
}

// XP2 pending 0x2ca6450
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityReligion, GameCore::City::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::City::Religion::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2ca6450: push   r15
    0x2ca6452: push   r14
    0x2ca6454: push   rbx
    0x2ca6455: mov    r15,rdx
    0x2ca6458: mov    rbx,rsi
    0x2ca645b: mov    r14,rdi
    0x2ca645e: mov    esi,0x1
    0x2ca6463: mov    edx,0x1
    0x2ca6468: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca646d: add    rax,r15
    0x2ca6470: test   bl,0x1
    0x2ca6473: je     2ca647d
    0x2ca6475: mov    rcx,QWORD PTR [rax]
    0x2ca6478: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ca647d: mov    rdi,rax
    0x2ca6480: call   rbx
    0x2ca6482: mov    rdi,r14
    0x2ca6485: mov    esi,eax
    0x2ca6487: call   1e67de0 <void GameCore::Lua::Args::pushValue<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes)@plt>
    0x2ca648c: mov    eax,0x1
    0x2ca6491: pop    rbx
    0x2ca6492: pop    r14
    0x2ca6494: pop    r15
    0x2ca6496: ret
    */
    xp2::unimplemented(0x2ca6450);
}

// XP2 pending 0x2ca64a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::ICityReligion, GameCore::City::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BeliefTypes (GameCore::City::Religion::*)() const"> func, xp2::Specialization<"GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x2ca64a0: push   r15
    0x2ca64a2: push   r14
    0x2ca64a4: push   rbx
    0x2ca64a5: mov    r15,rdx
    0x2ca64a8: mov    rbx,rsi
    0x2ca64ab: mov    r14,rdi
    0x2ca64ae: mov    esi,0x1
    0x2ca64b3: mov    edx,0x1
    0x2ca64b8: call   1f08fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca64bd: add    rax,r15
    0x2ca64c0: test   bl,0x1
    0x2ca64c3: je     2ca64cd
    0x2ca64c5: mov    rcx,QWORD PTR [rax]
    0x2ca64c8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ca64cd: mov    rdi,rax
    0x2ca64d0: call   rbx
    0x2ca64d2: mov    rdi,r14
    0x2ca64d5: mov    esi,eax
    0x2ca64d7: call   1f551f0 <void GameCore::Lua::Args::pushValue<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes)@plt>
    0x2ca64dc: mov    eax,0x1
    0x2ca64e1: pop    rbx
    0x2ca64e2: pop    r14
    0x2ca64e4: pop    r15
    0x2ca64e6: ret
    */
    xp2::unimplemented(0x2ca64a0);
}

// XP2 pending 0x2ca9a30
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Diplomacy::Deal::Instance::*)(unsigned int)"> func, xp2::Specialization<"bool, unsigned int">) {
    /* XP2 assembly
    0x2ca9a30: push   rbp
    0x2ca9a31: push   r15
    0x2ca9a33: push   r14
    0x2ca9a35: push   r12
    0x2ca9a37: push   rbx
    0x2ca9a38: mov    r12,rdx
    0x2ca9a3b: mov    rbx,rsi
    0x2ca9a3e: mov    r14,rdi
    0x2ca9a41: call   1e71e70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetStartingArgIndex()@plt>
    0x2ca9a46: mov    r15d,eax
    0x2ca9a49: mov    esi,0x1
    0x2ca9a4e: mov    edx,0x1
    0x2ca9a53: mov    rdi,r14
    0x2ca9a56: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca9a5b: mov    rbp,rax
    0x2ca9a5e: add    rbp,r12
    0x2ca9a61: test   bl,0x1
    0x2ca9a64: je     2ca9a6f
    0x2ca9a66: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca9a6a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca9a6f: mov    rdi,r14
    0x2ca9a72: mov    esi,r15d
    0x2ca9a75: call   1f4fbf0 <unsigned int GameCore::Lua::Args::toValue<unsigned int>(lua_State*, int)@plt>
    0x2ca9a7a: mov    rdi,rbp
    0x2ca9a7d: mov    esi,eax
    0x2ca9a7f: call   rbx
    0x2ca9a81: movzx  esi,al
    0x2ca9a84: mov    rdi,r14
    0x2ca9a87: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ca9a8c: mov    eax,0x1
    0x2ca9a91: pop    rbx
    0x2ca9a92: pop    r12
    0x2ca9a94: pop    r14
    0x2ca9a96: pop    r15
    0x2ca9a98: pop    rbp
    0x2ca9a99: ret
    */
    xp2::unimplemented(0x2ca9a30);
}

// XP2 pending 0x2ca9ab0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Diplomacy::Deal::Instance::*)(int)"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2ca9ab0: push   rbp
    0x2ca9ab1: push   r15
    0x2ca9ab3: push   r14
    0x2ca9ab5: push   r12
    0x2ca9ab7: push   rbx
    0x2ca9ab8: mov    r12,rdx
    0x2ca9abb: mov    rbx,rsi
    0x2ca9abe: mov    r14,rdi
    0x2ca9ac1: call   1e71e70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetStartingArgIndex()@plt>
    0x2ca9ac6: mov    r15d,eax
    0x2ca9ac9: mov    esi,0x1
    0x2ca9ace: mov    edx,0x1
    0x2ca9ad3: mov    rdi,r14
    0x2ca9ad6: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca9adb: mov    rbp,rax
    0x2ca9ade: add    rbp,r12
    0x2ca9ae1: test   bl,0x1
    0x2ca9ae4: je     2ca9aef
    0x2ca9ae6: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca9aea: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca9aef: mov    rdi,r14
    0x2ca9af2: mov    esi,r15d
    0x2ca9af5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ca9afa: mov    rdi,rbp
    0x2ca9afd: mov    esi,eax
    0x2ca9aff: call   rbx
    0x2ca9b01: xor    eax,eax
    0x2ca9b03: pop    rbx
    0x2ca9b04: pop    r12
    0x2ca9b06: pop    r14
    0x2ca9b08: pop    r15
    0x2ca9b0a: pop    rbp
    0x2ca9b0b: ret
    */
    xp2::unimplemented(0x2ca9ab0);
}

// XP2 pending 0x2ca9b10
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Diplomacy::Deal::Instance::*)(unsigned int)"> func, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x2ca9b10: push   rbp
    0x2ca9b11: push   r15
    0x2ca9b13: push   r14
    0x2ca9b15: push   r12
    0x2ca9b17: push   rbx
    0x2ca9b18: mov    r12,rdx
    0x2ca9b1b: mov    rbx,rsi
    0x2ca9b1e: mov    r14,rdi
    0x2ca9b21: call   1e71e70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetStartingArgIndex()@plt>
    0x2ca9b26: mov    r15d,eax
    0x2ca9b29: mov    esi,0x1
    0x2ca9b2e: mov    edx,0x1
    0x2ca9b33: mov    rdi,r14
    0x2ca9b36: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca9b3b: mov    rbp,rax
    0x2ca9b3e: add    rbp,r12
    0x2ca9b41: test   bl,0x1
    0x2ca9b44: je     2ca9b4f
    0x2ca9b46: mov    rax,QWORD PTR [rbp+0x0]
    0x2ca9b4a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ca9b4f: mov    rdi,r14
    0x2ca9b52: mov    esi,r15d
    0x2ca9b55: call   1f4fbf0 <unsigned int GameCore::Lua::Args::toValue<unsigned int>(lua_State*, int)@plt>
    0x2ca9b5a: mov    rdi,rbp
    0x2ca9b5d: mov    esi,eax
    0x2ca9b5f: call   rbx
    0x2ca9b61: xor    eax,eax
    0x2ca9b63: pop    rbx
    0x2ca9b64: pop    r12
    0x2ca9b66: pop    r14
    0x2ca9b68: pop    r15
    0x2ca9b6a: pop    rbp
    0x2ca9b6b: ret
    */
    xp2::unimplemented(0x2ca9b10);
}

// XP2 pending 0x2ca9b70
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Diplomacy::Deal::Instance::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2ca9b70: push   r15
    0x2ca9b72: push   r14
    0x2ca9b74: push   rbx
    0x2ca9b75: mov    r15,rdx
    0x2ca9b78: mov    rbx,rsi
    0x2ca9b7b: mov    r14,rdi
    0x2ca9b7e: mov    esi,0x1
    0x2ca9b83: mov    edx,0x1
    0x2ca9b88: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca9b8d: add    rax,r15
    0x2ca9b90: test   bl,0x1
    0x2ca9b93: je     2ca9b9d
    0x2ca9b95: mov    rcx,QWORD PTR [rax]
    0x2ca9b98: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ca9b9d: mov    rdi,rax
    0x2ca9ba0: call   rbx
    0x2ca9ba2: movzx  esi,al
    0x2ca9ba5: mov    rdi,r14
    0x2ca9ba8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ca9bad: mov    eax,0x1
    0x2ca9bb2: pop    rbx
    0x2ca9bb3: pop    r14
    0x2ca9bb5: pop    r15
    0x2ca9bb7: ret
    */
    xp2::unimplemented(0x2ca9b70);
}

// XP2 pending 0x2caad90
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Diplomacy::Deal::Item::Instance::*)() const"> func, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x2caad90: push   r15
    0x2caad92: push   r14
    0x2caad94: push   rbx
    0x2caad95: mov    r15,rdx
    0x2caad98: mov    rbx,rsi
    0x2caad9b: mov    r14,rdi
    0x2caad9e: mov    esi,0x1
    0x2caada3: mov    edx,0x1
    0x2caada8: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caadad: add    rax,r15
    0x2caadb0: test   bl,0x1
    0x2caadb3: je     2caadbd
    0x2caadb5: mov    rcx,QWORD PTR [rax]
    0x2caadb8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2caadbd: mov    rdi,rax
    0x2caadc0: call   rbx
    0x2caadc2: mov    rdi,r14
    0x2caadc5: mov    esi,eax
    0x2caadc7: call   1f72420 <void GameCore::Lua::Args::pushValue<unsigned int>(lua_State*, unsigned int)@plt>
    0x2caadcc: mov    eax,0x1
    0x2caadd1: pop    rbx
    0x2caadd2: pop    r14
    0x2caadd4: pop    r15
    0x2caadd6: ret
    */
    xp2::unimplemented(0x2caad90);
}

// XP2 pending 0x2caade0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Diplomacy::Deal::Item::Instance::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2caade0: push   r15
    0x2caade2: push   r14
    0x2caade4: push   rbx
    0x2caade5: mov    r15,rdx
    0x2caade8: mov    rbx,rsi
    0x2caadeb: mov    r14,rdi
    0x2caadee: mov    esi,0x1
    0x2caadf3: mov    edx,0x1
    0x2caadf8: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caadfd: add    rax,r15
    0x2caae00: test   bl,0x1
    0x2caae03: je     2caae0d
    0x2caae05: mov    rcx,QWORD PTR [rax]
    0x2caae08: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2caae0d: mov    rdi,rax
    0x2caae10: call   rbx
    0x2caae12: movzx  esi,al
    0x2caae15: mov    rdi,r14
    0x2caae18: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2caae1d: mov    eax,0x1
    0x2caae22: pop    rbx
    0x2caae23: pop    r14
    0x2caae25: pop    r15
    0x2caae27: ret
    */
    xp2::unimplemented(0x2caade0);
}

// XP2 pending 0x2caae30
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Diplomacy::Deal::Item::Instance::*)(unsigned int)"> func, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x2caae30: push   rbp
    0x2caae31: push   r15
    0x2caae33: push   r14
    0x2caae35: push   r12
    0x2caae37: push   rbx
    0x2caae38: mov    r12,rdx
    0x2caae3b: mov    rbx,rsi
    0x2caae3e: mov    r14,rdi
    0x2caae41: call   1efe410 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetStartingArgIndex()@plt>
    0x2caae46: mov    r15d,eax
    0x2caae49: mov    esi,0x1
    0x2caae4e: mov    edx,0x1
    0x2caae53: mov    rdi,r14
    0x2caae56: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caae5b: mov    rbp,rax
    0x2caae5e: add    rbp,r12
    0x2caae61: test   bl,0x1
    0x2caae64: je     2caae6f
    0x2caae66: mov    rax,QWORD PTR [rbp+0x0]
    0x2caae6a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2caae6f: mov    rdi,r14
    0x2caae72: mov    esi,r15d
    0x2caae75: call   1f4fbf0 <unsigned int GameCore::Lua::Args::toValue<unsigned int>(lua_State*, int)@plt>
    0x2caae7a: mov    rdi,rbp
    0x2caae7d: mov    esi,eax
    0x2caae7f: call   rbx
    0x2caae81: xor    eax,eax
    0x2caae83: pop    rbx
    0x2caae84: pop    r12
    0x2caae86: pop    r14
    0x2caae88: pop    r15
    0x2caae8a: pop    rbp
    0x2caae8b: ret
    */
    xp2::unimplemented(0x2caae30);
}

// XP2 pending 0x2caaea0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::Diplomacy::Deal::Item::Types (GameCore::Diplomacy::Deal::Item::Instance::*)() const"> func, xp2::Specialization<"GameCore::Diplomacy::Deal::Item::Types">) {
    /* XP2 assembly
    0x2caaea0: push   r15
    0x2caaea2: push   r14
    0x2caaea4: push   rbx
    0x2caaea5: mov    r15,rdx
    0x2caaea8: mov    rbx,rsi
    0x2caaeab: mov    r14,rdi
    0x2caaeae: mov    esi,0x1
    0x2caaeb3: mov    edx,0x1
    0x2caaeb8: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caaebd: add    rax,r15
    0x2caaec0: test   bl,0x1
    0x2caaec3: je     2caaecd
    0x2caaec5: mov    rcx,QWORD PTR [rax]
    0x2caaec8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2caaecd: mov    rdi,rax
    0x2caaed0: call   rbx
    0x2caaed2: mov    rdi,r14
    0x2caaed5: mov    esi,eax
    0x2caaed7: call   1f6cc90 <void GameCore::Lua::Args::pushValue<GameCore::Diplomacy::Deal::Item::Types>(lua_State*, GameCore::Diplomacy::Deal::Item::Types)@plt>
    0x2caaedc: mov    eax,0x1
    0x2caaee1: pop    rbx
    0x2caaee2: pop    r14
    0x2caaee4: pop    r15
    0x2caaee6: ret
    */
    xp2::unimplemented(0x2caaea0);
}

// XP2 pending 0x2caaf00
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Diplomacy::Deal::Item::Instance::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2caaf00: push   r15
    0x2caaf02: push   r14
    0x2caaf04: push   rbx
    0x2caaf05: mov    r15,rdx
    0x2caaf08: mov    rbx,rsi
    0x2caaf0b: mov    r14,rdi
    0x2caaf0e: mov    esi,0x1
    0x2caaf13: mov    edx,0x1
    0x2caaf18: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caaf1d: add    rax,r15
    0x2caaf20: test   bl,0x1
    0x2caaf23: je     2caaf2d
    0x2caaf25: mov    rcx,QWORD PTR [rax]
    0x2caaf28: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2caaf2d: mov    rdi,rax
    0x2caaf30: call   rbx
    0x2caaf32: mov    rdi,r14
    0x2caaf35: mov    esi,eax
    0x2caaf37: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2caaf3c: mov    eax,0x1
    0x2caaf41: pop    rbx
    0x2caaf42: pop    r14
    0x2caaf44: pop    r15
    0x2caaf46: ret
    */
    xp2::unimplemented(0x2caaf00);
}

// XP2 pending 0x2caaf50
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Diplomacy::Deal::Item::Instance::*)(int)"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2caaf50: push   rbp
    0x2caaf51: push   r15
    0x2caaf53: push   r14
    0x2caaf55: push   r12
    0x2caaf57: push   rbx
    0x2caaf58: mov    r12,rdx
    0x2caaf5b: mov    rbx,rsi
    0x2caaf5e: mov    r14,rdi
    0x2caaf61: call   1efe410 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetStartingArgIndex()@plt>
    0x2caaf66: mov    r15d,eax
    0x2caaf69: mov    esi,0x1
    0x2caaf6e: mov    edx,0x1
    0x2caaf73: mov    rdi,r14
    0x2caaf76: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caaf7b: mov    rbp,rax
    0x2caaf7e: add    rbp,r12
    0x2caaf81: test   bl,0x1
    0x2caaf84: je     2caaf8f
    0x2caaf86: mov    rax,QWORD PTR [rbp+0x0]
    0x2caaf8a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2caaf8f: mov    rdi,r14
    0x2caaf92: mov    esi,r15d
    0x2caaf95: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2caaf9a: mov    rdi,rbp
    0x2caaf9d: mov    esi,eax
    0x2caaf9f: call   rbx
    0x2caafa1: xor    eax,eax
    0x2caafa3: pop    rbx
    0x2caafa4: pop    r12
    0x2caafa6: pop    r14
    0x2caafa8: pop    r15
    0x2caafaa: pop    rbp
    0x2caafab: ret
    */
    xp2::unimplemented(0x2caaf50);
}

// XP2 pending 0x2caafb0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Diplomacy::Deal::Item::Instance::*)(bool)"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2caafb0: push   rbp
    0x2caafb1: push   r15
    0x2caafb3: push   r14
    0x2caafb5: push   r12
    0x2caafb7: push   rbx
    0x2caafb8: mov    r12,rdx
    0x2caafbb: mov    rbx,rsi
    0x2caafbe: mov    r14,rdi
    0x2caafc1: call   1efe410 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetStartingArgIndex()@plt>
    0x2caafc6: mov    r15d,eax
    0x2caafc9: mov    esi,0x1
    0x2caafce: mov    edx,0x1
    0x2caafd3: mov    rdi,r14
    0x2caafd6: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caafdb: mov    rbp,rax
    0x2caafde: add    rbp,r12
    0x2caafe1: test   bl,0x1
    0x2caafe4: je     2caafef
    0x2caafe6: mov    rax,QWORD PTR [rbp+0x0]
    0x2caafea: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2caafef: mov    rdi,r14
    0x2caaff2: mov    esi,r15d
    0x2caaff5: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2caaffa: movzx  esi,al
    0x2caaffd: mov    rdi,rbp
    0x2cab000: call   rbx
    0x2cab002: xor    eax,eax
    0x2cab004: pop    rbx
    0x2cab005: pop    r12
    0x2cab007: pop    r14
    0x2cab009: pop    r15
    0x2cab00b: pop    rbp
    0x2cab00c: ret
    */
    xp2::unimplemented(0x2caafb0);
}

// XP2 pending 0x2cac020
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::District::Instance::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2cac020: push   r15
    0x2cac022: push   r14
    0x2cac024: push   rbx
    0x2cac025: mov    r15,rdx
    0x2cac028: mov    rbx,rsi
    0x2cac02b: mov    r14,rdi
    0x2cac02e: mov    esi,0x1
    0x2cac033: mov    edx,0x1
    0x2cac038: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cac03d: add    rax,r15
    0x2cac040: test   bl,0x1
    0x2cac043: je     2cac04d
    0x2cac045: mov    rcx,QWORD PTR [rax]
    0x2cac048: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cac04d: mov    rdi,rax
    0x2cac050: call   rbx
    0x2cac052: mov    rdi,r14
    0x2cac055: mov    esi,eax
    0x2cac057: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cac05c: mov    eax,0x1
    0x2cac061: pop    rbx
    0x2cac062: pop    r14
    0x2cac064: pop    r15
    0x2cac066: ret
    */
    xp2::unimplemented(0x2cac020);
}

// XP2 pending 0x2cac070
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::District::Instance::*)() const"> func, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x2cac070: push   r15
    0x2cac072: push   r14
    0x2cac074: push   rbx
    0x2cac075: mov    r15,rdx
    0x2cac078: mov    rbx,rsi
    0x2cac07b: mov    r14,rdi
    0x2cac07e: mov    esi,0x1
    0x2cac083: mov    edx,0x1
    0x2cac088: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cac08d: add    rax,r15
    0x2cac090: test   bl,0x1
    0x2cac093: je     2cac09d
    0x2cac095: mov    rcx,QWORD PTR [rax]
    0x2cac098: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cac09d: mov    rdi,rax
    0x2cac0a0: call   rbx
    0x2cac0a2: mov    rdi,r14
    0x2cac0a5: mov    esi,eax
    0x2cac0a7: call   1f72420 <void GameCore::Lua::Args::pushValue<unsigned int>(lua_State*, unsigned int)@plt>
    0x2cac0ac: mov    eax,0x1
    0x2cac0b1: pop    rbx
    0x2cac0b2: pop    r14
    0x2cac0b4: pop    r15
    0x2cac0b6: ret
    */
    xp2::unimplemented(0x2cac070);
}

// XP2 pending 0x2cac0c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::District::Instance::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2cac0c0: push   r15
    0x2cac0c2: push   r14
    0x2cac0c4: push   rbx
    0x2cac0c5: mov    r15,rdx
    0x2cac0c8: mov    rbx,rsi
    0x2cac0cb: mov    r14,rdi
    0x2cac0ce: mov    esi,0x1
    0x2cac0d3: mov    edx,0x1
    0x2cac0d8: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cac0dd: add    rax,r15
    0x2cac0e0: test   bl,0x1
    0x2cac0e3: je     2cac0ed
    0x2cac0e5: mov    rcx,QWORD PTR [rax]
    0x2cac0e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cac0ed: mov    rdi,rax
    0x2cac0f0: call   rbx
    0x2cac0f2: movzx  esi,al
    0x2cac0f5: mov    rdi,r14
    0x2cac0f8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cac0fd: mov    eax,0x1
    0x2cac102: pop    rbx
    0x2cac103: pop    r14
    0x2cac105: pop    r15
    0x2cac107: ret
    */
    xp2::unimplemented(0x2cac0c0);
}

// XP2 pending 0x2cac110
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::District::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cac110: push   r15
    0x2cac112: push   r14
    0x2cac114: push   rbx
    0x2cac115: mov    r15,rdx
    0x2cac118: mov    rbx,rsi
    0x2cac11b: mov    r14,rdi
    0x2cac11e: mov    esi,0x1
    0x2cac123: mov    edx,0x1
    0x2cac128: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cac12d: add    rax,r15
    0x2cac130: test   bl,0x1
    0x2cac133: je     2cac13d
    0x2cac135: mov    rcx,QWORD PTR [rax]
    0x2cac138: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cac13d: mov    rdi,rax
    0x2cac140: call   rbx
    0x2cac142: mov    rdi,r14
    0x2cac145: mov    esi,eax
    0x2cac147: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cac14c: mov    eax,0x1
    0x2cac151: pop    rbx
    0x2cac152: pop    r14
    0x2cac154: pop    r15
    0x2cac156: ret
    */
    xp2::unimplemented(0x2cac110);
}

// XP2 pending 0x2cac160
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::DistrictTypes (GameCore::District::Instance::*)() const"> func, xp2::Specialization<"GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x2cac160: push   r15
    0x2cac162: push   r14
    0x2cac164: push   rbx
    0x2cac165: mov    r15,rdx
    0x2cac168: mov    rbx,rsi
    0x2cac16b: mov    r14,rdi
    0x2cac16e: mov    esi,0x1
    0x2cac173: mov    edx,0x1
    0x2cac178: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cac17d: add    rax,r15
    0x2cac180: test   bl,0x1
    0x2cac183: je     2cac18d
    0x2cac185: mov    rcx,QWORD PTR [rax]
    0x2cac188: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cac18d: mov    rdi,rax
    0x2cac190: call   rbx
    0x2cac192: mov    rdi,r14
    0x2cac195: mov    esi,eax
    0x2cac197: call   1fadfc0 <void GameCore::Lua::Args::pushValue<GameCore::DistrictTypes>(lua_State*, GameCore::DistrictTypes)@plt>
    0x2cac19c: mov    eax,0x1
    0x2cac1a1: pop    rbx
    0x2cac1a2: pop    r14
    0x2cac1a4: pop    r15
    0x2cac1a6: ret
    */
    xp2::unimplemented(0x2cac160);
}

// XP2 pending 0x2cac1b0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::District::Instance::*)(GameCore::DefenseTypes) const"> func, xp2::Specialization<"int, GameCore::DefenseTypes">) {
    /* XP2 assembly
    0x2cac1b0: push   rbp
    0x2cac1b1: push   r15
    0x2cac1b3: push   r14
    0x2cac1b5: push   r12
    0x2cac1b7: push   rbx
    0x2cac1b8: mov    r12,rdx
    0x2cac1bb: mov    rbx,rsi
    0x2cac1be: mov    r14,rdi
    0x2cac1c1: call   1e12b90 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetStartingArgIndex()@plt>
    0x2cac1c6: mov    r15d,eax
    0x2cac1c9: mov    esi,0x1
    0x2cac1ce: mov    edx,0x1
    0x2cac1d3: mov    rdi,r14
    0x2cac1d6: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cac1db: mov    rbp,rax
    0x2cac1de: add    rbp,r12
    0x2cac1e1: test   bl,0x1
    0x2cac1e4: je     2cac1ef
    0x2cac1e6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cac1ea: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cac1ef: mov    rdi,r14
    0x2cac1f2: mov    esi,r15d
    0x2cac1f5: call   1f5e400 <GameCore::DefenseTypes GameCore::Lua::Args::toValue<GameCore::DefenseTypes>(lua_State*, int)@plt>
    0x2cac1fa: mov    rdi,rbp
    0x2cac1fd: mov    esi,eax
    0x2cac1ff: call   rbx
    0x2cac201: mov    rdi,r14
    0x2cac204: mov    esi,eax
    0x2cac206: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cac20b: mov    eax,0x1
    0x2cac210: pop    rbx
    0x2cac211: pop    r12
    0x2cac213: pop    r14
    0x2cac215: pop    r15
    0x2cac217: pop    rbp
    0x2cac218: ret
    */
    xp2::unimplemented(0x2cac1b0);
}

// XP2 pending 0x2cac230
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::District::Instance::*)(GameCore::DefenseTypes, int)"> func, xp2::Specialization<"GameCore::DefenseTypes, int">) {
    /* XP2 assembly
    0x2cac230: push   rbp
    0x2cac231: push   r15
    0x2cac233: push   r14
    0x2cac235: push   r12
    0x2cac237: push   rbx
    0x2cac238: mov    r12,rdx
    0x2cac23b: mov    r14,rsi
    0x2cac23e: mov    r15,rdi
    0x2cac241: call   1e12b90 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetStartingArgIndex()@plt>
    0x2cac246: mov    ebp,eax
    0x2cac248: mov    esi,0x1
    0x2cac24d: mov    edx,0x1
    0x2cac252: mov    rdi,r15
    0x2cac255: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cac25a: mov    rbx,rax
    0x2cac25d: add    rbx,r12
    0x2cac260: test   r14b,0x1
    0x2cac264: je     2cac26e
    0x2cac266: mov    rax,QWORD PTR [rbx]
    0x2cac269: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cac26e: mov    rdi,r15
    0x2cac271: mov    esi,ebp
    0x2cac273: call   1f5e400 <GameCore::DefenseTypes GameCore::Lua::Args::toValue<GameCore::DefenseTypes>(lua_State*, int)@plt>
    0x2cac278: mov    r12d,eax
    0x2cac27b: add    ebp,0x1
    0x2cac27e: mov    rdi,r15
    0x2cac281: mov    esi,ebp
    0x2cac283: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2cac288: mov    rdi,rbx
    0x2cac28b: mov    esi,r12d
    0x2cac28e: mov    edx,eax
    0x2cac290: call   r14
    0x2cac293: xor    eax,eax
    0x2cac295: pop    rbx
    0x2cac296: pop    r12
    0x2cac298: pop    r14
    0x2cac29a: pop    r15
    0x2cac29c: pop    rbp
    0x2cac29d: ret
    */
    xp2::unimplemented(0x2cac230);
}

// XP2 pending 0x2cac2a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::District::Instance::*)(GameCore::DefenseTypes, int, GameCore::PlayerTypes)"> func, xp2::Specialization<"GameCore::DefenseTypes, int, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cac2a0: push   rbp
    0x2cac2a1: push   r15
    0x2cac2a3: push   r14
    0x2cac2a5: push   r13
    0x2cac2a7: push   r12
    0x2cac2a9: push   rbx
    0x2cac2aa: push   rax
    0x2cac2ab: mov    r13,rdx
    0x2cac2ae: mov    r14,rsi
    0x2cac2b1: mov    r15,rdi
    0x2cac2b4: call   1e12b90 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetStartingArgIndex()@plt>
    0x2cac2b9: mov    ebx,eax
    0x2cac2bb: mov    esi,0x1
    0x2cac2c0: mov    edx,0x1
    0x2cac2c5: mov    rdi,r15
    0x2cac2c8: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cac2cd: mov    r12,rax
    0x2cac2d0: add    r12,r13
    0x2cac2d3: test   r14b,0x1
    0x2cac2d7: je     2cac2e2
    0x2cac2d9: mov    rax,QWORD PTR [r12]
    0x2cac2dd: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cac2e2: mov    rdi,r15
    0x2cac2e5: mov    esi,ebx
    0x2cac2e7: call   1f5e400 <GameCore::DefenseTypes GameCore::Lua::Args::toValue<GameCore::DefenseTypes>(lua_State*, int)@plt>
    0x2cac2ec: mov    r13d,eax
    0x2cac2ef: lea    esi,[rbx+0x1]
    0x2cac2f2: mov    rdi,r15
    0x2cac2f5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2cac2fa: mov    ebp,eax
    0x2cac2fc: add    ebx,0x2
    0x2cac2ff: mov    rdi,r15
    0x2cac302: mov    esi,ebx
    0x2cac304: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cac309: mov    rdi,r12
    0x2cac30c: mov    esi,r13d
    0x2cac30f: mov    edx,ebp
    0x2cac311: mov    ecx,eax
    0x2cac313: call   r14
    0x2cac316: xor    eax,eax
    0x2cac318: add    rsp,0x8
    0x2cac31c: pop    rbx
    0x2cac31d: pop    r12
    0x2cac31f: pop    r13
    0x2cac321: pop    r14
    0x2cac323: pop    r15
    0x2cac325: pop    rbp
    0x2cac326: ret
    */
    xp2::unimplemented(0x2cac2a0);
}

// XP2 pending 0x2cac330
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::District::Instance::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"int, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2cac330: push   rbp
    0x2cac331: push   r15
    0x2cac333: push   r14
    0x2cac335: push   r12
    0x2cac337: push   rbx
    0x2cac338: mov    r12,rdx
    0x2cac33b: mov    rbx,rsi
    0x2cac33e: mov    r14,rdi
    0x2cac341: call   1e12b90 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetStartingArgIndex()@plt>
    0x2cac346: mov    r15d,eax
    0x2cac349: mov    esi,0x1
    0x2cac34e: mov    edx,0x1
    0x2cac353: mov    rdi,r14
    0x2cac356: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cac35b: mov    rbp,rax
    0x2cac35e: add    rbp,r12
    0x2cac361: test   bl,0x1
    0x2cac364: je     2cac36f
    0x2cac366: mov    rax,QWORD PTR [rbp+0x0]
    0x2cac36a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cac36f: mov    rdi,r14
    0x2cac372: mov    esi,r15d
    0x2cac375: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x2cac37a: mov    rdi,rbp
    0x2cac37d: mov    esi,eax
    0x2cac37f: call   rbx
    0x2cac381: mov    rdi,r14
    0x2cac384: mov    esi,eax
    0x2cac386: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cac38b: mov    eax,0x1
    0x2cac390: pop    rbx
    0x2cac391: pop    r12
    0x2cac393: pop    r14
    0x2cac395: pop    r15
    0x2cac397: pop    rbp
    0x2cac398: ret
    */
    xp2::unimplemented(0x2cac330);
}

// XP2 pending 0x2cb2640
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::FreeCities::Instance::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2cb2640: push   r15
    0x2cb2642: push   r14
    0x2cb2644: push   rbx
    0x2cb2645: mov    r15,rdx
    0x2cb2648: mov    rbx,rsi
    0x2cb264b: mov    r14,rdi
    0x2cb264e: mov    esi,0x1
    0x2cb2653: mov    edx,0x1
    0x2cb2658: call   1ea9a50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb265d: add    rax,r15
    0x2cb2660: test   bl,0x1
    0x2cb2663: je     2cb266d
    0x2cb2665: mov    rcx,QWORD PTR [rax]
    0x2cb2668: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cb266d: mov    rdi,rax
    0x2cb2670: call   rbx
    0x2cb2672: mov    rdi,r14
    0x2cb2675: mov    esi,eax
    0x2cb2677: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cb267c: mov    eax,0x1
    0x2cb2681: pop    rbx
    0x2cb2682: pop    r14
    0x2cb2684: pop    r15
    0x2cb2686: ret
    */
    xp2::unimplemented(0x2cb2640);
}

// XP2 pending 0x2cb26c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"int (GameCore::FreeCities::Instance::*)() const"> func, xp2::Specialization<"const int">) {
    /* XP2 assembly
    0x2cb26c0: push   r15
    0x2cb26c2: push   r14
    0x2cb26c4: push   rbx
    0x2cb26c5: mov    r15,rdx
    0x2cb26c8: mov    rbx,rsi
    0x2cb26cb: mov    r14,rdi
    0x2cb26ce: mov    esi,0x1
    0x2cb26d3: mov    edx,0x1
    0x2cb26d8: call   1ea9a50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb26dd: add    rax,r15
    0x2cb26e0: test   bl,0x1
    0x2cb26e3: je     2cb26ed
    0x2cb26e5: mov    rcx,QWORD PTR [rax]
    0x2cb26e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cb26ed: mov    rdi,rax
    0x2cb26f0: call   rbx
    0x2cb26f2: mov    rdi,r14
    0x2cb26f5: mov    esi,eax
    0x2cb26f7: call   1ea7470 <void GameCore::Lua::Args::pushValue<int const>(lua_State*, int const)@plt>
    0x2cb26fc: mov    eax,0x1
    0x2cb2701: pop    rbx
    0x2cb2702: pop    r14
    0x2cb2704: pop    r15
    0x2cb2706: ret
    */
    xp2::unimplemented(0x2cb26c0);
}

// XP2 pending 0x2cb5220
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Game::Instance::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2cb5220: push   r15
    0x2cb5222: push   r14
    0x2cb5224: push   rbx
    0x2cb5225: mov    r15,rdx
    0x2cb5228: mov    rbx,rsi
    0x2cb522b: mov    r14,rdi
    0x2cb522e: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb5233: add    rax,r15
    0x2cb5236: test   bl,0x1
    0x2cb5239: je     2cb5243
    0x2cb523b: mov    rcx,QWORD PTR [rax]
    0x2cb523e: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cb5243: mov    rdi,rax
    0x2cb5246: call   rbx
    0x2cb5248: mov    rdi,r14
    0x2cb524b: mov    esi,eax
    0x2cb524d: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cb5252: mov    eax,0x1
    0x2cb5257: pop    rbx
    0x2cb5258: pop    r14
    0x2cb525a: pop    r15
    0x2cb525c: ret
    */
    xp2::unimplemented(0x2cb5220);
}

// XP2 pending 0x2cb5260
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::Instance::*)(int)"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2cb5260: push   rbp
    0x2cb5261: push   r15
    0x2cb5263: push   r14
    0x2cb5265: push   r12
    0x2cb5267: push   rbx
    0x2cb5268: mov    r12,rdx
    0x2cb526b: mov    rbx,rsi
    0x2cb526e: mov    r14,rdi
    0x2cb5271: call   1f2c4f0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::GetStartingArgIndex()@plt>
    0x2cb5276: mov    r15d,eax
    0x2cb5279: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb527e: mov    rbp,rax
    0x2cb5281: add    rbp,r12
    0x2cb5284: test   bl,0x1
    0x2cb5287: je     2cb5292
    0x2cb5289: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb528d: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cb5292: mov    rdi,r14
    0x2cb5295: mov    esi,r15d
    0x2cb5298: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2cb529d: mov    rdi,rbp
    0x2cb52a0: mov    esi,eax
    0x2cb52a2: call   rbx
    0x2cb52a4: xor    eax,eax
    0x2cb52a6: pop    rbx
    0x2cb52a7: pop    r12
    0x2cb52a9: pop    r14
    0x2cb52ab: pop    r15
    0x2cb52ad: pop    rbp
    0x2cb52ae: ret
    */
    xp2::unimplemented(0x2cb5260);
}

// XP2 pending 0x2cb52c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Game::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cb52c0: push   r15
    0x2cb52c2: push   r14
    0x2cb52c4: push   rbx
    0x2cb52c5: mov    r15,rdx
    0x2cb52c8: mov    rbx,rsi
    0x2cb52cb: mov    r14,rdi
    0x2cb52ce: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb52d3: add    rax,r15
    0x2cb52d6: test   bl,0x1
    0x2cb52d9: je     2cb52e3
    0x2cb52db: mov    rcx,QWORD PTR [rax]
    0x2cb52de: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cb52e3: mov    rdi,rax
    0x2cb52e6: call   rbx
    0x2cb52e8: mov    rdi,r14
    0x2cb52eb: mov    esi,eax
    0x2cb52ed: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cb52f2: mov    eax,0x1
    0x2cb52f7: pop    rbx
    0x2cb52f8: pop    r14
    0x2cb52fa: pop    r15
    0x2cb52fc: ret
    */
    xp2::unimplemented(0x2cb52c0);
}

// XP2 pending 0x2cb5300
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Instance::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cb5300: push   rbp
    0x2cb5301: push   r15
    0x2cb5303: push   r14
    0x2cb5305: push   r12
    0x2cb5307: push   rbx
    0x2cb5308: mov    r12,rdx
    0x2cb530b: mov    rbx,rsi
    0x2cb530e: mov    r14,rdi
    0x2cb5311: call   1f2c4f0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::GetStartingArgIndex()@plt>
    0x2cb5316: mov    r15d,eax
    0x2cb5319: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb531e: mov    rbp,rax
    0x2cb5321: add    rbp,r12
    0x2cb5324: test   bl,0x1
    0x2cb5327: je     2cb5332
    0x2cb5329: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb532d: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cb5332: mov    rdi,r14
    0x2cb5335: mov    esi,r15d
    0x2cb5338: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cb533d: mov    rdi,rbp
    0x2cb5340: mov    esi,eax
    0x2cb5342: call   rbx
    0x2cb5344: movzx  esi,al
    0x2cb5347: mov    rdi,r14
    0x2cb534a: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cb534f: mov    eax,0x1
    0x2cb5354: pop    rbx
    0x2cb5355: pop    r12
    0x2cb5357: pop    r14
    0x2cb5359: pop    r15
    0x2cb535b: pop    rbp
    0x2cb535c: ret
    */
    xp2::unimplemented(0x2cb5300);
}

// XP2 pending 0x2cb5360
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Game::Instance::*)() const"> func, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x2cb5360: push   r15
    0x2cb5362: push   r14
    0x2cb5364: push   rbx
    0x2cb5365: mov    r15,rdx
    0x2cb5368: mov    rbx,rsi
    0x2cb536b: mov    r14,rdi
    0x2cb536e: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb5373: add    rax,r15
    0x2cb5376: test   bl,0x1
    0x2cb5379: je     2cb5383
    0x2cb537b: mov    rcx,QWORD PTR [rax]
    0x2cb537e: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cb5383: mov    rdi,rax
    0x2cb5386: call   rbx
    0x2cb5388: mov    rdi,r14
    0x2cb538b: mov    esi,eax
    0x2cb538d: call   1f72420 <void GameCore::Lua::Args::pushValue<unsigned int>(lua_State*, unsigned int)@plt>
    0x2cb5392: mov    eax,0x1
    0x2cb5397: pop    rbx
    0x2cb5398: pop    r14
    0x2cb539a: pop    r15
    0x2cb539c: ret
    */
    xp2::unimplemented(0x2cb5360);
}

// XP2 pending 0x2cb53b0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::Instance::*)(unsigned int)"> func, xp2::Specialization<"unsigned int">) {
    /* XP2 assembly
    0x2cb53b0: push   rbp
    0x2cb53b1: push   r15
    0x2cb53b3: push   r14
    0x2cb53b5: push   r12
    0x2cb53b7: push   rbx
    0x2cb53b8: mov    r12,rdx
    0x2cb53bb: mov    rbx,rsi
    0x2cb53be: mov    r14,rdi
    0x2cb53c1: call   1f2c4f0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::GetStartingArgIndex()@plt>
    0x2cb53c6: mov    r15d,eax
    0x2cb53c9: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb53ce: mov    rbp,rax
    0x2cb53d1: add    rbp,r12
    0x2cb53d4: test   bl,0x1
    0x2cb53d7: je     2cb53e2
    0x2cb53d9: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb53dd: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cb53e2: mov    rdi,r14
    0x2cb53e5: mov    esi,r15d
    0x2cb53e8: call   1f4fbf0 <unsigned int GameCore::Lua::Args::toValue<unsigned int>(lua_State*, int)@plt>
    0x2cb53ed: mov    rdi,rbp
    0x2cb53f0: mov    esi,eax
    0x2cb53f2: call   rbx
    0x2cb53f4: xor    eax,eax
    0x2cb53f6: pop    rbx
    0x2cb53f7: pop    r12
    0x2cb53f9: pop    r14
    0x2cb53fb: pop    r15
    0x2cb53fd: pop    rbp
    0x2cb53fe: ret
    */
    xp2::unimplemented(0x2cb53b0);
}

// XP2 pending 0x2cb5420
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Instance::*)(GameCore::PlayerTypes)"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cb5420: push   rbp
    0x2cb5421: push   r15
    0x2cb5423: push   r14
    0x2cb5425: push   r12
    0x2cb5427: push   rbx
    0x2cb5428: mov    r12,rdx
    0x2cb542b: mov    rbx,rsi
    0x2cb542e: mov    r14,rdi
    0x2cb5431: call   1f2c4f0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::GetStartingArgIndex()@plt>
    0x2cb5436: mov    r15d,eax
    0x2cb5439: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb543e: mov    rbp,rax
    0x2cb5441: add    rbp,r12
    0x2cb5444: test   bl,0x1
    0x2cb5447: je     2cb5452
    0x2cb5449: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb544d: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cb5452: mov    rdi,r14
    0x2cb5455: mov    esi,r15d
    0x2cb5458: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cb545d: mov    rdi,rbp
    0x2cb5460: mov    esi,eax
    0x2cb5462: call   rbx
    0x2cb5464: movzx  esi,al
    0x2cb5467: mov    rdi,r14
    0x2cb546a: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cb546f: mov    eax,0x1
    0x2cb5474: pop    rbx
    0x2cb5475: pop    r12
    0x2cb5477: pop    r14
    0x2cb5479: pop    r15
    0x2cb547b: pop    rbp
    0x2cb547c: ret
    */
    xp2::unimplemented(0x2cb5420);
}

// XP2 pending 0x2cb5480
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Game::Instance::*)() const"> func, xp2::Specialization<"const char *">) {
    /* XP2 assembly
    0x2cb5480: push   r15
    0x2cb5482: push   r14
    0x2cb5484: push   rbx
    0x2cb5485: mov    r15,rdx
    0x2cb5488: mov    rbx,rsi
    0x2cb548b: mov    r14,rdi
    0x2cb548e: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb5493: add    rax,r15
    0x2cb5496: test   bl,0x1
    0x2cb5499: je     2cb54a3
    0x2cb549b: mov    rcx,QWORD PTR [rax]
    0x2cb549e: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cb54a3: mov    rdi,rax
    0x2cb54a6: call   rbx
    0x2cb54a8: mov    rdi,r14
    0x2cb54ab: mov    rsi,rax
    0x2cb54ae: call   1f02ae0 <void GameCore::Lua::Args::pushValue<char const*>(lua_State*, char const*)@plt>
    0x2cb54b3: mov    eax,0x1
    0x2cb54b8: pop    rbx
    0x2cb54b9: pop    r14
    0x2cb54bb: pop    r15
    0x2cb54bd: ret
    */
    xp2::unimplemented(0x2cb5480);
}

// XP2 pending 0x2cb54c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TurnSegmentTypes (GameCore::Game::Instance::*)() const"> func, xp2::Specialization<"GameCore::TurnSegmentTypes">) {
    /* XP2 assembly
    0x2cb54c0: push   r15
    0x2cb54c2: push   r14
    0x2cb54c4: push   rbx
    0x2cb54c5: mov    r15,rdx
    0x2cb54c8: mov    rbx,rsi
    0x2cb54cb: mov    r14,rdi
    0x2cb54ce: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb54d3: add    rax,r15
    0x2cb54d6: test   bl,0x1
    0x2cb54d9: je     2cb54e3
    0x2cb54db: mov    rcx,QWORD PTR [rax]
    0x2cb54de: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cb54e3: mov    rdi,rax
    0x2cb54e6: call   rbx
    0x2cb54e8: mov    rdi,r14
    0x2cb54eb: mov    esi,eax
    0x2cb54ed: call   1e85b10 <void GameCore::Lua::Args::pushValue<GameCore::TurnSegmentTypes>(lua_State*, GameCore::TurnSegmentTypes)@plt>
    0x2cb54f2: mov    eax,0x1
    0x2cb54f7: pop    rbx
    0x2cb54f8: pop    r14
    0x2cb54fa: pop    r15
    0x2cb54fc: ret
    */
    xp2::unimplemented(0x2cb54c0);
}

// XP2 pending 0x2cb79c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::DiplomaticRelations::*)(bool)"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2cb79c0: push   rbp
    0x2cb79c1: push   r15
    0x2cb79c3: push   r14
    0x2cb79c5: push   r12
    0x2cb79c7: push   rbx
    0x2cb79c8: mov    r12,rdx
    0x2cb79cb: mov    rbx,rsi
    0x2cb79ce: mov    r14,rdi
    0x2cb79d1: call   1faf5e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::GetStartingArgIndex()@plt>
    0x2cb79d6: mov    r15d,eax
    0x2cb79d9: mov    esi,0x1
    0x2cb79de: mov    edx,0x1
    0x2cb79e3: mov    rdi,r14
    0x2cb79e6: call   1eb3c10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb79eb: mov    rbp,rax
    0x2cb79ee: add    rbp,r12
    0x2cb79f1: test   bl,0x1
    0x2cb79f4: je     2cb79ff
    0x2cb79f6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cb79fa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cb79ff: mov    rdi,r14
    0x2cb7a02: mov    esi,r15d
    0x2cb7a05: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cb7a0a: movzx  esi,al
    0x2cb7a0d: mov    rdi,rbp
    0x2cb7a10: call   rbx
    0x2cb7a12: xor    eax,eax
    0x2cb7a14: pop    rbx
    0x2cb7a15: pop    r12
    0x2cb7a17: pop    r14
    0x2cb7a19: pop    r15
    0x2cb7a1b: pop    rbp
    0x2cb7a1c: ret
    */
    xp2::unimplemented(0x2cb79c0);
}

// XP2 pending 0x2cbd210
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameEras, GameCore::Game::Eras">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::EraTypes (GameCore::Game::Eras::*)() const"> func, xp2::Specialization<"GameCore::EraTypes">) {
    /* XP2 assembly
    0x2cbd210: push   r15
    0x2cbd212: push   r14
    0x2cbd214: push   rbx
    0x2cbd215: mov    r15,rdx
    0x2cbd218: mov    rbx,rsi
    0x2cbd21b: mov    r14,rdi
    0x2cbd21e: mov    esi,0x1
    0x2cbd223: mov    edx,0x1
    0x2cbd228: call   1f4ae00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbd22d: add    rax,r15
    0x2cbd230: test   bl,0x1
    0x2cbd233: je     2cbd23d
    0x2cbd235: mov    rcx,QWORD PTR [rax]
    0x2cbd238: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cbd23d: mov    rdi,rax
    0x2cbd240: call   rbx
    0x2cbd242: mov    rdi,r14
    0x2cbd245: mov    esi,eax
    0x2cbd247: call   1f54df0 <void GameCore::Lua::Args::pushValue<GameCore::EraTypes>(lua_State*, GameCore::EraTypes)@plt>
    0x2cbd24c: mov    eax,0x1
    0x2cbd251: pop    rbx
    0x2cbd252: pop    r14
    0x2cbd254: pop    r15
    0x2cbd256: ret
    */
    xp2::unimplemented(0x2cbd210);
}

// XP2 pending 0x2ceb0c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Game::Fallout::Manager::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x2ceb0c0);
}

// XP2 pending 0x2cbd9f0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::GreatPeople::*)(GameCore::GreatPersonClassTypes) const"> func, xp2::Specialization<"bool, GameCore::GreatPersonClassTypes">) {
    /* XP2 assembly
    0x2cbd9f0: push   rbp
    0x2cbd9f1: push   r15
    0x2cbd9f3: push   r14
    0x2cbd9f5: push   r12
    0x2cbd9f7: push   rbx
    0x2cbd9f8: mov    r12,rdx
    0x2cbd9fb: mov    rbx,rsi
    0x2cbd9fe: mov    r14,rdi
    0x2cbda01: call   1f7c1f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetStartingArgIndex()@plt>
    0x2cbda06: mov    r15d,eax
    0x2cbda09: mov    esi,0x1
    0x2cbda0e: mov    edx,0x1
    0x2cbda13: mov    rdi,r14
    0x2cbda16: call   1f95310 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbda1b: mov    rbp,rax
    0x2cbda1e: add    rbp,r12
    0x2cbda21: test   bl,0x1
    0x2cbda24: je     2cbda2f
    0x2cbda26: mov    rax,QWORD PTR [rbp+0x0]
    0x2cbda2a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cbda2f: mov    rdi,r14
    0x2cbda32: mov    esi,r15d
    0x2cbda35: call   1e3d5e0 <GameCore::GreatPersonClassTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonClassTypes>(lua_State*, int)@plt>
    0x2cbda3a: mov    rdi,rbp
    0x2cbda3d: mov    esi,eax
    0x2cbda3f: call   rbx
    0x2cbda41: movzx  esi,al
    0x2cbda44: mov    rdi,r14
    0x2cbda47: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cbda4c: mov    eax,0x1
    0x2cbda51: pop    rbx
    0x2cbda52: pop    r12
    0x2cbda54: pop    r14
    0x2cbda56: pop    r15
    0x2cbda58: pop    rbp
    0x2cbda59: ret
    */
    xp2::unimplemented(0x2cbd9f0);
}

// XP2 pending 0x2cbda70
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x2cbda70: push   rbp
    0x2cbda71: push   r15
    0x2cbda73: push   r14
    0x2cbda75: push   r12
    0x2cbda77: push   rbx
    0x2cbda78: mov    r12,rdx
    0x2cbda7b: mov    r14,rsi
    0x2cbda7e: mov    r15,rdi
    0x2cbda81: call   1f7c1f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetStartingArgIndex()@plt>
    0x2cbda86: mov    ebp,eax
    0x2cbda88: mov    esi,0x1
    0x2cbda8d: mov    edx,0x1
    0x2cbda92: mov    rdi,r15
    0x2cbda95: call   1f95310 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbda9a: mov    rbx,rax
    0x2cbda9d: add    rbx,r12
    0x2cbdaa0: test   r14b,0x1
    0x2cbdaa4: je     2cbdaae
    0x2cbdaa6: mov    rax,QWORD PTR [rbx]
    0x2cbdaa9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cbdaae: mov    rdi,r15
    0x2cbdab1: mov    esi,ebp
    0x2cbdab3: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cbdab8: mov    r12d,eax
    0x2cbdabb: add    ebp,0x1
    0x2cbdabe: mov    rdi,r15
    0x2cbdac1: mov    esi,ebp
    0x2cbdac3: call   1f994a0 <GameCore::GreatPersonIndividualTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonIndividualTypes>(lua_State*, int)@plt>
    0x2cbdac8: mov    rdi,rbx
    0x2cbdacb: mov    esi,r12d
    0x2cbdace: mov    edx,eax
    0x2cbdad0: call   r14
    0x2cbdad3: mov    rdi,r15
    0x2cbdad6: mov    esi,eax
    0x2cbdad8: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cbdadd: mov    eax,0x1
    0x2cbdae2: pop    rbx
    0x2cbdae3: pop    r12
    0x2cbdae5: pop    r14
    0x2cbdae7: pop    r15
    0x2cbdae9: pop    rbp
    0x2cbdaea: ret
    */
    xp2::unimplemented(0x2cbda70);
}

// XP2 pending 0x2cbdaf0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x2cbdaf0: push   rbp
    0x2cbdaf1: push   r15
    0x2cbdaf3: push   r14
    0x2cbdaf5: push   r12
    0x2cbdaf7: push   rbx
    0x2cbdaf8: mov    r12,rdx
    0x2cbdafb: mov    r14,rsi
    0x2cbdafe: mov    r15,rdi
    0x2cbdb01: call   1f7c1f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetStartingArgIndex()@plt>
    0x2cbdb06: mov    ebp,eax
    0x2cbdb08: mov    esi,0x1
    0x2cbdb0d: mov    edx,0x1
    0x2cbdb12: mov    rdi,r15
    0x2cbdb15: call   1f95310 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbdb1a: mov    rbx,rax
    0x2cbdb1d: add    rbx,r12
    0x2cbdb20: test   r14b,0x1
    0x2cbdb24: je     2cbdb2e
    0x2cbdb26: mov    rax,QWORD PTR [rbx]
    0x2cbdb29: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cbdb2e: mov    rdi,r15
    0x2cbdb31: mov    esi,ebp
    0x2cbdb33: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cbdb38: mov    r12d,eax
    0x2cbdb3b: add    ebp,0x1
    0x2cbdb3e: mov    rdi,r15
    0x2cbdb41: mov    esi,ebp
    0x2cbdb43: call   1f994a0 <GameCore::GreatPersonIndividualTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonIndividualTypes>(lua_State*, int)@plt>
    0x2cbdb48: mov    rdi,rbx
    0x2cbdb4b: mov    esi,r12d
    0x2cbdb4e: mov    edx,eax
    0x2cbdb50: call   r14
    0x2cbdb53: movzx  esi,al
    0x2cbdb56: mov    rdi,r15
    0x2cbdb59: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cbdb5e: mov    eax,0x1
    0x2cbdb63: pop    rbx
    0x2cbdb64: pop    r12
    0x2cbdb66: pop    r14
    0x2cbdb68: pop    r15
    0x2cbdb6a: pop    rbp
    0x2cbdb6b: ret
    */
    xp2::unimplemented(0x2cbdaf0);
}

// XP2 pending 0x2cbdb70
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2cbdb70: push   rbp
    0x2cbdb71: push   r15
    0x2cbdb73: push   r14
    0x2cbdb75: push   r13
    0x2cbdb77: push   r12
    0x2cbdb79: push   rbx
    0x2cbdb7a: push   rax
    0x2cbdb7b: mov    r13,rdx
    0x2cbdb7e: mov    r14,rsi
    0x2cbdb81: mov    r15,rdi
    0x2cbdb84: call   1f7c1f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetStartingArgIndex()@plt>
    0x2cbdb89: mov    ebx,eax
    0x2cbdb8b: mov    esi,0x1
    0x2cbdb90: mov    edx,0x1
    0x2cbdb95: mov    rdi,r15
    0x2cbdb98: call   1f95310 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbdb9d: mov    r12,rax
    0x2cbdba0: add    r12,r13
    0x2cbdba3: test   r14b,0x1
    0x2cbdba7: je     2cbdbb2
    0x2cbdba9: mov    rax,QWORD PTR [r12]
    0x2cbdbad: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cbdbb2: mov    rdi,r15
    0x2cbdbb5: mov    esi,ebx
    0x2cbdbb7: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cbdbbc: mov    r13d,eax
    0x2cbdbbf: lea    esi,[rbx+0x1]
    0x2cbdbc2: mov    rdi,r15
    0x2cbdbc5: call   1f994a0 <GameCore::GreatPersonIndividualTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonIndividualTypes>(lua_State*, int)@plt>
    0x2cbdbca: mov    ebp,eax
    0x2cbdbcc: add    ebx,0x2
    0x2cbdbcf: mov    rdi,r15
    0x2cbdbd2: mov    esi,ebx
    0x2cbdbd4: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x2cbdbd9: mov    rdi,r12
    0x2cbdbdc: mov    esi,r13d
    0x2cbdbdf: mov    edx,ebp
    0x2cbdbe1: mov    ecx,eax
    0x2cbdbe3: call   r14
    0x2cbdbe6: mov    rdi,r15
    0x2cbdbe9: mov    esi,eax
    0x2cbdbeb: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cbdbf0: mov    eax,0x1
    0x2cbdbf5: add    rsp,0x8
    0x2cbdbf9: pop    rbx
    0x2cbdbfa: pop    r12
    0x2cbdbfc: pop    r13
    0x2cbdbfe: pop    r14
    0x2cbdc00: pop    r15
    0x2cbdc02: pop    rbp
    0x2cbdc03: ret
    */
    xp2::unimplemented(0x2cbdb70);
}

// XP2 pending 0x2cbdc10
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2cbdc10: push   rbp
    0x2cbdc11: push   r15
    0x2cbdc13: push   r14
    0x2cbdc15: push   r13
    0x2cbdc17: push   r12
    0x2cbdc19: push   rbx
    0x2cbdc1a: push   rax
    0x2cbdc1b: mov    r13,rdx
    0x2cbdc1e: mov    r14,rsi
    0x2cbdc21: mov    r15,rdi
    0x2cbdc24: call   1f7c1f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetStartingArgIndex()@plt>
    0x2cbdc29: mov    ebx,eax
    0x2cbdc2b: mov    esi,0x1
    0x2cbdc30: mov    edx,0x1
    0x2cbdc35: mov    rdi,r15
    0x2cbdc38: call   1f95310 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbdc3d: mov    r12,rax
    0x2cbdc40: add    r12,r13
    0x2cbdc43: test   r14b,0x1
    0x2cbdc47: je     2cbdc52
    0x2cbdc49: mov    rax,QWORD PTR [r12]
    0x2cbdc4d: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cbdc52: mov    rdi,r15
    0x2cbdc55: mov    esi,ebx
    0x2cbdc57: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cbdc5c: mov    r13d,eax
    0x2cbdc5f: lea    esi,[rbx+0x1]
    0x2cbdc62: mov    rdi,r15
    0x2cbdc65: call   1f994a0 <GameCore::GreatPersonIndividualTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonIndividualTypes>(lua_State*, int)@plt>
    0x2cbdc6a: mov    ebp,eax
    0x2cbdc6c: add    ebx,0x2
    0x2cbdc6f: mov    rdi,r15
    0x2cbdc72: mov    esi,ebx
    0x2cbdc74: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x2cbdc79: mov    rdi,r12
    0x2cbdc7c: mov    esi,r13d
    0x2cbdc7f: mov    edx,ebp
    0x2cbdc81: mov    ecx,eax
    0x2cbdc83: call   r14
    0x2cbdc86: movzx  esi,al
    0x2cbdc89: mov    rdi,r15
    0x2cbdc8c: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cbdc91: mov    eax,0x1
    0x2cbdc96: add    rsp,0x8
    0x2cbdc9a: pop    rbx
    0x2cbdc9b: pop    r12
    0x2cbdc9d: pop    r13
    0x2cbdc9f: pop    r14
    0x2cbdca1: pop    r15
    0x2cbdca3: pop    rbp
    0x2cbdca4: ret
    */
    xp2::unimplemented(0x2cbdc10);
}

// XP2 pending 0x2cbf360
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameReligion, GameCore::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Religion::*)(GameCore::ReligionTypes) const"> func, xp2::Specialization<"bool, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2cbf360: push   rbp
    0x2cbf361: push   r15
    0x2cbf363: push   r14
    0x2cbf365: push   r12
    0x2cbf367: push   rbx
    0x2cbf368: mov    r12,rdx
    0x2cbf36b: mov    rbx,rsi
    0x2cbf36e: mov    r14,rdi
    0x2cbf371: call   1ea5000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetStartingArgIndex()@plt>
    0x2cbf376: mov    r15d,eax
    0x2cbf379: mov    esi,0x1
    0x2cbf37e: mov    edx,0x1
    0x2cbf383: mov    rdi,r14
    0x2cbf386: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbf38b: mov    rbp,rax
    0x2cbf38e: add    rbp,r12
    0x2cbf391: test   bl,0x1
    0x2cbf394: je     2cbf39f
    0x2cbf396: mov    rax,QWORD PTR [rbp+0x0]
    0x2cbf39a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cbf39f: mov    rdi,r14
    0x2cbf3a2: mov    esi,r15d
    0x2cbf3a5: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x2cbf3aa: mov    rdi,rbp
    0x2cbf3ad: mov    esi,eax
    0x2cbf3af: call   rbx
    0x2cbf3b1: movzx  esi,al
    0x2cbf3b4: mov    rdi,r14
    0x2cbf3b7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cbf3bc: mov    eax,0x1
    0x2cbf3c1: pop    rbx
    0x2cbf3c2: pop    r12
    0x2cbf3c4: pop    r14
    0x2cbf3c6: pop    r15
    0x2cbf3c8: pop    rbp
    0x2cbf3c9: ret
    */
    xp2::unimplemented(0x2cbf360);
}

// XP2 pending 0x2cbf3e0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameReligion, GameCore::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Religion::*)(GameCore::ReligionTypes, GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::ReligionTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cbf3e0: push   rbp
    0x2cbf3e1: push   r15
    0x2cbf3e3: push   r14
    0x2cbf3e5: push   r12
    0x2cbf3e7: push   rbx
    0x2cbf3e8: mov    r12,rdx
    0x2cbf3eb: mov    r14,rsi
    0x2cbf3ee: mov    r15,rdi
    0x2cbf3f1: call   1ea5000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetStartingArgIndex()@plt>
    0x2cbf3f6: mov    ebp,eax
    0x2cbf3f8: mov    esi,0x1
    0x2cbf3fd: mov    edx,0x1
    0x2cbf402: mov    rdi,r15
    0x2cbf405: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbf40a: mov    rbx,rax
    0x2cbf40d: add    rbx,r12
    0x2cbf410: test   r14b,0x1
    0x2cbf414: je     2cbf41e
    0x2cbf416: mov    rax,QWORD PTR [rbx]
    0x2cbf419: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cbf41e: mov    rdi,r15
    0x2cbf421: mov    esi,ebp
    0x2cbf423: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x2cbf428: mov    r12d,eax
    0x2cbf42b: add    ebp,0x1
    0x2cbf42e: mov    rdi,r15
    0x2cbf431: mov    esi,ebp
    0x2cbf433: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cbf438: mov    rdi,rbx
    0x2cbf43b: mov    esi,r12d
    0x2cbf43e: mov    edx,eax
    0x2cbf440: call   r14
    0x2cbf443: movzx  esi,al
    0x2cbf446: mov    rdi,r15
    0x2cbf449: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cbf44e: mov    eax,0x1
    0x2cbf453: pop    rbx
    0x2cbf454: pop    r12
    0x2cbf456: pop    r14
    0x2cbf458: pop    r15
    0x2cbf45a: pop    rbp
    0x2cbf45b: ret
    */
    xp2::unimplemented(0x2cbf3e0);
}

// XP2 pending 0x2cbf460
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameReligion, GameCore::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes) const"> func, xp2::Specialization<"bool, GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x2cbf460: push   rbp
    0x2cbf461: push   r15
    0x2cbf463: push   r14
    0x2cbf465: push   r12
    0x2cbf467: push   rbx
    0x2cbf468: mov    r12,rdx
    0x2cbf46b: mov    rbx,rsi
    0x2cbf46e: mov    r14,rdi
    0x2cbf471: call   1ea5000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetStartingArgIndex()@plt>
    0x2cbf476: mov    r15d,eax
    0x2cbf479: mov    esi,0x1
    0x2cbf47e: mov    edx,0x1
    0x2cbf483: mov    rdi,r14
    0x2cbf486: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbf48b: mov    rbp,rax
    0x2cbf48e: add    rbp,r12
    0x2cbf491: test   bl,0x1
    0x2cbf494: je     2cbf49f
    0x2cbf496: mov    rax,QWORD PTR [rbp+0x0]
    0x2cbf49a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cbf49f: mov    rdi,r14
    0x2cbf4a2: mov    esi,r15d
    0x2cbf4a5: call   1e049a0 <GameCore::BeliefTypes GameCore::Lua::Args::toValue<GameCore::BeliefTypes>(lua_State*, int)@plt>
    0x2cbf4aa: mov    rdi,rbp
    0x2cbf4ad: mov    esi,eax
    0x2cbf4af: call   rbx
    0x2cbf4b1: movzx  esi,al
    0x2cbf4b4: mov    rdi,r14
    0x2cbf4b7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cbf4bc: mov    eax,0x1
    0x2cbf4c1: pop    rbx
    0x2cbf4c2: pop    r12
    0x2cbf4c4: pop    r14
    0x2cbf4c6: pop    r15
    0x2cbf4c8: pop    rbp
    0x2cbf4c9: ret
    */
    xp2::unimplemented(0x2cbf460);
}

// XP2 pending 0x2cbf4d0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameReligion, GameCore::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const"> func, xp2::Specialization<"bool, GameCore::BeliefTypes, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2cbf4d0: push   rbp
    0x2cbf4d1: push   r15
    0x2cbf4d3: push   r14
    0x2cbf4d5: push   r12
    0x2cbf4d7: push   rbx
    0x2cbf4d8: mov    r12,rdx
    0x2cbf4db: mov    r14,rsi
    0x2cbf4de: mov    r15,rdi
    0x2cbf4e1: call   1ea5000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetStartingArgIndex()@plt>
    0x2cbf4e6: mov    ebp,eax
    0x2cbf4e8: mov    esi,0x1
    0x2cbf4ed: mov    edx,0x1
    0x2cbf4f2: mov    rdi,r15
    0x2cbf4f5: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbf4fa: mov    rbx,rax
    0x2cbf4fd: add    rbx,r12
    0x2cbf500: test   r14b,0x1
    0x2cbf504: je     2cbf50e
    0x2cbf506: mov    rax,QWORD PTR [rbx]
    0x2cbf509: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cbf50e: mov    rdi,r15
    0x2cbf511: mov    esi,ebp
    0x2cbf513: call   1e049a0 <GameCore::BeliefTypes GameCore::Lua::Args::toValue<GameCore::BeliefTypes>(lua_State*, int)@plt>
    0x2cbf518: mov    r12d,eax
    0x2cbf51b: add    ebp,0x1
    0x2cbf51e: mov    rdi,r15
    0x2cbf521: mov    esi,ebp
    0x2cbf523: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x2cbf528: mov    rdi,rbx
    0x2cbf52b: mov    esi,r12d
    0x2cbf52e: mov    edx,eax
    0x2cbf530: call   r14
    0x2cbf533: movzx  esi,al
    0x2cbf536: mov    rdi,r15
    0x2cbf539: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cbf53e: mov    eax,0x1
    0x2cbf543: pop    rbx
    0x2cbf544: pop    r12
    0x2cbf546: pop    r14
    0x2cbf548: pop    r15
    0x2cbf54a: pop    rbp
    0x2cbf54b: ret
    */
    xp2::unimplemented(0x2cbf4d0);
}

// XP2 pending 0x2cbf550
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameReligion, GameCore::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::Religion::*)(GameCore::PlayerTypes, GameCore::BeliefTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x2cbf550: push   rbp
    0x2cbf551: push   r15
    0x2cbf553: push   r14
    0x2cbf555: push   r12
    0x2cbf557: push   rbx
    0x2cbf558: mov    r12,rdx
    0x2cbf55b: mov    r14,rsi
    0x2cbf55e: mov    r15,rdi
    0x2cbf561: call   1ea5000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetStartingArgIndex()@plt>
    0x2cbf566: mov    ebp,eax
    0x2cbf568: mov    esi,0x1
    0x2cbf56d: mov    edx,0x1
    0x2cbf572: mov    rdi,r15
    0x2cbf575: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbf57a: mov    rbx,rax
    0x2cbf57d: add    rbx,r12
    0x2cbf580: test   r14b,0x1
    0x2cbf584: je     2cbf58e
    0x2cbf586: mov    rax,QWORD PTR [rbx]
    0x2cbf589: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cbf58e: mov    rdi,r15
    0x2cbf591: mov    esi,ebp
    0x2cbf593: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cbf598: mov    r12d,eax
    0x2cbf59b: add    ebp,0x1
    0x2cbf59e: mov    rdi,r15
    0x2cbf5a1: mov    esi,ebp
    0x2cbf5a3: call   1e049a0 <GameCore::BeliefTypes GameCore::Lua::Args::toValue<GameCore::BeliefTypes>(lua_State*, int)@plt>
    0x2cbf5a8: mov    rdi,rbx
    0x2cbf5ab: mov    esi,r12d
    0x2cbf5ae: mov    edx,eax
    0x2cbf5b0: call   r14
    0x2cbf5b3: xor    eax,eax
    0x2cbf5b5: pop    rbx
    0x2cbf5b6: pop    r12
    0x2cbf5b8: pop    r14
    0x2cbf5ba: pop    r15
    0x2cbf5bc: pop    rbp
    0x2cbf5bd: ret
    */
    xp2::unimplemented(0x2cbf550);
}

// XP2 pending 0x2cbf5c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameReligion, GameCore::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::Religion::*)(GameCore::PlayerTypes, GameCore::ReligionTypes, const char *)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::ReligionTypes, const char *">) {
    /* XP2 assembly
    0x2cbf5c0: push   rbp
    0x2cbf5c1: push   r15
    0x2cbf5c3: push   r14
    0x2cbf5c5: push   r13
    0x2cbf5c7: push   r12
    0x2cbf5c9: push   rbx
    0x2cbf5ca: push   rax
    0x2cbf5cb: mov    r13,rdx
    0x2cbf5ce: mov    r14,rsi
    0x2cbf5d1: mov    r15,rdi
    0x2cbf5d4: call   1ea5000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetStartingArgIndex()@plt>
    0x2cbf5d9: mov    ebx,eax
    0x2cbf5db: mov    esi,0x1
    0x2cbf5e0: mov    edx,0x1
    0x2cbf5e5: mov    rdi,r15
    0x2cbf5e8: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbf5ed: mov    r12,rax
    0x2cbf5f0: add    r12,r13
    0x2cbf5f3: test   r14b,0x1
    0x2cbf5f7: je     2cbf602
    0x2cbf5f9: mov    rax,QWORD PTR [r12]
    0x2cbf5fd: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cbf602: mov    rdi,r15
    0x2cbf605: mov    esi,ebx
    0x2cbf607: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cbf60c: mov    r13d,eax
    0x2cbf60f: lea    esi,[rbx+0x1]
    0x2cbf612: mov    rdi,r15
    0x2cbf615: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x2cbf61a: mov    ebp,eax
    0x2cbf61c: add    ebx,0x2
    0x2cbf61f: mov    rdi,r15
    0x2cbf622: mov    esi,ebx
    0x2cbf624: call   1f3ad30 <char const* GameCore::Lua::Args::toValue<char const*>(lua_State*, int)@plt>
    0x2cbf629: mov    rdi,r12
    0x2cbf62c: mov    esi,r13d
    0x2cbf62f: mov    edx,ebp
    0x2cbf631: mov    rcx,rax
    0x2cbf634: call   r14
    0x2cbf637: xor    eax,eax
    0x2cbf639: add    rsp,0x8
    0x2cbf63d: pop    rbx
    0x2cbf63e: pop    r12
    0x2cbf640: pop    r13
    0x2cbf642: pop    r14
    0x2cbf644: pop    r15
    0x2cbf646: pop    rbp
    0x2cbf647: ret
    */
    xp2::unimplemented(0x2cbf5c0);
}

// XP2 pending 0x2cbf650
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IGameReligion, GameCore::Game::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::Religion::*)(GameCore::ReligionTypes, GameCore::BuildingTypes)"> func, xp2::Specialization<"GameCore::ReligionTypes, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2cbf650: push   rbp
    0x2cbf651: push   r15
    0x2cbf653: push   r14
    0x2cbf655: push   r12
    0x2cbf657: push   rbx
    0x2cbf658: mov    r12,rdx
    0x2cbf65b: mov    r14,rsi
    0x2cbf65e: mov    r15,rdi
    0x2cbf661: call   1ea5000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetStartingArgIndex()@plt>
    0x2cbf666: mov    ebp,eax
    0x2cbf668: mov    esi,0x1
    0x2cbf66d: mov    edx,0x1
    0x2cbf672: mov    rdi,r15
    0x2cbf675: call   1fb8540 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cbf67a: mov    rbx,rax
    0x2cbf67d: add    rbx,r12
    0x2cbf680: test   r14b,0x1
    0x2cbf684: je     2cbf68e
    0x2cbf686: mov    rax,QWORD PTR [rbx]
    0x2cbf689: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cbf68e: mov    rdi,r15
    0x2cbf691: mov    esi,ebp
    0x2cbf693: call   1ec6440 <GameCore::ReligionTypes GameCore::Lua::Args::toValue<GameCore::ReligionTypes>(lua_State*, int)@plt>
    0x2cbf698: mov    r12d,eax
    0x2cbf69b: add    ebp,0x1
    0x2cbf69e: mov    rdi,r15
    0x2cbf6a1: mov    esi,ebp
    0x2cbf6a3: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x2cbf6a8: mov    rdi,rbx
    0x2cbf6ab: mov    esi,r12d
    0x2cbf6ae: mov    edx,eax
    0x2cbf6b0: call   r14
    0x2cbf6b3: xor    eax,eax
    0x2cbf6b5: pop    rbx
    0x2cbf6b6: pop    r12
    0x2cbf6b8: pop    r14
    0x2cbf6ba: pop    r15
    0x2cbf6bc: pop    rbp
    0x2cbf6bd: ret
    */
    xp2::unimplemented(0x2cbf650);
}

// XP2 pending 0x2cc98c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Map::Plot::Instance::*)(GameCore::PlayerTypes, unsigned int)"> func, xp2::Specialization<"GameCore::PlayerTypes, unsigned int">) {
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
    xp2::unimplemented(0x2cc98c0);
}

// XP2 pending 0x2cc9c60
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x2cc9c60);
}

// XP2 pending 0x2cc9cb0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Map::Plot::Instance::*)(int, int) const"> func, xp2::Specialization<"bool, int, int">) {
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
    xp2::unimplemented(0x2cc9cb0);
}

// XP2 pending 0x2cc9d60
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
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
    xp2::unimplemented(0x2cc9d60);
}

// XP2 pending 0x2cc9db0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"bool">) {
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
    xp2::unimplemented(0x2cc9db0);
}

// XP2 pending 0x2cc9ec0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Map::Plot::Instance::*)(GameCore::DirectionTypes) const"> func, xp2::Specialization<"bool, GameCore::DirectionTypes">) {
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
    xp2::unimplemented(0x2cc9ec0);
}

// XP2 pending 0x2cc9f40
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::FlowDirectionTypes (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"GameCore::FlowDirectionTypes">) {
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
    xp2::unimplemented(0x2cc9f40);
}

// XP2 pending 0x2cc9fa0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Map::Plot::Instance::*)(int) const"> func, xp2::Specialization<"bool, int">) {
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
    xp2::unimplemented(0x2cc9fa0);
}

// XP2 pending 0x2cca010
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::RouteTypes (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"GameCore::RouteTypes">) {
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
    xp2::unimplemented(0x2cca010);
}

// XP2 pending 0x2cca070
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ImprovementTypes (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"GameCore::ImprovementTypes">) {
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
    xp2::unimplemented(0x2cca070);
}

// XP2 pending 0x2cca0d0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Map::Plot::Instance::*)(GameCore::PlayerTypes, bool) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, bool">) {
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
    xp2::unimplemented(0x2cca0d0);
}

// XP2 pending 0x2cd0370
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"bool">) {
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
    xp2::unimplemented(0x2cd0370);
}

// XP2 pending 0x2cd03c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x2cd03c0);
}

// XP2 pending 0x2cd0430
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::EndTurnBlockingTypes (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"GameCore::EndTurnBlockingTypes">) {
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
    xp2::unimplemented(0x2cd0430);
}

// XP2 pending 0x2cd04a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::Notifications::Group::Types (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"GameCore::Notifications::Group::Types">) {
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
    xp2::unimplemented(0x2cd04a0);
}

// XP2 pending 0x2cd0510
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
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
    xp2::unimplemented(0x2cd0510);
}

// XP2 pending 0x2cd0570
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::Notifications::Severity::Types (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"GameCore::Notifications::Severity::Types">) {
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
    xp2::unimplemented(0x2cd0570);
}

// XP2 pending 0x2cd05e0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::Notifications::Types (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"GameCore::Notifications::Types">) {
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
    xp2::unimplemented(0x2cd05e0);
}

// XP2 pending 0x2cd72b0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::CivilizationTypes (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::CivilizationTypes">) {
    /* XP2 assembly
    0x2cd72b0: push   r15
    0x2cd72b2: push   r14
    0x2cd72b4: push   rbx
    0x2cd72b5: mov    r15,rdx
    0x2cd72b8: mov    rbx,rsi
    0x2cd72bb: mov    r14,rdi
    0x2cd72be: mov    esi,0x1
    0x2cd72c3: mov    edx,0x1
    0x2cd72c8: call   1e5f3a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd72cd: add    rax,r15
    0x2cd72d0: test   bl,0x1
    0x2cd72d3: je     2cd72dd
    0x2cd72d5: mov    rcx,QWORD PTR [rax]
    0x2cd72d8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd72dd: mov    rdi,rax
    0x2cd72e0: call   rbx
    0x2cd72e2: mov    rdi,r14
    0x2cd72e5: mov    esi,eax
    0x2cd72e7: call   1f92d90 <void GameCore::Lua::Args::pushValue<GameCore::CivilizationTypes>(lua_State*, GameCore::CivilizationTypes)@plt>
    0x2cd72ec: mov    eax,0x1
    0x2cd72f1: pop    rbx
    0x2cd72f2: pop    r14
    0x2cd72f4: pop    r15
    0x2cd72f6: ret
    */
    xp2::unimplemented(0x2cd72b0);
}

// XP2 pending 0x2cd7310
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Configuration::Player::Instance::*)(bool) const"> func, xp2::Specialization<"const char *, bool">) {
    /* XP2 assembly
    0x2cd7310: push   rbp
    0x2cd7311: push   r15
    0x2cd7313: push   r14
    0x2cd7315: push   r12
    0x2cd7317: push   rbx
    0x2cd7318: mov    r12,rdx
    0x2cd731b: mov    rbx,rsi
    0x2cd731e: mov    r14,rdi
    0x2cd7321: call   1f092e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetStartingArgIndex()@plt>
    0x2cd7326: mov    r15d,eax
    0x2cd7329: mov    esi,0x1
    0x2cd732e: mov    edx,0x1
    0x2cd7333: mov    rdi,r14
    0x2cd7336: call   1e5f3a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd733b: mov    rbp,rax
    0x2cd733e: add    rbp,r12
    0x2cd7341: test   bl,0x1
    0x2cd7344: je     2cd734f
    0x2cd7346: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd734a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd734f: mov    rdi,r14
    0x2cd7352: mov    esi,r15d
    0x2cd7355: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cd735a: movzx  esi,al
    0x2cd735d: mov    rdi,rbp
    0x2cd7360: call   rbx
    0x2cd7362: mov    rdi,r14
    0x2cd7365: mov    rsi,rax
    0x2cd7368: call   1f02ae0 <void GameCore::Lua::Args::pushValue<char const*>(lua_State*, char const*)@plt>
    0x2cd736d: mov    eax,0x1
    0x2cd7372: pop    rbx
    0x2cd7373: pop    r12
    0x2cd7375: pop    r14
    0x2cd7377: pop    r15
    0x2cd7379: pop    rbp
    0x2cd737a: ret
    */
    xp2::unimplemented(0x2cd7310);
}

// XP2 pending 0x2cd7390
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"const char *">) {
    /* XP2 assembly
    0x2cd7390: push   r15
    0x2cd7392: push   r14
    0x2cd7394: push   rbx
    0x2cd7395: mov    r15,rdx
    0x2cd7398: mov    rbx,rsi
    0x2cd739b: mov    r14,rdi
    0x2cd739e: mov    esi,0x1
    0x2cd73a3: mov    edx,0x1
    0x2cd73a8: call   1e5f3a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd73ad: add    rax,r15
    0x2cd73b0: test   bl,0x1
    0x2cd73b3: je     2cd73bd
    0x2cd73b5: mov    rcx,QWORD PTR [rax]
    0x2cd73b8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd73bd: mov    rdi,rax
    0x2cd73c0: call   rbx
    0x2cd73c2: mov    rdi,r14
    0x2cd73c5: mov    rsi,rax
    0x2cd73c8: call   1f02ae0 <void GameCore::Lua::Args::pushValue<char const*>(lua_State*, char const*)@plt>
    0x2cd73cd: mov    eax,0x1
    0x2cd73d2: pop    rbx
    0x2cd73d3: pop    r14
    0x2cd73d5: pop    r15
    0x2cd73d7: ret
    */
    xp2::unimplemented(0x2cd7390);
}

// XP2 pending 0x2cd73e0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::CivilizationLevelTypes (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::CivilizationLevelTypes">) {
    /* XP2 assembly
    0x2cd73e0: push   r15
    0x2cd73e2: push   r14
    0x2cd73e4: push   rbx
    0x2cd73e5: mov    r15,rdx
    0x2cd73e8: mov    rbx,rsi
    0x2cd73eb: mov    r14,rdi
    0x2cd73ee: mov    esi,0x1
    0x2cd73f3: mov    edx,0x1
    0x2cd73f8: call   1e5f3a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd73fd: add    rax,r15
    0x2cd7400: test   bl,0x1
    0x2cd7403: je     2cd740d
    0x2cd7405: mov    rcx,QWORD PTR [rax]
    0x2cd7408: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd740d: mov    rdi,rax
    0x2cd7410: call   rbx
    0x2cd7412: mov    rdi,r14
    0x2cd7415: mov    esi,eax
    0x2cd7417: call   1e05060 <void GameCore::Lua::Args::pushValue<GameCore::CivilizationLevelTypes>(lua_State*, GameCore::CivilizationLevelTypes)@plt>
    0x2cd741c: mov    eax,0x1
    0x2cd7421: pop    rbx
    0x2cd7422: pop    r14
    0x2cd7424: pop    r15
    0x2cd7426: ret
    */
    xp2::unimplemented(0x2cd73e0);
}

// XP2 pending 0x2cd7440
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::LeaderTypes (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::LeaderTypes">) {
    /* XP2 assembly
    0x2cd7440: push   r15
    0x2cd7442: push   r14
    0x2cd7444: push   rbx
    0x2cd7445: mov    r15,rdx
    0x2cd7448: mov    rbx,rsi
    0x2cd744b: mov    r14,rdi
    0x2cd744e: mov    esi,0x1
    0x2cd7453: mov    edx,0x1
    0x2cd7458: call   1e5f3a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd745d: add    rax,r15
    0x2cd7460: test   bl,0x1
    0x2cd7463: je     2cd746d
    0x2cd7465: mov    rcx,QWORD PTR [rax]
    0x2cd7468: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd746d: mov    rdi,rax
    0x2cd7470: call   rbx
    0x2cd7472: mov    rdi,r14
    0x2cd7475: mov    esi,eax
    0x2cd7477: call   1e0ad90 <void GameCore::Lua::Args::pushValue<GameCore::LeaderTypes>(lua_State*, GameCore::LeaderTypes)@plt>
    0x2cd747c: mov    eax,0x1
    0x2cd7481: pop    rbx
    0x2cd7482: pop    r14
    0x2cd7484: pop    r15
    0x2cd7486: ret
    */
    xp2::unimplemented(0x2cd7440);
}

// XP2 pending 0x2cd74a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HandicapTypes (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::HandicapTypes">) {
    /* XP2 assembly
    0x2cd74a0: push   r15
    0x2cd74a2: push   r14
    0x2cd74a4: push   rbx
    0x2cd74a5: mov    r15,rdx
    0x2cd74a8: mov    rbx,rsi
    0x2cd74ab: mov    r14,rdi
    0x2cd74ae: mov    esi,0x1
    0x2cd74b3: mov    edx,0x1
    0x2cd74b8: call   1e5f3a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd74bd: add    rax,r15
    0x2cd74c0: test   bl,0x1
    0x2cd74c3: je     2cd74cd
    0x2cd74c5: mov    rcx,QWORD PTR [rax]
    0x2cd74c8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd74cd: mov    rdi,rax
    0x2cd74d0: call   rbx
    0x2cd74d2: mov    rdi,r14
    0x2cd74d5: mov    esi,eax
    0x2cd74d7: call   1ef56e0 <void GameCore::Lua::Args::pushValue<GameCore::HandicapTypes>(lua_State*, GameCore::HandicapTypes)@plt>
    0x2cd74dc: mov    eax,0x1
    0x2cd74e1: pop    rbx
    0x2cd74e2: pop    r14
    0x2cd74e4: pop    r15
    0x2cd74e6: ret
    */
    xp2::unimplemented(0x2cd74a0);
}

// XP2 pending 0x2cd7500
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerColorTypes (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerColorTypes">) {
    /* XP2 assembly
    0x2cd7500: push   r15
    0x2cd7502: push   r14
    0x2cd7504: push   rbx
    0x2cd7505: mov    r15,rdx
    0x2cd7508: mov    rbx,rsi
    0x2cd750b: mov    r14,rdi
    0x2cd750e: mov    esi,0x1
    0x2cd7513: mov    edx,0x1
    0x2cd7518: call   1e5f3a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd751d: add    rax,r15
    0x2cd7520: test   bl,0x1
    0x2cd7523: je     2cd752d
    0x2cd7525: mov    rcx,QWORD PTR [rax]
    0x2cd7528: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd752d: mov    rdi,rax
    0x2cd7530: call   rbx
    0x2cd7532: mov    rdi,r14
    0x2cd7535: mov    esi,eax
    0x2cd7537: call   1e9c5e0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerColorTypes>(lua_State*, GameCore::PlayerColorTypes)@plt>
    0x2cd753c: mov    eax,0x1
    0x2cd7541: pop    rbx
    0x2cd7542: pop    r14
    0x2cd7544: pop    r15
    0x2cd7546: ret
    */
    xp2::unimplemented(0x2cd7500);
}

// XP2 pending 0x2cd7560
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::SlotStatus (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::SlotStatus">) {
    /* XP2 assembly
    0x2cd7560: push   r15
    0x2cd7562: push   r14
    0x2cd7564: push   rbx
    0x2cd7565: mov    r15,rdx
    0x2cd7568: mov    rbx,rsi
    0x2cd756b: mov    r14,rdi
    0x2cd756e: mov    esi,0x1
    0x2cd7573: mov    edx,0x1
    0x2cd7578: call   1e5f3a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd757d: add    rax,r15
    0x2cd7580: test   bl,0x1
    0x2cd7583: je     2cd758d
    0x2cd7585: mov    rcx,QWORD PTR [rax]
    0x2cd7588: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd758d: mov    rdi,rax
    0x2cd7590: call   rbx
    0x2cd7592: mov    rdi,r14
    0x2cd7595: mov    esi,eax
    0x2cd7597: call   1f93340 <void GameCore::Lua::Args::pushValue<GameCore::SlotStatus>(lua_State*, GameCore::SlotStatus)@plt>
    0x2cd759c: mov    eax,0x1
    0x2cd75a1: pop    rbx
    0x2cd75a2: pop    r14
    0x2cd75a4: pop    r15
    0x2cd75a6: ret
    */
    xp2::unimplemented(0x2cd7560);
}

// XP2 pending 0x2cd7f20
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Culture::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x2cd7f20: push   r15
    0x2cd7f22: push   r14
    0x2cd7f24: push   rbx
    0x2cd7f25: sub    rsp,0x10
    0x2cd7f29: mov    r15,rdx
    0x2cd7f2c: mov    rbx,rsi
    0x2cd7f2f: mov    r14,rdi
    0x2cd7f32: mov    esi,0x1
    0x2cd7f37: mov    edx,0x1
    0x2cd7f3c: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd7f41: add    rax,r15
    0x2cd7f44: test   bl,0x1
    0x2cd7f47: je     2cd7f51
    0x2cd7f49: mov    rcx,QWORD PTR [rax]
    0x2cd7f4c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd7f51: lea    r15,[rsp+0x8]
    0x2cd7f56: mov    rdi,r15
    0x2cd7f59: mov    rsi,rax
    0x2cd7f5c: call   rbx
    0x2cd7f5e: mov    rdi,r14
    0x2cd7f61: mov    rsi,r15
    0x2cd7f64: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2cd7f69: mov    eax,0x1
    0x2cd7f6e: add    rsp,0x10
    0x2cd7f72: pop    rbx
    0x2cd7f73: pop    r14
    0x2cd7f75: pop    r15
    0x2cd7f77: ret
    */
    xp2::unimplemented(0x2cd7f20);
}

// XP2 pending 0x2cd7f80
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(FixedPointT<8>)"> func, xp2::Specialization<"bool, FixedPointT<8>">) {
    /* XP2 assembly
    0x2cd7f80: push   rbp
    0x2cd7f81: push   r15
    0x2cd7f83: push   r14
    0x2cd7f85: push   r12
    0x2cd7f87: push   rbx
    0x2cd7f88: sub    rsp,0x10
    0x2cd7f8c: mov    r12,rdx
    0x2cd7f8f: mov    rbx,rsi
    0x2cd7f92: mov    r14,rdi
    0x2cd7f95: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd7f9a: mov    r15d,eax
    0x2cd7f9d: mov    esi,0x1
    0x2cd7fa2: mov    edx,0x1
    0x2cd7fa7: mov    rdi,r14
    0x2cd7faa: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd7faf: mov    rbp,rax
    0x2cd7fb2: add    rbp,r12
    0x2cd7fb5: test   bl,0x1
    0x2cd7fb8: je     2cd7fc3
    0x2cd7fba: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd7fbe: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd7fc3: lea    r12,[rsp+0x8]
    0x2cd7fc8: mov    rdi,r12
    0x2cd7fcb: mov    rsi,r14
    0x2cd7fce: mov    edx,r15d
    0x2cd7fd1: call   1fb3850 <FixedPointT<8u> GameCore::Lua::Args::toValue<FixedPointT<8u> >(lua_State*, int)@plt>
    0x2cd7fd6: mov    rdi,rbp
    0x2cd7fd9: mov    rsi,r12
    0x2cd7fdc: call   rbx
    0x2cd7fde: movzx  esi,al
    0x2cd7fe1: mov    rdi,r14
    0x2cd7fe4: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd7fe9: mov    eax,0x1
    0x2cd7fee: add    rsp,0x10
    0x2cd7ff2: pop    rbx
    0x2cd7ff3: pop    r12
    0x2cd7ff5: pop    r14
    0x2cd7ff7: pop    r15
    0x2cd7ff9: pop    rbp
    0x2cd7ffa: ret
    */
    xp2::unimplemented(0x2cd7f80);
}

// XP2 pending 0x2cd8030
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::CivicTypes, FixedPointT<8>)"> func, xp2::Specialization<"bool, GameCore::CivicTypes, FixedPointT<8>">) {
    /* XP2 assembly
    0x2cd8030: push   rbp
    0x2cd8031: push   r15
    0x2cd8033: push   r14
    0x2cd8035: push   r13
    0x2cd8037: push   r12
    0x2cd8039: push   rbx
    0x2cd803a: push   rax
    0x2cd803b: mov    r12,rdx
    0x2cd803e: mov    r14,rsi
    0x2cd8041: mov    r15,rdi
    0x2cd8044: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd8049: mov    ebp,eax
    0x2cd804b: mov    esi,0x1
    0x2cd8050: mov    edx,0x1
    0x2cd8055: mov    rdi,r15
    0x2cd8058: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd805d: mov    rbx,rax
    0x2cd8060: add    rbx,r12
    0x2cd8063: test   r14b,0x1
    0x2cd8067: je     2cd8071
    0x2cd8069: mov    rax,QWORD PTR [rbx]
    0x2cd806c: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cd8071: mov    rdi,r15
    0x2cd8074: mov    esi,ebp
    0x2cd8076: call   1e805a0 <GameCore::CivicTypes GameCore::Lua::Args::toValue<GameCore::CivicTypes>(lua_State*, int)@plt>
    0x2cd807b: mov    r12d,eax
    0x2cd807e: add    ebp,0x1
    0x2cd8081: mov    r13,rsp
    0x2cd8084: mov    rdi,r13
    0x2cd8087: mov    rsi,r15
    0x2cd808a: mov    edx,ebp
    0x2cd808c: call   1fb3850 <FixedPointT<8u> GameCore::Lua::Args::toValue<FixedPointT<8u> >(lua_State*, int)@plt>
    0x2cd8091: mov    rdi,rbx
    0x2cd8094: mov    esi,r12d
    0x2cd8097: mov    rdx,r13
    0x2cd809a: call   r14
    0x2cd809d: movzx  esi,al
    0x2cd80a0: mov    rdi,r15
    0x2cd80a3: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd80a8: mov    eax,0x1
    0x2cd80ad: add    rsp,0x8
    0x2cd80b1: pop    rbx
    0x2cd80b2: pop    r12
    0x2cd80b4: pop    r13
    0x2cd80b6: pop    r14
    0x2cd80b8: pop    r15
    0x2cd80ba: pop    rbp
    0x2cd80bb: ret
    */
    xp2::unimplemented(0x2cd8030);
}

// XP2 pending 0x2cd80c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Culture::*)(GameCore::CivicTypes) const"> func, xp2::Specialization<"int, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2cd80c0: push   rbp
    0x2cd80c1: push   r15
    0x2cd80c3: push   r14
    0x2cd80c5: push   r12
    0x2cd80c7: push   rbx
    0x2cd80c8: mov    r12,rdx
    0x2cd80cb: mov    rbx,rsi
    0x2cd80ce: mov    r14,rdi
    0x2cd80d1: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd80d6: mov    r15d,eax
    0x2cd80d9: mov    esi,0x1
    0x2cd80de: mov    edx,0x1
    0x2cd80e3: mov    rdi,r14
    0x2cd80e6: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd80eb: mov    rbp,rax
    0x2cd80ee: add    rbp,r12
    0x2cd80f1: test   bl,0x1
    0x2cd80f4: je     2cd80ff
    0x2cd80f6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd80fa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd80ff: mov    rdi,r14
    0x2cd8102: mov    esi,r15d
    0x2cd8105: call   1e805a0 <GameCore::CivicTypes GameCore::Lua::Args::toValue<GameCore::CivicTypes>(lua_State*, int)@plt>
    0x2cd810a: mov    rdi,rbp
    0x2cd810d: mov    esi,eax
    0x2cd810f: call   rbx
    0x2cd8111: mov    rdi,r14
    0x2cd8114: mov    esi,eax
    0x2cd8116: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cd811b: mov    eax,0x1
    0x2cd8120: pop    rbx
    0x2cd8121: pop    r12
    0x2cd8123: pop    r14
    0x2cd8125: pop    r15
    0x2cd8127: pop    rbp
    0x2cd8128: ret
    */
    xp2::unimplemented(0x2cd80c0);
}

// XP2 pending 0x2cd8130
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::CivicTypes) const"> func, xp2::Specialization<"bool, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2cd8130: push   rbp
    0x2cd8131: push   r15
    0x2cd8133: push   r14
    0x2cd8135: push   r12
    0x2cd8137: push   rbx
    0x2cd8138: mov    r12,rdx
    0x2cd813b: mov    rbx,rsi
    0x2cd813e: mov    r14,rdi
    0x2cd8141: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd8146: mov    r15d,eax
    0x2cd8149: mov    esi,0x1
    0x2cd814e: mov    edx,0x1
    0x2cd8153: mov    rdi,r14
    0x2cd8156: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd815b: mov    rbp,rax
    0x2cd815e: add    rbp,r12
    0x2cd8161: test   bl,0x1
    0x2cd8164: je     2cd816f
    0x2cd8166: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd816a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd816f: mov    rdi,r14
    0x2cd8172: mov    esi,r15d
    0x2cd8175: call   1e805a0 <GameCore::CivicTypes GameCore::Lua::Args::toValue<GameCore::CivicTypes>(lua_State*, int)@plt>
    0x2cd817a: mov    rdi,rbp
    0x2cd817d: mov    esi,eax
    0x2cd817f: call   rbx
    0x2cd8181: movzx  esi,al
    0x2cd8184: mov    rdi,r14
    0x2cd8187: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd818c: mov    eax,0x1
    0x2cd8191: pop    rbx
    0x2cd8192: pop    r12
    0x2cd8194: pop    r14
    0x2cd8196: pop    r15
    0x2cd8198: pop    rbp
    0x2cd8199: ret
    */
    xp2::unimplemented(0x2cd8130);
}

// XP2 pending 0x2cd81a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(GameCore::CivicTypes, GameCore::BoostSource)"> func, xp2::Specialization<"GameCore::CivicTypes, GameCore::BoostSource">) {
    /* XP2 assembly
    0x2cd81a0: push   rbp
    0x2cd81a1: push   r15
    0x2cd81a3: push   r14
    0x2cd81a5: push   r12
    0x2cd81a7: push   rbx
    0x2cd81a8: mov    r12,rdx
    0x2cd81ab: mov    r14,rsi
    0x2cd81ae: mov    r15,rdi
    0x2cd81b1: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd81b6: mov    ebp,eax
    0x2cd81b8: mov    esi,0x1
    0x2cd81bd: mov    edx,0x1
    0x2cd81c2: mov    rdi,r15
    0x2cd81c5: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd81ca: mov    rbx,rax
    0x2cd81cd: add    rbx,r12
    0x2cd81d0: test   r14b,0x1
    0x2cd81d4: je     2cd81de
    0x2cd81d6: mov    rax,QWORD PTR [rbx]
    0x2cd81d9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cd81de: mov    rdi,r15
    0x2cd81e1: mov    esi,ebp
    0x2cd81e3: call   1e805a0 <GameCore::CivicTypes GameCore::Lua::Args::toValue<GameCore::CivicTypes>(lua_State*, int)@plt>
    0x2cd81e8: mov    r12d,eax
    0x2cd81eb: add    ebp,0x1
    0x2cd81ee: mov    rdi,r15
    0x2cd81f1: mov    esi,ebp
    0x2cd81f3: call   1ecc830 <GameCore::BoostSource GameCore::Lua::Args::toValue<GameCore::BoostSource>(lua_State*, int)@plt>
    0x2cd81f8: mov    rdi,rbx
    0x2cd81fb: mov    esi,r12d
    0x2cd81fe: mov    edx,eax
    0x2cd8200: call   r14
    0x2cd8203: xor    eax,eax
    0x2cd8205: pop    rbx
    0x2cd8206: pop    r12
    0x2cd8208: pop    r14
    0x2cd820a: pop    r15
    0x2cd820c: pop    rbp
    0x2cd820d: ret
    */
    xp2::unimplemented(0x2cd81a0);
}

// XP2 pending 0x2cd8220
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(GameCore::CivicTypes)"> func, xp2::Specialization<"GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2cd8220: push   rbp
    0x2cd8221: push   r15
    0x2cd8223: push   r14
    0x2cd8225: push   r12
    0x2cd8227: push   rbx
    0x2cd8228: mov    r12,rdx
    0x2cd822b: mov    rbx,rsi
    0x2cd822e: mov    r14,rdi
    0x2cd8231: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd8236: mov    r15d,eax
    0x2cd8239: mov    esi,0x1
    0x2cd823e: mov    edx,0x1
    0x2cd8243: mov    rdi,r14
    0x2cd8246: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd824b: mov    rbp,rax
    0x2cd824e: add    rbp,r12
    0x2cd8251: test   bl,0x1
    0x2cd8254: je     2cd825f
    0x2cd8256: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd825a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd825f: mov    rdi,r14
    0x2cd8262: mov    esi,r15d
    0x2cd8265: call   1e805a0 <GameCore::CivicTypes GameCore::Lua::Args::toValue<GameCore::CivicTypes>(lua_State*, int)@plt>
    0x2cd826a: mov    rdi,rbp
    0x2cd826d: mov    esi,eax
    0x2cd826f: call   rbx
    0x2cd8271: xor    eax,eax
    0x2cd8273: pop    rbx
    0x2cd8274: pop    r12
    0x2cd8276: pop    r14
    0x2cd8278: pop    r15
    0x2cd827a: pop    rbp
    0x2cd827b: ret
    */
    xp2::unimplemented(0x2cd8220);
}

// XP2 pending 0x2cd8280
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::PolicyTypes) const"> func, xp2::Specialization<"bool, GameCore::PolicyTypes">) {
    /* XP2 assembly
    0x2cd8280: push   rbp
    0x2cd8281: push   r15
    0x2cd8283: push   r14
    0x2cd8285: push   r12
    0x2cd8287: push   rbx
    0x2cd8288: mov    r12,rdx
    0x2cd828b: mov    rbx,rsi
    0x2cd828e: mov    r14,rdi
    0x2cd8291: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd8296: mov    r15d,eax
    0x2cd8299: mov    esi,0x1
    0x2cd829e: mov    edx,0x1
    0x2cd82a3: mov    rdi,r14
    0x2cd82a6: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd82ab: mov    rbp,rax
    0x2cd82ae: add    rbp,r12
    0x2cd82b1: test   bl,0x1
    0x2cd82b4: je     2cd82bf
    0x2cd82b6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd82ba: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd82bf: mov    rdi,r14
    0x2cd82c2: mov    esi,r15d
    0x2cd82c5: call   1f43970 <GameCore::PolicyTypes GameCore::Lua::Args::toValue<GameCore::PolicyTypes>(lua_State*, int)@plt>
    0x2cd82ca: mov    rdi,rbp
    0x2cd82cd: mov    esi,eax
    0x2cd82cf: call   rbx
    0x2cd82d1: movzx  esi,al
    0x2cd82d4: mov    rdi,r14
    0x2cd82d7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd82dc: mov    eax,0x1
    0x2cd82e1: pop    rbx
    0x2cd82e2: pop    r12
    0x2cd82e4: pop    r14
    0x2cd82e6: pop    r15
    0x2cd82e8: pop    rbp
    0x2cd82e9: ret
    */
    xp2::unimplemented(0x2cd8280);
}

// XP2 pending 0x2cd8300
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PolicyTypes (GameCore::Player::Culture::*)(int) const"> func, xp2::Specialization<"GameCore::PolicyTypes, int">) {
    /* XP2 assembly
    0x2cd8300: push   rbp
    0x2cd8301: push   r15
    0x2cd8303: push   r14
    0x2cd8305: push   r12
    0x2cd8307: push   rbx
    0x2cd8308: mov    r12,rdx
    0x2cd830b: mov    rbx,rsi
    0x2cd830e: mov    r14,rdi
    0x2cd8311: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd8316: mov    r15d,eax
    0x2cd8319: mov    esi,0x1
    0x2cd831e: mov    edx,0x1
    0x2cd8323: mov    rdi,r14
    0x2cd8326: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd832b: mov    rbp,rax
    0x2cd832e: add    rbp,r12
    0x2cd8331: test   bl,0x1
    0x2cd8334: je     2cd833f
    0x2cd8336: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd833a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd833f: mov    rdi,r14
    0x2cd8342: mov    esi,r15d
    0x2cd8345: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2cd834a: mov    rdi,rbp
    0x2cd834d: mov    esi,eax
    0x2cd834f: call   rbx
    0x2cd8351: mov    rdi,r14
    0x2cd8354: mov    esi,eax
    0x2cd8356: call   1f3c2c0 <void GameCore::Lua::Args::pushValue<GameCore::PolicyTypes>(lua_State*, GameCore::PolicyTypes)@plt>
    0x2cd835b: mov    eax,0x1
    0x2cd8360: pop    rbx
    0x2cd8361: pop    r12
    0x2cd8363: pop    r14
    0x2cd8365: pop    r15
    0x2cd8367: pop    rbp
    0x2cd8368: ret
    */
    xp2::unimplemented(0x2cd8300);
}

// XP2 pending 0x2cd8380
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(int)"> func, xp2::Specialization<"bool, int">) {
    /* XP2 assembly
    0x2cd8380: push   rbp
    0x2cd8381: push   r15
    0x2cd8383: push   r14
    0x2cd8385: push   r12
    0x2cd8387: push   rbx
    0x2cd8388: mov    r12,rdx
    0x2cd838b: mov    rbx,rsi
    0x2cd838e: mov    r14,rdi
    0x2cd8391: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd8396: mov    r15d,eax
    0x2cd8399: mov    esi,0x1
    0x2cd839e: mov    edx,0x1
    0x2cd83a3: mov    rdi,r14
    0x2cd83a6: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd83ab: mov    rbp,rax
    0x2cd83ae: add    rbp,r12
    0x2cd83b1: test   bl,0x1
    0x2cd83b4: je     2cd83bf
    0x2cd83b6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd83ba: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd83bf: mov    rdi,r14
    0x2cd83c2: mov    esi,r15d
    0x2cd83c5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2cd83ca: mov    rdi,rbp
    0x2cd83cd: mov    esi,eax
    0x2cd83cf: call   rbx
    0x2cd83d1: movzx  esi,al
    0x2cd83d4: mov    rdi,r14
    0x2cd83d7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd83dc: mov    eax,0x1
    0x2cd83e1: pop    rbx
    0x2cd83e2: pop    r12
    0x2cd83e4: pop    r14
    0x2cd83e6: pop    r15
    0x2cd83e8: pop    rbp
    0x2cd83e9: ret
    */
    xp2::unimplemented(0x2cd8380);
}

// XP2 pending 0x2cd83f0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::GovernmentTypes) const"> func, xp2::Specialization<"bool, GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x2cd83f0: push   rbp
    0x2cd83f1: push   r15
    0x2cd83f3: push   r14
    0x2cd83f5: push   r12
    0x2cd83f7: push   rbx
    0x2cd83f8: mov    r12,rdx
    0x2cd83fb: mov    rbx,rsi
    0x2cd83fe: mov    r14,rdi
    0x2cd8401: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd8406: mov    r15d,eax
    0x2cd8409: mov    esi,0x1
    0x2cd840e: mov    edx,0x1
    0x2cd8413: mov    rdi,r14
    0x2cd8416: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd841b: mov    rbp,rax
    0x2cd841e: add    rbp,r12
    0x2cd8421: test   bl,0x1
    0x2cd8424: je     2cd842f
    0x2cd8426: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd842a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd842f: mov    rdi,r14
    0x2cd8432: mov    esi,r15d
    0x2cd8435: call   1f04020 <GameCore::GovernmentTypes GameCore::Lua::Args::toValue<GameCore::GovernmentTypes>(lua_State*, int)@plt>
    0x2cd843a: mov    rdi,rbp
    0x2cd843d: mov    esi,eax
    0x2cd843f: call   rbx
    0x2cd8441: movzx  esi,al
    0x2cd8444: mov    rdi,r14
    0x2cd8447: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd844c: mov    eax,0x1
    0x2cd8451: pop    rbx
    0x2cd8452: pop    r12
    0x2cd8454: pop    r14
    0x2cd8456: pop    r15
    0x2cd8458: pop    rbp
    0x2cd8459: ret
    */
    xp2::unimplemented(0x2cd83f0);
}

// XP2 pending 0x2cd8460
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Culture::*)(GameCore::GovernmentTypes) const"> func, xp2::Specialization<"int, GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x2cd8460: push   rbp
    0x2cd8461: push   r15
    0x2cd8463: push   r14
    0x2cd8465: push   r12
    0x2cd8467: push   rbx
    0x2cd8468: mov    r12,rdx
    0x2cd846b: mov    rbx,rsi
    0x2cd846e: mov    r14,rdi
    0x2cd8471: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd8476: mov    r15d,eax
    0x2cd8479: mov    esi,0x1
    0x2cd847e: mov    edx,0x1
    0x2cd8483: mov    rdi,r14
    0x2cd8486: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd848b: mov    rbp,rax
    0x2cd848e: add    rbp,r12
    0x2cd8491: test   bl,0x1
    0x2cd8494: je     2cd849f
    0x2cd8496: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd849a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd849f: mov    rdi,r14
    0x2cd84a2: mov    esi,r15d
    0x2cd84a5: call   1f04020 <GameCore::GovernmentTypes GameCore::Lua::Args::toValue<GameCore::GovernmentTypes>(lua_State*, int)@plt>
    0x2cd84aa: mov    rdi,rbp
    0x2cd84ad: mov    esi,eax
    0x2cd84af: call   rbx
    0x2cd84b1: mov    rdi,r14
    0x2cd84b4: mov    esi,eax
    0x2cd84b6: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cd84bb: mov    eax,0x1
    0x2cd84c0: pop    rbx
    0x2cd84c1: pop    r12
    0x2cd84c3: pop    r14
    0x2cd84c5: pop    r15
    0x2cd84c7: pop    rbp
    0x2cd84c8: ret
    */
    xp2::unimplemented(0x2cd8460);
}

// XP2 pending 0x2cd84d0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(GameCore::CivicTypes, bool)"> func, xp2::Specialization<"GameCore::CivicTypes, bool">) {
    /* XP2 assembly
    0x2cd84d0: push   rbp
    0x2cd84d1: push   r15
    0x2cd84d3: push   r14
    0x2cd84d5: push   r12
    0x2cd84d7: push   rbx
    0x2cd84d8: mov    r12,rdx
    0x2cd84db: mov    r14,rsi
    0x2cd84de: mov    r15,rdi
    0x2cd84e1: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd84e6: mov    ebp,eax
    0x2cd84e8: mov    esi,0x1
    0x2cd84ed: mov    edx,0x1
    0x2cd84f2: mov    rdi,r15
    0x2cd84f5: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd84fa: mov    rbx,rax
    0x2cd84fd: add    rbx,r12
    0x2cd8500: test   r14b,0x1
    0x2cd8504: je     2cd850e
    0x2cd8506: mov    rax,QWORD PTR [rbx]
    0x2cd8509: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cd850e: mov    rdi,r15
    0x2cd8511: mov    esi,ebp
    0x2cd8513: call   1e805a0 <GameCore::CivicTypes GameCore::Lua::Args::toValue<GameCore::CivicTypes>(lua_State*, int)@plt>
    0x2cd8518: mov    r12d,eax
    0x2cd851b: add    ebp,0x1
    0x2cd851e: mov    rdi,r15
    0x2cd8521: mov    esi,ebp
    0x2cd8523: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cd8528: movzx  edx,al
    0x2cd852b: mov    rdi,rbx
    0x2cd852e: mov    esi,r12d
    0x2cd8531: call   r14
    0x2cd8534: xor    eax,eax
    0x2cd8536: pop    rbx
    0x2cd8537: pop    r12
    0x2cd8539: pop    r14
    0x2cd853b: pop    r15
    0x2cd853d: pop    rbp
    0x2cd853e: ret
    */
    xp2::unimplemented(0x2cd84d0);
}

// XP2 pending 0x2cd8540
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(GameCore::GovernmentTypes)"> func, xp2::Specialization<"GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x2cd8540: push   rbp
    0x2cd8541: push   r15
    0x2cd8543: push   r14
    0x2cd8545: push   r12
    0x2cd8547: push   rbx
    0x2cd8548: mov    r12,rdx
    0x2cd854b: mov    rbx,rsi
    0x2cd854e: mov    r14,rdi
    0x2cd8551: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd8556: mov    r15d,eax
    0x2cd8559: mov    esi,0x1
    0x2cd855e: mov    edx,0x1
    0x2cd8563: mov    rdi,r14
    0x2cd8566: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd856b: mov    rbp,rax
    0x2cd856e: add    rbp,r12
    0x2cd8571: test   bl,0x1
    0x2cd8574: je     2cd857f
    0x2cd8576: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd857a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd857f: mov    rdi,r14
    0x2cd8582: mov    esi,r15d
    0x2cd8585: call   1f04020 <GameCore::GovernmentTypes GameCore::Lua::Args::toValue<GameCore::GovernmentTypes>(lua_State*, int)@plt>
    0x2cd858a: mov    rdi,rbp
    0x2cd858d: mov    esi,eax
    0x2cd858f: call   rbx
    0x2cd8591: xor    eax,eax
    0x2cd8593: pop    rbx
    0x2cd8594: pop    r12
    0x2cd8596: pop    r14
    0x2cd8598: pop    r15
    0x2cd859a: pop    rbp
    0x2cd859b: ret
    */
    xp2::unimplemented(0x2cd8540);
}

// XP2 pending 0x2cd85a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(GameCore::PolicyTypes)"> func, xp2::Specialization<"GameCore::PolicyTypes">) {
    /* XP2 assembly
    0x2cd85a0: push   rbp
    0x2cd85a1: push   r15
    0x2cd85a3: push   r14
    0x2cd85a5: push   r12
    0x2cd85a7: push   rbx
    0x2cd85a8: mov    r12,rdx
    0x2cd85ab: mov    rbx,rsi
    0x2cd85ae: mov    r14,rdi
    0x2cd85b1: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd85b6: mov    r15d,eax
    0x2cd85b9: mov    esi,0x1
    0x2cd85be: mov    edx,0x1
    0x2cd85c3: mov    rdi,r14
    0x2cd85c6: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd85cb: mov    rbp,rax
    0x2cd85ce: add    rbp,r12
    0x2cd85d1: test   bl,0x1
    0x2cd85d4: je     2cd85df
    0x2cd85d6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd85da: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd85df: mov    rdi,r14
    0x2cd85e2: mov    esi,r15d
    0x2cd85e5: call   1f43970 <GameCore::PolicyTypes GameCore::Lua::Args::toValue<GameCore::PolicyTypes>(lua_State*, int)@plt>
    0x2cd85ea: mov    rdi,rbp
    0x2cd85ed: mov    esi,eax
    0x2cd85ef: call   rbx
    0x2cd85f1: xor    eax,eax
    0x2cd85f3: pop    rbx
    0x2cd85f4: pop    r12
    0x2cd85f6: pop    r14
    0x2cd85f8: pop    r15
    0x2cd85fa: pop    rbp
    0x2cd85fb: ret
    */
    xp2::unimplemented(0x2cd85a0);
}

// XP2 pending 0x2cd8600
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::CivicTypes (GameCore::Player::Culture::*)() const"> func, xp2::Specialization<"GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2cd8600: push   r15
    0x2cd8602: push   r14
    0x2cd8604: push   rbx
    0x2cd8605: mov    r15,rdx
    0x2cd8608: mov    rbx,rsi
    0x2cd860b: mov    r14,rdi
    0x2cd860e: mov    esi,0x1
    0x2cd8613: mov    edx,0x1
    0x2cd8618: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd861d: add    rax,r15
    0x2cd8620: test   bl,0x1
    0x2cd8623: je     2cd862d
    0x2cd8625: mov    rcx,QWORD PTR [rax]
    0x2cd8628: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd862d: mov    rdi,rax
    0x2cd8630: call   rbx
    0x2cd8632: mov    rdi,r14
    0x2cd8635: mov    esi,eax
    0x2cd8637: call   1eb2730 <void GameCore::Lua::Args::pushValue<GameCore::CivicTypes>(lua_State*, GameCore::CivicTypes)@plt>
    0x2cd863c: mov    eax,0x1
    0x2cd8641: pop    rbx
    0x2cd8642: pop    r14
    0x2cd8644: pop    r15
    0x2cd8646: ret
    */
    xp2::unimplemented(0x2cd8600);
}

// XP2 pending 0x2cd8650
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Culture::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2cd8650: push   r15
    0x2cd8652: push   r14
    0x2cd8654: push   rbx
    0x2cd8655: mov    r15,rdx
    0x2cd8658: mov    rbx,rsi
    0x2cd865b: mov    r14,rdi
    0x2cd865e: mov    esi,0x1
    0x2cd8663: mov    edx,0x1
    0x2cd8668: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd866d: add    rax,r15
    0x2cd8670: test   bl,0x1
    0x2cd8673: je     2cd867d
    0x2cd8675: mov    rcx,QWORD PTR [rax]
    0x2cd8678: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd867d: mov    rdi,rax
    0x2cd8680: call   rbx
    0x2cd8682: mov    rdi,r14
    0x2cd8685: mov    esi,eax
    0x2cd8687: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cd868c: mov    eax,0x1
    0x2cd8691: pop    rbx
    0x2cd8692: pop    r14
    0x2cd8694: pop    r15
    0x2cd8696: ret
    */
    xp2::unimplemented(0x2cd8650);
}

// XP2 pending 0x2cd86a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::GovernmentTypes)"> func, xp2::Specialization<"bool, GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x2cd86a0: push   rbp
    0x2cd86a1: push   r15
    0x2cd86a3: push   r14
    0x2cd86a5: push   r12
    0x2cd86a7: push   rbx
    0x2cd86a8: mov    r12,rdx
    0x2cd86ab: mov    rbx,rsi
    0x2cd86ae: mov    r14,rdi
    0x2cd86b1: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd86b6: mov    r15d,eax
    0x2cd86b9: mov    esi,0x1
    0x2cd86be: mov    edx,0x1
    0x2cd86c3: mov    rdi,r14
    0x2cd86c6: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd86cb: mov    rbp,rax
    0x2cd86ce: add    rbp,r12
    0x2cd86d1: test   bl,0x1
    0x2cd86d4: je     2cd86df
    0x2cd86d6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd86da: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd86df: mov    rdi,r14
    0x2cd86e2: mov    esi,r15d
    0x2cd86e5: call   1f04020 <GameCore::GovernmentTypes GameCore::Lua::Args::toValue<GameCore::GovernmentTypes>(lua_State*, int)@plt>
    0x2cd86ea: mov    rdi,rbp
    0x2cd86ed: mov    esi,eax
    0x2cd86ef: call   rbx
    0x2cd86f1: movzx  esi,al
    0x2cd86f4: mov    rdi,r14
    0x2cd86f7: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd86fc: mov    eax,0x1
    0x2cd8701: pop    rbx
    0x2cd8702: pop    r12
    0x2cd8704: pop    r14
    0x2cd8706: pop    r15
    0x2cd8708: pop    rbp
    0x2cd8709: ret
    */
    xp2::unimplemented(0x2cd86a0);
}

// XP2 pending 0x2cd8710
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2cd8710: push   r15
    0x2cd8712: push   r14
    0x2cd8714: push   rbx
    0x2cd8715: mov    r15,rdx
    0x2cd8718: mov    rbx,rsi
    0x2cd871b: mov    r14,rdi
    0x2cd871e: mov    esi,0x1
    0x2cd8723: mov    edx,0x1
    0x2cd8728: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd872d: add    rax,r15
    0x2cd8730: test   bl,0x1
    0x2cd8733: je     2cd873d
    0x2cd8735: mov    rcx,QWORD PTR [rax]
    0x2cd8738: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd873d: mov    rdi,rax
    0x2cd8740: call   rbx
    0x2cd8742: movzx  esi,al
    0x2cd8745: mov    rdi,r14
    0x2cd8748: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd874d: mov    eax,0x1
    0x2cd8752: pop    rbx
    0x2cd8753: pop    r14
    0x2cd8755: pop    r15
    0x2cd8757: ret
    */
    xp2::unimplemented(0x2cd8710);
}

// XP2 pending 0x2cd8760
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(bool)"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2cd8760: push   rbp
    0x2cd8761: push   r15
    0x2cd8763: push   r14
    0x2cd8765: push   r12
    0x2cd8767: push   rbx
    0x2cd8768: mov    r12,rdx
    0x2cd876b: mov    rbx,rsi
    0x2cd876e: mov    r14,rdi
    0x2cd8771: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd8776: mov    r15d,eax
    0x2cd8779: mov    esi,0x1
    0x2cd877e: mov    edx,0x1
    0x2cd8783: mov    rdi,r14
    0x2cd8786: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd878b: mov    rbp,rax
    0x2cd878e: add    rbp,r12
    0x2cd8791: test   bl,0x1
    0x2cd8794: je     2cd879f
    0x2cd8796: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd879a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd879f: mov    rdi,r14
    0x2cd87a2: mov    esi,r15d
    0x2cd87a5: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cd87aa: movzx  esi,al
    0x2cd87ad: mov    rdi,rbp
    0x2cd87b0: call   rbx
    0x2cd87b2: xor    eax,eax
    0x2cd87b4: pop    rbx
    0x2cd87b5: pop    r12
    0x2cd87b7: pop    r14
    0x2cd87b9: pop    r15
    0x2cd87bb: pop    rbp
    0x2cd87bc: ret
    */
    xp2::unimplemented(0x2cd8760);
}

// XP2 pending 0x2cd87c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cd87c0: push   rbp
    0x2cd87c1: push   r15
    0x2cd87c3: push   r14
    0x2cd87c5: push   r12
    0x2cd87c7: push   rbx
    0x2cd87c8: mov    r12,rdx
    0x2cd87cb: mov    rbx,rsi
    0x2cd87ce: mov    r14,rdi
    0x2cd87d1: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2cd87d6: mov    r15d,eax
    0x2cd87d9: mov    esi,0x1
    0x2cd87de: mov    edx,0x1
    0x2cd87e3: mov    rdi,r14
    0x2cd87e6: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd87eb: mov    rbp,rax
    0x2cd87ee: add    rbp,r12
    0x2cd87f1: test   bl,0x1
    0x2cd87f4: je     2cd87ff
    0x2cd87f6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd87fa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd87ff: mov    rdi,r14
    0x2cd8802: mov    esi,r15d
    0x2cd8805: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cd880a: mov    rdi,rbp
    0x2cd880d: mov    esi,eax
    0x2cd880f: call   rbx
    0x2cd8811: movzx  esi,al
    0x2cd8814: mov    rdi,r14
    0x2cd8817: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd881c: mov    eax,0x1
    0x2cd8821: pop    rbx
    0x2cd8822: pop    r12
    0x2cd8824: pop    r14
    0x2cd8826: pop    r15
    0x2cd8828: pop    rbp
    0x2cd8829: ret
    */
    xp2::unimplemented(0x2cd87c0);
}

// XP2 pending 0x2cd8830
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)()"> func) {
    /* XP2 assembly
    0x2cd8830: push   r14
    0x2cd8832: push   rbx
    0x2cd8833: push   rax
    0x2cd8834: mov    r14,rdx
    0x2cd8837: mov    rbx,rsi
    0x2cd883a: mov    esi,0x1
    0x2cd883f: mov    edx,0x1
    0x2cd8844: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd8849: add    rax,r14
    0x2cd884c: test   bl,0x1
    0x2cd884f: je     2cd8859
    0x2cd8851: mov    rcx,QWORD PTR [rax]
    0x2cd8854: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd8859: mov    rdi,rax
    0x2cd885c: call   rbx
    0x2cd885e: xor    eax,eax
    0x2cd8860: add    rsp,0x8
    0x2cd8864: pop    rbx
    0x2cd8865: pop    r14
    0x2cd8867: ret
    */
    xp2::unimplemented(0x2cd8830);
}

// XP2 pending 0x2ceabb0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Culture::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2ceabb0: push   rbp
    0x2ceabb1: push   r15
    0x2ceabb3: push   r14
    0x2ceabb5: push   r12
    0x2ceabb7: push   rbx
    0x2ceabb8: mov    r12,rdx
    0x2ceabbb: mov    rbx,rsi
    0x2ceabbe: mov    r14,rdi
    0x2ceabc1: call   1f6b340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetStartingArgIndex()@plt>
    0x2ceabc6: mov    r15d,eax
    0x2ceabc9: mov    esi,0x1
    0x2ceabce: mov    edx,0x1
    0x2ceabd3: mov    rdi,r14
    0x2ceabd6: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceabdb: mov    rbp,rax
    0x2ceabde: add    rbp,r12
    0x2ceabe1: test   bl,0x1
    0x2ceabe4: je     2ceabef
    0x2ceabe6: mov    rax,QWORD PTR [rbp+0x0]
    0x2ceabea: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ceabef: mov    rdi,r14
    0x2ceabf2: mov    esi,r15d
    0x2ceabf5: call   1f1baa0 <GameCore::BuildingTypes GameCore::Lua::Args::toValue<GameCore::BuildingTypes>(lua_State*, int)@plt>
    0x2ceabfa: mov    rdi,rbp
    0x2ceabfd: mov    esi,eax
    0x2ceabff: call   rbx
    0x2ceac01: mov    rdi,r14
    0x2ceac04: mov    esi,eax
    0x2ceac06: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ceac0b: mov    eax,0x1
    0x2ceac10: pop    rbx
    0x2ceac11: pop    r12
    0x2ceac13: pop    r14
    0x2ceac15: pop    r15
    0x2ceac17: pop    rbp
    0x2ceac18: ret
    */
    xp2::unimplemented(0x2ceabb0);
}

// XP2 pending 0x2cd9210
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cd9210: push   rbp
    0x2cd9211: push   r15
    0x2cd9213: push   r14
    0x2cd9215: push   r12
    0x2cd9217: push   rbx
    0x2cd9218: mov    r12,rdx
    0x2cd921b: mov    rbx,rsi
    0x2cd921e: mov    r14,rdi
    0x2cd9221: call   1e889f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x2cd9226: mov    r15d,eax
    0x2cd9229: mov    esi,0x1
    0x2cd922e: mov    edx,0x1
    0x2cd9233: mov    rdi,r14
    0x2cd9236: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd923b: mov    rbp,rax
    0x2cd923e: add    rbp,r12
    0x2cd9241: test   bl,0x1
    0x2cd9244: je     2cd924f
    0x2cd9246: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd924a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd924f: mov    rdi,r14
    0x2cd9252: mov    esi,r15d
    0x2cd9255: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cd925a: mov    rdi,rbp
    0x2cd925d: mov    esi,eax
    0x2cd925f: call   rbx
    0x2cd9261: movzx  esi,al
    0x2cd9264: mov    rdi,r14
    0x2cd9267: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd926c: mov    eax,0x1
    0x2cd9271: pop    rbx
    0x2cd9272: pop    r12
    0x2cd9274: pop    r14
    0x2cd9276: pop    r15
    0x2cd9278: pop    rbp
    0x2cd9279: ret
    */
    xp2::unimplemented(0x2cd9210);
}

// XP2 pending 0x2cd9290
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Diplomacy::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2cd9290: push   r15
    0x2cd9292: push   r14
    0x2cd9294: push   rbx
    0x2cd9295: mov    r15,rdx
    0x2cd9298: mov    rbx,rsi
    0x2cd929b: mov    r14,rdi
    0x2cd929e: mov    esi,0x1
    0x2cd92a3: mov    edx,0x1
    0x2cd92a8: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd92ad: add    rax,r15
    0x2cd92b0: test   bl,0x1
    0x2cd92b3: je     2cd92bd
    0x2cd92b5: mov    rcx,QWORD PTR [rax]
    0x2cd92b8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd92bd: mov    rdi,rax
    0x2cd92c0: call   rbx
    0x2cd92c2: movzx  esi,al
    0x2cd92c5: mov    rdi,r14
    0x2cd92c8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd92cd: mov    eax,0x1
    0x2cd92d2: pop    rbx
    0x2cd92d3: pop    r14
    0x2cd92d5: pop    r15
    0x2cd92d7: ret
    */
    xp2::unimplemented(0x2cd9290);
}

// XP2 pending 0x2cd92e0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool">) {
    /* XP2 assembly
    0x2cd92e0: push   rbp
    0x2cd92e1: push   r15
    0x2cd92e3: push   r14
    0x2cd92e5: push   r13
    0x2cd92e7: push   r12
    0x2cd92e9: push   rbx
    0x2cd92ea: push   rax
    0x2cd92eb: mov    rbp,rdx
    0x2cd92ee: mov    r14,rsi
    0x2cd92f1: mov    r15,rdi
    0x2cd92f4: call   1e889f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x2cd92f9: mov    ebx,eax
    0x2cd92fb: mov    esi,0x1
    0x2cd9300: mov    edx,0x1
    0x2cd9305: mov    rdi,r15
    0x2cd9308: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd930d: mov    r12,rax
    0x2cd9310: add    r12,rbp
    0x2cd9313: test   r14b,0x1
    0x2cd9317: je     2cd9322
    0x2cd9319: mov    rax,QWORD PTR [r12]
    0x2cd931d: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cd9322: mov    rdi,r15
    0x2cd9325: mov    esi,ebx
    0x2cd9327: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cd932c: mov    DWORD PTR [rsp+0x4],eax
    0x2cd9330: lea    esi,[rbx+0x1]
    0x2cd9333: mov    rdi,r15
    0x2cd9336: call   1e622f0 <GameCore::WarTypes GameCore::Lua::Args::toValue<GameCore::WarTypes>(lua_State*, int)@plt>
    0x2cd933b: mov    DWORD PTR [rsp],eax
    0x2cd933e: lea    esi,[rbx+0x2]
    0x2cd9341: mov    rdi,r15
    0x2cd9344: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cd9349: mov    r13d,eax
    0x2cd934c: lea    esi,[rbx+0x3]
    0x2cd934f: mov    rdi,r15
    0x2cd9352: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cd9357: mov    ebp,eax
    0x2cd9359: add    ebx,0x4
    0x2cd935c: mov    rdi,r15
    0x2cd935f: mov    esi,ebx
    0x2cd9361: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cd9366: movzx  ecx,r13b
    0x2cd936a: movzx  r8d,bpl
    0x2cd936e: movzx  r9d,al
    0x2cd9372: mov    rdi,r12
    0x2cd9375: mov    esi,DWORD PTR [rsp+0x4]
    0x2cd9379: mov    edx,DWORD PTR [rsp]
    0x2cd937c: call   r14
    0x2cd937f: xor    eax,eax
    0x2cd9381: add    rsp,0x8
    0x2cd9385: pop    rbx
    0x2cd9386: pop    r12
    0x2cd9388: pop    r13
    0x2cd938a: pop    r14
    0x2cd938c: pop    r15
    0x2cd938e: pop    rbp
    0x2cd938f: ret
    */
    xp2::unimplemented(0x2cd92e0);
}

// XP2 pending 0x2cd93a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, bool)"> func, xp2::Specialization<"GameCore::PlayerTypes, bool">) {
    /* XP2 assembly
    0x2cd93a0: push   rbp
    0x2cd93a1: push   r15
    0x2cd93a3: push   r14
    0x2cd93a5: push   r12
    0x2cd93a7: push   rbx
    0x2cd93a8: mov    r12,rdx
    0x2cd93ab: mov    r14,rsi
    0x2cd93ae: mov    r15,rdi
    0x2cd93b1: call   1e889f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x2cd93b6: mov    ebp,eax
    0x2cd93b8: mov    esi,0x1
    0x2cd93bd: mov    edx,0x1
    0x2cd93c2: mov    rdi,r15
    0x2cd93c5: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd93ca: mov    rbx,rax
    0x2cd93cd: add    rbx,r12
    0x2cd93d0: test   r14b,0x1
    0x2cd93d4: je     2cd93de
    0x2cd93d6: mov    rax,QWORD PTR [rbx]
    0x2cd93d9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cd93de: mov    rdi,r15
    0x2cd93e1: mov    esi,ebp
    0x2cd93e3: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cd93e8: mov    r12d,eax
    0x2cd93eb: add    ebp,0x1
    0x2cd93ee: mov    rdi,r15
    0x2cd93f1: mov    esi,ebp
    0x2cd93f3: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cd93f8: movzx  edx,al
    0x2cd93fb: mov    rdi,rbx
    0x2cd93fe: mov    esi,r12d
    0x2cd9401: call   r14
    0x2cd9404: xor    eax,eax
    0x2cd9406: pop    rbx
    0x2cd9407: pop    r12
    0x2cd9409: pop    r14
    0x2cd940b: pop    r15
    0x2cd940d: pop    rbp
    0x2cd940e: ret
    */
    xp2::unimplemented(0x2cd93a0);
}

// XP2 pending 0x2cd9410
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cd9410: push   rbp
    0x2cd9411: push   r15
    0x2cd9413: push   r14
    0x2cd9415: push   r12
    0x2cd9417: push   rbx
    0x2cd9418: mov    r12,rdx
    0x2cd941b: mov    rbx,rsi
    0x2cd941e: mov    r14,rdi
    0x2cd9421: call   1e889f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x2cd9426: mov    r15d,eax
    0x2cd9429: mov    esi,0x1
    0x2cd942e: mov    edx,0x1
    0x2cd9433: mov    rdi,r14
    0x2cd9436: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd943b: mov    rbp,rax
    0x2cd943e: add    rbp,r12
    0x2cd9441: test   bl,0x1
    0x2cd9444: je     2cd944f
    0x2cd9446: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd944a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd944f: mov    rdi,r14
    0x2cd9452: mov    esi,r15d
    0x2cd9455: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cd945a: mov    rdi,rbp
    0x2cd945d: mov    esi,eax
    0x2cd945f: call   rbx
    0x2cd9461: mov    rdi,r14
    0x2cd9464: mov    esi,eax
    0x2cd9466: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cd946b: mov    eax,0x1
    0x2cd9470: pop    rbx
    0x2cd9471: pop    r12
    0x2cd9473: pop    r14
    0x2cd9475: pop    r15
    0x2cd9477: pop    rbp
    0x2cd9478: ret
    */
    xp2::unimplemented(0x2cd9410);
}

// XP2 pending 0x2cd9480
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::AllianceTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::AllianceTypes">) {
    /* XP2 assembly
    0x2cd9480: push   rbp
    0x2cd9481: push   r15
    0x2cd9483: push   r14
    0x2cd9485: push   r12
    0x2cd9487: push   rbx
    0x2cd9488: mov    r12,rdx
    0x2cd948b: mov    r14,rsi
    0x2cd948e: mov    r15,rdi
    0x2cd9491: call   1e889f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x2cd9496: mov    ebp,eax
    0x2cd9498: mov    esi,0x1
    0x2cd949d: mov    edx,0x1
    0x2cd94a2: mov    rdi,r15
    0x2cd94a5: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd94aa: mov    rbx,rax
    0x2cd94ad: add    rbx,r12
    0x2cd94b0: test   r14b,0x1
    0x2cd94b4: je     2cd94be
    0x2cd94b6: mov    rax,QWORD PTR [rbx]
    0x2cd94b9: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cd94be: mov    rdi,r15
    0x2cd94c1: mov    esi,ebp
    0x2cd94c3: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cd94c8: mov    r12d,eax
    0x2cd94cb: add    ebp,0x1
    0x2cd94ce: mov    rdi,r15
    0x2cd94d1: mov    esi,ebp
    0x2cd94d3: call   1fa3de0 <GameCore::AllianceTypes GameCore::Lua::Args::toValue<GameCore::AllianceTypes>(lua_State*, int)@plt>
    0x2cd94d8: mov    rdi,rbx
    0x2cd94db: mov    esi,r12d
    0x2cd94de: mov    edx,eax
    0x2cd94e0: call   r14
    0x2cd94e3: xor    eax,eax
    0x2cd94e5: pop    rbx
    0x2cd94e6: pop    r12
    0x2cd94e8: pop    r14
    0x2cd94ea: pop    r15
    0x2cd94ec: pop    rbp
    0x2cd94ed: ret
    */
    xp2::unimplemented(0x2cd9480);
}

// XP2 pending 0x2cd9500
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cd9500: push   rbp
    0x2cd9501: push   r15
    0x2cd9503: push   r14
    0x2cd9505: push   r12
    0x2cd9507: push   rbx
    0x2cd9508: mov    r12,rdx
    0x2cd950b: mov    rbx,rsi
    0x2cd950e: mov    r14,rdi
    0x2cd9511: call   1e889f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x2cd9516: mov    r15d,eax
    0x2cd9519: mov    esi,0x1
    0x2cd951e: mov    edx,0x1
    0x2cd9523: mov    rdi,r14
    0x2cd9526: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd952b: mov    rbp,rax
    0x2cd952e: add    rbp,r12
    0x2cd9531: test   bl,0x1
    0x2cd9534: je     2cd953f
    0x2cd9536: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd953a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd953f: mov    rdi,r14
    0x2cd9542: mov    esi,r15d
    0x2cd9545: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cd954a: mov    rdi,rbp
    0x2cd954d: mov    esi,eax
    0x2cd954f: call   rbx
    0x2cd9551: xor    eax,eax
    0x2cd9553: pop    rbx
    0x2cd9554: pop    r12
    0x2cd9556: pop    r14
    0x2cd9558: pop    r15
    0x2cd955a: pop    rbp
    0x2cd955b: ret
    */
    xp2::unimplemented(0x2cd9500);
}

// XP2 pending 0x2cd9560
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::DiplomaticVisibilityTypes (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cd9560: push   rbp
    0x2cd9561: push   r15
    0x2cd9563: push   r14
    0x2cd9565: push   r12
    0x2cd9567: push   rbx
    0x2cd9568: mov    r12,rdx
    0x2cd956b: mov    rbx,rsi
    0x2cd956e: mov    r14,rdi
    0x2cd9571: call   1e889f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x2cd9576: mov    r15d,eax
    0x2cd9579: mov    esi,0x1
    0x2cd957e: mov    edx,0x1
    0x2cd9583: mov    rdi,r14
    0x2cd9586: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd958b: mov    rbp,rax
    0x2cd958e: add    rbp,r12
    0x2cd9591: test   bl,0x1
    0x2cd9594: je     2cd959f
    0x2cd9596: mov    rax,QWORD PTR [rbp+0x0]
    0x2cd959a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cd959f: mov    rdi,r14
    0x2cd95a2: mov    esi,r15d
    0x2cd95a5: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cd95aa: mov    rdi,rbp
    0x2cd95ad: mov    esi,eax
    0x2cd95af: call   rbx
    0x2cd95b1: mov    rdi,r14
    0x2cd95b4: mov    esi,eax
    0x2cd95b6: call   1f57c40 <void GameCore::Lua::Args::pushValue<GameCore::DiplomaticVisibilityTypes>(lua_State*, GameCore::DiplomaticVisibilityTypes)@plt>
    0x2cd95bb: mov    eax,0x1
    0x2cd95c0: pop    rbx
    0x2cd95c1: pop    r12
    0x2cd95c3: pop    r14
    0x2cd95c5: pop    r15
    0x2cd95c7: pop    rbp
    0x2cd95c8: ret
    */
    xp2::unimplemented(0x2cd9560);
}

// XP2 pending 0x2cd95d0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes">) {
    /* XP2 assembly
    0x2cd95d0: push   rbp
    0x2cd95d1: push   r15
    0x2cd95d3: push   r14
    0x2cd95d5: push   r12
    0x2cd95d7: push   rbx
    0x2cd95d8: mov    r12,rdx
    0x2cd95db: mov    r14,rsi
    0x2cd95de: mov    r15,rdi
    0x2cd95e1: call   1e889f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x2cd95e6: mov    ebp,eax
    0x2cd95e8: mov    esi,0x1
    0x2cd95ed: mov    edx,0x1
    0x2cd95f2: mov    rdi,r15
    0x2cd95f5: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd95fa: mov    rbx,rax
    0x2cd95fd: add    rbx,r12
    0x2cd9600: test   r14b,0x1
    0x2cd9604: je     2cd960e
    0x2cd9606: mov    rax,QWORD PTR [rbx]
    0x2cd9609: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cd960e: mov    rdi,r15
    0x2cd9611: mov    esi,ebp
    0x2cd9613: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cd9618: mov    r12d,eax
    0x2cd961b: add    ebp,0x1
    0x2cd961e: mov    rdi,r15
    0x2cd9621: mov    esi,ebp
    0x2cd9623: call   1f30a50 <GameCore::DiplomaticVisibilityTypes GameCore::Lua::Args::toValue<GameCore::DiplomaticVisibilityTypes>(lua_State*, int)@plt>
    0x2cd9628: mov    rdi,rbx
    0x2cd962b: mov    esi,r12d
    0x2cd962e: mov    edx,eax
    0x2cd9630: call   r14
    0x2cd9633: xor    eax,eax
    0x2cd9635: pop    rbx
    0x2cd9636: pop    r12
    0x2cd9638: pop    r14
    0x2cd963a: pop    r15
    0x2cd963c: pop    rbp
    0x2cd963d: ret
    */
    xp2::unimplemented(0x2cd95d0);
}

// XP2 pending 0x2cd9650
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources">) {
    /* XP2 assembly
    0x2cd9650: push   rbp
    0x2cd9651: push   r15
    0x2cd9653: push   r14
    0x2cd9655: push   r12
    0x2cd9657: push   rbx
    0x2cd9658: mov    r12,rdx
    0x2cd965b: mov    r14,rsi
    0x2cd965e: mov    r15,rdi
    0x2cd9661: call   1e889f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x2cd9666: mov    ebp,eax
    0x2cd9668: mov    esi,0x1
    0x2cd966d: mov    edx,0x1
    0x2cd9672: mov    rdi,r15
    0x2cd9675: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd967a: mov    rbx,rax
    0x2cd967d: add    rbx,r12
    0x2cd9680: test   r14b,0x1
    0x2cd9684: je     2cd968e
    0x2cd9686: mov    rax,QWORD PTR [rbx]
    0x2cd9689: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cd968e: mov    rdi,r15
    0x2cd9691: mov    esi,ebp
    0x2cd9693: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cd9698: mov    r12d,eax
    0x2cd969b: add    ebp,0x1
    0x2cd969e: mov    rdi,r15
    0x2cd96a1: mov    esi,ebp
    0x2cd96a3: call   1e96fc0 <GameCore::DiplomaticVisibilitySources GameCore::Lua::Args::toValue<GameCore::DiplomaticVisibilitySources>(lua_State*, int)@plt>
    0x2cd96a8: mov    rdi,rbx
    0x2cd96ab: mov    esi,r12d
    0x2cd96ae: mov    edx,eax
    0x2cd96b0: call   r14
    0x2cd96b3: movzx  esi,al
    0x2cd96b6: mov    rdi,r15
    0x2cd96b9: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cd96be: mov    eax,0x1
    0x2cd96c3: pop    rbx
    0x2cd96c4: pop    r12
    0x2cd96c6: pop    r14
    0x2cd96c8: pop    r15
    0x2cd96ca: pop    rbp
    0x2cd96cb: ret
    */
    xp2::unimplemented(0x2cd9650);
}

// XP2 pending 0x2cd96d0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)()"> func) {
    /* XP2 assembly
    0x2cd96d0: push   r14
    0x2cd96d2: push   rbx
    0x2cd96d3: push   rax
    0x2cd96d4: mov    r14,rdx
    0x2cd96d7: mov    rbx,rsi
    0x2cd96da: mov    esi,0x1
    0x2cd96df: mov    edx,0x1
    0x2cd96e4: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd96e9: add    rax,r14
    0x2cd96ec: test   bl,0x1
    0x2cd96ef: je     2cd96f9
    0x2cd96f1: mov    rcx,QWORD PTR [rax]
    0x2cd96f4: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd96f9: mov    rdi,rax
    0x2cd96fc: call   rbx
    0x2cd96fe: xor    eax,eax
    0x2cd9700: add    rsp,0x8
    0x2cd9704: pop    rbx
    0x2cd9705: pop    r14
    0x2cd9707: ret
    */
    xp2::unimplemented(0x2cd96d0);
}

// XP2 pending 0x2cd9710
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, unsigned int, bool)"> func, xp2::Specialization<"GameCore::PlayerTypes, unsigned int, bool">) {
    /* XP2 assembly
    0x2cd9710: push   rbp
    0x2cd9711: push   r15
    0x2cd9713: push   r14
    0x2cd9715: push   r13
    0x2cd9717: push   r12
    0x2cd9719: push   rbx
    0x2cd971a: push   rax
    0x2cd971b: mov    r13,rdx
    0x2cd971e: mov    r14,rsi
    0x2cd9721: mov    r15,rdi
    0x2cd9724: call   1e889f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetStartingArgIndex()@plt>
    0x2cd9729: mov    ebx,eax
    0x2cd972b: mov    esi,0x1
    0x2cd9730: mov    edx,0x1
    0x2cd9735: mov    rdi,r15
    0x2cd9738: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd973d: mov    r12,rax
    0x2cd9740: add    r12,r13
    0x2cd9743: test   r14b,0x1
    0x2cd9747: je     2cd9752
    0x2cd9749: mov    rax,QWORD PTR [r12]
    0x2cd974d: mov    r14,QWORD PTR [rax+r14*1-0x1]
    0x2cd9752: mov    rdi,r15
    0x2cd9755: mov    esi,ebx
    0x2cd9757: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cd975c: mov    r13d,eax
    0x2cd975f: lea    esi,[rbx+0x1]
    0x2cd9762: mov    rdi,r15
    0x2cd9765: call   1f4fbf0 <unsigned int GameCore::Lua::Args::toValue<unsigned int>(lua_State*, int)@plt>
    0x2cd976a: mov    ebp,eax
    0x2cd976c: add    ebx,0x2
    0x2cd976f: mov    rdi,r15
    0x2cd9772: mov    esi,ebx
    0x2cd9774: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cd9779: movzx  ecx,al
    0x2cd977c: mov    rdi,r12
    0x2cd977f: mov    esi,r13d
    0x2cd9782: mov    edx,ebp
    0x2cd9784: call   r14
    0x2cd9787: xor    eax,eax
    0x2cd9789: add    rsp,0x8
    0x2cd978d: pop    rbx
    0x2cd978e: pop    r12
    0x2cd9790: pop    r13
    0x2cd9792: pop    r14
    0x2cd9794: pop    r15
    0x2cd9796: pop    rbp
    0x2cd9797: ret
    */
    xp2::unimplemented(0x2cd9710);
}

// XP2 pending 0x2ceb9a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Diplomacy::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2ceb9a0: push   r15
    0x2ceb9a2: push   r14
    0x2ceb9a4: push   rbx
    0x2ceb9a5: mov    r15,rdx
    0x2ceb9a8: mov    rbx,rsi
    0x2ceb9ab: mov    r14,rdi
    0x2ceb9ae: mov    esi,0x1
    0x2ceb9b3: mov    edx,0x1
    0x2ceb9b8: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceb9bd: add    rax,r15
    0x2ceb9c0: test   bl,0x1
    0x2ceb9c3: je     2ceb9cd
    0x2ceb9c5: mov    rcx,QWORD PTR [rax]
    0x2ceb9c8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ceb9cd: mov    rdi,rax
    0x2ceb9d0: call   rbx
    0x2ceb9d2: mov    rdi,r14
    0x2ceb9d5: mov    esi,eax
    0x2ceb9d7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ceb9dc: mov    eax,0x1
    0x2ceb9e1: pop    rbx
    0x2ceb9e2: pop    r14
    0x2ceb9e4: pop    r15
    0x2ceb9e6: ret
    */
    xp2::unimplemented(0x2ceb9a0);
}

// XP2 pending 0x2cd9d40
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerEras, GameCore::Player::Eras">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::EraTypes (GameCore::Player::Eras::*)() const"> func, xp2::Specialization<"GameCore::EraTypes">) {
    /* XP2 assembly
    0x2cd9d40: push   r15
    0x2cd9d42: push   r14
    0x2cd9d44: push   rbx
    0x2cd9d45: mov    r15,rdx
    0x2cd9d48: mov    rbx,rsi
    0x2cd9d4b: mov    r14,rdi
    0x2cd9d4e: mov    esi,0x1
    0x2cd9d53: mov    edx,0x1
    0x2cd9d58: call   1e4f3d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd9d5d: add    rax,r15
    0x2cd9d60: test   bl,0x1
    0x2cd9d63: je     2cd9d6d
    0x2cd9d65: mov    rcx,QWORD PTR [rax]
    0x2cd9d68: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd9d6d: mov    rdi,rax
    0x2cd9d70: call   rbx
    0x2cd9d72: mov    rdi,r14
    0x2cd9d75: mov    esi,eax
    0x2cd9d77: call   1f54df0 <void GameCore::Lua::Args::pushValue<GameCore::EraTypes>(lua_State*, GameCore::EraTypes)@plt>
    0x2cd9d7c: mov    eax,0x1
    0x2cd9d81: pop    rbx
    0x2cd9d82: pop    r14
    0x2cd9d84: pop    r15
    0x2cd9d86: ret
    */
    xp2::unimplemented(0x2cd9d40);
}

// XP2 pending 0x2cd9f20
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"int (GameCore::Player::Governors::*)() const"> func, xp2::Specialization<"const int">) {
    /* XP2 assembly
    0x2cd9f20: push   r15
    0x2cd9f22: push   r14
    0x2cd9f24: push   rbx
    0x2cd9f25: mov    r15,rdx
    0x2cd9f28: mov    rbx,rsi
    0x2cd9f2b: mov    r14,rdi
    0x2cd9f2e: mov    esi,0x1
    0x2cd9f33: mov    edx,0x1
    0x2cd9f38: call   1e69e60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd9f3d: add    rax,r15
    0x2cd9f40: test   bl,0x1
    0x2cd9f43: je     2cd9f4d
    0x2cd9f45: mov    rcx,QWORD PTR [rax]
    0x2cd9f48: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cd9f4d: mov    rdi,rax
    0x2cd9f50: call   rbx
    0x2cd9f52: mov    rdi,r14
    0x2cd9f55: mov    esi,eax
    0x2cd9f57: call   1ea7470 <void GameCore::Lua::Args::pushValue<int const>(lua_State*, int const)@plt>
    0x2cd9f5c: mov    eax,0x1
    0x2cd9f61: pop    rbx
    0x2cd9f62: pop    r14
    0x2cd9f64: pop    r15
    0x2cd9f66: ret
    */
    xp2::unimplemented(0x2cd9f20);
}

// XP2 pending 0x2cda060
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Governors::*)(int)"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2cda060: push   rbp
    0x2cda061: push   r15
    0x2cda063: push   r14
    0x2cda065: push   r12
    0x2cda067: push   rbx
    0x2cda068: mov    r12,rdx
    0x2cda06b: mov    rbx,rsi
    0x2cda06e: mov    r14,rdi
    0x2cda071: call   1f654c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::GetStartingArgIndex()@plt>
    0x2cda076: mov    r15d,eax
    0x2cda079: mov    esi,0x1
    0x2cda07e: mov    edx,0x1
    0x2cda083: mov    rdi,r14
    0x2cda086: call   1e69e60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::GetInstance(lua_State*, int, bool)@plt>
    0x2cda08b: mov    rbp,rax
    0x2cda08e: add    rbp,r12
    0x2cda091: test   bl,0x1
    0x2cda094: je     2cda09f
    0x2cda096: mov    rax,QWORD PTR [rbp+0x0]
    0x2cda09a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cda09f: mov    rdi,r14
    0x2cda0a2: mov    esi,r15d
    0x2cda0a5: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2cda0aa: mov    rdi,rbp
    0x2cda0ad: mov    esi,eax
    0x2cda0af: call   rbx
    0x2cda0b1: xor    eax,eax
    0x2cda0b3: pop    rbx
    0x2cda0b4: pop    r12
    0x2cda0b6: pop    r14
    0x2cda0b8: pop    r15
    0x2cda0ba: pop    rbp
    0x2cda0bb: ret
    */
    xp2::unimplemented(0x2cda060);
}

// XP2 pending 0x2cda3a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::GreatPersonClassTypes">) {
    /* XP2 assembly
    0x2cda3a0: push   rbp
    0x2cda3a1: push   r15
    0x2cda3a3: push   r14
    0x2cda3a5: push   r12
    0x2cda3a7: push   rbx
    0x2cda3a8: sub    rsp,0x10
    0x2cda3ac: mov    r12,rdx
    0x2cda3af: mov    rbx,rsi
    0x2cda3b2: mov    r14,rdi
    0x2cda3b5: call   1edd6c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::GetStartingArgIndex()@plt>
    0x2cda3ba: mov    r15d,eax
    0x2cda3bd: mov    esi,0x1
    0x2cda3c2: mov    edx,0x1
    0x2cda3c7: mov    rdi,r14
    0x2cda3ca: call   1ec7700 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::GetInstance(lua_State*, int, bool)@plt>
    0x2cda3cf: mov    rbp,rax
    0x2cda3d2: add    rbp,r12
    0x2cda3d5: test   bl,0x1
    0x2cda3d8: je     2cda3e3
    0x2cda3da: mov    rax,QWORD PTR [rbp+0x0]
    0x2cda3de: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cda3e3: mov    rdi,r14
    0x2cda3e6: mov    esi,r15d
    0x2cda3e9: call   1e3d5e0 <GameCore::GreatPersonClassTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonClassTypes>(lua_State*, int)@plt>
    0x2cda3ee: lea    r15,[rsp+0x8]
    0x2cda3f3: mov    rdi,r15
    0x2cda3f6: mov    rsi,rbp
    0x2cda3f9: mov    edx,eax
    0x2cda3fb: call   rbx
    0x2cda3fd: mov    rdi,r14
    0x2cda400: mov    rsi,r15
    0x2cda403: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2cda408: mov    eax,0x1
    0x2cda40d: add    rsp,0x10
    0x2cda411: pop    rbx
    0x2cda412: pop    r12
    0x2cda414: pop    r14
    0x2cda416: pop    r15
    0x2cda418: pop    rbp
    0x2cda419: ret
    */
    xp2::unimplemented(0x2cda3a0);
}

// XP2 pending 0x2cda430
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes)"> func, xp2::Specialization<"FixedPointT<8>, GameCore::GreatPersonClassTypes">) {
    /* XP2 assembly
    0x2cda430: push   rbp
    0x2cda431: push   r15
    0x2cda433: push   r14
    0x2cda435: push   r12
    0x2cda437: push   rbx
    0x2cda438: sub    rsp,0x10
    0x2cda43c: mov    r12,rdx
    0x2cda43f: mov    rbx,rsi
    0x2cda442: mov    r14,rdi
    0x2cda445: call   1edd6c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::GetStartingArgIndex()@plt>
    0x2cda44a: mov    r15d,eax
    0x2cda44d: mov    esi,0x1
    0x2cda452: mov    edx,0x1
    0x2cda457: mov    rdi,r14
    0x2cda45a: call   1ec7700 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::GetInstance(lua_State*, int, bool)@plt>
    0x2cda45f: mov    rbp,rax
    0x2cda462: add    rbp,r12
    0x2cda465: test   bl,0x1
    0x2cda468: je     2cda473
    0x2cda46a: mov    rax,QWORD PTR [rbp+0x0]
    0x2cda46e: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cda473: mov    rdi,r14
    0x2cda476: mov    esi,r15d
    0x2cda479: call   1e3d5e0 <GameCore::GreatPersonClassTypes GameCore::Lua::Args::toValue<GameCore::GreatPersonClassTypes>(lua_State*, int)@plt>
    0x2cda47e: lea    r15,[rsp+0x8]
    0x2cda483: mov    rdi,r15
    0x2cda486: mov    rsi,rbp
    0x2cda489: mov    edx,eax
    0x2cda48b: call   rbx
    0x2cda48d: mov    rdi,r14
    0x2cda490: mov    rsi,r15
    0x2cda493: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2cda498: mov    eax,0x1
    0x2cda49d: add    rsp,0x10
    0x2cda4a1: pop    rbx
    0x2cda4a2: pop    r12
    0x2cda4a4: pop    r14
    0x2cda4a6: pop    r15
    0x2cda4a8: pop    rbp
    0x2cda4a9: ret
    */
    xp2::unimplemented(0x2cda430);
}

// XP2 pending 0x2cda8c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Influence::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2cda8c0: push   r15
    0x2cda8c2: push   r14
    0x2cda8c4: push   rbx
    0x2cda8c5: mov    r15,rdx
    0x2cda8c8: mov    rbx,rsi
    0x2cda8cb: mov    r14,rdi
    0x2cda8ce: mov    esi,0x1
    0x2cda8d3: mov    edx,0x1
    0x2cda8d8: call   1f79e60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x2cda8dd: add    rax,r15
    0x2cda8e0: test   bl,0x1
    0x2cda8e3: je     2cda8ed
    0x2cda8e5: mov    rcx,QWORD PTR [rax]
    0x2cda8e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cda8ed: mov    rdi,rax
    0x2cda8f0: call   rbx
    0x2cda8f2: movzx  esi,al
    0x2cda8f5: mov    rdi,r14
    0x2cda8f8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cda8fd: mov    eax,0x1
    0x2cda902: pop    rbx
    0x2cda903: pop    r14
    0x2cda905: pop    r15
    0x2cda907: ret
    */
    xp2::unimplemented(0x2cda8c0);
}

// XP2 pending 0x2cda910
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Influence::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x2cda910: push   r15
    0x2cda912: push   r14
    0x2cda914: push   rbx
    0x2cda915: sub    rsp,0x10
    0x2cda919: mov    r15,rdx
    0x2cda91c: mov    rbx,rsi
    0x2cda91f: mov    r14,rdi
    0x2cda922: mov    esi,0x1
    0x2cda927: mov    edx,0x1
    0x2cda92c: call   1f79e60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x2cda931: add    rax,r15
    0x2cda934: test   bl,0x1
    0x2cda937: je     2cda941
    0x2cda939: mov    rcx,QWORD PTR [rax]
    0x2cda93c: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cda941: lea    r15,[rsp+0x8]
    0x2cda946: mov    rdi,r15
    0x2cda949: mov    rsi,rax
    0x2cda94c: call   rbx
    0x2cda94e: mov    rdi,r14
    0x2cda951: mov    rsi,r15
    0x2cda954: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2cda959: mov    eax,0x1
    0x2cda95e: add    rsp,0x10
    0x2cda962: pop    rbx
    0x2cda963: pop    r14
    0x2cda965: pop    r15
    0x2cda967: ret
    */
    xp2::unimplemented(0x2cda910);
}

// XP2 pending 0x2cda970
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Influence::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2cda970: push   r15
    0x2cda972: push   r14
    0x2cda974: push   rbx
    0x2cda975: mov    r15,rdx
    0x2cda978: mov    rbx,rsi
    0x2cda97b: mov    r14,rdi
    0x2cda97e: mov    esi,0x1
    0x2cda983: mov    edx,0x1
    0x2cda988: call   1f79e60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x2cda98d: add    rax,r15
    0x2cda990: test   bl,0x1
    0x2cda993: je     2cda99d
    0x2cda995: mov    rcx,QWORD PTR [rax]
    0x2cda998: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cda99d: mov    rdi,rax
    0x2cda9a0: call   rbx
    0x2cda9a2: mov    rdi,r14
    0x2cda9a5: mov    esi,eax
    0x2cda9a7: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cda9ac: mov    eax,0x1
    0x2cda9b1: pop    rbx
    0x2cda9b2: pop    r14
    0x2cda9b4: pop    r15
    0x2cda9b6: ret
    */
    xp2::unimplemented(0x2cda970);
}

// XP2 pending 0x2cda9c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Influence::*)(int)"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2cda9c0: push   rbp
    0x2cda9c1: push   r15
    0x2cda9c3: push   r14
    0x2cda9c5: push   r12
    0x2cda9c7: push   rbx
    0x2cda9c8: mov    r12,rdx
    0x2cda9cb: mov    rbx,rsi
    0x2cda9ce: mov    r14,rdi
    0x2cda9d1: call   1e3fa50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetStartingArgIndex()@plt>
    0x2cda9d6: mov    r15d,eax
    0x2cda9d9: mov    esi,0x1
    0x2cda9de: mov    edx,0x1
    0x2cda9e3: mov    rdi,r14
    0x2cda9e6: call   1f79e60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x2cda9eb: mov    rbp,rax
    0x2cda9ee: add    rbp,r12
    0x2cda9f1: test   bl,0x1
    0x2cda9f4: je     2cda9ff
    0x2cda9f6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cda9fa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cda9ff: mov    rdi,r14
    0x2cdaa02: mov    esi,r15d
    0x2cdaa05: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2cdaa0a: mov    rdi,rbp
    0x2cdaa0d: mov    esi,eax
    0x2cdaa0f: call   rbx
    0x2cdaa11: xor    eax,eax
    0x2cdaa13: pop    rbx
    0x2cdaa14: pop    r12
    0x2cdaa16: pop    r14
    0x2cdaa18: pop    r15
    0x2cdaa1a: pop    rbp
    0x2cdaa1b: ret
    */
    xp2::unimplemented(0x2cda9c0);
}

// XP2 pending 0x2cdaa30
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Player::Influence::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cdaa30: push   r15
    0x2cdaa32: push   r14
    0x2cdaa34: push   rbx
    0x2cdaa35: mov    r15,rdx
    0x2cdaa38: mov    rbx,rsi
    0x2cdaa3b: mov    r14,rdi
    0x2cdaa3e: mov    esi,0x1
    0x2cdaa43: mov    edx,0x1
    0x2cdaa48: call   1f79e60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdaa4d: add    rax,r15
    0x2cdaa50: test   bl,0x1
    0x2cdaa53: je     2cdaa5d
    0x2cdaa55: mov    rcx,QWORD PTR [rax]
    0x2cdaa58: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cdaa5d: mov    rdi,rax
    0x2cdaa60: call   rbx
    0x2cdaa62: mov    rdi,r14
    0x2cdaa65: mov    esi,eax
    0x2cdaa67: call   1f9e0f0 <void GameCore::Lua::Args::pushValue<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cdaa6c: mov    eax,0x1
    0x2cdaa71: pop    rbx
    0x2cdaa72: pop    r14
    0x2cdaa74: pop    r15
    0x2cdaa76: ret
    */
    xp2::unimplemented(0x2cdaa30);
}

// XP2 pending 0x2cdaa80
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Influence::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x2cdaa80: push   rbp
    0x2cdaa81: push   r15
    0x2cdaa83: push   r14
    0x2cdaa85: push   r12
    0x2cdaa87: push   rbx
    0x2cdaa88: mov    r12,rdx
    0x2cdaa8b: mov    rbx,rsi
    0x2cdaa8e: mov    r14,rdi
    0x2cdaa91: call   1e3fa50 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetStartingArgIndex()@plt>
    0x2cdaa96: mov    r15d,eax
    0x2cdaa99: mov    esi,0x1
    0x2cdaa9e: mov    edx,0x1
    0x2cdaaa3: mov    rdi,r14
    0x2cdaaa6: call   1f79e60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdaaab: mov    rbp,rax
    0x2cdaaae: add    rbp,r12
    0x2cdaab1: test   bl,0x1
    0x2cdaab4: je     2cdaabf
    0x2cdaab6: mov    rax,QWORD PTR [rbp+0x0]
    0x2cdaaba: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cdaabf: mov    rdi,r14
    0x2cdaac2: mov    esi,r15d
    0x2cdaac5: call   1e485d0 <GameCore::PlayerTypes GameCore::Lua::Args::toValue<GameCore::PlayerTypes>(lua_State*, int)@plt>
    0x2cdaaca: mov    rdi,rbp
    0x2cdaacd: mov    esi,eax
    0x2cdaacf: call   rbx
    0x2cdaad1: mov    rdi,r14
    0x2cdaad4: mov    esi,eax
    0x2cdaad6: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cdaadb: mov    eax,0x1
    0x2cdaae0: pop    rbx
    0x2cdaae1: pop    r12
    0x2cdaae3: pop    r14
    0x2cdaae5: pop    r15
    0x2cdaae7: pop    rbp
    0x2cdaae8: ret
    */
    xp2::unimplemented(0x2cdaa80);
}

// XP2 pending 0x2cdbbb0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerManager, GameCore::Player::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Manager::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x2cdbbb0);
}

// XP2 pending 0x2cdc0a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerReligion, GameCore::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Religion::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x2cdc0a0: push   r15
    0x2cdc0a2: push   r14
    0x2cdc0a4: push   rbx
    0x2cdc0a5: sub    rsp,0x10
    0x2cdc0a9: mov    r15,rdx
    0x2cdc0ac: mov    rbx,rsi
    0x2cdc0af: mov    r14,rdi
    0x2cdc0b2: mov    esi,0x1
    0x2cdc0b7: mov    edx,0x1
    0x2cdc0bc: call   1e6e2f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc0c1: add    rax,r15
    0x2cdc0c4: test   bl,0x1
    0x2cdc0c7: je     2cdc0d1
    0x2cdc0c9: mov    rcx,QWORD PTR [rax]
    0x2cdc0cc: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cdc0d1: lea    r15,[rsp+0x8]
    0x2cdc0d6: mov    rdi,r15
    0x2cdc0d9: mov    rsi,rax
    0x2cdc0dc: call   rbx
    0x2cdc0de: mov    rdi,r14
    0x2cdc0e1: mov    rsi,r15
    0x2cdc0e4: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2cdc0e9: mov    eax,0x1
    0x2cdc0ee: add    rsp,0x10
    0x2cdc0f2: pop    rbx
    0x2cdc0f3: pop    r14
    0x2cdc0f5: pop    r15
    0x2cdc0f7: ret
    */
    xp2::unimplemented(0x2cdc0a0);
}

// XP2 pending 0x2cdc100
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerReligion, GameCore::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Religion::*)(FixedPointT<8>)"> func, xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x2cdc100: push   rbp
    0x2cdc101: push   r15
    0x2cdc103: push   r14
    0x2cdc105: push   r12
    0x2cdc107: push   rbx
    0x2cdc108: sub    rsp,0x10
    0x2cdc10c: mov    r12,rdx
    0x2cdc10f: mov    rbx,rsi
    0x2cdc112: mov    r14,rdi
    0x2cdc115: call   1f4cc00 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetStartingArgIndex()@plt>
    0x2cdc11a: mov    r15d,eax
    0x2cdc11d: mov    esi,0x1
    0x2cdc122: mov    edx,0x1
    0x2cdc127: mov    rdi,r14
    0x2cdc12a: call   1e6e2f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc12f: mov    rbp,rax
    0x2cdc132: add    rbp,r12
    0x2cdc135: test   bl,0x1
    0x2cdc138: je     2cdc143
    0x2cdc13a: mov    rax,QWORD PTR [rbp+0x0]
    0x2cdc13e: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cdc143: lea    r12,[rsp+0x8]
    0x2cdc148: mov    rdi,r12
    0x2cdc14b: mov    rsi,r14
    0x2cdc14e: mov    edx,r15d
    0x2cdc151: call   1fb3850 <FixedPointT<8u> GameCore::Lua::Args::toValue<FixedPointT<8u> >(lua_State*, int)@plt>
    0x2cdc156: mov    rdi,rbp
    0x2cdc159: mov    rsi,r12
    0x2cdc15c: call   rbx
    0x2cdc15e: xor    eax,eax
    0x2cdc160: add    rsp,0x10
    0x2cdc164: pop    rbx
    0x2cdc165: pop    r12
    0x2cdc167: pop    r14
    0x2cdc169: pop    r15
    0x2cdc16b: pop    rbp
    0x2cdc16c: ret
    */
    xp2::unimplemented(0x2cdc100);
}

// XP2 pending 0x2cdc180
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerReligion, GameCore::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Religion::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2cdc180: push   r15
    0x2cdc182: push   r14
    0x2cdc184: push   rbx
    0x2cdc185: mov    r15,rdx
    0x2cdc188: mov    rbx,rsi
    0x2cdc18b: mov    r14,rdi
    0x2cdc18e: mov    esi,0x1
    0x2cdc193: mov    edx,0x1
    0x2cdc198: call   1e6e2f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc19d: add    rax,r15
    0x2cdc1a0: test   bl,0x1
    0x2cdc1a3: je     2cdc1ad
    0x2cdc1a5: mov    rcx,QWORD PTR [rax]
    0x2cdc1a8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cdc1ad: mov    rdi,rax
    0x2cdc1b0: call   rbx
    0x2cdc1b2: movzx  esi,al
    0x2cdc1b5: mov    rdi,r14
    0x2cdc1b8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cdc1bd: mov    eax,0x1
    0x2cdc1c2: pop    rbx
    0x2cdc1c3: pop    r14
    0x2cdc1c5: pop    r15
    0x2cdc1c7: ret
    */
    xp2::unimplemented(0x2cdc180);
}

// XP2 pending 0x2cdc1d0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerReligion, GameCore::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BeliefTypes (GameCore::Player::Religion::*)() const"> func, xp2::Specialization<"GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x2cdc1d0: push   r15
    0x2cdc1d2: push   r14
    0x2cdc1d4: push   rbx
    0x2cdc1d5: mov    r15,rdx
    0x2cdc1d8: mov    rbx,rsi
    0x2cdc1db: mov    r14,rdi
    0x2cdc1de: mov    esi,0x1
    0x2cdc1e3: mov    edx,0x1
    0x2cdc1e8: call   1e6e2f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc1ed: add    rax,r15
    0x2cdc1f0: test   bl,0x1
    0x2cdc1f3: je     2cdc1fd
    0x2cdc1f5: mov    rcx,QWORD PTR [rax]
    0x2cdc1f8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cdc1fd: mov    rdi,rax
    0x2cdc200: call   rbx
    0x2cdc202: mov    rdi,r14
    0x2cdc205: mov    esi,eax
    0x2cdc207: call   1f551f0 <void GameCore::Lua::Args::pushValue<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes)@plt>
    0x2cdc20c: mov    eax,0x1
    0x2cdc211: pop    rbx
    0x2cdc212: pop    r14
    0x2cdc214: pop    r15
    0x2cdc216: ret
    */
    xp2::unimplemented(0x2cdc1d0);
}

// XP2 pending 0x2cdc220
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerReligion, GameCore::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Religion::*)(bool) const"> func, xp2::Specialization<"bool, bool">) {
    /* XP2 assembly
    0x2cdc220: push   rbp
    0x2cdc221: push   r15
    0x2cdc223: push   r14
    0x2cdc225: push   r12
    0x2cdc227: push   rbx
    0x2cdc228: mov    r12,rdx
    0x2cdc22b: mov    rbx,rsi
    0x2cdc22e: mov    r14,rdi
    0x2cdc231: call   1f4cc00 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetStartingArgIndex()@plt>
    0x2cdc236: mov    r15d,eax
    0x2cdc239: mov    esi,0x1
    0x2cdc23e: mov    edx,0x1
    0x2cdc243: mov    rdi,r14
    0x2cdc246: call   1e6e2f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc24b: mov    rbp,rax
    0x2cdc24e: add    rbp,r12
    0x2cdc251: test   bl,0x1
    0x2cdc254: je     2cdc25f
    0x2cdc256: mov    rax,QWORD PTR [rbp+0x0]
    0x2cdc25a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2cdc25f: mov    rdi,r14
    0x2cdc262: mov    esi,r15d
    0x2cdc265: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2cdc26a: movzx  esi,al
    0x2cdc26d: mov    rdi,rbp
    0x2cdc270: call   rbx
    0x2cdc272: movzx  esi,al
    0x2cdc275: mov    rdi,r14
    0x2cdc278: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2cdc27d: mov    eax,0x1
    0x2cdc282: pop    rbx
    0x2cdc283: pop    r12
    0x2cdc285: pop    r14
    0x2cdc287: pop    r15
    0x2cdc289: pop    rbp
    0x2cdc28a: ret
    */
    xp2::unimplemented(0x2cdc220);
}

// XP2 pending 0x2cdc290
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerReligion, GameCore::Player::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::Player::Religion::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2cdc290: push   r15
    0x2cdc292: push   r14
    0x2cdc294: push   rbx
    0x2cdc295: mov    r15,rdx
    0x2cdc298: mov    rbx,rsi
    0x2cdc29b: mov    r14,rdi
    0x2cdc29e: mov    esi,0x1
    0x2cdc2a3: mov    edx,0x1
    0x2cdc2a8: call   1e6e2f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc2ad: add    rax,r15
    0x2cdc2b0: test   bl,0x1
    0x2cdc2b3: je     2cdc2bd
    0x2cdc2b5: mov    rcx,QWORD PTR [rax]
    0x2cdc2b8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cdc2bd: mov    rdi,rax
    0x2cdc2c0: call   rbx
    0x2cdc2c2: mov    rdi,r14
    0x2cdc2c5: mov    esi,eax
    0x2cdc2c7: call   1e67de0 <void GameCore::Lua::Args::pushValue<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes)@plt>
    0x2cdc2cc: mov    eax,0x1
    0x2cdc2d1: pop    rbx
    0x2cdc2d2: pop    r14
    0x2cdc2d4: pop    r15
    0x2cdc2d6: ret
    */
    xp2::unimplemented(0x2cdc290);
}

// XP2 pending 0x2cdcb00
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerStats, GameCore::Player::Stats">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Stats::*)(GameCore::ReligionTypes) const"> func, xp2::Specialization<"int, GameCore::ReligionTypes">) {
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
    xp2::unimplemented(0x2cdcb00);
}

// XP2 pending 0x2cdcb80
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerStats, GameCore::Player::Stats">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Stats::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x2cdcb80);
}

// XP2 pending 0x2cdcbd0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerStats, GameCore::Player::Stats">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Stats::*)(int)"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x2cdcbd0);
}

// XP2 pending 0x2cebbf0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerStats, GameCore::Player::Stats">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Stats::*)(FixedPointT<8>)"> func, xp2::Specialization<"FixedPointT<8>">) {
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
    xp2::unimplemented(0x2cebbf0);
}

// XP2 pending 0x2cdd410
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Techs::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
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
    xp2::unimplemented(0x2cdd410);
}

// XP2 pending 0x2cdd470
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Techs::*)(GameCore::TechTypes)"> func, xp2::Specialization<"bool, GameCore::TechTypes">) {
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
    xp2::unimplemented(0x2cdd470);
}

// XP2 pending 0x2cdd4f0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TechTypes (GameCore::Player::Techs::*)() const"> func, xp2::Specialization<"GameCore::TechTypes">) {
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
    xp2::unimplemented(0x2cdd4f0);
}

// XP2 pending 0x2cdd540
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"int, GameCore::TechTypes">) {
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
    xp2::unimplemented(0x2cdd540);
}

// XP2 pending 0x2cdd5b0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::TechTypes">) {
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
    xp2::unimplemented(0x2cdd5b0);
}

// XP2 pending 0x2cdd630
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"bool, GameCore::TechTypes">) {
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
    xp2::unimplemented(0x2cdd630);
}

// XP2 pending 0x2cdd6a0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Techs::*)(GameCore::TechTypes, bool)"> func, xp2::Specialization<"GameCore::TechTypes, bool">) {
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
    xp2::unimplemented(0x2cdd6a0);
}

// XP2 pending 0x2cdd710
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Techs::*)(GameCore::TechTypes, GameCore::BoostSource)"> func, xp2::Specialization<"GameCore::TechTypes, GameCore::BoostSource">) {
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
    xp2::unimplemented(0x2cdd710);
}

// XP2 pending 0x2cdd780
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Techs::*)(GameCore::TechTypes)"> func, xp2::Specialization<"GameCore::TechTypes">) {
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
    xp2::unimplemented(0x2cdd780);
}

// XP2 pending 0x2cdd7e0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Techs::*)(GameCore::TechTypes, FixedPointT<8>)"> func, xp2::Specialization<"bool, GameCore::TechTypes, FixedPointT<8>">) {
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
    xp2::unimplemented(0x2cdd7e0);
}

// XP2 pending 0x2cdd870
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Techs::*)(FixedPointT<8>)"> func, xp2::Specialization<"bool, FixedPointT<8>">) {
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
    xp2::unimplemented(0x2cdd870);
}

// XP2 pending 0x2cdda20
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTrade, GameCore::Player::Trade">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Trade::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2cdda20: push   r15
    0x2cdda22: push   r14
    0x2cdda24: push   rbx
    0x2cdda25: mov    r15,rdx
    0x2cdda28: mov    rbx,rsi
    0x2cdda2b: mov    r14,rdi
    0x2cdda2e: mov    esi,0x1
    0x2cdda33: mov    edx,0x1
    0x2cdda38: call   1e2a2b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdda3d: add    rax,r15
    0x2cdda40: test   bl,0x1
    0x2cdda43: je     2cdda4d
    0x2cdda45: mov    rcx,QWORD PTR [rax]
    0x2cdda48: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2cdda4d: mov    rdi,rax
    0x2cdda50: call   rbx
    0x2cdda52: mov    rdi,r14
    0x2cdda55: mov    esi,eax
    0x2cdda57: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2cdda5c: mov    eax,0x1
    0x2cdda61: pop    rbx
    0x2cdda62: pop    r14
    0x2cdda64: pop    r15
    0x2cdda66: ret
    */
    xp2::unimplemented(0x2cdda20);
}

// XP2 pending 0x2cddf20
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Treasury::*)() const"> func, xp2::Specialization<"FixedPointT<8>">) {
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
    xp2::unimplemented(0x2cddf20);
}

// XP2 pending 0x2cddf80
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Treasury::*)(FixedPointT<8>)"> func, xp2::Specialization<"FixedPointT<8>">) {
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
    xp2::unimplemented(0x2cddf80);
}

// XP2 pending 0x2cde000
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Treasury::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x2cde000);
}

// XP2 pending 0x2cde5d0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerUnits, GameCore::Player::Units">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Units::*)(GameCore::UnitTypes) const"> func, xp2::Specialization<"bool, GameCore::UnitTypes">) {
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
    xp2::unimplemented(0x2cde5d0);
}

// XP2 pending 0x2cde650
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerUnits, GameCore::Player::Units">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Units::*)(GameCore::UnitTypes, bool)"> func, xp2::Specialization<"GameCore::UnitTypes, bool">) {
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
    xp2::unimplemented(0x2cde650);
}

// XP2 pending 0x2cde6c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerUnits, GameCore::Player::Units">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Units::*)(GameCore::UnitTypes)"> func, xp2::Specialization<"int, GameCore::UnitTypes">) {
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
    xp2::unimplemented(0x2cde6c0);
}

// XP2 pending 0x2cde730
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerUnits, GameCore::Player::Units">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Units::*)()"> func) {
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
    xp2::unimplemented(0x2cde730);
}

// XP2 pending 0x2cdf670
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IQuestsManager, GameCore::Quests::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes">) {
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
    xp2::unimplemented(0x2cdf670);
}

// XP2 pending 0x2ce3890
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnit, GameCore::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::Instance::*)(FixedPointT<8>)"> func, xp2::Specialization<"bool, FixedPointT<8>">) {
    /* XP2 assembly
    0x2ce3890: push   rbp
    0x2ce3891: push   r15
    0x2ce3893: push   r14
    0x2ce3895: push   r12
    0x2ce3897: push   rbx
    0x2ce3898: sub    rsp,0x10
    0x2ce389c: mov    r12,rdx
    0x2ce389f: mov    rbx,rsi
    0x2ce38a2: mov    r14,rdi
    0x2ce38a5: call   1ef7350 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetStartingArgIndex()@plt>
    0x2ce38aa: mov    r15d,eax
    0x2ce38ad: mov    esi,0x1
    0x2ce38b2: mov    edx,0x1
    0x2ce38b7: mov    rdi,r14
    0x2ce38ba: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce38bf: mov    rbp,rax
    0x2ce38c2: add    rbp,r12
    0x2ce38c5: test   bl,0x1
    0x2ce38c8: je     2ce38d3
    0x2ce38ca: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce38ce: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ce38d3: lea    r12,[rsp+0x8]
    0x2ce38d8: mov    rdi,r12
    0x2ce38db: mov    rsi,r14
    0x2ce38de: mov    edx,r15d
    0x2ce38e1: call   1fb3850 <FixedPointT<8u> GameCore::Lua::Args::toValue<FixedPointT<8u> >(lua_State*, int)@plt>
    0x2ce38e6: mov    rdi,rbp
    0x2ce38e9: mov    rsi,r12
    0x2ce38ec: call   rbx
    0x2ce38ee: movzx  esi,al
    0x2ce38f1: mov    rdi,r14
    0x2ce38f4: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ce38f9: mov    eax,0x1
    0x2ce38fe: add    rsp,0x10
    0x2ce3902: pop    rbx
    0x2ce3903: pop    r12
    0x2ce3905: pop    r14
    0x2ce3907: pop    r15
    0x2ce3909: pop    rbp
    0x2ce390a: ret
    */
    xp2::unimplemented(0x2ce3890);
}

// XP2 pending 0x2ce3920
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnit, GameCore::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Instance::*)(int)"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2ce3920: push   rbp
    0x2ce3921: push   r15
    0x2ce3923: push   r14
    0x2ce3925: push   r12
    0x2ce3927: push   rbx
    0x2ce3928: mov    r12,rdx
    0x2ce392b: mov    rbx,rsi
    0x2ce392e: mov    r14,rdi
    0x2ce3931: call   1ef7350 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetStartingArgIndex()@plt>
    0x2ce3936: mov    r15d,eax
    0x2ce3939: mov    esi,0x1
    0x2ce393e: mov    edx,0x1
    0x2ce3943: mov    rdi,r14
    0x2ce3946: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce394b: mov    rbp,rax
    0x2ce394e: add    rbp,r12
    0x2ce3951: test   bl,0x1
    0x2ce3954: je     2ce395f
    0x2ce3956: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce395a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ce395f: mov    rdi,r14
    0x2ce3962: mov    esi,r15d
    0x2ce3965: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ce396a: mov    rdi,rbp
    0x2ce396d: mov    esi,eax
    0x2ce396f: call   rbx
    0x2ce3971: xor    eax,eax
    0x2ce3973: pop    rbx
    0x2ce3974: pop    r12
    0x2ce3976: pop    r14
    0x2ce3978: pop    r15
    0x2ce397a: pop    rbp
    0x2ce397b: ret
    */
    xp2::unimplemented(0x2ce3920);
}

// XP2 pending 0x2ce3980
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnit, GameCore::Unit::Instance">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::Instance::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2ce3980: push   r15
    0x2ce3982: push   r14
    0x2ce3984: push   rbx
    0x2ce3985: mov    r15,rdx
    0x2ce3988: mov    rbx,rsi
    0x2ce398b: mov    r14,rdi
    0x2ce398e: mov    esi,0x1
    0x2ce3993: mov    edx,0x1
    0x2ce3998: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce399d: add    rax,r15
    0x2ce39a0: test   bl,0x1
    0x2ce39a3: je     2ce39ad
    0x2ce39a5: mov    rcx,QWORD PTR [rax]
    0x2ce39a8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce39ad: mov    rdi,rax
    0x2ce39b0: call   rbx
    0x2ce39b2: movzx  esi,al
    0x2ce39b5: mov    rdi,r14
    0x2ce39b8: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ce39bd: mov    eax,0x1
    0x2ce39c2: pop    rbx
    0x2ce39c3: pop    r14
    0x2ce39c5: pop    r15
    0x2ce39c7: ret
    */
    xp2::unimplemented(0x2ce3980);
}

// XP2 pending 0x2ce4400
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitExperience, GameCore::Unit::Experience">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Unit::Experience::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2ce4400: push   r15
    0x2ce4402: push   r14
    0x2ce4404: push   rbx
    0x2ce4405: mov    r15,rdx
    0x2ce4408: mov    rbx,rsi
    0x2ce440b: mov    r14,rdi
    0x2ce440e: mov    esi,0x1
    0x2ce4413: mov    edx,0x1
    0x2ce4418: call   1f72fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce441d: add    rax,r15
    0x2ce4420: test   bl,0x1
    0x2ce4423: je     2ce442d
    0x2ce4425: mov    rcx,QWORD PTR [rax]
    0x2ce4428: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce442d: mov    rdi,rax
    0x2ce4430: call   rbx
    0x2ce4432: mov    rdi,r14
    0x2ce4435: mov    esi,eax
    0x2ce4437: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ce443c: mov    eax,0x1
    0x2ce4441: pop    rbx
    0x2ce4442: pop    r14
    0x2ce4444: pop    r15
    0x2ce4446: ret
    */
    xp2::unimplemented(0x2ce4400);
}

// XP2 pending 0x2ce4450
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitExperience, GameCore::Unit::Experience">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Experience::*)(int)"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2ce4450: push   rbp
    0x2ce4451: push   r15
    0x2ce4453: push   r14
    0x2ce4455: push   r12
    0x2ce4457: push   rbx
    0x2ce4458: mov    r12,rdx
    0x2ce445b: mov    rbx,rsi
    0x2ce445e: mov    r14,rdi
    0x2ce4461: call   1f9fc60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetStartingArgIndex()@plt>
    0x2ce4466: mov    r15d,eax
    0x2ce4469: mov    esi,0x1
    0x2ce446e: mov    edx,0x1
    0x2ce4473: mov    rdi,r14
    0x2ce4476: call   1f72fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce447b: mov    rbp,rax
    0x2ce447e: add    rbp,r12
    0x2ce4481: test   bl,0x1
    0x2ce4484: je     2ce448f
    0x2ce4486: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce448a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ce448f: mov    rdi,r14
    0x2ce4492: mov    esi,r15d
    0x2ce4495: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ce449a: mov    rdi,rbp
    0x2ce449d: mov    esi,eax
    0x2ce449f: call   rbx
    0x2ce44a1: xor    eax,eax
    0x2ce44a3: pop    rbx
    0x2ce44a4: pop    r12
    0x2ce44a6: pop    r14
    0x2ce44a8: pop    r15
    0x2ce44aa: pop    rbp
    0x2ce44ab: ret
    */
    xp2::unimplemented(0x2ce4450);
}

// XP2 pending 0x2ce44c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitExperience, GameCore::Unit::Experience">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Experience::*)(bool)"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2ce44c0: push   rbp
    0x2ce44c1: push   r15
    0x2ce44c3: push   r14
    0x2ce44c5: push   r12
    0x2ce44c7: push   rbx
    0x2ce44c8: mov    r12,rdx
    0x2ce44cb: mov    rbx,rsi
    0x2ce44ce: mov    r14,rdi
    0x2ce44d1: call   1f9fc60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetStartingArgIndex()@plt>
    0x2ce44d6: mov    r15d,eax
    0x2ce44d9: mov    esi,0x1
    0x2ce44de: mov    edx,0x1
    0x2ce44e3: mov    rdi,r14
    0x2ce44e6: call   1f72fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce44eb: mov    rbp,rax
    0x2ce44ee: add    rbp,r12
    0x2ce44f1: test   bl,0x1
    0x2ce44f4: je     2ce44ff
    0x2ce44f6: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce44fa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ce44ff: mov    rdi,r14
    0x2ce4502: mov    esi,r15d
    0x2ce4505: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ce450a: movzx  esi,al
    0x2ce450d: mov    rdi,rbp
    0x2ce4510: call   rbx
    0x2ce4512: xor    eax,eax
    0x2ce4514: pop    rbx
    0x2ce4515: pop    r12
    0x2ce4517: pop    r14
    0x2ce4519: pop    r15
    0x2ce451b: pop    rbp
    0x2ce451c: ret
    */
    xp2::unimplemented(0x2ce44c0);
}

// XP2 pending 0x2ce4530
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitExperience, GameCore::Unit::Experience">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::Experience::*)(GameCore::UnitPromotionTypes) const"> func, xp2::Specialization<"bool, GameCore::UnitPromotionTypes">) {
    /* XP2 assembly
    0x2ce4530: push   rbp
    0x2ce4531: push   r15
    0x2ce4533: push   r14
    0x2ce4535: push   r12
    0x2ce4537: push   rbx
    0x2ce4538: mov    r12,rdx
    0x2ce453b: mov    rbx,rsi
    0x2ce453e: mov    r14,rdi
    0x2ce4541: call   1f9fc60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetStartingArgIndex()@plt>
    0x2ce4546: mov    r15d,eax
    0x2ce4549: mov    esi,0x1
    0x2ce454e: mov    edx,0x1
    0x2ce4553: mov    rdi,r14
    0x2ce4556: call   1f72fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce455b: mov    rbp,rax
    0x2ce455e: add    rbp,r12
    0x2ce4561: test   bl,0x1
    0x2ce4564: je     2ce456f
    0x2ce4566: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce456a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ce456f: mov    rdi,r14
    0x2ce4572: mov    esi,r15d
    0x2ce4575: call   1f11de0 <GameCore::UnitPromotionTypes GameCore::Lua::Args::toValue<GameCore::UnitPromotionTypes>(lua_State*, int)@plt>
    0x2ce457a: mov    rdi,rbp
    0x2ce457d: mov    esi,eax
    0x2ce457f: call   rbx
    0x2ce4581: movzx  esi,al
    0x2ce4584: mov    rdi,r14
    0x2ce4587: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ce458c: mov    eax,0x1
    0x2ce4591: pop    rbx
    0x2ce4592: pop    r12
    0x2ce4594: pop    r14
    0x2ce4596: pop    r15
    0x2ce4598: pop    rbp
    0x2ce4599: ret
    */
    xp2::unimplemented(0x2ce4530);
}

// XP2 pending 0x2ce45b0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitExperience, GameCore::Unit::Experience">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Experience::*)(GameCore::UnitPromotionTypes)"> func, xp2::Specialization<"GameCore::UnitPromotionTypes">) {
    /* XP2 assembly
    0x2ce45b0: push   rbp
    0x2ce45b1: push   r15
    0x2ce45b3: push   r14
    0x2ce45b5: push   r12
    0x2ce45b7: push   rbx
    0x2ce45b8: mov    r12,rdx
    0x2ce45bb: mov    rbx,rsi
    0x2ce45be: mov    r14,rdi
    0x2ce45c1: call   1f9fc60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetStartingArgIndex()@plt>
    0x2ce45c6: mov    r15d,eax
    0x2ce45c9: mov    esi,0x1
    0x2ce45ce: mov    edx,0x1
    0x2ce45d3: mov    rdi,r14
    0x2ce45d6: call   1f72fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce45db: mov    rbp,rax
    0x2ce45de: add    rbp,r12
    0x2ce45e1: test   bl,0x1
    0x2ce45e4: je     2ce45ef
    0x2ce45e6: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce45ea: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ce45ef: mov    rdi,r14
    0x2ce45f2: mov    esi,r15d
    0x2ce45f5: call   1f11de0 <GameCore::UnitPromotionTypes GameCore::Lua::Args::toValue<GameCore::UnitPromotionTypes>(lua_State*, int)@plt>
    0x2ce45fa: mov    rdi,rbp
    0x2ce45fd: mov    esi,eax
    0x2ce45ff: call   rbx
    0x2ce4601: xor    eax,eax
    0x2ce4603: pop    rbx
    0x2ce4604: pop    r12
    0x2ce4606: pop    r14
    0x2ce4608: pop    r15
    0x2ce460a: pop    rbp
    0x2ce460b: ret
    */
    xp2::unimplemented(0x2ce45b0);
}

// XP2 pending 0x2ce4610
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitExperience, GameCore::Unit::Experience">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::Experience::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2ce4610: push   r15
    0x2ce4612: push   r14
    0x2ce4614: push   rbx
    0x2ce4615: mov    r15,rdx
    0x2ce4618: mov    rbx,rsi
    0x2ce461b: mov    r14,rdi
    0x2ce461e: mov    esi,0x1
    0x2ce4623: mov    edx,0x1
    0x2ce4628: call   1f72fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce462d: add    rax,r15
    0x2ce4630: test   bl,0x1
    0x2ce4633: je     2ce463d
    0x2ce4635: mov    rcx,QWORD PTR [rax]
    0x2ce4638: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce463d: mov    rdi,rax
    0x2ce4640: call   rbx
    0x2ce4642: movzx  esi,al
    0x2ce4645: mov    rdi,r14
    0x2ce4648: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ce464d: mov    eax,0x1
    0x2ce4652: pop    rbx
    0x2ce4653: pop    r14
    0x2ce4655: pop    r15
    0x2ce4657: ret
    */
    xp2::unimplemented(0x2ce4610);
}

// XP2 pending 0x2ce48c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatPersonIndividualTypes (GameCore::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x2ce48c0: push   r15
    0x2ce48c2: push   r14
    0x2ce48c4: push   rbx
    0x2ce48c5: mov    r15,rdx
    0x2ce48c8: mov    rbx,rsi
    0x2ce48cb: mov    r14,rdi
    0x2ce48ce: mov    esi,0x1
    0x2ce48d3: mov    edx,0x1
    0x2ce48d8: call   1e1b430 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce48dd: add    rax,r15
    0x2ce48e0: test   bl,0x1
    0x2ce48e3: je     2ce48ed
    0x2ce48e5: mov    rcx,QWORD PTR [rax]
    0x2ce48e8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce48ed: mov    rdi,rax
    0x2ce48f0: call   rbx
    0x2ce48f2: mov    rdi,r14
    0x2ce48f5: mov    esi,eax
    0x2ce48f7: call   1ef8380 <void GameCore::Lua::Args::pushValue<GameCore::GreatPersonIndividualTypes>(lua_State*, GameCore::GreatPersonIndividualTypes)@plt>
    0x2ce48fc: mov    eax,0x1
    0x2ce4901: pop    rbx
    0x2ce4902: pop    r14
    0x2ce4904: pop    r15
    0x2ce4906: ret
    */
    xp2::unimplemented(0x2ce48c0);
}

// XP2 pending 0x2ce4910
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatPersonClassTypes (GameCore::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"GameCore::GreatPersonClassTypes">) {
    /* XP2 assembly
    0x2ce4910: push   r15
    0x2ce4912: push   r14
    0x2ce4914: push   rbx
    0x2ce4915: mov    r15,rdx
    0x2ce4918: mov    rbx,rsi
    0x2ce491b: mov    r14,rdi
    0x2ce491e: mov    esi,0x1
    0x2ce4923: mov    edx,0x1
    0x2ce4928: call   1e1b430 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce492d: add    rax,r15
    0x2ce4930: test   bl,0x1
    0x2ce4933: je     2ce493d
    0x2ce4935: mov    rcx,QWORD PTR [rax]
    0x2ce4938: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce493d: mov    rdi,rax
    0x2ce4940: call   rbx
    0x2ce4942: mov    rdi,r14
    0x2ce4945: mov    esi,eax
    0x2ce4947: call   1e920b0 <void GameCore::Lua::Args::pushValue<GameCore::GreatPersonClassTypes>(lua_State*, GameCore::GreatPersonClassTypes)@plt>
    0x2ce494c: mov    eax,0x1
    0x2ce4951: pop    rbx
    0x2ce4952: pop    r14
    0x2ce4954: pop    r15
    0x2ce4956: ret
    */
    xp2::unimplemented(0x2ce4910);
}

// XP2 pending 0x2ce4960
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2ce4960: push   r15
    0x2ce4962: push   r14
    0x2ce4964: push   rbx
    0x2ce4965: mov    r15,rdx
    0x2ce4968: mov    rbx,rsi
    0x2ce496b: mov    r14,rdi
    0x2ce496e: mov    esi,0x1
    0x2ce4973: mov    edx,0x1
    0x2ce4978: call   1e1b430 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce497d: add    rax,r15
    0x2ce4980: test   bl,0x1
    0x2ce4983: je     2ce498d
    0x2ce4985: mov    rcx,QWORD PTR [rax]
    0x2ce4988: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce498d: mov    rdi,rax
    0x2ce4990: call   rbx
    0x2ce4992: mov    rdi,r14
    0x2ce4995: mov    esi,eax
    0x2ce4997: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ce499c: mov    eax,0x1
    0x2ce49a1: pop    rbx
    0x2ce49a2: pop    r14
    0x2ce49a4: pop    r15
    0x2ce49a6: ret
    */
    xp2::unimplemented(0x2ce4960);
}

// XP2 pending 0x2ce61e0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Unit::Religion::*)() const"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2ce61e0: push   r15
    0x2ce61e2: push   r14
    0x2ce61e4: push   rbx
    0x2ce61e5: mov    r15,rdx
    0x2ce61e8: mov    rbx,rsi
    0x2ce61eb: mov    r14,rdi
    0x2ce61ee: mov    esi,0x1
    0x2ce61f3: mov    edx,0x1
    0x2ce61f8: call   1e5b540 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce61fd: add    rax,r15
    0x2ce6200: test   bl,0x1
    0x2ce6203: je     2ce620d
    0x2ce6205: mov    rcx,QWORD PTR [rax]
    0x2ce6208: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce620d: mov    rdi,rax
    0x2ce6210: call   rbx
    0x2ce6212: mov    rdi,r14
    0x2ce6215: mov    esi,eax
    0x2ce6217: call   1f5e1e0 <void GameCore::Lua::Args::pushValue<int>(lua_State*, int)@plt>
    0x2ce621c: mov    eax,0x1
    0x2ce6221: pop    rbx
    0x2ce6222: pop    r14
    0x2ce6224: pop    r15
    0x2ce6226: ret
    */
    xp2::unimplemented(0x2ce61e0);
}

// XP2 pending 0x2ce6230
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Religion::*)(int)"> func, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2ce6230: push   rbp
    0x2ce6231: push   r15
    0x2ce6233: push   r14
    0x2ce6235: push   r12
    0x2ce6237: push   rbx
    0x2ce6238: mov    r12,rdx
    0x2ce623b: mov    rbx,rsi
    0x2ce623e: mov    r14,rdi
    0x2ce6241: call   1e3b920 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetStartingArgIndex()@plt>
    0x2ce6246: mov    r15d,eax
    0x2ce6249: mov    esi,0x1
    0x2ce624e: mov    edx,0x1
    0x2ce6253: mov    rdi,r14
    0x2ce6256: call   1e5b540 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce625b: mov    rbp,rax
    0x2ce625e: add    rbp,r12
    0x2ce6261: test   bl,0x1
    0x2ce6264: je     2ce626f
    0x2ce6266: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce626a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ce626f: mov    rdi,r14
    0x2ce6272: mov    esi,r15d
    0x2ce6275: call   1f41bc0 <int GameCore::Lua::Args::toValue<int>(lua_State*, int)@plt>
    0x2ce627a: mov    rdi,rbp
    0x2ce627d: mov    esi,eax
    0x2ce627f: call   rbx
    0x2ce6281: xor    eax,eax
    0x2ce6283: pop    rbx
    0x2ce6284: pop    r12
    0x2ce6286: pop    r14
    0x2ce6288: pop    r15
    0x2ce628a: pop    rbp
    0x2ce628b: ret
    */
    xp2::unimplemented(0x2ce6230);
}

// XP2 pending 0x2ce62b0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::Unit::Religion::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2ce62b0: push   r15
    0x2ce62b2: push   r14
    0x2ce62b4: push   rbx
    0x2ce62b5: mov    r15,rdx
    0x2ce62b8: mov    rbx,rsi
    0x2ce62bb: mov    r14,rdi
    0x2ce62be: mov    esi,0x1
    0x2ce62c3: mov    edx,0x1
    0x2ce62c8: call   1e5b540 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce62cd: add    rax,r15
    0x2ce62d0: test   bl,0x1
    0x2ce62d3: je     2ce62dd
    0x2ce62d5: mov    rcx,QWORD PTR [rax]
    0x2ce62d8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce62dd: mov    rdi,rax
    0x2ce62e0: call   rbx
    0x2ce62e2: mov    rdi,r14
    0x2ce62e5: mov    esi,eax
    0x2ce62e7: call   1e67de0 <void GameCore::Lua::Args::pushValue<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes)@plt>
    0x2ce62ec: mov    eax,0x1
    0x2ce62f1: pop    rbx
    0x2ce62f2: pop    r14
    0x2ce62f4: pop    r15
    0x2ce62f6: ret
    */
    xp2::unimplemented(0x2ce62b0);
}

// XP2 pending 0x2ce6300
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::YieldTypes (GameCore::Unit::Religion::*)() const"> func, xp2::Specialization<"GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2ce6300: push   r15
    0x2ce6302: push   r14
    0x2ce6304: push   rbx
    0x2ce6305: mov    r15,rdx
    0x2ce6308: mov    rbx,rsi
    0x2ce630b: mov    r14,rdi
    0x2ce630e: mov    esi,0x1
    0x2ce6313: mov    edx,0x1
    0x2ce6318: call   1e5b540 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce631d: add    rax,r15
    0x2ce6320: test   bl,0x1
    0x2ce6323: je     2ce632d
    0x2ce6325: mov    rcx,QWORD PTR [rax]
    0x2ce6328: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce632d: mov    rdi,rax
    0x2ce6330: call   rbx
    0x2ce6332: mov    rdi,r14
    0x2ce6335: mov    esi,eax
    0x2ce6337: call   1edd420 <void GameCore::Lua::Args::pushValue<GameCore::YieldTypes>(lua_State*, GameCore::YieldTypes)@plt>
    0x2ce633c: mov    eax,0x1
    0x2ce6341: pop    rbx
    0x2ce6342: pop    r14
    0x2ce6344: pop    r15
    0x2ce6346: ret
    */
    xp2::unimplemented(0x2ce6300);
}

// XP2 pending 0x2ce6370
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Religion::*)(GameCore::YieldTypes)"> func, xp2::Specialization<"GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2ce6370: push   rbp
    0x2ce6371: push   r15
    0x2ce6373: push   r14
    0x2ce6375: push   r12
    0x2ce6377: push   rbx
    0x2ce6378: mov    r12,rdx
    0x2ce637b: mov    rbx,rsi
    0x2ce637e: mov    r14,rdi
    0x2ce6381: call   1e3b920 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetStartingArgIndex()@plt>
    0x2ce6386: mov    r15d,eax
    0x2ce6389: mov    esi,0x1
    0x2ce638e: mov    edx,0x1
    0x2ce6393: mov    rdi,r14
    0x2ce6396: call   1e5b540 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce639b: mov    rbp,rax
    0x2ce639e: add    rbp,r12
    0x2ce63a1: test   bl,0x1
    0x2ce63a4: je     2ce63af
    0x2ce63a6: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce63aa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ce63af: mov    rdi,r14
    0x2ce63b2: mov    esi,r15d
    0x2ce63b5: call   1f07770 <GameCore::YieldTypes GameCore::Lua::Args::toValue<GameCore::YieldTypes>(lua_State*, int)@plt>
    0x2ce63ba: mov    rdi,rbp
    0x2ce63bd: mov    esi,eax
    0x2ce63bf: call   rbx
    0x2ce63c1: xor    eax,eax
    0x2ce63c3: pop    rbx
    0x2ce63c4: pop    r12
    0x2ce63c6: pop    r14
    0x2ce63c8: pop    r15
    0x2ce63ca: pop    rbp
    0x2ce63cb: ret
    */
    xp2::unimplemented(0x2ce6370);
}

// XP2 pending 0x2ce6410
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::Religion::*)() const"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2ce6410: push   r15
    0x2ce6412: push   r14
    0x2ce6414: push   rbx
    0x2ce6415: mov    r15,rdx
    0x2ce6418: mov    rbx,rsi
    0x2ce641b: mov    r14,rdi
    0x2ce641e: mov    esi,0x1
    0x2ce6423: mov    edx,0x1
    0x2ce6428: call   1e5b540 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce642d: add    rax,r15
    0x2ce6430: test   bl,0x1
    0x2ce6433: je     2ce643d
    0x2ce6435: mov    rcx,QWORD PTR [rax]
    0x2ce6438: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce643d: mov    rdi,rax
    0x2ce6440: call   rbx
    0x2ce6442: movzx  esi,al
    0x2ce6445: mov    rdi,r14
    0x2ce6448: call   1f572e0 <void GameCore::Lua::Args::pushValue<bool>(lua_State*, bool)@plt>
    0x2ce644d: mov    eax,0x1
    0x2ce6452: pop    rbx
    0x2ce6453: pop    r14
    0x2ce6455: pop    r15
    0x2ce6457: ret
    */
    xp2::unimplemented(0x2ce6410);
}

// XP2 pending 0x2ce6470
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Religion::*)(bool)"> func, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2ce6470: push   rbp
    0x2ce6471: push   r15
    0x2ce6473: push   r14
    0x2ce6475: push   r12
    0x2ce6477: push   rbx
    0x2ce6478: mov    r12,rdx
    0x2ce647b: mov    rbx,rsi
    0x2ce647e: mov    r14,rdi
    0x2ce6481: call   1e3b920 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetStartingArgIndex()@plt>
    0x2ce6486: mov    r15d,eax
    0x2ce6489: mov    esi,0x1
    0x2ce648e: mov    edx,0x1
    0x2ce6493: mov    rdi,r14
    0x2ce6496: call   1e5b540 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce649b: mov    rbp,rax
    0x2ce649e: add    rbp,r12
    0x2ce64a1: test   bl,0x1
    0x2ce64a4: je     2ce64af
    0x2ce64a6: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce64aa: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ce64af: mov    rdi,r14
    0x2ce64b2: mov    esi,r15d
    0x2ce64b5: call   1f39660 <bool GameCore::Lua::Args::toValue<bool>(lua_State*, int)@plt>
    0x2ce64ba: movzx  esi,al
    0x2ce64bd: mov    rdi,rbp
    0x2ce64c0: call   rbx
    0x2ce64c2: xor    eax,eax
    0x2ce64c4: pop    rbx
    0x2ce64c5: pop    r12
    0x2ce64c7: pop    r14
    0x2ce64c9: pop    r15
    0x2ce64cb: pop    rbp
    0x2ce64cc: ret
    */
    xp2::unimplemented(0x2ce6470);
}

// XP2 pending 0x2ce64d0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::RelicSource (GameCore::Unit::Religion::*)() const"> func, xp2::Specialization<"GameCore::RelicSource">) {
    /* XP2 assembly
    0x2ce64d0: push   r15
    0x2ce64d2: push   r14
    0x2ce64d4: push   rbx
    0x2ce64d5: mov    r15,rdx
    0x2ce64d8: mov    rbx,rsi
    0x2ce64db: mov    r14,rdi
    0x2ce64de: mov    esi,0x1
    0x2ce64e3: mov    edx,0x1
    0x2ce64e8: call   1e5b540 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce64ed: add    rax,r15
    0x2ce64f0: test   bl,0x1
    0x2ce64f3: je     2ce64fd
    0x2ce64f5: mov    rcx,QWORD PTR [rax]
    0x2ce64f8: mov    rbx,QWORD PTR [rcx+rbx*1-0x1]
    0x2ce64fd: mov    rdi,rax
    0x2ce6500: call   rbx
    0x2ce6502: mov    rdi,r14
    0x2ce6505: mov    esi,eax
    0x2ce6507: call   1f64b00 <void GameCore::Lua::Args::pushValue<GameCore::RelicSource>(lua_State*, GameCore::RelicSource)@plt>
    0x2ce650c: mov    eax,0x1
    0x2ce6511: pop    rbx
    0x2ce6512: pop    r14
    0x2ce6514: pop    r15
    0x2ce6516: ret
    */
    xp2::unimplemented(0x2ce64d0);
}

// XP2 pending 0x2ce6530
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Religion::*)(GameCore::RelicSource)"> func, xp2::Specialization<"GameCore::RelicSource">) {
    /* XP2 assembly
    0x2ce6530: push   rbp
    0x2ce6531: push   r15
    0x2ce6533: push   r14
    0x2ce6535: push   r12
    0x2ce6537: push   rbx
    0x2ce6538: mov    r12,rdx
    0x2ce653b: mov    rbx,rsi
    0x2ce653e: mov    r14,rdi
    0x2ce6541: call   1e3b920 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetStartingArgIndex()@plt>
    0x2ce6546: mov    r15d,eax
    0x2ce6549: mov    esi,0x1
    0x2ce654e: mov    edx,0x1
    0x2ce6553: mov    rdi,r14
    0x2ce6556: call   1e5b540 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce655b: mov    rbp,rax
    0x2ce655e: add    rbp,r12
    0x2ce6561: test   bl,0x1
    0x2ce6564: je     2ce656f
    0x2ce6566: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce656a: mov    rbx,QWORD PTR [rax+rbx*1-0x1]
    0x2ce656f: mov    rdi,r14
    0x2ce6572: mov    esi,r15d
    0x2ce6575: call   1e84980 <GameCore::RelicSource GameCore::Lua::Args::toValue<GameCore::RelicSource>(lua_State*, int)@plt>
    0x2ce657a: mov    rdi,rbp
    0x2ce657d: mov    esi,eax
    0x2ce657f: call   rbx
    0x2ce6581: xor    eax,eax
    0x2ce6583: pop    rbx
    0x2ce6584: pop    r12
    0x2ce6586: pop    r14
    0x2ce6588: pop    r15
    0x2ce658a: pop    rbp
    0x2ce658b: ret
    */
    xp2::unimplemented(0x2ce6530);
}

// XP2 pending 0x2ce66c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Unit::RockBand::*)() const"> func, xp2::Specialization<"int">) {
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
    xp2::unimplemented(0x2ce66c0);
}

// XP2 pending 0x2ce6800
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::RockBand::*)() const"> func, xp2::Specialization<"bool">) {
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
    xp2::unimplemented(0x2ce6800);
}

// XP2 pending 0x2d42110
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::WorldBuilder::Manager::*)() const"> func, xp2::Specialization<"bool">) {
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
    xp2::unimplemented(0x2d42110);
}

// XP2 pending 0x2d42150
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::WorldBuilder::Manager::*)(bool)"> func, xp2::Specialization<"bool">) {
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
    xp2::unimplemented(0x2d42150);
}

// XP2 pending 0x2d421c0
int32_t MethodWrapper<xp2::Type<"GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager">>::BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::WorldBuilder::Manager::*)() const"> func, xp2::Specialization<"bool">) {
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
    xp2::unimplemented(0x2d421c0);
}

} // namespace xp2::GameCore::Lua
