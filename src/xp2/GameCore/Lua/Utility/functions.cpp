#include "xp2/GameCore/Lua/Utility/functions.hpp"
#include "xp2/GameCore/Player/CityID.hpp"
#include "xp2/GameCore/Player/DistrictID.hpp"
#include "xp2/GameCore/Player/UnitID.hpp"

namespace xp2::GameCore::Lua::Utility {

// XP2 pending 0x2c9b170
int GetProperty(xp2::Type<"lua_State"> * L, int idx, const GameCore::Lua::Utility::PropertyMap & kPropertiesMap) {
    /* XP2 assembly
    0x2c9b170: push   rbp
    0x2c9b171: push   r14
    0x2c9b173: push   rbx
    0x2c9b174: mov    r14,rdx
    0x2c9b177: mov    ebp,esi
    0x2c9b179: mov    rbx,rdi
    0x2c9b17c: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2c9b181: mov    rdi,rbx
    0x2c9b184: test   eax,eax
    0x2c9b186: je     2c9b1c0
    0x2c9b188: mov    esi,ebp
    0x2c9b18a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2c9b18f: mov    esi,eax
    0x2c9b191: mov    rax,QWORD PTR [r14]
    0x2c9b194: mov    rdi,r14
    0x2c9b197: call   QWORD PTR [rax+0x60]
    0x2c9b19a: mov    rbp,rax
    0x2c9b19d: test   rbp,rbp
    0x2c9b1a0: je     2c9b1f5
    0x2c9b1a2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2c9b1a7: mov    rcx,QWORD PTR [rax]
    0x2c9b1aa: mov    rdi,rax
    0x2c9b1ad: mov    rsi,rbx
    0x2c9b1b0: mov    rdx,rbp
    0x2c9b1b3: call   QWORD PTR [rcx+0xa0]
    0x2c9b1b9: mov    eax,0x1
    0x2c9b1be: jmp    2c9b1f7
    0x2c9b1c0: mov    esi,ebp
    0x2c9b1c2: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2c9b1c7: test   eax,eax
    0x2c9b1c9: je     2c9b1fc
    0x2c9b1cb: mov    rdi,rbx
    0x2c9b1ce: mov    esi,ebp
    0x2c9b1d0: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2c9b1d5: mov    rbp,rax
    0x2c9b1d8: cmp    BYTE PTR [rbp+0x0],0x0
    0x2c9b1dc: je     2c9b1f5
    0x2c9b1de: mov    rax,QWORD PTR [r14]
    0x2c9b1e1: mov    rdi,r14
    0x2c9b1e4: call   QWORD PTR [rax+0x28]
    0x2c9b1e7: mov    rcx,QWORD PTR [rax]
    0x2c9b1ea: mov    rdi,rax
    0x2c9b1ed: mov    rsi,rbp
    0x2c9b1f0: call   QWORD PTR [rcx+0x10]
    0x2c9b1f3: jmp    2c9b18f
    0x2c9b1f5: xor    eax,eax
    0x2c9b1f7: pop    rbx
    0x2c9b1f8: pop    r14
    0x2c9b1fa: pop    rbp
    0x2c9b1fb: ret
    0x2c9b1fc: xor    esi,esi
    0x2c9b1fe: jmp    2c9b191
    */
    xp2::unimplemented(0x2c9b170);
}

// XP2 pending 0x2c9b200
GameCore::Lua::Utility::PropertyResult SetProperty(xp2::Type<"lua_State"> * L, int idx, GameCore::Lua::Utility::PropertyMap & kPropertiesMap, unsigned int * puiKey) {
    /* XP2 assembly
    0x2c9b200: push   rbp
    0x2c9b201: push   r15
    0x2c9b203: push   r14
    0x2c9b205: push   r13
    0x2c9b207: push   r12
    0x2c9b209: push   rbx
    0x2c9b20a: push   rax
    0x2c9b20b: mov    r12,rcx
    0x2c9b20e: mov    r15,rdx
    0x2c9b211: mov    ebx,esi
    0x2c9b213: mov    r14,rdi
    0x2c9b216: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2c9b21b: mov    rdi,r14
    0x2c9b21e: mov    esi,ebx
    0x2c9b220: test   eax,eax
    0x2c9b222: je     2c9b2aa
    0x2c9b228: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2c9b22d: mov    r13d,eax
    0x2c9b230: lea    ecx,[r13+0x1]
    0x2c9b234: mov    eax,0x2
    0x2c9b239: cmp    ecx,0x2
    0x2c9b23c: jb     2c9b303
    0x2c9b242: test   r12,r12
    0x2c9b245: je     2c9b24b
    0x2c9b247: mov    DWORD PTR [r12],r13d
    0x2c9b24b: add    ebx,0x1
    0x2c9b24e: mov    rdi,r14
    0x2c9b251: mov    esi,ebx
    0x2c9b253: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2c9b258: test   eax,eax
    0x2c9b25a: jle    2c9b2e0
    0x2c9b260: mov    rax,QWORD PTR [r15]
    0x2c9b263: xor    edx,edx
    0x2c9b265: xor    ecx,ecx
    0x2c9b267: mov    rdi,r15
    0x2c9b26a: mov    esi,r13d
    0x2c9b26d: call   QWORD PTR [rax+0x150]
    0x2c9b273: mov    r12,rax
    0x2c9b276: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2c9b27b: mov    r13,rax
    0x2c9b27e: mov    rax,QWORD PTR [r13+0x0]
    0x2c9b282: mov    rbp,QWORD PTR [rax+0xb8]
    0x2c9b289: mov    rax,QWORD PTR [r15]
    0x2c9b28c: mov    rdi,r15
    0x2c9b28f: call   QWORD PTR [rax+0x30]
    0x2c9b292: mov    rdi,r13
    0x2c9b295: mov    rsi,r14
    0x2c9b298: mov    rdx,r12
    0x2c9b29b: mov    rcx,rax
    0x2c9b29e: mov    r8d,ebx
    0x2c9b2a1: call   rbp
    0x2c9b2a3: mov    eax,0x3
    0x2c9b2a8: jmp    2c9b303
    0x2c9b2aa: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2c9b2af: test   eax,eax
    0x2c9b2b1: je     2c9b2f7
    0x2c9b2b3: mov    rdi,r14
    0x2c9b2b6: mov    esi,ebx
    0x2c9b2b8: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2c9b2bd: mov    r13,rax
    0x2c9b2c0: cmp    BYTE PTR [r13+0x0],0x0
    0x2c9b2c5: je     2c9b2fe
    0x2c9b2c7: mov    rax,QWORD PTR [r15]
    0x2c9b2ca: mov    rdi,r15
    0x2c9b2cd: call   QWORD PTR [rax+0x30]
    0x2c9b2d0: mov    rdi,rax
    0x2c9b2d3: mov    rsi,r13
    0x2c9b2d6: call   1f2c5c0 <Data::VariantManager::RegisterKey(char const*)@plt>
    0x2c9b2db: jmp    2c9b22d
    0x2c9b2e0: mov    rax,QWORD PTR [r15]
    0x2c9b2e3: mov    rdi,r15
    0x2c9b2e6: mov    esi,r13d
    0x2c9b2e9: call   QWORD PTR [rax+0x148]
    0x2c9b2ef: movzx  eax,al
    0x2c9b2f2: shl    eax,0x2
    0x2c9b2f5: jmp    2c9b303
    0x2c9b2f7: mov    eax,0x2
    0x2c9b2fc: jmp    2c9b303
    0x2c9b2fe: mov    eax,0x1
    0x2c9b303: add    rsp,0x8
    0x2c9b307: pop    rbx
    0x2c9b308: pop    r12
    0x2c9b30a: pop    r13
    0x2c9b30c: pop    r14
    0x2c9b30e: pop    r15
    0x2c9b310: pop    rbp
    0x2c9b311: ret
    */
    xp2::unimplemented(0x2c9b200);
}

// XP2 pending 0x2ce78a0
void DumpCallStack(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2ce78a0: ret
    */
    xp2::unimplemented(0x2ce78a0);
}

// XP2 pending 0x2ce78b0
bool CallHook(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, bool & value) {
    /* XP2 assembly
    0x2ce78b0: push   rbp
    0x2ce78b1: push   r15
    0x2ce78b3: push   r14
    0x2ce78b5: push   r13
    0x2ce78b7: push   r12
    0x2ce78b9: push   rbx
    0x2ce78ba: push   rax
    0x2ce78bb: mov    r14,rcx
    0x2ce78be: mov    r15,rdx
    0x2ce78c1: mov    r12,rsi
    0x2ce78c4: mov    r13,rdi
    0x2ce78c7: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce78cc: mov    rcx,QWORD PTR [rax]
    0x2ce78cf: mov    rdi,rax
    0x2ce78d2: call   QWORD PTR [rcx+0x30]
    0x2ce78d5: mov    ebx,eax
    0x2ce78d7: test   bl,bl
    0x2ce78d9: je     2ce78e9
    0x2ce78db: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce78e0: mov    rcx,QWORD PTR [rax]
    0x2ce78e3: mov    rdi,rax
    0x2ce78e6: call   QWORD PTR [rcx+0x38]
    0x2ce78e9: mov    rax,QWORD PTR [r13+0x0]
    0x2ce78ed: mov    rdi,r13
    0x2ce78f0: mov    rsi,r12
    0x2ce78f3: mov    rdx,r15
    0x2ce78f6: mov    rcx,r14
    0x2ce78f9: call   QWORD PTR [rax+0x60]
    0x2ce78fc: mov    ebp,eax
    0x2ce78fe: test   bl,bl
    0x2ce7900: je     2ce7910
    0x2ce7902: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7907: mov    rcx,QWORD PTR [rax]
    0x2ce790a: mov    rdi,rax
    0x2ce790d: call   QWORD PTR [rcx+0x40]
    0x2ce7910: mov    eax,ebp
    0x2ce7912: add    rsp,0x8
    0x2ce7916: pop    rbx
    0x2ce7917: pop    r12
    0x2ce7919: pop    r13
    0x2ce791b: pop    r14
    0x2ce791d: pop    r15
    0x2ce791f: pop    rbp
    0x2ce7920: ret
    */
    xp2::unimplemented(0x2ce78b0);
}

// XP2 pending 0x2ce7930
bool CallProcessor(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, xp2::Type<"Data::TypedVariantMap"> & value) {
    /* XP2 assembly
    0x2ce7930: push   rbp
    0x2ce7931: push   r15
    0x2ce7933: push   r14
    0x2ce7935: push   r13
    0x2ce7937: push   r12
    0x2ce7939: push   rbx
    0x2ce793a: push   rax
    0x2ce793b: mov    r14,rcx
    0x2ce793e: mov    r15,rdx
    0x2ce7941: mov    r12,rsi
    0x2ce7944: mov    r13,rdi
    0x2ce7947: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce794c: mov    rcx,QWORD PTR [rax]
    0x2ce794f: mov    rdi,rax
    0x2ce7952: call   QWORD PTR [rcx+0x30]
    0x2ce7955: mov    ebx,eax
    0x2ce7957: test   bl,bl
    0x2ce7959: je     2ce7969
    0x2ce795b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7960: mov    rcx,QWORD PTR [rax]
    0x2ce7963: mov    rdi,rax
    0x2ce7966: call   QWORD PTR [rcx+0x38]
    0x2ce7969: mov    rax,QWORD PTR [r13+0x0]
    0x2ce796d: mov    rdi,r13
    0x2ce7970: mov    rsi,r12
    0x2ce7973: mov    rdx,r15
    0x2ce7976: mov    rcx,r14
    0x2ce7979: call   QWORD PTR [rax+0x68]
    0x2ce797c: mov    ebp,eax
    0x2ce797e: test   bl,bl
    0x2ce7980: je     2ce7990
    0x2ce7982: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7987: mov    rcx,QWORD PTR [rax]
    0x2ce798a: mov    rdi,rax
    0x2ce798d: call   QWORD PTR [rcx+0x40]
    0x2ce7990: mov    eax,ebp
    0x2ce7992: add    rsp,0x8
    0x2ce7996: pop    rbx
    0x2ce7997: pop    r12
    0x2ce7999: pop    r13
    0x2ce799b: pop    r14
    0x2ce799d: pop    r15
    0x2ce799f: pop    rbp
    0x2ce79a0: ret
    */
    xp2::unimplemented(0x2ce7930);
}

// XP2 pending 0x2ce79b0
bool CallTestAll(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, bool & value) {
    /* XP2 assembly
    0x2ce79b0: push   rbp
    0x2ce79b1: push   r15
    0x2ce79b3: push   r14
    0x2ce79b5: push   r13
    0x2ce79b7: push   r12
    0x2ce79b9: push   rbx
    0x2ce79ba: push   rax
    0x2ce79bb: mov    r14,rcx
    0x2ce79be: mov    r15,rdx
    0x2ce79c1: mov    r12,rsi
    0x2ce79c4: mov    r13,rdi
    0x2ce79c7: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce79cc: mov    rcx,QWORD PTR [rax]
    0x2ce79cf: mov    rdi,rax
    0x2ce79d2: call   QWORD PTR [rcx+0x30]
    0x2ce79d5: mov    ebx,eax
    0x2ce79d7: test   bl,bl
    0x2ce79d9: je     2ce79e9
    0x2ce79db: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce79e0: mov    rcx,QWORD PTR [rax]
    0x2ce79e3: mov    rdi,rax
    0x2ce79e6: call   QWORD PTR [rcx+0x38]
    0x2ce79e9: mov    rax,QWORD PTR [r13+0x0]
    0x2ce79ed: mov    rdi,r13
    0x2ce79f0: mov    rsi,r12
    0x2ce79f3: mov    rdx,r15
    0x2ce79f6: mov    rcx,r14
    0x2ce79f9: call   QWORD PTR [rax+0x80]
    0x2ce79ff: mov    ebp,eax
    0x2ce7a01: test   bl,bl
    0x2ce7a03: je     2ce7a13
    0x2ce7a05: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7a0a: mov    rcx,QWORD PTR [rax]
    0x2ce7a0d: mov    rdi,rax
    0x2ce7a10: call   QWORD PTR [rcx+0x40]
    0x2ce7a13: mov    eax,ebp
    0x2ce7a15: add    rsp,0x8
    0x2ce7a19: pop    rbx
    0x2ce7a1a: pop    r12
    0x2ce7a1c: pop    r13
    0x2ce7a1e: pop    r14
    0x2ce7a20: pop    r15
    0x2ce7a22: pop    rbp
    0x2ce7a23: ret
    */
    xp2::unimplemented(0x2ce79b0);
}

// XP2 pending 0x2ce7a30
bool CallTestAny(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, bool & value) {
    /* XP2 assembly
    0x2ce7a30: push   rbp
    0x2ce7a31: push   r15
    0x2ce7a33: push   r14
    0x2ce7a35: push   r13
    0x2ce7a37: push   r12
    0x2ce7a39: push   rbx
    0x2ce7a3a: push   rax
    0x2ce7a3b: mov    r14,rcx
    0x2ce7a3e: mov    r15,rdx
    0x2ce7a41: mov    r12,rsi
    0x2ce7a44: mov    r13,rdi
    0x2ce7a47: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7a4c: mov    rcx,QWORD PTR [rax]
    0x2ce7a4f: mov    rdi,rax
    0x2ce7a52: call   QWORD PTR [rcx+0x30]
    0x2ce7a55: mov    ebx,eax
    0x2ce7a57: test   bl,bl
    0x2ce7a59: je     2ce7a69
    0x2ce7a5b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7a60: mov    rcx,QWORD PTR [rax]
    0x2ce7a63: mov    rdi,rax
    0x2ce7a66: call   QWORD PTR [rcx+0x38]
    0x2ce7a69: mov    rax,QWORD PTR [r13+0x0]
    0x2ce7a6d: mov    rdi,r13
    0x2ce7a70: mov    rsi,r12
    0x2ce7a73: mov    rdx,r15
    0x2ce7a76: mov    rcx,r14
    0x2ce7a79: call   QWORD PTR [rax+0x88]
    0x2ce7a7f: mov    ebp,eax
    0x2ce7a81: test   bl,bl
    0x2ce7a83: je     2ce7a93
    0x2ce7a85: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7a8a: mov    rcx,QWORD PTR [rax]
    0x2ce7a8d: mov    rdi,rax
    0x2ce7a90: call   QWORD PTR [rcx+0x40]
    0x2ce7a93: mov    eax,ebp
    0x2ce7a95: add    rsp,0x8
    0x2ce7a99: pop    rbx
    0x2ce7a9a: pop    r12
    0x2ce7a9c: pop    r13
    0x2ce7a9e: pop    r14
    0x2ce7aa0: pop    r15
    0x2ce7aa2: pop    rbp
    0x2ce7aa3: ret
    */
    xp2::unimplemented(0x2ce7a30);
}

// XP2 pending 0x2ce7ab0
bool CallAccumulator(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, int & value) {
    /* XP2 assembly
    0x2ce7ab0: push   rbp
    0x2ce7ab1: push   r15
    0x2ce7ab3: push   r14
    0x2ce7ab5: push   r13
    0x2ce7ab7: push   r12
    0x2ce7ab9: push   rbx
    0x2ce7aba: push   rax
    0x2ce7abb: mov    r14,rcx
    0x2ce7abe: mov    r15,rdx
    0x2ce7ac1: mov    r12,rsi
    0x2ce7ac4: mov    r13,rdi
    0x2ce7ac7: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7acc: mov    rcx,QWORD PTR [rax]
    0x2ce7acf: mov    rdi,rax
    0x2ce7ad2: call   QWORD PTR [rcx+0x30]
    0x2ce7ad5: mov    ebx,eax
    0x2ce7ad7: test   bl,bl
    0x2ce7ad9: je     2ce7ae9
    0x2ce7adb: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7ae0: mov    rcx,QWORD PTR [rax]
    0x2ce7ae3: mov    rdi,rax
    0x2ce7ae6: call   QWORD PTR [rcx+0x38]
    0x2ce7ae9: mov    rax,QWORD PTR [r13+0x0]
    0x2ce7aed: mov    rdi,r13
    0x2ce7af0: mov    rsi,r12
    0x2ce7af3: mov    rdx,r15
    0x2ce7af6: mov    rcx,r14
    0x2ce7af9: call   QWORD PTR [rax+0x70]
    0x2ce7afc: mov    ebp,eax
    0x2ce7afe: test   bl,bl
    0x2ce7b00: je     2ce7b10
    0x2ce7b02: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7b07: mov    rcx,QWORD PTR [rax]
    0x2ce7b0a: mov    rdi,rax
    0x2ce7b0d: call   QWORD PTR [rcx+0x40]
    0x2ce7b10: mov    eax,ebp
    0x2ce7b12: add    rsp,0x8
    0x2ce7b16: pop    rbx
    0x2ce7b17: pop    r12
    0x2ce7b19: pop    r13
    0x2ce7b1b: pop    r14
    0x2ce7b1d: pop    r15
    0x2ce7b1f: pop    rbp
    0x2ce7b20: ret
    */
    xp2::unimplemented(0x2ce7ab0);
}

// XP2 pending 0x2ce7b30
bool CallAccumulator(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, float & value) {
    /* XP2 assembly
    0x2ce7b30: push   rbp
    0x2ce7b31: push   r15
    0x2ce7b33: push   r14
    0x2ce7b35: push   r13
    0x2ce7b37: push   r12
    0x2ce7b39: push   rbx
    0x2ce7b3a: push   rax
    0x2ce7b3b: mov    r14,rcx
    0x2ce7b3e: mov    r15,rdx
    0x2ce7b41: mov    r12,rsi
    0x2ce7b44: mov    r13,rdi
    0x2ce7b47: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7b4c: mov    rcx,QWORD PTR [rax]
    0x2ce7b4f: mov    rdi,rax
    0x2ce7b52: call   QWORD PTR [rcx+0x30]
    0x2ce7b55: mov    ebx,eax
    0x2ce7b57: test   bl,bl
    0x2ce7b59: je     2ce7b69
    0x2ce7b5b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7b60: mov    rcx,QWORD PTR [rax]
    0x2ce7b63: mov    rdi,rax
    0x2ce7b66: call   QWORD PTR [rcx+0x38]
    0x2ce7b69: mov    rax,QWORD PTR [r13+0x0]
    0x2ce7b6d: mov    rdi,r13
    0x2ce7b70: mov    rsi,r12
    0x2ce7b73: mov    rdx,r15
    0x2ce7b76: mov    rcx,r14
    0x2ce7b79: call   QWORD PTR [rax+0x78]
    0x2ce7b7c: mov    ebp,eax
    0x2ce7b7e: test   bl,bl
    0x2ce7b80: je     2ce7b90
    0x2ce7b82: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7b87: mov    rcx,QWORD PTR [rax]
    0x2ce7b8a: mov    rdi,rax
    0x2ce7b8d: call   QWORD PTR [rcx+0x40]
    0x2ce7b90: mov    eax,ebp
    0x2ce7b92: add    rsp,0x8
    0x2ce7b96: pop    rbx
    0x2ce7b97: pop    r12
    0x2ce7b99: pop    r13
    0x2ce7b9b: pop    r14
    0x2ce7b9d: pop    r15
    0x2ce7b9f: pop    rbp
    0x2ce7ba0: ret
    */
    xp2::unimplemented(0x2ce7b30);
}

// XP2 pending 0x2ce7bb0
bool SendLuaEvent(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, xp2::Type<"GameCore::Interfaces::IScriptSystem1::EventTarget"> eTarget, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args) {
    /* XP2 assembly
    0x2ce7bb0: push   rbp
    0x2ce7bb1: push   r15
    0x2ce7bb3: push   r14
    0x2ce7bb5: push   r12
    0x2ce7bb7: push   rbx
    0x2ce7bb8: mov    r14,rcx
    0x2ce7bbb: mov    r15,rdx
    0x2ce7bbe: mov    r12d,esi
    0x2ce7bc1: mov    rbp,rdi
    0x2ce7bc4: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7bc9: mov    rcx,QWORD PTR [rax]
    0x2ce7bcc: mov    rdi,rax
    0x2ce7bcf: call   QWORD PTR [rcx+0x30]
    0x2ce7bd2: mov    ebx,eax
    0x2ce7bd4: test   bl,bl
    0x2ce7bd6: je     2ce7be6
    0x2ce7bd8: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7bdd: mov    rcx,QWORD PTR [rax]
    0x2ce7be0: mov    rdi,rax
    0x2ce7be3: call   QWORD PTR [rcx+0x38]
    0x2ce7be6: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce7bea: mov    rdi,rbp
    0x2ce7bed: mov    esi,r12d
    0x2ce7bf0: mov    rdx,r15
    0x2ce7bf3: mov    rcx,r14
    0x2ce7bf6: call   QWORD PTR [rax+0x90]
    0x2ce7bfc: mov    ebp,eax
    0x2ce7bfe: test   bl,bl
    0x2ce7c00: je     2ce7c10
    0x2ce7c02: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2ce7c07: mov    rcx,QWORD PTR [rax]
    0x2ce7c0a: mov    rdi,rax
    0x2ce7c0d: call   QWORD PTR [rcx+0x40]
    0x2ce7c10: mov    eax,ebp
    0x2ce7c12: pop    rbx
    0x2ce7c13: pop    r12
    0x2ce7c15: pop    r14
    0x2ce7c17: pop    r15
    0x2ce7c19: pop    rbp
    0x2ce7c1a: ret
    */
    xp2::unimplemented(0x2ce7bb0);
}

// XP2 pending 0x2ce7c20
bool GetPlotIndex(xp2::Type<"lua_State"> * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    /* XP2 assembly
    0x2ce7c20: jmp    1ea7d50 <GameCore::Lua::IMapPlot::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    */
    xp2::unimplemented(0x2ce7c20);
}

// XP2 pending 0x2ce7c30
bool GetPlotLocation(xp2::Type<"lua_State"> * L, GameCore::PlotCoord * pPlotLocation, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    /* XP2 assembly
    0x2ce7c30: jmp    1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    */
    xp2::unimplemented(0x2ce7c30);
}

// XP2 pending 0x2ce7c40
bool GetPlotInstance(xp2::Type<"lua_State"> * L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    /* XP2 assembly
    0x2ce7c40: jmp    1e1f420 <GameCore::Lua::IMapPlot::GetPlotInstance(lua_State*, GameCore::Map::Plot::Instance const**, int, int, int*)@plt>
    */
    xp2::unimplemented(0x2ce7c40);
}

// XP2 pending 0x2ce7c50
GameCore::Unit::Instance * GetUnitInstance(xp2::Type<"lua_State"> * L, int iParamIndex) {
    /* XP2 assembly
    0x2ce7c50: push   rbp
    0x2ce7c51: push   r14
    0x2ce7c53: push   rbx
    0x2ce7c54: sub    rsp,0x10
    0x2ce7c58: mov    ebp,esi
    0x2ce7c5a: mov    rbx,rdi
    0x2ce7c5d: call   1ece8e0 <GameCore::Lua::IUnit::GetTypeName()@plt>
    0x2ce7c62: mov    rdi,rbx
    0x2ce7c65: mov    esi,ebp
    0x2ce7c67: mov    rdx,rax
    0x2ce7c6a: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce7c6f: test   al,al
    0x2ce7c71: je     2ce7c8a
    0x2ce7c73: mov    edx,0x1
    0x2ce7c78: mov    rdi,rbx
    0x2ce7c7b: mov    esi,ebp
    0x2ce7c7d: add    rsp,0x10
    0x2ce7c81: pop    rbx
    0x2ce7c82: pop    r14
    0x2ce7c84: pop    rbp
    0x2ce7c85: jmp    1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce7c8a: lea    r14,[rsp+0x8]
    0x2ce7c8f: mov    rdi,r14
    0x2ce7c92: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ce7c97: mov    rdi,rbx
    0x2ce7c9a: mov    rsi,r14
    0x2ce7c9d: mov    edx,ebp
    0x2ce7c9f: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ce7ca4: test   al,al
    0x2ce7ca6: je     2ce7cf8
    0x2ce7ca8: lea    rdi,[rsp+0x8]
    0x2ce7cad: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce7cb2: test   al,al
    0x2ce7cb4: je     2ce7cf8
    0x2ce7cb6: lea    rdi,[rsp+0x8]
    0x2ce7cbb: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2ce7cc0: cmp    eax,0x1
    0x2ce7cc3: jne    2ce7cf8
    0x2ce7cc5: lea    rbx,[rsp+0x8]
    0x2ce7cca: mov    rdi,rbx
    0x2ce7ccd: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2ce7cd2: mov    edi,eax
    0x2ce7cd4: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce7cd9: mov    rdi,rax
    0x2ce7cdc: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2ce7ce1: mov    rbp,rax
    0x2ce7ce4: mov    rdi,rbx
    0x2ce7ce7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce7cec: mov    rdi,rbp
    0x2ce7cef: mov    esi,eax
    0x2ce7cf1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2ce7cf6: jmp    2ce7cfa
    0x2ce7cf8: xor    eax,eax
    0x2ce7cfa: add    rsp,0x10
    0x2ce7cfe: pop    rbx
    0x2ce7cff: pop    r14
    0x2ce7d01: pop    rbp
    0x2ce7d02: ret
    */
    xp2::unimplemented(0x2ce7c50);
}

// XP2 pending 0x2ce7d10
GameCore::Player::UnitID GetUnitID(xp2::Type<"lua_State"> * L, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    /* XP2 assembly
    0x2ce7d10: push   rbp
    0x2ce7d11: push   r15
    0x2ce7d13: push   r14
    0x2ce7d15: push   r13
    0x2ce7d17: push   r12
    0x2ce7d19: push   rbx
    0x2ce7d1a: push   rax
    0x2ce7d1b: mov    r15,r8
    0x2ce7d1e: mov    r13d,ecx
    0x2ce7d21: mov    ebx,edx
    0x2ce7d23: mov    r12,rsi
    0x2ce7d26: mov    r14,rdi
    0x2ce7d29: call   1ece8e0 <GameCore::Lua::IUnit::GetTypeName()@plt>
    0x2ce7d2e: mov    rdi,r12
    0x2ce7d31: mov    esi,ebx
    0x2ce7d33: mov    rdx,rax
    0x2ce7d36: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce7d3b: test   al,al
    0x2ce7d3d: je     2ce7d72
    0x2ce7d3f: mov    edx,0x1
    0x2ce7d44: mov    rdi,r12
    0x2ce7d47: mov    esi,ebx
    0x2ce7d49: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce7d4e: test   r15,r15
    0x2ce7d51: je     2ce7d59
    0x2ce7d53: add    ebx,0x1
    0x2ce7d56: mov    DWORD PTR [r15],ebx
    0x2ce7d59: test   rax,rax
    0x2ce7d5c: je     2ce7e12
    0x2ce7d62: mov    rdi,r14
    0x2ce7d65: mov    rsi,rax
    0x2ce7d68: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2ce7d6d: jmp    2ce7e1a
    0x2ce7d72: mov    rbp,rsp
    0x2ce7d75: mov    rdi,rbp
    0x2ce7d78: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ce7d7d: mov    rdi,r12
    0x2ce7d80: mov    rsi,rbp
    0x2ce7d83: mov    edx,ebx
    0x2ce7d85: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ce7d8a: test   al,al
    0x2ce7d8c: je     2ce7dc9
    0x2ce7d8e: test   r15,r15
    0x2ce7d91: je     2ce7d99
    0x2ce7d93: add    ebx,0x1
    0x2ce7d96: mov    DWORD PTR [r15],ebx
    0x2ce7d99: mov    rdi,rsp
    0x2ce7d9c: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce7da1: test   al,al
    0x2ce7da3: je     2ce7e12
    0x2ce7da5: mov    rdi,rsp
    0x2ce7da8: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2ce7dad: cmp    eax,0x1
    0x2ce7db0: jne    2ce7e12
    0x2ce7db2: mov    rbx,rsp
    0x2ce7db5: mov    rdi,rbx
    0x2ce7db8: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2ce7dbd: mov    ebp,eax
    0x2ce7dbf: mov    rdi,rbx
    0x2ce7dc2: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce7dc7: jmp    2ce7e04
    0x2ce7dc9: mov    rdi,r12
    0x2ce7dcc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce7dd1: mov    ecx,0x1
    0x2ce7dd6: sub    ecx,ebx
    0x2ce7dd8: sub    ecx,r13d
    0x2ce7ddb: add    ecx,eax
    0x2ce7ddd: cmp    ecx,0x2
    0x2ce7de0: jne    2ce7e12
    0x2ce7de2: mov    rdi,r12
    0x2ce7de5: mov    esi,ebx
    0x2ce7de7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce7dec: mov    ebp,eax
    0x2ce7dee: lea    esi,[rbx+0x1]
    0x2ce7df1: mov    rdi,r12
    0x2ce7df4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce7df9: test   r15,r15
    0x2ce7dfc: je     2ce7e04
    0x2ce7dfe: add    ebx,0x2
    0x2ce7e01: mov    DWORD PTR [r15],ebx
    0x2ce7e04: mov    rdi,r14
    0x2ce7e07: mov    esi,ebp
    0x2ce7e09: mov    edx,eax
    0x2ce7e0b: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce7e10: jmp    2ce7e1a
    0x2ce7e12: mov    rdi,r14
    0x2ce7e15: call   1f3c1d0 <GameCore::Player::UnitID::UnitID()@plt>
    0x2ce7e1a: mov    rax,r14
    0x2ce7e1d: add    rsp,0x8
    0x2ce7e21: pop    rbx
    0x2ce7e22: pop    r12
    0x2ce7e24: pop    r13
    0x2ce7e26: pop    r14
    0x2ce7e28: pop    r15
    0x2ce7e2a: pop    rbp
    0x2ce7e2b: ret
    */
    xp2::unimplemented(0x2ce7d10);
}

// XP2 pending 0x2ce7e30
GameCore::District::Instance * GetDistrictInstance(xp2::Type<"lua_State"> * L, int iParamIndex) {
    /* XP2 assembly
    0x2ce7e30: push   rbp
    0x2ce7e31: push   r14
    0x2ce7e33: push   rbx
    0x2ce7e34: sub    rsp,0x10
    0x2ce7e38: mov    ebp,esi
    0x2ce7e3a: mov    rbx,rdi
    0x2ce7e3d: call   1fa0ff0 <GameCore::Lua::IDistrict::GetTypeName()@plt>
    0x2ce7e42: mov    rdi,rbx
    0x2ce7e45: mov    esi,ebp
    0x2ce7e47: mov    rdx,rax
    0x2ce7e4a: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce7e4f: test   al,al
    0x2ce7e51: je     2ce7e6a
    0x2ce7e53: mov    edx,0x1
    0x2ce7e58: mov    rdi,rbx
    0x2ce7e5b: mov    esi,ebp
    0x2ce7e5d: add    rsp,0x10
    0x2ce7e61: pop    rbx
    0x2ce7e62: pop    r14
    0x2ce7e64: pop    rbp
    0x2ce7e65: jmp    1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce7e6a: lea    r14,[rsp+0x8]
    0x2ce7e6f: mov    rdi,r14
    0x2ce7e72: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ce7e77: mov    rdi,rbx
    0x2ce7e7a: mov    rsi,r14
    0x2ce7e7d: mov    edx,ebp
    0x2ce7e7f: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ce7e84: test   al,al
    0x2ce7e86: je     2ce7ed8
    0x2ce7e88: lea    rdi,[rsp+0x8]
    0x2ce7e8d: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce7e92: test   al,al
    0x2ce7e94: je     2ce7ed8
    0x2ce7e96: lea    rdi,[rsp+0x8]
    0x2ce7e9b: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2ce7ea0: cmp    eax,0x3
    0x2ce7ea3: jne    2ce7ed8
    0x2ce7ea5: lea    rbx,[rsp+0x8]
    0x2ce7eaa: mov    rdi,rbx
    0x2ce7ead: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2ce7eb2: mov    edi,eax
    0x2ce7eb4: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce7eb9: mov    rdi,rax
    0x2ce7ebc: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2ce7ec1: mov    rbp,rax
    0x2ce7ec4: mov    rdi,rbx
    0x2ce7ec7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce7ecc: mov    rdi,rbp
    0x2ce7ecf: mov    esi,eax
    0x2ce7ed1: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x2ce7ed6: jmp    2ce7eda
    0x2ce7ed8: xor    eax,eax
    0x2ce7eda: add    rsp,0x10
    0x2ce7ede: pop    rbx
    0x2ce7edf: pop    r14
    0x2ce7ee1: pop    rbp
    0x2ce7ee2: ret
    */
    xp2::unimplemented(0x2ce7e30);
}

// XP2 pending 0x2ce7ef0
GameCore::Player::DistrictID GetDistrictID(xp2::Type<"lua_State"> * L, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    /* XP2 assembly
    0x2ce7ef0: push   rbp
    0x2ce7ef1: push   r15
    0x2ce7ef3: push   r14
    0x2ce7ef5: push   r13
    0x2ce7ef7: push   r12
    0x2ce7ef9: push   rbx
    0x2ce7efa: push   rax
    0x2ce7efb: mov    r15,r8
    0x2ce7efe: mov    ebp,ecx
    0x2ce7f00: mov    ebx,edx
    0x2ce7f02: mov    r12,rsi
    0x2ce7f05: mov    r14,rdi
    0x2ce7f08: xor    edx,edx
    0x2ce7f0a: mov    rdi,r12
    0x2ce7f0d: mov    esi,ebx
    0x2ce7f0f: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce7f14: test   rax,rax
    0x2ce7f17: je     2ce7f34
    0x2ce7f19: test   r15,r15
    0x2ce7f1c: je     2ce7f24
    0x2ce7f1e: add    ebx,0x1
    0x2ce7f21: mov    DWORD PTR [r15],ebx
    0x2ce7f24: mov    rdi,r14
    0x2ce7f27: mov    rsi,rax
    0x2ce7f2a: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2ce7f2f: jmp    2ce8007
    0x2ce7f34: xor    edx,edx
    0x2ce7f36: mov    rdi,r12
    0x2ce7f39: mov    esi,ebx
    0x2ce7f3b: call   1fa9600 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce7f40: test   rax,rax
    0x2ce7f43: je     2ce7f60
    0x2ce7f45: test   r15,r15
    0x2ce7f48: je     2ce7f50
    0x2ce7f4a: add    ebx,0x1
    0x2ce7f4d: mov    DWORD PTR [r15],ebx
    0x2ce7f50: mov    rdi,r14
    0x2ce7f53: mov    rsi,rax
    0x2ce7f56: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x2ce7f5b: jmp    2ce8007
    0x2ce7f60: mov    r13,rsp
    0x2ce7f63: mov    rdi,r13
    0x2ce7f66: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ce7f6b: mov    rdi,r12
    0x2ce7f6e: mov    rsi,r13
    0x2ce7f71: mov    edx,ebx
    0x2ce7f73: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ce7f78: test   al,al
    0x2ce7f7a: je     2ce7fb7
    0x2ce7f7c: test   r15,r15
    0x2ce7f7f: je     2ce7f87
    0x2ce7f81: add    ebx,0x1
    0x2ce7f84: mov    DWORD PTR [r15],ebx
    0x2ce7f87: mov    rdi,rsp
    0x2ce7f8a: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce7f8f: test   al,al
    0x2ce7f91: je     2ce7fff
    0x2ce7f93: mov    rdi,rsp
    0x2ce7f96: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2ce7f9b: cmp    eax,0x3
    0x2ce7f9e: jne    2ce7fff
    0x2ce7fa0: mov    rbx,rsp
    0x2ce7fa3: mov    rdi,rbx
    0x2ce7fa6: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2ce7fab: mov    ebp,eax
    0x2ce7fad: mov    rdi,rbx
    0x2ce7fb0: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce7fb5: jmp    2ce7ff1
    0x2ce7fb7: mov    rdi,r12
    0x2ce7fba: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce7fbf: mov    ecx,0x1
    0x2ce7fc4: sub    ecx,ebx
    0x2ce7fc6: sub    ecx,ebp
    0x2ce7fc8: add    ecx,eax
    0x2ce7fca: cmp    ecx,0x2
    0x2ce7fcd: jne    2ce7fff
    0x2ce7fcf: mov    rdi,r12
    0x2ce7fd2: mov    esi,ebx
    0x2ce7fd4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce7fd9: mov    ebp,eax
    0x2ce7fdb: lea    esi,[rbx+0x1]
    0x2ce7fde: mov    rdi,r12
    0x2ce7fe1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce7fe6: test   r15,r15
    0x2ce7fe9: je     2ce7ff1
    0x2ce7feb: add    ebx,0x2
    0x2ce7fee: mov    DWORD PTR [r15],ebx
    0x2ce7ff1: mov    rdi,r14
    0x2ce7ff4: mov    esi,ebp
    0x2ce7ff6: mov    edx,eax
    0x2ce7ff8: call   1fb84a0 <GameCore::Player::DistrictID::DistrictID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce7ffd: jmp    2ce8007
    0x2ce7fff: mov    rdi,r14
    0x2ce8002: call   1e9c450 <GameCore::Player::DistrictID::DistrictID()@plt>
    0x2ce8007: mov    rax,r14
    0x2ce800a: add    rsp,0x8
    0x2ce800e: pop    rbx
    0x2ce800f: pop    r12
    0x2ce8011: pop    r13
    0x2ce8013: pop    r14
    0x2ce8015: pop    r15
    0x2ce8017: pop    rbp
    0x2ce8018: ret
    */
    xp2::unimplemented(0x2ce7ef0);
}

// XP2 pending 0x2ce8020
GameCore::City::Instance * GetCityInstance(xp2::Type<"lua_State"> * L, int iParamIndex) {
    /* XP2 assembly
    0x2ce8020: push   rbp
    0x2ce8021: push   r14
    0x2ce8023: push   rbx
    0x2ce8024: sub    rsp,0x10
    0x2ce8028: mov    ebp,esi
    0x2ce802a: mov    rbx,rdi
    0x2ce802d: call   1ee6c70 <GameCore::Lua::ICity::GetTypeName()@plt>
    0x2ce8032: mov    rdi,rbx
    0x2ce8035: mov    esi,ebp
    0x2ce8037: mov    rdx,rax
    0x2ce803a: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce803f: test   al,al
    0x2ce8041: je     2ce805a
    0x2ce8043: mov    edx,0x1
    0x2ce8048: mov    rdi,rbx
    0x2ce804b: mov    esi,ebp
    0x2ce804d: add    rsp,0x10
    0x2ce8051: pop    rbx
    0x2ce8052: pop    r14
    0x2ce8054: pop    rbp
    0x2ce8055: jmp    1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce805a: lea    r14,[rsp+0x8]
    0x2ce805f: mov    rdi,r14
    0x2ce8062: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ce8067: mov    rdi,rbx
    0x2ce806a: mov    rsi,r14
    0x2ce806d: mov    edx,ebp
    0x2ce806f: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ce8074: test   al,al
    0x2ce8076: je     2ce80c8
    0x2ce8078: lea    rdi,[rsp+0x8]
    0x2ce807d: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce8082: test   al,al
    0x2ce8084: je     2ce80c8
    0x2ce8086: lea    rdi,[rsp+0x8]
    0x2ce808b: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2ce8090: cmp    eax,0x2
    0x2ce8093: jne    2ce80c8
    0x2ce8095: lea    rbx,[rsp+0x8]
    0x2ce809a: mov    rdi,rbx
    0x2ce809d: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2ce80a2: mov    edi,eax
    0x2ce80a4: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce80a9: mov    rdi,rax
    0x2ce80ac: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2ce80b1: mov    rbp,rax
    0x2ce80b4: mov    rdi,rbx
    0x2ce80b7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce80bc: mov    rdi,rbp
    0x2ce80bf: mov    esi,eax
    0x2ce80c1: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2ce80c6: jmp    2ce80ca
    0x2ce80c8: xor    eax,eax
    0x2ce80ca: add    rsp,0x10
    0x2ce80ce: pop    rbx
    0x2ce80cf: pop    r14
    0x2ce80d1: pop    rbp
    0x2ce80d2: ret
    */
    xp2::unimplemented(0x2ce8020);
}

// XP2 pending 0x2ce80e0
GameCore::Player::CityID GetCityID(xp2::Type<"lua_State"> * L, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    /* XP2 assembly
    0x2ce80e0: push   rbp
    0x2ce80e1: push   r15
    0x2ce80e3: push   r14
    0x2ce80e5: push   r13
    0x2ce80e7: push   r12
    0x2ce80e9: push   rbx
    0x2ce80ea: push   rax
    0x2ce80eb: mov    r15,r8
    0x2ce80ee: mov    ebp,ecx
    0x2ce80f0: mov    ebx,edx
    0x2ce80f2: mov    r12,rsi
    0x2ce80f5: mov    r14,rdi
    0x2ce80f8: xor    edx,edx
    0x2ce80fa: mov    rdi,r12
    0x2ce80fd: mov    esi,ebx
    0x2ce80ff: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce8104: test   rax,rax
    0x2ce8107: je     2ce8124
    0x2ce8109: test   r15,r15
    0x2ce810c: je     2ce8114
    0x2ce810e: add    ebx,0x1
    0x2ce8111: mov    DWORD PTR [r15],ebx
    0x2ce8114: mov    rdi,r14
    0x2ce8117: mov    rsi,rax
    0x2ce811a: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2ce811f: jmp    2ce81f7
    0x2ce8124: xor    edx,edx
    0x2ce8126: mov    rdi,r12
    0x2ce8129: mov    esi,ebx
    0x2ce812b: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce8130: test   rax,rax
    0x2ce8133: je     2ce8150
    0x2ce8135: test   r15,r15
    0x2ce8138: je     2ce8140
    0x2ce813a: add    ebx,0x1
    0x2ce813d: mov    DWORD PTR [r15],ebx
    0x2ce8140: mov    rdi,r14
    0x2ce8143: mov    rsi,rax
    0x2ce8146: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2ce814b: jmp    2ce81f7
    0x2ce8150: mov    r13,rsp
    0x2ce8153: mov    rdi,r13
    0x2ce8156: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ce815b: mov    rdi,r12
    0x2ce815e: mov    rsi,r13
    0x2ce8161: mov    edx,ebx
    0x2ce8163: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2ce8168: test   al,al
    0x2ce816a: je     2ce81a7
    0x2ce816c: test   r15,r15
    0x2ce816f: je     2ce8177
    0x2ce8171: add    ebx,0x1
    0x2ce8174: mov    DWORD PTR [r15],ebx
    0x2ce8177: mov    rdi,rsp
    0x2ce817a: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce817f: test   al,al
    0x2ce8181: je     2ce81ef
    0x2ce8183: mov    rdi,rsp
    0x2ce8186: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2ce818b: cmp    eax,0x2
    0x2ce818e: jne    2ce81ef
    0x2ce8190: mov    rbx,rsp
    0x2ce8193: mov    rdi,rbx
    0x2ce8196: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2ce819b: mov    ebp,eax
    0x2ce819d: mov    rdi,rbx
    0x2ce81a0: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce81a5: jmp    2ce81e1
    0x2ce81a7: mov    rdi,r12
    0x2ce81aa: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce81af: mov    ecx,0x1
    0x2ce81b4: sub    ecx,ebx
    0x2ce81b6: sub    ecx,ebp
    0x2ce81b8: add    ecx,eax
    0x2ce81ba: cmp    ecx,0x2
    0x2ce81bd: jne    2ce81ef
    0x2ce81bf: mov    rdi,r12
    0x2ce81c2: mov    esi,ebx
    0x2ce81c4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce81c9: mov    ebp,eax
    0x2ce81cb: lea    esi,[rbx+0x1]
    0x2ce81ce: mov    rdi,r12
    0x2ce81d1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce81d6: test   r15,r15
    0x2ce81d9: je     2ce81e1
    0x2ce81db: add    ebx,0x2
    0x2ce81de: mov    DWORD PTR [r15],ebx
    0x2ce81e1: mov    rdi,r14
    0x2ce81e4: mov    esi,ebp
    0x2ce81e6: mov    edx,eax
    0x2ce81e8: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce81ed: jmp    2ce81f7
    0x2ce81ef: mov    rdi,r14
    0x2ce81f2: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2ce81f7: mov    rax,r14
    0x2ce81fa: add    rsp,0x8
    0x2ce81fe: pop    rbx
    0x2ce81ff: pop    r12
    0x2ce8201: pop    r13
    0x2ce8203: pop    r14
    0x2ce8205: pop    r15
    0x2ce8207: pop    rbp
    0x2ce8208: ret
    */
    xp2::unimplemented(0x2ce80e0);
}

// XP2 pending 0x2ce8210
GameCore::Player::Instance * GetPlayerInstance(xp2::Type<"lua_State"> * L, int iParamIndex) {
    /* XP2 assembly
    0x2ce8210: push   rbp
    0x2ce8211: push   rbx
    0x2ce8212: push   rax
    0x2ce8213: mov    ebp,esi
    0x2ce8215: mov    rbx,rdi
    0x2ce8218: call   1f71f60 <GameCore::Lua::IPlayer::GetTypeName()@plt>
    0x2ce821d: mov    rdi,rbx
    0x2ce8220: mov    esi,ebp
    0x2ce8222: mov    rdx,rax
    0x2ce8225: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce822a: test   al,al
    0x2ce822c: je     2ce8241
    0x2ce822e: mov    edx,0x1
    0x2ce8233: mov    rdi,rbx
    0x2ce8236: mov    esi,ebp
    0x2ce8238: call   1f853f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce823d: mov    ebx,DWORD PTR [rax]
    0x2ce823f: jmp    2ce8262
    0x2ce8241: mov    rdi,rbx
    0x2ce8244: mov    esi,ebp
    0x2ce8246: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2ce824b: test   eax,eax
    0x2ce824d: je     2ce825d
    0x2ce824f: mov    rdi,rbx
    0x2ce8252: mov    esi,ebp
    0x2ce8254: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce8259: mov    ebx,eax
    0x2ce825b: jmp    2ce8262
    0x2ce825d: mov    ebx,0xffffffff
    0x2ce8262: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2ce8267: mov    rdi,rax
    0x2ce826a: mov    esi,ebx
    0x2ce826c: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2ce8271: test   al,al
    0x2ce8273: je     2ce8286
    0x2ce8275: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2ce827a: mov    rdi,rax
    0x2ce827d: mov    esi,ebx
    0x2ce827f: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2ce8284: jmp    2ce8288
    0x2ce8286: xor    eax,eax
    0x2ce8288: add    rsp,0x8
    0x2ce828c: pop    rbx
    0x2ce828d: pop    rbp
    0x2ce828e: ret
    */
    xp2::unimplemented(0x2ce8210);
}

// XP2 pending 0x2ce8290
GameCore::PlayerTypes GetPlayerID(xp2::Type<"lua_State"> * L, int iParamIndex) {
    /* XP2 assembly
    0x2ce8290: push   rbp
    0x2ce8291: push   rbx
    0x2ce8292: push   rax
    0x2ce8293: mov    ebp,esi
    0x2ce8295: mov    rbx,rdi
    0x2ce8298: call   1f71f60 <GameCore::Lua::IPlayer::GetTypeName()@plt>
    0x2ce829d: mov    rdi,rbx
    0x2ce82a0: mov    esi,ebp
    0x2ce82a2: mov    rdx,rax
    0x2ce82a5: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2ce82aa: test   al,al
    0x2ce82ac: je     2ce82c1
    0x2ce82ae: mov    edx,0x1
    0x2ce82b3: mov    rdi,rbx
    0x2ce82b6: mov    esi,ebp
    0x2ce82b8: call   1f853f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce82bd: mov    eax,DWORD PTR [rax]
    0x2ce82bf: jmp    2ce82e4
    0x2ce82c1: mov    rdi,rbx
    0x2ce82c4: mov    esi,ebp
    0x2ce82c6: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2ce82cb: test   eax,eax
    0x2ce82cd: je     2ce82df
    0x2ce82cf: mov    rdi,rbx
    0x2ce82d2: mov    esi,ebp
    0x2ce82d4: add    rsp,0x8
    0x2ce82d8: pop    rbx
    0x2ce82d9: pop    rbp
    0x2ce82da: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce82df: mov    eax,0xffffffff
    0x2ce82e4: add    rsp,0x8
    0x2ce82e8: pop    rbx
    0x2ce82e9: pop    rbp
    0x2ce82ea: ret
    */
    xp2::unimplemented(0x2ce8290);
}

// XP2 pending 0x2ce82f0
int GetNumberOrHash(xp2::Type<"lua_State"> * L, int iParamIndex) {
    /* XP2 assembly
    0x2ce82f0: push   rbp
    0x2ce82f1: push   rbx
    0x2ce82f2: push   rax
    0x2ce82f3: mov    ebp,esi
    0x2ce82f5: mov    rbx,rdi
    0x2ce82f8: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce82fd: cmp    eax,ebp
    0x2ce82ff: jge    2ce830d
    0x2ce8301: mov    eax,0xffffffff
    0x2ce8306: add    rsp,0x8
    0x2ce830a: pop    rbx
    0x2ce830b: pop    rbp
    0x2ce830c: ret
    0x2ce830d: mov    rdi,rbx
    0x2ce8310: mov    esi,ebp
    0x2ce8312: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2ce8317: test   eax,eax
    0x2ce8319: je     2ce832b
    0x2ce831b: mov    rdi,rbx
    0x2ce831e: mov    esi,ebp
    0x2ce8320: add    rsp,0x8
    0x2ce8324: pop    rbx
    0x2ce8325: pop    rbp
    0x2ce8326: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce832b: mov    rdi,rbx
    0x2ce832e: mov    esi,ebp
    0x2ce8330: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2ce8335: test   eax,eax
    0x2ce8337: je     2ce8301
    0x2ce8339: mov    rdi,rbx
    0x2ce833c: mov    esi,ebp
    0x2ce833e: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ce8343: cmp    BYTE PTR [rax],0x0
    0x2ce8346: je     2ce8301
    0x2ce8348: mov    rdi,rax
    0x2ce834b: add    rsp,0x8
    0x2ce834f: pop    rbx
    0x2ce8350: pop    rbp
    0x2ce8351: jmp    1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    */
    xp2::unimplemented(0x2ce82f0);
}

// XP2 pending 0x2ce8360
int GetNumberOrHash(xp2::Type<"Lua::Table::Field"> & kField) {
    /* XP2 assembly
    0x2ce8360: push   rbx
    0x2ce8361: mov    rbx,rdi
    0x2ce8364: call   1f349b0 <Lua::Table::Field::GetType() const@plt>
    0x2ce8369: cmp    eax,0x3
    0x2ce836c: jne    2ce8377
    0x2ce836e: mov    rdi,rbx
    0x2ce8371: pop    rbx
    0x2ce8372: jmp    1e59d40 <Lua::Table::Field::operator unsigned int<unsigned int>() const@plt>
    0x2ce8377: mov    rdi,rbx
    0x2ce837a: call   1f349b0 <Lua::Table::Field::GetType() const@plt>
    0x2ce837f: cmp    eax,0x4
    0x2ce8382: jne    2ce839a
    0x2ce8384: mov    rdi,rbx
    0x2ce8387: call   1f65bb0 <Lua::Table::Field::operator char const*<char const*>() const@plt>
    0x2ce838c: cmp    BYTE PTR [rax],0x0
    0x2ce838f: je     2ce839a
    0x2ce8391: mov    rdi,rax
    0x2ce8394: pop    rbx
    0x2ce8395: jmp    1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2ce839a: mov    eax,0xffffffff
    0x2ce839f: pop    rbx
    0x2ce83a0: ret
    */
    xp2::unimplemented(0x2ce8360);
}

// XP2 pending 0x2ce83b0
bool GetNumberOrHashArray(xp2::Type<"lua_State"> * L, int iParamIndex, GameCore::Lua::Utility::NumberOrHashArray & kArray) {
    /* XP2 assembly
    0x2ce83b0: push   rbp
    0x2ce83b1: push   r15
    0x2ce83b3: push   r14
    0x2ce83b5: push   r13
    0x2ce83b7: push   r12
    0x2ce83b9: push   rbx
    0x2ce83ba: push   rax
    0x2ce83bb: mov    r14,rdx
    0x2ce83be: mov    r15d,esi
    0x2ce83c1: mov    rbx,rdi
    0x2ce83c4: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2ce83c9: test   eax,eax
    0x2ce83cb: je     2ce84ae
    0x2ce83d1: mov    edx,0x1
    0x2ce83d6: mov    rdi,rbx
    0x2ce83d9: mov    esi,r15d
    0x2ce83dc: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x2ce83e1: mov    esi,0xffffffff
    0x2ce83e6: mov    rdi,rbx
    0x2ce83e9: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce83ee: mov    ebp,0x2
    0x2ce83f3: lea    r12,[rsp+0x4]
    0x2ce83f8: mov    r13,rsp
    0x2ce83fb: cmp    eax,0x3
    0x2ce83fe: jne    2ce843f
    0x2ce8400: jmp    2ce8450
    0x2ce8402: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce8410: mov    esi,0x1
    0x2ce8415: mov    rdi,rbx
    0x2ce8418: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce841d: mov    rdi,rbx
    0x2ce8420: mov    esi,r15d
    0x2ce8423: mov    edx,ebp
    0x2ce8425: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x2ce842a: mov    esi,0xffffffff
    0x2ce842f: mov    rdi,rbx
    0x2ce8432: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce8437: add    ebp,0x1
    0x2ce843a: cmp    eax,0x3
    0x2ce843d: je     2ce8450
    0x2ce843f: cmp    eax,0x4
    0x2ce8442: je     2ce8470
    0x2ce8444: test   eax,eax
    0x2ce8446: jne    2ce8410
    0x2ce8448: jmp    2ce849d
    0x2ce844a: nop    WORD PTR [rax+rax*1+0x0]
    0x2ce8450: mov    esi,0xffffffff
    0x2ce8455: mov    rdi,rbx
    0x2ce8458: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce845d: mov    DWORD PTR [rsp+0x4],eax
    0x2ce8461: mov    rdi,r14
    0x2ce8464: mov    rsi,r12
    0x2ce8467: jmp    2ce8493
    0x2ce8469: nop    DWORD PTR [rax+0x0]
    0x2ce8470: mov    esi,0xffffffff
    0x2ce8475: mov    rdi,rbx
    0x2ce8478: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ce847d: test   rax,rax
    0x2ce8480: je     2ce8410
    0x2ce8482: mov    rdi,rax
    0x2ce8485: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2ce848a: mov    DWORD PTR [rsp],eax
    0x2ce848d: mov    rdi,r14
    0x2ce8490: mov    rsi,r13
    0x2ce8493: call   1f50de0 <eastl::vector<int, eastl::allocator>::push_back(int&&)@plt>
    0x2ce8498: jmp    2ce8410
    0x2ce849d: mov    esi,0x1
    0x2ce84a2: mov    rdi,rbx
    0x2ce84a5: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce84aa: mov    al,0x1
    0x2ce84ac: jmp    2ce84b0
    0x2ce84ae: xor    eax,eax
    0x2ce84b0: add    rsp,0x8
    0x2ce84b4: pop    rbx
    0x2ce84b5: pop    r12
    0x2ce84b7: pop    r13
    0x2ce84b9: pop    r14
    0x2ce84bb: pop    r15
    0x2ce84bd: pop    rbp
    0x2ce84be: ret
    */
    xp2::unimplemented(0x2ce83b0);
}

// XP2 pending 0x2ce84c0
void TableToTypedVariantMap(xp2::Type<"lua_State"> * L, int iIndex, xp2::Type<"Data::TypedVariantMap"> * pkVariant) {
    /* XP2 assembly
    0x2ce84c0: push   rbp
    0x2ce84c1: push   r14
    0x2ce84c3: push   rbx
    0x2ce84c4: mov    r14,rdx
    0x2ce84c7: mov    ebp,esi
    0x2ce84c9: mov    rbx,rdi
    0x2ce84cc: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ce84d1: mov    rcx,QWORD PTR [rax]
    0x2ce84d4: mov    r8,QWORD PTR [rcx+0xc0]
    0x2ce84db: mov    rdi,rax
    0x2ce84de: mov    rsi,rbx
    0x2ce84e1: mov    edx,ebp
    0x2ce84e3: mov    rcx,r14
    0x2ce84e6: pop    rbx
    0x2ce84e7: pop    r14
    0x2ce84e9: pop    rbp
    0x2ce84ea: jmp    r8
    */
    xp2::unimplemented(0x2ce84c0);
}

// XP2 pending 0x2ce84f0
void TableToTypedVariantMap(xp2::Type<"lua_State"> * L, int iIndex, xp2::Type<"Data::TypedVariantVectorMap"> * pkVariant) {
    /* XP2 assembly
    0x2ce84f0: push   rbp
    0x2ce84f1: push   r14
    0x2ce84f3: push   rbx
    0x2ce84f4: mov    r14,rdx
    0x2ce84f7: mov    ebp,esi
    0x2ce84f9: mov    rbx,rdi
    0x2ce84fc: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ce8501: mov    rcx,QWORD PTR [rax]
    0x2ce8504: mov    r8,QWORD PTR [rcx+0xc8]
    0x2ce850b: mov    rdi,rax
    0x2ce850e: mov    rsi,rbx
    0x2ce8511: mov    edx,ebp
    0x2ce8513: mov    rcx,r14
    0x2ce8516: pop    rbx
    0x2ce8517: pop    r14
    0x2ce8519: pop    rbp
    0x2ce851a: jmp    r8
    */
    xp2::unimplemented(0x2ce84f0);
}

// XP2 pending 0x2ce8520
bool PushObject(xp2::Type<"lua_State"> * L, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x2ce8520: push   r15
    0x2ce8522: push   r14
    0x2ce8524: push   r12
    0x2ce8526: push   rbx
    0x2ce8527: push   rax
    0x2ce8528: mov    rbx,rsi
    0x2ce852b: mov    r14,rdi
    0x2ce852e: mov    rdi,rbx
    0x2ce8531: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2ce8536: mov    ecx,eax
    0x2ce8538: xor    eax,eax
    0x2ce853a: lea    edx,[rcx-0x1]
    0x2ce853d: cmp    edx,0x11
    0x2ce8540: ja     2ce856f
    0x2ce8542: lea    rcx,[rip+0x29a9bf]        # 2f82f08 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x608>
    0x2ce8549: movsxd rdx,DWORD PTR [rcx+rdx*4]
    0x2ce854d: add    rdx,rcx
    0x2ce8550: jmp    rdx
    0x2ce8552: mov    rdi,rbx
    0x2ce8555: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2ce855a: test   rax,rax
    0x2ce855d: je     2ce85d9
    0x2ce855f: mov    rdi,r14
    0x2ce8562: mov    rsi,rax
    0x2ce8565: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2ce856a: jmp    2ce85ef
    0x2ce856f: cmp    ecx,0x4e
    0x2ce8572: jne    2ce85f1
    0x2ce8574: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2ce8579: mov    r15,rax
    0x2ce857c: mov    rax,QWORD PTR [r15]
    0x2ce857f: mov    r12,QWORD PTR [rax+0x40]
    0x2ce8583: mov    rdi,rbx
    0x2ce8586: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ce858b: mov    rdi,r15
    0x2ce858e: mov    esi,eax
    0x2ce8590: call   r12
    0x2ce8593: test   rax,rax
    0x2ce8596: je     2ce85d9
    0x2ce8598: mov    rdi,r14
    0x2ce859b: mov    rsi,rax
    0x2ce859e: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2ce85a3: jmp    2ce85ef
    0x2ce85a5: mov    rdi,rbx
    0x2ce85a8: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2ce85ad: test   rax,rax
    0x2ce85b0: je     2ce85d9
    0x2ce85b2: mov    rdi,r14
    0x2ce85b5: mov    rsi,rax
    0x2ce85b8: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2ce85bd: jmp    2ce85ef
    0x2ce85bf: mov    rdi,rbx
    0x2ce85c2: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2ce85c7: test   rax,rax
    0x2ce85ca: je     2ce85d9
    0x2ce85cc: mov    rdi,r14
    0x2ce85cf: mov    rsi,rax
    0x2ce85d2: call   1e0baf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State*, GameCore::District::Instance*)@plt>
    0x2ce85d7: jmp    2ce85ef
    0x2ce85d9: xor    eax,eax
    0x2ce85db: jmp    2ce85f1
    0x2ce85dd: mov    rdi,rbx
    0x2ce85e0: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2ce85e5: mov    rdi,r14
    0x2ce85e8: mov    esi,eax
    0x2ce85ea: call   1fabf00 <GameCore::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x2ce85ef: mov    al,0x1
    0x2ce85f1: add    rsp,0x8
    0x2ce85f5: pop    rbx
    0x2ce85f6: pop    r12
    0x2ce85f8: pop    r14
    0x2ce85fa: pop    r15
    0x2ce85fc: ret
    */
    xp2::unimplemented(0x2ce8520);
}

