#include "xp2/GameCore/Definition/DiscussionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f46f0
GameCore::Definition::Discussion * DiscussionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f46f0: push   r14
    0x21f46f2: push   rbx
    0x21f46f3: push   rax
    0x21f46f4: mov    r14,rdi
    0x21f46f7: mov    edi,0x78
    0x21f46fc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f4701: mov    rbx,rax
    0x21f4704: xorps  xmm0,xmm0
    0x21f4707: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x21f470b: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x21f470f: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21f4713: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f4717: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f471b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f471f: movaps XMMWORD PTR [rbx],xmm0
    0x21f4722: mov    QWORD PTR [rbx+0x70],0x0
    0x21f472a: mov    rdi,rbx
    0x21f472d: call   1ed87b0 <GameCore::Definition::Discussion::Discussion()@plt>
    0x21f4732: mov    rax,QWORD PTR [r14]
    0x21f4735: xor    esi,esi
    0x21f4737: mov    rdi,r14
    0x21f473a: call   QWORD PTR [rax+0xf8]
    0x21f4740: mov    rdi,rbx
    0x21f4743: mov    esi,eax
    0x21f4745: call   1f16b30 <GameCore::Definition::Discussion::SetDatabaseRowId(int)@plt>
    0x21f474a: mov    rax,QWORD PTR [r14]
    0x21f474d: mov    esi,0x1
    0x21f4752: mov    rdi,r14
    0x21f4755: call   QWORD PTR [rax+0xe8]
    0x21f475b: mov    rdi,rbx
    0x21f475e: mov    rsi,rax
    0x21f4761: call   1f00920 <GameCore::Definition::Discussion::SetDescription(char const*)@plt>
    0x21f4766: mov    rax,QWORD PTR [r14]
    0x21f4769: mov    esi,0x2
    0x21f476e: mov    rdi,r14
    0x21f4771: call   QWORD PTR [rax+0xe8]
    0x21f4777: mov    rdi,rbx
    0x21f477a: mov    rsi,rax
    0x21f477d: call   1f76cb0 <GameCore::Definition::Discussion::SetDiscussionType(char const*)@plt>
    0x21f4782: mov    rax,QWORD PTR [r14]
    0x21f4785: mov    esi,0x3
    0x21f478a: mov    rdi,r14
    0x21f478d: call   QWORD PTR [rax+0xd0]
    0x21f4793: cmp    eax,0x5
    0x21f4796: jne    21f479f
    0x21f4798: xor    esi,esi
    0x21f479a: mov    rdi,rbx
    0x21f479d: jmp    21f47b6
    0x21f479f: mov    rax,QWORD PTR [r14]
    0x21f47a2: mov    esi,0x3
    0x21f47a7: mov    rdi,r14
    0x21f47aa: call   QWORD PTR [rax+0xe8]
    0x21f47b0: mov    rdi,rbx
    0x21f47b3: mov    rsi,rax
    0x21f47b6: call   1ed7af0 <GameCore::Definition::Discussion::SetEmergencyType(char const*)@plt>
    0x21f47bb: mov    rax,QWORD PTR [r14]
    0x21f47be: mov    esi,0x4
    0x21f47c3: mov    rdi,r14
    0x21f47c6: call   QWORD PTR [rax+0xe8]
    0x21f47cc: mov    rdi,rbx
    0x21f47cf: mov    rsi,rax
    0x21f47d2: call   1e364c0 <GameCore::Definition::Discussion::SetName(char const*)@plt>
    0x21f47d7: mov    rax,QWORD PTR [r14]
    0x21f47da: mov    esi,0x5
    0x21f47df: mov    rdi,r14
    0x21f47e2: call   QWORD PTR [rax+0xe8]
    0x21f47e8: mov    rdi,rbx
    0x21f47eb: mov    rsi,rax
    0x21f47ee: call   1e4c490 <GameCore::Definition::Discussion::SetProposalType(char const*)@plt>
    0x21f47f3: mov    rax,rbx
    0x21f47f6: add    rsp,0x8
    0x21f47fa: pop    rbx
    0x21f47fb: pop    r14
    0x21f47fd: ret
    0x21f47fe: mov    r14,rax
    0x21f4801: mov    rdi,rbx
    0x21f4804: call   1e79f60 <operator delete(void*)@plt>
    0x21f4809: mov    rdi,r14
    0x21f480c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f46f0);
}

// XP2 pending 0x21f4820
const char * DiscussionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f4820: lea    rax,[rip+0xc45013]        # 2e3983a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3c1a>
    0x21f4827: ret
    */
    xp2::unimplemented(0x21f4820);
}

// XP2 pending 0x21f4830
const char * DiscussionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f4830: lea    rax,[rip+0xc45024]        # 2e3985b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3c3b>
    0x21f4837: ret
    */
    xp2::unimplemented(0x21f4830);
}

} // namespace xp2::GameCore::Definition
