#include "xp2/GameCore/Definition/BeliefClassCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eb210
GameCore::Definition::BeliefClass * BeliefClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eb210: push   r14
    0x21eb212: push   rbx
    0x21eb213: push   rax
    0x21eb214: mov    r14,rdi
    0x21eb217: mov    edi,0x38
    0x21eb21c: call   1e72570 <operator new(unsigned long)@plt>
    0x21eb221: mov    rbx,rax
    0x21eb224: xorps  xmm0,xmm0
    0x21eb227: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21eb22b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eb22f: movaps XMMWORD PTR [rbx],xmm0
    0x21eb232: mov    QWORD PTR [rbx+0x30],0x0
    0x21eb23a: mov    rdi,rbx
    0x21eb23d: call   1f063b0 <GameCore::Definition::BeliefClass::BeliefClass()@plt>
    0x21eb242: mov    rax,QWORD PTR [r14]
    0x21eb245: xor    esi,esi
    0x21eb247: mov    rdi,r14
    0x21eb24a: call   QWORD PTR [rax+0xf8]
    0x21eb250: mov    rdi,rbx
    0x21eb253: mov    esi,eax
    0x21eb255: call   1f96980 <GameCore::Definition::BeliefClass::SetDatabaseRowId(int)@plt>
    0x21eb25a: mov    rax,QWORD PTR [r14]
    0x21eb25d: mov    esi,0x1
    0x21eb262: mov    rdi,r14
    0x21eb265: call   QWORD PTR [rax+0xf8]
    0x21eb26b: mov    rdi,rbx
    0x21eb26e: mov    esi,eax
    0x21eb270: call   1ef2fe0 <GameCore::Definition::BeliefClass::SetAdoptionOrder(int)@plt>
    0x21eb275: mov    rax,QWORD PTR [r14]
    0x21eb278: mov    esi,0x2
    0x21eb27d: mov    rdi,r14
    0x21eb280: call   QWORD PTR [rax+0xe8]
    0x21eb286: mov    rdi,rbx
    0x21eb289: mov    rsi,rax
    0x21eb28c: call   1eb50a0 <GameCore::Definition::BeliefClass::SetBeliefClassType(char const*)@plt>
    0x21eb291: mov    rax,QWORD PTR [r14]
    0x21eb294: mov    esi,0x3
    0x21eb299: mov    rdi,r14
    0x21eb29c: call   QWORD PTR [rax+0xf8]
    0x21eb2a2: mov    rdi,rbx
    0x21eb2a5: mov    esi,eax
    0x21eb2a7: call   1e2b670 <GameCore::Definition::BeliefClass::SetMaxInReligion(int)@plt>
    0x21eb2ac: mov    rax,QWORD PTR [r14]
    0x21eb2af: mov    esi,0x4
    0x21eb2b4: mov    rdi,r14
    0x21eb2b7: call   QWORD PTR [rax+0xe8]
    0x21eb2bd: mov    rdi,rbx
    0x21eb2c0: mov    rsi,rax
    0x21eb2c3: call   1e4bc30 <GameCore::Definition::BeliefClass::SetName(char const*)@plt>
    0x21eb2c8: mov    rax,rbx
    0x21eb2cb: add    rsp,0x8
    0x21eb2cf: pop    rbx
    0x21eb2d0: pop    r14
    0x21eb2d2: ret
    0x21eb2d3: mov    r14,rax
    0x21eb2d6: mov    rdi,rbx
    0x21eb2d9: call   1e79f60 <operator delete(void*)@plt>
    0x21eb2de: mov    rdi,r14
    0x21eb2e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb210);
}

// XP2 pending 0x21eb2f0
const char * BeliefClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eb2f0: lea    rax,[rip+0xc4b9eb]        # 2e36ce2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10c2>
    0x21eb2f7: ret
    */
    xp2::unimplemented(0x21eb2f0);
}

// XP2 pending 0x21eb300
const char * BeliefClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eb300: lea    rax,[rip+0xc4b9fe]        # 2e36d05 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10e5>
    0x21eb307: ret
    */
    xp2::unimplemented(0x21eb300);
}

} // namespace xp2::GameCore::Definition