// XP2 pending 0x2ce8600
bool StringParamEquals(xp2::Type<"lua_State"> * L, int iParam, const char * pszString, bool bCaseSensitive) {
    /* XP2 assembly
    0x2ce8600: push   rbp
    0x2ce8601: push   r15
    0x2ce8603: push   r14
    0x2ce8605: push   rbx
    0x2ce8606: push   rax
    0x2ce8607: mov    r14d,ecx
    0x2ce860a: mov    r15,rdx
    0x2ce860d: mov    ebp,esi
    0x2ce860f: mov    rbx,rdi
    0x2ce8612: test   r15,r15
    0x2ce8615: je     2ce8644
    0x2ce8617: mov    rdi,rbx
    0x2ce861a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce861f: cmp    eax,ebp
    0x2ce8621: jl     2ce8644
    0x2ce8623: mov    rdi,rbx
    0x2ce8626: mov    esi,ebp
    0x2ce8628: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ce862d: test   rax,rax
    0x2ce8630: je     2ce8644
    0x2ce8632: mov    rdi,rax
    0x2ce8635: mov    rsi,r15
    0x2ce8638: test   r14b,r14b
    0x2ce863b: je     2ce8648
    0x2ce863d: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2ce8642: jmp    2ce864d
    0x2ce8644: xor    eax,eax
    0x2ce8646: jmp    2ce8652
    0x2ce8648: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x2ce864d: test   eax,eax
    0x2ce864f: sete   al
    0x2ce8652: add    rsp,0x8
    0x2ce8656: pop    rbx
    0x2ce8657: pop    r14
    0x2ce8659: pop    r15
    0x2ce865b: pop    rbp
    0x2ce865c: ret
    */
    xp2::unimplemented(0x2ce8600);
}

