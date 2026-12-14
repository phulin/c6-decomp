#include "xp2/GameCore/Definition/CityNameCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eef60
GameCore::Definition::CityName * CityNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eef60: push   r15
    0x21eef62: push   r14
    0x21eef64: push   rbx
    0x21eef65: sub    rsp,0x10
    0x21eef69: mov    rbx,rdi
    0x21eef6c: mov    edi,0x60
    0x21eef71: call   1e72570 <operator new(unsigned long)@plt>
    0x21eef76: mov    r14,rax
    0x21eef79: xorps  xmm0,xmm0
    0x21eef7c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21eef81: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21eef86: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21eef8b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21eef90: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21eef95: movaps XMMWORD PTR [r14],xmm0
    0x21eef99: mov    rdi,r14
    0x21eef9c: call   1e747f0 <GameCore::Definition::CityName::CityName()@plt>
    0x21eefa1: mov    rax,QWORD PTR [rbx]
    0x21eefa4: xor    esi,esi
    0x21eefa6: mov    rdi,rbx
    0x21eefa9: call   QWORD PTR [rax+0xf8]
    0x21eefaf: mov    rdi,r14
    0x21eefb2: mov    esi,eax
    0x21eefb4: call   1f98e80 <GameCore::Definition::CityName::SetDatabaseRowId(int)@plt>
    0x21eefb9: mov    rax,QWORD PTR [rbx]
    0x21eefbc: mov    esi,0x1
    0x21eefc1: mov    rdi,rbx
    0x21eefc4: call   QWORD PTR [rax+0xe8]
    0x21eefca: mov    rdi,r14
    0x21eefcd: mov    rsi,rax
    0x21eefd0: call   1f00f10 <GameCore::Definition::CityName::SetCityName(char const*)@plt>
    0x21eefd5: mov    rax,QWORD PTR [rbx]
    0x21eefd8: mov    esi,0x2
    0x21eefdd: mov    rdi,rbx
    0x21eefe0: call   QWORD PTR [rax+0xd0]
    0x21eefe6: cmp    eax,0x5
    0x21eefe9: jne    21eeff2
    0x21eefeb: xor    esi,esi
    0x21eefed: mov    rdi,r14
    0x21eeff0: jmp    21ef009
    0x21eeff2: mov    rax,QWORD PTR [rbx]
    0x21eeff5: mov    esi,0x2
    0x21eeffa: mov    rdi,rbx
    0x21eeffd: call   QWORD PTR [rax+0xe8]
    0x21ef003: mov    rdi,r14
    0x21ef006: mov    rsi,rax
    0x21ef009: call   1e532c0 <GameCore::Definition::CityName::SetCivilizationType(char const*)@plt>
    0x21ef00e: mov    rax,QWORD PTR [rbx]
    0x21ef011: mov    esi,0x3
    0x21ef016: mov    rdi,rbx
    0x21ef019: call   QWORD PTR [rax+0xd0]
    0x21ef01f: cmp    eax,0x5
    0x21ef022: jne    21ef02b
    0x21ef024: xor    esi,esi
    0x21ef026: mov    rdi,r14
    0x21ef029: jmp    21ef042
    0x21ef02b: mov    rax,QWORD PTR [rbx]
    0x21ef02e: mov    esi,0x3
    0x21ef033: mov    rdi,rbx
    0x21ef036: call   QWORD PTR [rax+0xe8]
    0x21ef03c: mov    rdi,r14
    0x21ef03f: mov    rsi,rax
    0x21ef042: call   1dff7b0 <GameCore::Definition::CityName::SetContinentType(char const*)@plt>
    0x21ef047: mov    rax,QWORD PTR [rbx]
    0x21ef04a: mov    esi,0x4
    0x21ef04f: mov    rdi,rbx
    0x21ef052: call   QWORD PTR [rax+0xd0]
    0x21ef058: cmp    eax,0x5
    0x21ef05b: jne    21ef077
    0x21ef05d: mov    QWORD PTR [rsp],0x0
    0x21ef065: lea    r15,[rsp+0x8]
    0x21ef06a: mov    rsi,rsp
    0x21ef06d: mov    rdi,r15
    0x21ef070: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ef075: jmp    21ef09b
    0x21ef077: mov    rax,QWORD PTR [rbx]
    0x21ef07a: mov    esi,0x4
    0x21ef07f: mov    rdi,rbx
    0x21ef082: call   QWORD PTR [rax+0xf8]
    0x21ef088: mov    DWORD PTR [rsp],eax
    0x21ef08b: lea    r15,[rsp+0x8]
    0x21ef090: mov    rsi,rsp
    0x21ef093: mov    rdi,r15
    0x21ef096: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ef09b: mov    rdi,r14
    0x21ef09e: mov    rsi,r15
    0x21ef0a1: call   1e89880 <GameCore::Definition::CityName::SetID(GameCore::Optional<int> const&)@plt>
    0x21ef0a6: mov    rax,QWORD PTR [rbx]
    0x21ef0a9: mov    esi,0x5
    0x21ef0ae: mov    rdi,rbx
    0x21ef0b1: call   QWORD PTR [rax+0xd0]
    0x21ef0b7: cmp    eax,0x5
    0x21ef0ba: jne    21ef0c3
    0x21ef0bc: xor    esi,esi
    0x21ef0be: mov    rdi,r14
    0x21ef0c1: jmp    21ef0da
    0x21ef0c3: mov    rax,QWORD PTR [rbx]
    0x21ef0c6: mov    esi,0x5
    0x21ef0cb: mov    rdi,rbx
    0x21ef0ce: call   QWORD PTR [rax+0xe8]
    0x21ef0d4: mov    rdi,r14
    0x21ef0d7: mov    rsi,rax
    0x21ef0da: call   1eea070 <GameCore::Definition::CityName::SetLeaderType(char const*)@plt>
    0x21ef0df: mov    rax,QWORD PTR [rbx]
    0x21ef0e2: mov    esi,0x6
    0x21ef0e7: mov    rdi,rbx
    0x21ef0ea: call   QWORD PTR [rax+0xf8]
    0x21ef0f0: mov    rdi,r14
    0x21ef0f3: mov    esi,eax
    0x21ef0f5: call   1e2c5f0 <GameCore::Definition::CityName::SetSortIndex(int)@plt>
    0x21ef0fa: mov    rax,r14
    0x21ef0fd: add    rsp,0x10
    0x21ef101: pop    rbx
    0x21ef102: pop    r14
    0x21ef104: pop    r15
    0x21ef106: ret
    0x21ef107: mov    rbx,rax
    0x21ef10a: mov    rdi,r14
    0x21ef10d: call   1e79f60 <operator delete(void*)@plt>
    0x21ef112: mov    rdi,rbx
    0x21ef115: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eef60);
}

// XP2 pending 0x21ef120
const char * CityNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ef120: lea    rax,[rip+0xc48cca]        # 2e37df1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21d1>
    0x21ef127: ret
    */
    xp2::unimplemented(0x21ef120);
}

// XP2 pending 0x21ef130
const char * CityNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ef130: lea    rax,[rip+0xc48cd9]        # 2e37e10 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21f0>
    0x21ef137: ret
    */
    xp2::unimplemented(0x21ef130);
}

} // namespace xp2::GameCore::Definition
