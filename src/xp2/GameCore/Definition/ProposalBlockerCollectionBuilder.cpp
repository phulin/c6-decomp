#include "xp2/GameCore/Definition/ProposalBlockerCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22075a0
GameCore::Definition::ProposalBlocker * ProposalBlockerCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22075a0: push   r14
    0x22075a2: push   rbx
    0x22075a3: push   rax
    0x22075a4: mov    r14,rdi
    0x22075a7: mov    edi,0x30
    0x22075ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22075b1: mov    rbx,rax
    0x22075b4: xorps  xmm0,xmm0
    0x22075b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22075bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22075bf: movaps XMMWORD PTR [rbx],xmm0
    0x22075c2: mov    rdi,rbx
    0x22075c5: call   1e63670 <GameCore::Definition::ProposalBlocker::ProposalBlocker()@plt>
    0x22075ca: mov    rax,QWORD PTR [r14]
    0x22075cd: xor    esi,esi
    0x22075cf: mov    rdi,r14
    0x22075d2: call   QWORD PTR [rax+0xf8]
    0x22075d8: mov    rdi,rbx
    0x22075db: mov    esi,eax
    0x22075dd: call   1eab490 <GameCore::Definition::ProposalBlocker::SetDatabaseRowId(int)@plt>
    0x22075e2: mov    rax,QWORD PTR [r14]
    0x22075e5: mov    esi,0x1
    0x22075ea: mov    rdi,r14
    0x22075ed: call   QWORD PTR [rax+0xe8]
    0x22075f3: mov    rdi,rbx
    0x22075f6: mov    rsi,rax
    0x22075f9: call   1e19250 <GameCore::Definition::ProposalBlocker::SetDescription(char const*)@plt>
    0x22075fe: mov    rax,QWORD PTR [r14]
    0x2207601: mov    esi,0x2
    0x2207606: mov    rdi,r14
    0x2207609: call   QWORD PTR [rax+0xe8]
    0x220760f: mov    rdi,rbx
    0x2207612: mov    rsi,rax
    0x2207615: call   1eebdd0 <GameCore::Definition::ProposalBlocker::SetProposalBlockerType(char const*)@plt>
    0x220761a: mov    rax,rbx
    0x220761d: add    rsp,0x8
    0x2207621: pop    rbx
    0x2207622: pop    r14
    0x2207624: ret
    0x2207625: mov    r14,rax
    0x2207628: mov    rdi,rbx
    0x220762b: call   1e79f60 <operator delete(void*)@plt>
    0x2207630: mov    rdi,r14
    0x2207633: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22075a0);
}

// XP2 pending 0x2207640
const char * ProposalBlockerCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207640: lea    rax,[rip+0xc38148]        # 2e3f78f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9b6f>
    0x2207647: ret
    */
    xp2::unimplemented(0x2207640);
}

// XP2 pending 0x2207650
const char * ProposalBlockerCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207650: lea    rax,[rip+0xc3815e]        # 2e3f7b5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9b95>
    0x2207657: ret
    */
    xp2::unimplemented(0x2207650);
}

} // namespace xp2::GameCore::Definition