// XP2 pending 0x2ce8660
bool AnyStringParamEquals(xp2::Type<"lua_State"> * L, int iFromParam, const char * pszString, bool bCaseSensitive) {
    /* XP2 assembly
    0x2ce8660: push   rbp
    0x2ce8661: push   r15
    0x2ce8663: push   r14
    0x2ce8665: push   r12
    0x2ce8667: push   rbx
    0x2ce8668: mov    r12d,ecx
    0x2ce866b: mov    r14,rdx
    0x2ce866e: mov    ebx,esi
    0x2ce8670: mov    r15,rdi
    0x2ce8673: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce8678: mov    ebp,eax
    0x2ce867a: cmp    ebp,ebx
    0x2ce867c: jl     2ce86ad
    0x2ce867e: movzx  r12d,r12b
    0x2ce8682: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2ce8690: mov    rdi,r15
    0x2ce8693: mov    esi,ebx
    0x2ce8695: mov    rdx,r14
    0x2ce8698: mov    ecx,r12d
    0x2ce869b: call   1f23df0 <GameCore::Lua::Utility::StringParamEquals(lua_State*, int, char const*, bool)@plt>
    0x2ce86a0: test   al,al
    0x2ce86a2: jne    2ce86b1
    0x2ce86a4: lea    eax,[rbx+0x1]
    0x2ce86a7: cmp    ebx,ebp
    0x2ce86a9: mov    ebx,eax
    0x2ce86ab: jl     2ce8690
    0x2ce86ad: xor    eax,eax
    0x2ce86af: jmp    2ce86b3
    0x2ce86b1: mov    al,0x1
    0x2ce86b3: pop    rbx
    0x2ce86b4: pop    r12
    0x2ce86b6: pop    r14
    0x2ce86b8: pop    r15
    0x2ce86ba: pop    rbp
    0x2ce86bb: ret
    */
    xp2::unimplemented(0x2ce8660);
}

