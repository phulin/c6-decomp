#include "xp2/GameCore/Definition/Feature_YieldChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f9880
GameCore::Definition::Feature_YieldChange * Feature_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9880: push   r14
    0x21f9882: push   rbx
    0x21f9883: push   rax
    0x21f9884: mov    r14,rdi
    0x21f9887: mov    edi,0x40
    0x21f988c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f9891: mov    rbx,rax
    0x21f9894: xorps  xmm0,xmm0
    0x21f9897: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f989b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f989f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f98a3: movaps XMMWORD PTR [rbx],xmm0
    0x21f98a6: mov    rdi,rbx
    0x21f98a9: call   1ee52e0 <GameCore::Definition::Feature_YieldChange::Feature_YieldChange()@plt>
    0x21f98ae: mov    rax,QWORD PTR [r14]
    0x21f98b1: xor    esi,esi
    0x21f98b3: mov    rdi,r14
    0x21f98b6: call   QWORD PTR [rax+0xf8]
    0x21f98bc: mov    rdi,rbx
    0x21f98bf: mov    esi,eax
    0x21f98c1: call   1efbd20 <GameCore::Definition::Feature_YieldChange::SetDatabaseRowId(int)@plt>
    0x21f98c6: mov    rax,QWORD PTR [r14]
    0x21f98c9: mov    esi,0x1
    0x21f98ce: mov    rdi,r14
    0x21f98d1: call   QWORD PTR [rax+0xe8]
    0x21f98d7: mov    rdi,rbx
    0x21f98da: mov    rsi,rax
    0x21f98dd: call   1f480c0 <GameCore::Definition::Feature_YieldChange::SetFeatureType(char const*)@plt>
    0x21f98e2: mov    rax,QWORD PTR [r14]
    0x21f98e5: mov    esi,0x2
    0x21f98ea: mov    rdi,r14
    0x21f98ed: call   QWORD PTR [rax+0xf8]
    0x21f98f3: mov    rdi,rbx
    0x21f98f6: mov    esi,eax
    0x21f98f8: call   1f912f0 <GameCore::Definition::Feature_YieldChange::SetYieldChange(int)@plt>
    0x21f98fd: mov    rax,QWORD PTR [r14]
    0x21f9900: mov    esi,0x3
    0x21f9905: mov    rdi,r14
    0x21f9908: call   QWORD PTR [rax+0xe8]
    0x21f990e: mov    rdi,rbx
    0x21f9911: mov    rsi,rax
    0x21f9914: call   1f602f0 <GameCore::Definition::Feature_YieldChange::SetYieldType(char const*)@plt>
    0x21f9919: mov    rax,rbx
    0x21f991c: add    rsp,0x8
    0x21f9920: pop    rbx
    0x21f9921: pop    r14
    0x21f9923: ret
    0x21f9924: mov    r14,rax
    0x21f9927: mov    rdi,rbx
    0x21f992a: call   1e79f60 <operator delete(void*)@plt>
    0x21f992f: mov    rdi,r14
    0x21f9932: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f9880);
}

// XP2 pending 0x21f9940
const char * Feature_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9940: lea    rax,[rip+0xc41742]        # 2e3b089 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5469>
    0x21f9947: ret
    */
    xp2::unimplemented(0x21f9940);
}

// XP2 pending 0x21f9950
const char * Feature_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9950: lea    rax,[rip+0xc4175c]        # 2e3b0b3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5493>
    0x21f9957: ret
    */
    xp2::unimplemented(0x21f9950);
}

} // namespace xp2::GameCore::Definition
