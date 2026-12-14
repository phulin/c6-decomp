#include "xp2/GameCore/Lua/IReportingEvents.hpp"

namespace xp2::GameCore::Lua {

// XP2 pending 0x2d3e8e0
void IReportingEvents::Register(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2d3e8e0: mov    rsi,QWORD PTR [rip+0xdc78e9]        # 3b061d0 <GameCore::Lua::IReportingEvents::pRegister(lua_State*)+0xdc78e0>
    0x2d3e8e7: xor    edx,edx
    0x2d3e8e9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2d3e8e0);
}

// XP2 pending 0x2d3e8f0
int IReportingEvents::pRegister(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2d3e8f0: push   rbx
    0x2d3e8f1: mov    rbx,rdi
    0x2d3e8f4: lea    rsi,[rip+0x248d87]        # 2f87682 <GameSummaryRepository_CurrentVersion+0x12>
    0x2d3e8fb: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2d3e900: mov    esi,0xffffffff
    0x2d3e905: mov    rdi,rbx
    0x2d3e908: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2d3e90d: test   eax,eax
    0x2d3e90f: je     2d3e949
    0x2d3e911: mov    esi,0x1
    0x2d3e916: mov    rdi,rbx
    0x2d3e919: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2d3e91e: xor    esi,esi
    0x2d3e920: mov    edx,0x3
    0x2d3e925: mov    rdi,rbx
    0x2d3e928: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d3e92d: mov    esi,0xffffffff
    0x2d3e932: mov    rdi,rbx
    0x2d3e935: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2d3e93a: lea    rsi,[rip+0x248d41]        # 2f87682 <GameSummaryRepository_CurrentVersion+0x12>
    0x2d3e941: mov    rdi,rbx
    0x2d3e944: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2d3e949: mov    rsi,QWORD PTR [rip+0xdc7330]        # 3b05c80 <GameCore::Lua::IReportingEvents::lSend(lua_State*)+0xdc72d0>
    0x2d3e950: lea    rcx,[rip+0x248d3b]        # 2f87692 <GameSummaryRepository_CurrentVersion+0x22>
    0x2d3e957: xor    edx,edx
    0x2d3e959: xor    r8d,r8d
    0x2d3e95c: mov    rdi,rbx
    0x2d3e95f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3e964: lea    rdx,[rip+0x248d28]        # 2f87693 <GameSummaryRepository_CurrentVersion+0x23>
    0x2d3e96b: mov    esi,0xfffffffe
    0x2d3e970: mov    rdi,rbx
    0x2d3e973: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3e978: mov    rsi,QWORD PTR [rip+0xdd4f91]        # 3b13910 <GameCore::Lua::IReportingEvents::lSendLuaEvent(lua_State*)+0xdd4db0>
    0x2d3e97f: lea    rcx,[rip+0x248d12]        # 2f87698 <GameSummaryRepository_CurrentVersion+0x28>
    0x2d3e986: xor    edx,edx
    0x2d3e988: xor    r8d,r8d
    0x2d3e98b: mov    rdi,rbx
    0x2d3e98e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3e993: lea    rdx,[rip+0x248cff]        # 2f87699 <GameSummaryRepository_CurrentVersion+0x29>
    0x2d3e99a: mov    esi,0xfffffffe
    0x2d3e99f: mov    rdi,rbx
    0x2d3e9a2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d3e9a7: xor    eax,eax
    0x2d3e9a9: pop    rbx
    0x2d3e9aa: ret
    */
    xp2::unimplemented(0x2d3e8f0);
}