// XP2 pending 0x2ce86c0
bool GetTableNumberOrHashValue(xp2::Type<"lua_State"> * L, int iParam, const char * pszFieldName, int & iVal) {
    /* XP2 assembly
    0x2ce86c0: push   rbp
    0x2ce86c1: push   r14
    0x2ce86c3: push   rbx
    0x2ce86c4: mov    r14,rcx
    0x2ce86c7: mov    rbx,rdi
    0x2ce86ca: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ce86cf: mov    esi,0xffffffff
    0x2ce86d4: mov    rdi,rbx
    0x2ce86d7: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce86dc: test   eax,eax
    0x2ce86de: jle    2ce8706
    0x2ce86e0: mov    esi,0xffffffff
    0x2ce86e5: mov    rdi,rbx
    0x2ce86e8: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2ce86ed: mov    esi,0xffffffff
    0x2ce86f2: mov    rdi,rbx
    0x2ce86f5: test   eax,eax
    0x2ce86f7: je     2ce871c
    0x2ce86f9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce86fe: mov    DWORD PTR [r14],eax
    0x2ce8701: mov    bpl,0x1
    0x2ce8704: jmp    2ce8708
    0x2ce8706: xor    ebp,ebp
    0x2ce8708: mov    esi,0x1
    0x2ce870d: mov    rdi,rbx
    0x2ce8710: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce8715: mov    eax,ebp
    0x2ce8717: pop    rbx
    0x2ce8718: pop    r14
    0x2ce871a: pop    rbp
    0x2ce871b: ret
    0x2ce871c: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2ce8721: test   eax,eax
    0x2ce8723: je     2ce8741
    0x2ce8725: mov    esi,0xffffffff
    0x2ce872a: mov    rdi,rbx
    0x2ce872d: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ce8732: cmp    BYTE PTR [rax],0x0
    0x2ce8735: je     2ce8741
    0x2ce8737: mov    rdi,rax
    0x2ce873a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2ce873f: jmp    2ce86fe
    0x2ce8741: xor    ebp,ebp
    0x2ce8743: jmp    2ce8715
    */
    xp2::unimplemented(0x2ce86c0);
}

