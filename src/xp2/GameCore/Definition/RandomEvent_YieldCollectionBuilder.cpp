#include "xp2/GameCore/Definition/RandomEvent_YieldCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2209d40
GameCore::Definition::RandomEvent_Yield * RandomEvent_YieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209d40: push   r15
    0x2209d42: push   r14
    0x2209d44: push   rbx
    0x2209d45: sub    rsp,0x10
    0x2209d49: mov    rbx,rdi
    0x2209d4c: mov    edi,0x58
    0x2209d51: call   1e72570 <operator new(unsigned long)@plt>
    0x2209d56: mov    r14,rax
    0x2209d59: xorps  xmm0,xmm0
    0x2209d5c: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2209d61: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2209d66: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2209d6b: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2209d70: movaps XMMWORD PTR [r14],xmm0
    0x2209d74: mov    QWORD PTR [r14+0x50],0x0
    0x2209d7c: mov    rdi,r14
    0x2209d7f: call   1ec5730 <GameCore::Definition::RandomEvent_Yield::RandomEvent_Yield()@plt>
    0x2209d84: mov    rax,QWORD PTR [rbx]
    0x2209d87: xor    esi,esi
    0x2209d89: mov    rdi,rbx
    0x2209d8c: call   QWORD PTR [rax+0xf8]
    0x2209d92: mov    rdi,r14
    0x2209d95: mov    esi,eax
    0x2209d97: call   1fb1c60 <GameCore::Definition::RandomEvent_Yield::SetDatabaseRowId(int)@plt>
    0x2209d9c: mov    rax,QWORD PTR [rbx]
    0x2209d9f: mov    esi,0x1
    0x2209da4: mov    rdi,rbx
    0x2209da7: call   QWORD PTR [rax+0xf8]
    0x2209dad: mov    rdi,r14
    0x2209db0: mov    esi,eax
    0x2209db2: call   1e6f0d0 <GameCore::Definition::RandomEvent_Yield::SetAmount(int)@plt>
    0x2209db7: mov    rax,QWORD PTR [rbx]
    0x2209dba: mov    esi,0x2
    0x2209dbf: mov    rdi,rbx
    0x2209dc2: call   QWORD PTR [rax+0xe8]
    0x2209dc8: mov    rdi,r14
    0x2209dcb: mov    rsi,rax
    0x2209dce: call   1fa5380 <GameCore::Definition::RandomEvent_Yield::SetFeatureType(char const*)@plt>
    0x2209dd3: mov    rax,QWORD PTR [rbx]
    0x2209dd6: mov    esi,0x3
    0x2209ddb: mov    rdi,rbx
    0x2209dde: call   QWORD PTR [rax+0xf8]
    0x2209de4: mov    rdi,r14
    0x2209de7: mov    esi,eax
    0x2209de9: call   1f120c0 <GameCore::Definition::RandomEvent_Yield::SetPercentage(int)@plt>
    0x2209dee: mov    rax,QWORD PTR [rbx]
    0x2209df1: mov    esi,0x4
    0x2209df6: mov    rdi,rbx
    0x2209df9: call   QWORD PTR [rax+0xe8]
    0x2209dff: mov    rdi,r14
    0x2209e02: mov    rsi,rax
    0x2209e05: call   1ed67b0 <GameCore::Definition::RandomEvent_Yield::SetRandomEventType(char const*)@plt>
    0x2209e0a: mov    rax,QWORD PTR [rbx]
    0x2209e0d: mov    esi,0x5
    0x2209e12: mov    rdi,rbx
    0x2209e15: call   QWORD PTR [rax+0xf0]
    0x2209e1b: movzx  esi,al
    0x2209e1e: mov    rdi,r14
    0x2209e21: call   1f12260 <GameCore::Definition::RandomEvent_Yield::SetIsReplaceFeature(bool)@plt>
    0x2209e26: mov    rax,QWORD PTR [rbx]
    0x2209e29: mov    esi,0x6
    0x2209e2e: mov    rdi,rbx
    0x2209e31: call   QWORD PTR [rax+0xd0]
    0x2209e37: cmp    eax,0x5
    0x2209e3a: jne    2209e56
    0x2209e3c: mov    QWORD PTR [rsp],0x0
    0x2209e44: lea    r15,[rsp+0x8]
    0x2209e49: mov    rsi,rsp
    0x2209e4c: mov    rdi,r15
    0x2209e4f: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2209e54: jmp    2209e7a
    0x2209e56: mov    rax,QWORD PTR [rbx]
    0x2209e59: mov    esi,0x6
    0x2209e5e: mov    rdi,rbx
    0x2209e61: call   QWORD PTR [rax+0xf8]
    0x2209e67: mov    DWORD PTR [rsp],eax
    0x2209e6a: lea    r15,[rsp+0x8]
    0x2209e6f: mov    rsi,rsp
    0x2209e72: mov    rdi,r15
    0x2209e75: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2209e7a: mov    rdi,r14
    0x2209e7d: mov    rsi,r15
    0x2209e80: call   1e0b570 <GameCore::Definition::RandomEvent_Yield::SetTurn(GameCore::Optional<int> const&)@plt>
    0x2209e85: mov    rax,QWORD PTR [rbx]
    0x2209e88: mov    esi,0x7
    0x2209e8d: mov    rdi,rbx
    0x2209e90: call   QWORD PTR [rax+0xe8]
    0x2209e96: mov    rdi,r14
    0x2209e99: mov    rsi,rax
    0x2209e9c: call   1ef8fc0 <GameCore::Definition::RandomEvent_Yield::SetYieldType(char const*)@plt>
    0x2209ea1: mov    rax,r14
    0x2209ea4: add    rsp,0x10
    0x2209ea8: pop    rbx
    0x2209ea9: pop    r14
    0x2209eab: pop    r15
    0x2209ead: ret
    0x2209eae: mov    rbx,rax
    0x2209eb1: mov    rdi,r14
    0x2209eb4: call   1e79f60 <operator delete(void*)@plt>
    0x2209eb9: mov    rdi,rbx
    0x2209ebc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2209d40);
}

// XP2 pending 0x2209ed0
const char * RandomEvent_YieldCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2209ed0: lea    rax,[rip+0xc365a7]        # 2e4047e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa85e>
    0x2209ed7: ret
    */
    xp2::unimplemented(0x2209ed0);
}

// XP2 pending 0x2209ee0
const char * RandomEvent_YieldCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2209ee0: lea    rax,[rip+0xc365bf]        # 2e404a6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa886>
    0x2209ee7: ret
    */
    xp2::unimplemented(0x2209ee0);
}

} // namespace xp2::GameCore::Definition