// XP2 pending 0x2d3e9b0
int32_t IReportingEvents::lSend(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2d3e9b0: push   rbp
    0x2d3e9b1: push   r15
    0x2d3e9b3: push   r14
    0x2d3e9b5: push   r13
    0x2d3e9b7: push   r12
    0x2d3e9b9: push   rbx
    0x2d3e9ba: sub    rsp,0x68
    0x2d3e9be: mov    rbx,rdi
    0x2d3e9c1: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3e9c6: mov    r15d,eax
    0x2d3e9c9: test   r15d,r15d
    0x2d3e9cc: jle    2d3eb35
    0x2d3e9d2: mov    ebp,0x1
    0x2d3e9d7: mov    esi,0x1
    0x2d3e9dc: mov    rdi,rbx
    0x2d3e9df: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d3e9e4: mov    DWORD PTR [rsp+0xc],eax
    0x2d3e9e8: lea    rdi,[rsp+0x10]
    0x2d3e9ed: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2d3e9f2: cmp    r15d,0x1
    0x2d3e9f6: je     2d3eb1d
    0x2d3e9fc: xor    r13d,r13d
    0x2d3e9ff: lea    r12,[rsp+0x10]
    0x2d3ea04: xor    r14d,r14d
    0x2d3ea07: nop    WORD PTR [rax+rax*1+0x0]
    0x2d3ea10: add    ebp,0x1
    0x2d3ea13: mov    rdi,rbx
    0x2d3ea16: mov    esi,ebp
    0x2d3ea18: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2d3ea1d: test   eax,eax
    0x2d3ea1f: je     2d3ea40
    0x2d3ea21: mov    rdi,rbx
    0x2d3ea24: mov    esi,ebp
    0x2d3ea26: mov    rdx,r12
    0x2d3ea29: call   1eb9eb0 <GameCore::Lua::Utility::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x2d3ea2e: jmp    2d3eaeb
    0x2d3ea33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d3ea40: mov    rdi,rbx
    0x2d3ea43: mov    esi,ebp
    0x2d3ea45: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d3ea4a: test   eax,eax
    0x2d3ea4c: je     2d3ea7e
    0x2d3ea4e: cmp    r14d,0x2
    0x2d3ea52: je     2d3eab3
    0x2d3ea54: cmp    r14d,0x1
    0x2d3ea58: je     2d3eace
    0x2d3ea5a: test   r14d,r14d
    0x2d3ea5d: jne    2d3eae7
    0x2d3ea63: mov    rdi,rbx
    0x2d3ea66: mov    esi,ebp
    0x2d3ea68: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3ea6d: mov    esi,0xd6fcf3e4
    0x2d3ea72: mov    rdi,r12
    0x2d3ea75: mov    edx,eax
    0x2d3ea77: call   1f26920 <Data::TypedVariantMap::SetVariant(unsigned int, int)@plt>
    0x2d3ea7c: jmp    2d3eae7
    0x2d3ea7e: mov    rdi,rbx
    0x2d3ea81: mov    esi,ebp
    0x2d3ea83: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2d3ea88: test   eax,eax
    0x2d3ea8a: je     2d3eaeb
    0x2d3ea8c: cmp    r13d,0x1
    0x2d3ea90: je     2d3eaf6
    0x2d3ea92: test   r13d,r13d
    0x2d3ea95: jne    2d3eb10
    0x2d3ea97: mov    rdi,rbx
    0x2d3ea9a: mov    esi,ebp
    0x2d3ea9c: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d3eaa1: mov    esi,0xc4d568d1
    0x2d3eaa6: mov    rdi,r12
    0x2d3eaa9: mov    rdx,rax
    0x2d3eaac: call   1e93eb0 <Data::TypedVariantMap::SetVariant(unsigned int, char const*)@plt>
    0x2d3eab1: jmp    2d3eb10
    0x2d3eab3: mov    rdi,rbx
    0x2d3eab6: mov    esi,ebp
    0x2d3eab8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3eabd: mov    esi,0x38f292c8
    0x2d3eac2: mov    rdi,r12
    0x2d3eac5: mov    edx,eax
    0x2d3eac7: call   1f26920 <Data::TypedVariantMap::SetVariant(unsigned int, int)@plt>
    0x2d3eacc: jmp    2d3eae7
    0x2d3eace: mov    rdi,rbx
    0x2d3ead1: mov    esi,ebp
    0x2d3ead3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d3ead8: mov    esi,0xa1fbc372
    0x2d3eadd: mov    rdi,r12
    0x2d3eae0: mov    edx,eax
    0x2d3eae2: call   1f26920 <Data::TypedVariantMap::SetVariant(unsigned int, int)@plt>
    0x2d3eae7: add    r14d,0x1
    0x2d3eaeb: cmp    ebp,r15d
    0x2d3eaee: jl     2d3ea10
    0x2d3eaf4: jmp    2d3eb1d
    0x2d3eaf6: mov    rdi,rbx
    0x2d3eaf9: mov    esi,ebp
    0x2d3eafb: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d3eb00: mov    esi,0xb3d25847
    0x2d3eb05: mov    rdi,r12
    0x2d3eb08: mov    rdx,rax
    0x2d3eb0b: call   1e93eb0 <Data::TypedVariantMap::SetVariant(unsigned int, char const*)@plt>
    0x2d3eb10: add    r13d,0x1
    0x2d3eb14: cmp    ebp,r15d
    0x2d3eb17: jl     2d3ea10
    0x2d3eb1d: lea    rsi,[rsp+0x10]
    0x2d3eb22: mov    edi,DWORD PTR [rsp+0xc]
    0x2d3eb26: call   1ec7440 <GameCore::Reporting::Event::Send(unsigned int, Data::TypedVariantMap const&)@plt>
    0x2d3eb2b: lea    rdi,[rsp+0x10]
    0x2d3eb30: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d3eb35: xor    eax,eax
    0x2d3eb37: add    rsp,0x68
    0x2d3eb3b: pop    rbx
    0x2d3eb3c: pop    r12
    0x2d3eb3e: pop    r13
    0x2d3eb40: pop    r14
    0x2d3eb42: pop    r15
    0x2d3eb44: pop    rbp
    0x2d3eb45: ret
    0x2d3eb46: jmp    2d3eb48
    0x2d3eb48: mov    rbx,rax
    0x2d3eb4b: lea    rdi,[rsp+0x10]
    0x2d3eb50: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d3eb55: mov    rdi,rbx
    0x2d3eb58: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d3e9b0);
}