// XP2 pending 0x2ce8750
bool GetTableValue(xp2::Type<"lua_State"> * L, int iParam, const char * pszFieldName, int & iVal) {
    /* XP2 assembly
    0x2ce8750: push   rbp
    0x2ce8751: push   r14
    0x2ce8753: push   rbx
    0x2ce8754: mov    r14,rcx
    0x2ce8757: mov    rbx,rdi
    0x2ce875a: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ce875f: mov    esi,0xffffffff
    0x2ce8764: mov    rdi,rbx
    0x2ce8767: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce876c: test   eax,eax
    0x2ce876e: jle    2ce8785
    0x2ce8770: mov    esi,0xffffffff
    0x2ce8775: mov    rdi,rbx
    0x2ce8778: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce877d: mov    DWORD PTR [r14],eax
    0x2ce8780: mov    bpl,0x1
    0x2ce8783: jmp    2ce8787
    0x2ce8785: xor    ebp,ebp
    0x2ce8787: mov    esi,0x1
    0x2ce878c: mov    rdi,rbx
    0x2ce878f: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce8794: mov    eax,ebp
    0x2ce8796: pop    rbx
    0x2ce8797: pop    r14
    0x2ce8799: pop    rbp
    0x2ce879a: ret
    */
    xp2::unimplemented(0x2ce8750);
}

// XP2 pending 0x2ce87a0
bool GetTableValue(xp2::Type<"lua_State"> * L, int iParam, const char * pszFieldName, float & fVal) {
    /* XP2 assembly
    0x2ce87a0: push   rbp
    0x2ce87a1: push   r14
    0x2ce87a3: push   rbx
    0x2ce87a4: mov    r14,rcx
    0x2ce87a7: mov    rbx,rdi
    0x2ce87aa: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ce87af: mov    esi,0xffffffff
    0x2ce87b4: mov    rdi,rbx
    0x2ce87b7: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce87bc: test   eax,eax
    0x2ce87be: jle    2ce87db
    0x2ce87c0: mov    esi,0xffffffff
    0x2ce87c5: mov    rdi,rbx
    0x2ce87c8: call   1f21cc0 <lua_tonumber(lua_State*, int)@plt>
    0x2ce87cd: cvtsd2ss xmm0,xmm0
    0x2ce87d1: movss  DWORD PTR [r14],xmm0
    0x2ce87d6: mov    bpl,0x1
    0x2ce87d9: jmp    2ce87dd
    0x2ce87db: xor    ebp,ebp
    0x2ce87dd: mov    esi,0x1
    0x2ce87e2: mov    rdi,rbx
    0x2ce87e5: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce87ea: mov    eax,ebp
    0x2ce87ec: pop    rbx
    0x2ce87ed: pop    r14
    0x2ce87ef: pop    rbp
    0x2ce87f0: ret
    */
    xp2::unimplemented(0x2ce87a0);
}