// XP2 pending 0x2d3eb60
int32_t IReportingEvents::lSendLuaEvent(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2d3eb60: push   rbp
    0x2d3eb61: push   r14
    0x2d3eb63: push   rbx
    0x2d3eb64: sub    rsp,0x60
    0x2d3eb68: mov    rbx,rdi
    0x2d3eb6b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d3eb70: mov    ebp,eax
    0x2d3eb72: test   ebp,ebp
    0x2d3eb74: jle    2d3ebee
    0x2d3eb76: mov    esi,0x1
    0x2d3eb7b: mov    rdi,rbx
    0x2d3eb7e: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2d3eb83: mov    r14,rax
    0x2d3eb86: test   r14,r14
    0x2d3eb89: je     2d3ebee
    0x2d3eb8b: cmp    BYTE PTR [r14],0x0
    0x2d3eb8f: je     2d3ebee
    0x2d3eb91: lea    rdi,[rsp+0x8]
    0x2d3eb96: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2d3eb9b: cmp    ebp,0x2
    0x2d3eb9e: jl     2d3ebc3
    0x2d3eba0: mov    esi,0x2
    0x2d3eba5: mov    rdi,rbx
    0x2d3eba8: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2d3ebad: test   eax,eax
    0x2d3ebaf: je     2d3ebc3
    0x2d3ebb1: lea    rdx,[rsp+0x8]
    0x2d3ebb6: mov    esi,0x2
    0x2d3ebbb: mov    rdi,rbx
    0x2d3ebbe: call   1eb9eb0 <GameCore::Lua::Utility::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantMap*)@plt>
    0x2d3ebc3: lea    rdi,[rsp+0x8]
    0x2d3ebc8: mov    esi,0xdfbb704d
    0x2d3ebcd: mov    rdx,r14
    0x2d3ebd0: call   1e93eb0 <Data::TypedVariantMap::SetVariant(unsigned int, char const*)@plt>
    0x2d3ebd5: lea    rsi,[rsp+0x8]
    0x2d3ebda: mov    edi,0xac565dea
    0x2d3ebdf: call   1ec7440 <GameCore::Reporting::Event::Send(unsigned int, Data::TypedVariantMap const&)@plt>
    0x2d3ebe4: lea    rdi,[rsp+0x8]
    0x2d3ebe9: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d3ebee: xor    eax,eax
    0x2d3ebf0: add    rsp,0x60
    0x2d3ebf4: pop    rbx
    0x2d3ebf5: pop    r14
    0x2d3ebf7: pop    rbp
    0x2d3ebf8: ret
    0x2d3ebf9: jmp    2d3ebfb
    0x2d3ebfb: mov    rbx,rax
    0x2d3ebfe: lea    rdi,[rsp+0x8]
    0x2d3ec03: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d3ec08: mov    rdi,rbx
    0x2d3ec0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d3eb60);
}

} // namespace xp2::GameCore::Lua