// XP2 pending 0x2ce8800
bool GetTableValue(xp2::Type<"lua_State"> * L, int iParam, const char * pszFieldName, bool & bVal) {
    /* XP2 assembly
    0x2ce8800: push   rbp
    0x2ce8801: push   r14
    0x2ce8803: push   rbx
    0x2ce8804: mov    r14,rcx
    0x2ce8807: mov    rbx,rdi
    0x2ce880a: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2ce880f: mov    esi,0xffffffff
    0x2ce8814: mov    rdi,rbx
    0x2ce8817: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2ce881c: test   eax,eax
    0x2ce881e: jle    2ce8835
    0x2ce8820: mov    esi,0xffffffff
    0x2ce8825: mov    rdi,rbx
    0x2ce8828: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ce882d: mov    BYTE PTR [r14],al
    0x2ce8830: mov    bpl,0x1
    0x2ce8833: jmp    2ce8837
    0x2ce8835: xor    ebp,ebp
    0x2ce8837: mov    esi,0x1
    0x2ce883c: mov    rdi,rbx
    0x2ce883f: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce8844: mov    eax,ebp
    0x2ce8846: pop    rbx
    0x2ce8847: pop    r14
    0x2ce8849: pop    rbp
    0x2ce884a: ret
    */
    xp2::unimplemented(0x2ce8800);
}

// XP2 pending 0x2ce8ad0
void RegisterScriptData(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2ce8ad0: push   rbx
    0x2ce8ad1: mov    rbx,rdi
    0x2ce8ad4: call   1e035f0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>::Register(lua_State*)@plt>
    0x2ce8ad9: mov    rdi,rbx
    0x2ce8adc: call   1fa0060 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::Register(lua_State*)@plt>
    0x2ce8ae1: mov    rdi,rbx
    0x2ce8ae4: call   1e2ba20 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::Register(lua_State*)@plt>
    0x2ce8ae9: mov    rdi,rbx
    0x2ce8aec: call   1e51b70 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::Register(lua_State*)@plt>
    0x2ce8af1: mov    rdi,rbx
    0x2ce8af4: call   1eeefc0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::Register(lua_State*)@plt>
    0x2ce8af9: mov    rdi,rbx
    0x2ce8afc: call   1e7cbf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::Register(lua_State*)@plt>
    0x2ce8b01: mov    rdi,rbx
    0x2ce8b04: call   1f93680 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::Register(lua_State*)@plt>
    0x2ce8b09: mov    rdi,rbx
    0x2ce8b0c: call   1f167c0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::Register(lua_State*)@plt>
    0x2ce8b11: mov    rdi,rbx
    0x2ce8b14: call   1f6a5d0 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::Register(lua_State*)@plt>
    0x2ce8b19: mov    rdi,rbx
    0x2ce8b1c: call   1e42d10 <GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::Register(lua_State*)@plt>
    0x2ce8b21: mov    rdi,rbx
    0x2ce8b24: call   1f6d3b0 <GameCore::Lua::IFractal::Register(lua_State*)@plt>
    0x2ce8b29: mov    rdi,rbx
    0x2ce8b2c: call   1f89e60 <GameCore::Lua::XP1::IPlayer::Register(lua_State*)@plt>
    0x2ce8b31: mov    rdi,rbx
    0x2ce8b34: call   1f2cbe0 <GameCore::Lua::XP1::IGame::Register(lua_State*)@plt>
    0x2ce8b39: mov    rdi,rbx
    0x2ce8b3c: call   1f61cf0 <GameCore::Lua::IGameEffects::Register(lua_State*)@plt>
    0x2ce8b41: mov    rdi,rbx
    0x2ce8b44: call   1edac90 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::Register(lua_State*)@plt>
    0x2ce8b49: mov    rdi,rbx
    0x2ce8b4c: call   1e3c940 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::Register(lua_State*)@plt>
    0x2ce8b51: mov    rdi,rbx
    0x2ce8b54: call   1eda840 <GameCore::Lua::IEnums::Register(lua_State*)@plt>
    0x2ce8b59: mov    rdi,rbx
    0x2ce8b5c: call   1ed7cc0 <GameCore::Lua::IPlayerVisibility::Register(lua_State*)@plt>
    0x2ce8b61: mov    rdi,rbx
    0x2ce8b64: call   1e9a1d0 <GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::Register(lua_State*)@plt>
    0x2ce8b69: mov    rdi,rbx
    0x2ce8b6c: call   1ecae10 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::Register(lua_State*)@plt>
    0x2ce8b71: mov    rdi,rbx
    0x2ce8b74: call   1e55120 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>::Register(lua_State*)@plt>
    0x2ce8b79: mov    rdi,rbx
    0x2ce8b7c: call   1e67bd0 <GameCore::Lua::IPlayerConfiguration::Register(lua_State*)@plt>
    0x2ce8b81: mov    rdi,rbx
    0x2ce8b84: call   1eecb80 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>::Register(lua_State*)@plt>
    0x2ce8b89: mov    rdi,rbx
    0x2ce8b8c: call   1e633f0 <GameCore::Lua::XP1::ICityManager::Register(lua_State*)@plt>
    0x2ce8b91: mov    rdi,rbx
    0x2ce8b94: call   1e609b0 <GameCore::Lua::XP1::IPlayerManager::Register(lua_State*)@plt>
    0x2ce8b99: mov    rdi,rbx
    0x2ce8b9c: call   1f425e0 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::Register(lua_State*)@plt>
    0x2ce8ba1: mov    rdi,rbx
    0x2ce8ba4: call   1ec8a70 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::Register(lua_State*)@plt>
    0x2ce8ba9: mov    rdi,rbx
    0x2ce8bac: call   1eb96e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::Register(lua_State*)@plt>
    0x2ce8bb1: mov    rdi,rbx
    0x2ce8bb4: call   1eb2c50 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::Register(lua_State*)@plt>
    0x2ce8bb9: mov    rdi,rbx
    0x2ce8bbc: call   1e54010 <GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::Register(lua_State*)@plt>
    0x2ce8bc1: mov    rdi,rbx
    0x2ce8bc4: call   1e97630 <GameCore::Lua::IReportingEvents::Register(lua_State*)@plt>
    0x2ce8bc9: mov    rdi,rbx
    0x2ce8bcc: call   1eace00 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::Register(lua_State*)@plt>
    0x2ce8bd1: mov    rdi,rbx
    0x2ce8bd4: call   1ea0890 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::Register(lua_State*)@plt>
    0x2ce8bd9: mov    rdi,rbx
    0x2ce8bdc: call   1f0f4b0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>::Register(lua_State*)@plt>
    0x2ce8be1: mov    rdi,rbx
    0x2ce8be4: call   1f5c0d0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::Register(lua_State*)@plt>
    0x2ce8be9: mov    rdi,rbx
    0x2ce8bec: call   1eccc30 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::Register(lua_State*)@plt>
    0x2ce8bf1: mov    rdi,rbx
    0x2ce8bf4: call   1e73d10 <GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>::Register(lua_State*)@plt>
    0x2ce8bf9: mov    rdi,rbx
    0x2ce8bfc: call   1f51b20 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::Register(lua_State*)@plt>
    0x2ce8c01: mov    rdi,rbx
    0x2ce8c04: call   1e38e70 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>::Register(lua_State*)@plt>
    0x2ce8c09: mov    rdi,rbx
    0x2ce8c0c: call   1f04e70 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::Register(lua_State*)@plt>
    0x2ce8c11: mov    rdi,rbx
    0x2ce8c14: call   1ea96d0 <GameCore::Lua::IGameEras::Register(lua_State*)@plt>
    0x2ce8c19: mov    rdi,rbx
    0x2ce8c1c: call   1ef7330 <GameCore::Lua::XP1::ICity::Register(lua_State*)@plt>
    0x2ce8c21: mov    rdi,rbx
    0x2ce8c24: call   1f52720 <GameCore::Lua::XP1::IPlayerCulture::Register(lua_State*)@plt>
    0x2ce8c29: mov    rdi,rbx
    0x2ce8c2c: call   1ede8a0 <GameCore::Lua::XP2::IGameDiplomacy::Register(lua_State*)@plt>
    0x2ce8c31: mov    rdi,rbx
    0x2ce8c34: call   1f46150 <GameCore::Lua::XP2::IGameFalloutManager::Register(lua_State*)@plt>
    0x2ce8c39: mov    rdi,rbx
    0x2ce8c3c: call   1f73ca0 <GameCore::Lua::XP2::IPlayerDiplomacy::Register(lua_State*)@plt>
    0x2ce8c41: mov    rdi,rbx
    0x2ce8c44: call   1f11d10 <GameCore::Lua::XP2::IPlayerResources::Register(lua_State*)@plt>
    0x2ce8c49: mov    rdi,rbx
    0x2ce8c4c: call   1e6b910 <GameCore::Lua::XP2::IPlayerStats::Register(lua_State*)@plt>
    0x2ce8c51: mov    rdi,rbx
    0x2ce8c54: pop    rbx
    0x2ce8c55: jmp    1e790e0 <GameCore::Lua::XP2::IPlayerTrade::Register(lua_State*)@plt>
    */
    xp2::unimplemented(0x2ce8ad0);
}

// XP2 pending 0x2ce8c60
void RegisterScriptDataForUI(xp2::Type<"lua_State"> * pkMainState, xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2ce8c60: push   rbx
    0x2ce8c61: mov    rbx,rsi
    0x2ce8c64: mov    rdi,rbx
    0x2ce8c67: call   1f23950 <GameCore::Lua::IEnums::RegisterForUI(lua_State*)@plt>
    0x2ce8c6c: mov    rdi,rbx
    0x2ce8c6f: call   1ec8a70 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::Register(lua_State*)@plt>
    0x2ce8c74: mov    rdi,rbx
    0x2ce8c77: call   1eb2c50 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::Register(lua_State*)@plt>
    0x2ce8c7c: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2ce8c81: mov    rdi,rax
    0x2ce8c84: call   1fb9328 <GameCore::WorldBuilder::Manager::IsActive() const@plt>
    0x2ce8c89: mov    rdi,rbx
    0x2ce8c8c: test   al,al
    0x2ce8c8e: je     2ce8ca7
    0x2ce8c90: call   1e51b70 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::Register(lua_State*)@plt>
    0x2ce8c95: mov    rdi,rbx
    0x2ce8c98: call   1e7cbf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::Register(lua_State*)@plt>
    0x2ce8c9d: mov    rdi,rbx
    0x2ce8ca0: call   1e54010 <GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::Register(lua_State*)@plt>
    0x2ce8ca5: jmp    2ce8cac
    0x2ce8ca7: call   1f33c10 <GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::Register(lua_State*)@plt>
    0x2ce8cac: mov    rdi,rbx
    0x2ce8caf: call   1f61cf0 <GameCore::Lua::IGameEffects::Register(lua_State*)@plt>
    0x2ce8cb4: mov    rdi,rbx
    0x2ce8cb7: call   1f425e0 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::Register(lua_State*)@plt>
    0x2ce8cbc: mov    rdi,rbx
    0x2ce8cbf: call   1f560b0 <GameCore::Cache::Lua::XP2::IGame::Register(lua_State*)@plt>
    0x2ce8cc4: mov    rdi,rbx
    0x2ce8cc7: call   1f61aa0 <GameCore::Cache::Lua::XP1::IMap::Register(lua_State*)@plt>
    0x2ce8ccc: mov    rdi,rbx
    0x2ce8ccf: call   1f84540 <GameCore::Cache::Lua::XP2::IPlayer::Register(lua_State*)@plt>
    0x2ce8cd4: mov    rdi,rbx
    0x2ce8cd7: call   1e482d0 <GameCore::Cache::Lua::IUnits::Register(lua_State*)@plt>
    0x2ce8cdc: mov    rdi,rbx
    0x2ce8cdf: call   1f38b30 <GameCore::Cache::Lua::ICities::Register(lua_State*)@plt>
    0x2ce8ce4: mov    rdi,rbx
    0x2ce8ce7: call   1e1ca90 <GameCore::Cache::Lua::IPlayerVisibility::Register(lua_State*)@plt>
    0x2ce8cec: mov    rdi,rbx
    0x2ce8cef: call   1f1f610 <GameCore::Cache::Lua::IPlayerVisibilityManager::Register(lua_State*)@plt>
    0x2ce8cf4: mov    rdi,rbx
    0x2ce8cf7: call   1f2f4f0 <GameCore::Cache::Lua::IUnitManager::Register(lua_State*)@plt>
    0x2ce8cfc: mov    rdi,rbx
    0x2ce8cff: call   1fa8f10 <GameCore::Cache::Lua::IDiplomacyManager::Register(lua_State*)@plt>
    0x2ce8d04: mov    rdi,rbx
    0x2ce8d07: call   1f09430 <GameCore::Cache::Lua::IDealManager::Register(lua_State*)@plt>
    0x2ce8d0c: mov    rdi,rbx
    0x2ce8d0f: call   1ec06d0 <GameCore::Cache::Lua::ICityManager::Register(lua_State*)@plt>
    0x2ce8d14: mov    rdi,rbx
    0x2ce8d17: call   1e157f0 <GameCore::Cache::Lua::IPlayerManager::Register(lua_State*)@plt>
    0x2ce8d1c: mov    rdi,rbx
    0x2ce8d1f: call   1f51ab0 <GameCore::Cache::Lua::ICalendar::Register(lua_State*)@plt>
    0x2ce8d24: mov    rdi,rbx
    0x2ce8d27: call   1fa0a20 <GameCore::Cache::Lua::IDefinitions::Register(lua_State*)@plt>
    0x2ce8d2c: mov    rdi,rbx
    0x2ce8d2f: call   1e97630 <GameCore::Lua::IReportingEvents::Register(lua_State*)@plt>
    0x2ce8d34: mov    rdi,rbx
    0x2ce8d37: call   1eace00 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::Register(lua_State*)@plt>
    0x2ce8d3c: mov    rdi,rbx
    0x2ce8d3f: call   1ea0890 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::Register(lua_State*)@plt>
    0x2ce8d44: mov    rdi,rbx
    0x2ce8d47: call   1f0f4b0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>::Register(lua_State*)@plt>
    0x2ce8d4c: mov    rdi,rbx
    0x2ce8d4f: call   1f5c0d0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::Register(lua_State*)@plt>
    0x2ce8d54: mov    rdi,rbx
    0x2ce8d57: call   1eccc30 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::Register(lua_State*)@plt>
    0x2ce8d5c: mov    rdi,rbx
    0x2ce8d5f: call   1f51b20 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::Register(lua_State*)@plt>
    0x2ce8d64: mov    rdi,rbx
    0x2ce8d67: call   1edac90 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::Register(lua_State*)@plt>
    0x2ce8d6c: mov    rdi,rbx
    0x2ce8d6f: call   1e38e70 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>::Register(lua_State*)@plt>
    0x2ce8d74: mov    rdi,rbx
    0x2ce8d77: call   1f04e70 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::Register(lua_State*)@plt>
    0x2ce8d7c: mov    rdi,rbx
    0x2ce8d7f: call   1f03b40 <GameCore::Cache::Lua::XP1::ICityGrowth::Register(lua_State*)@plt>
    0x2ce8d84: mov    rdi,rbx
    0x2ce8d87: call   1ec3510 <GameCore::Cache::Lua::XP1::IPlayerCities::Register(lua_State*)@plt>
    0x2ce8d8c: mov    rdi,rbx
    0x2ce8d8f: call   1f904d0 <GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints::Register(lua_State*)@plt>
    0x2ce8d94: mov    rdi,rbx
    0x2ce8d97: call   1f06c20 <GameCore::Cache::Lua::XP2::ICity::Register(lua_State*)@plt>
    0x2ce8d9c: mov    rdi,rbx
    0x2ce8d9f: call   1e23940 <GameCore::Cache::Lua::XP2::ICityBuildQueue::Register(lua_State*)@plt>
    0x2ce8da4: mov    rdi,rbx
    0x2ce8da7: call   1ec3070 <GameCore::Cache::Lua::XP2::ICityCulturalIdentity::Register(lua_State*)@plt>
    0x2ce8dac: mov    rdi,rbx
    0x2ce8daf: call   1f68ae0 <GameCore::Cache::Lua::XP2::IGameFalloutManager::Register(lua_State*)@plt>
    0x2ce8db4: mov    rdi,rbx
    0x2ce8db7: call   1e67870 <GameCore::Cache::Lua::XP2::IGameDiplomacy::Register(lua_State*)@plt>
    0x2ce8dbc: mov    rdi,rbx
    0x2ce8dbf: call   1e1cce0 <GameCore::Cache::Lua::XP2::IGovernor::Register(lua_State*)@plt>
    0x2ce8dc4: mov    rdi,rbx
    0x2ce8dc7: call   1eada70 <GameCore::Cache::Lua::XP2::IPlayerCulture::Register(lua_State*)@plt>
    0x2ce8dcc: mov    rdi,rbx
    0x2ce8dcf: call   1fb1470 <GameCore::Cache::Lua::XP2::IPlayerDiplomacy::Register(lua_State*)@plt>
    0x2ce8dd4: mov    rdi,rbx
    0x2ce8dd7: call   1f4ac00 <GameCore::Cache::Lua::XP2::IPlayerInfluence::Register(lua_State*)@plt>
    0x2ce8ddc: mov    rdi,rbx
    0x2ce8ddf: call   1e25220 <GameCore::Cache::Lua::XP2::IPlayerResources::Register(lua_State*)@plt>
    0x2ce8de4: mov    rdi,rbx
    0x2ce8de7: call   1ef6850 <GameCore::Cache::Lua::XP2::IPlayerStats::Register(lua_State*)@plt>
    0x2ce8dec: mov    rdi,rbx
    0x2ce8def: call   1eb77a0 <GameCore::Cache::Lua::XP2::IPlayerTrade::Register(lua_State*)@plt>
    0x2ce8df4: mov    rdi,rbx
    0x2ce8df7: pop    rbx
    0x2ce8df8: jmp    1ea74a0 <GameCore::Cache::Lua::XP2::IUnit::Register(lua_State*)@plt>
    */
    xp2::unimplemented(0x2ce8c60);
}

} // namespace xp2::GameCore::Lua::Utility
