#include "xp2/GameCore/Definition/ProposalTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2207720
GameCore::Definition::ProposalType * ProposalTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207720: push   r15
    0x2207722: push   r14
    0x2207724: push   rbx
    0x2207725: sub    rsp,0x10
    0x2207729: mov    rbx,rdi
    0x220772c: mov    edi,0x50
    0x2207731: call   1e72570 <operator new(unsigned long)@plt>
    0x2207736: mov    r14,rax
    0x2207739: xorps  xmm0,xmm0
    0x220773c: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2207741: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2207746: movaps XMMWORD PTR [r14+0x20],xmm0
    0x220774b: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2207750: movaps XMMWORD PTR [r14],xmm0
    0x2207754: mov    rdi,r14
    0x2207757: call   1e372e0 <GameCore::Definition::ProposalType::ProposalType()@plt>
    0x220775c: mov    rax,QWORD PTR [rbx]
    0x220775f: xor    esi,esi
    0x2207761: mov    rdi,rbx
    0x2207764: call   QWORD PTR [rax+0xf8]
    0x220776a: mov    rdi,r14
    0x220776d: mov    esi,eax
    0x220776f: call   1eb9f20 <GameCore::Definition::ProposalType::SetDatabaseRowId(int)@plt>
    0x2207774: mov    rax,QWORD PTR [rbx]
    0x2207777: mov    esi,0x1
    0x220777c: mov    rdi,rbx
    0x220777f: call   QWORD PTR [rax+0xf0]
    0x2207785: movzx  esi,al
    0x2207788: mov    rdi,r14
    0x220778b: call   1e19050 <GameCore::Definition::ProposalType::SetIsBigVersion(bool)@plt>
    0x2207790: mov    rax,QWORD PTR [rbx]
    0x2207793: mov    esi,0x2
    0x2207798: mov    rdi,rbx
    0x220779b: call   QWORD PTR [rax+0xe8]
    0x22077a1: mov    rdi,r14
    0x22077a4: mov    rsi,rax
    0x22077a7: call   1e968e0 <GameCore::Definition::ProposalType::SetDescription(char const*)@plt>
    0x22077ac: mov    rax,QWORD PTR [rbx]
    0x22077af: mov    esi,0x3
    0x22077b4: mov    rdi,rbx
    0x22077b7: call   QWORD PTR [rax+0xd0]
    0x22077bd: cmp    eax,0x5
    0x22077c0: jne    22077dc
    0x22077c2: mov    QWORD PTR [rsp],0x0
    0x22077ca: lea    r15,[rsp+0x8]
    0x22077cf: mov    rsi,rsp
    0x22077d2: mov    rdi,r15
    0x22077d5: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x22077da: jmp    2207800
    0x22077dc: mov    rax,QWORD PTR [rbx]
    0x22077df: mov    esi,0x3
    0x22077e4: mov    rdi,rbx
    0x22077e7: call   QWORD PTR [rax+0xf8]
    0x22077ed: mov    DWORD PTR [rsp],eax
    0x22077f0: lea    r15,[rsp+0x8]
    0x22077f5: mov    rsi,rsp
    0x22077f8: mov    rdi,r15
    0x22077fb: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2207800: mov    rdi,r14
    0x2207803: mov    rsi,r15
    0x2207806: call   1fa4b70 <GameCore::Definition::ProposalType::SetIcon(GameCore::Optional<int> const&)@plt>
    0x220780b: mov    rax,QWORD PTR [rbx]
    0x220780e: mov    esi,0x4
    0x2207813: mov    rdi,rbx
    0x2207816: call   QWORD PTR [rax+0xe8]
    0x220781c: mov    rdi,r14
    0x220781f: mov    rsi,rax
    0x2207822: call   1f219d0 <GameCore::Definition::ProposalType::SetName(char const*)@plt>
    0x2207827: mov    rax,QWORD PTR [rbx]
    0x220782a: mov    esi,0x5
    0x220782f: mov    rdi,rbx
    0x2207832: call   QWORD PTR [rax+0xd0]
    0x2207838: cmp    eax,0x5
    0x220783b: jne    2207844
    0x220783d: xor    esi,esi
    0x220783f: mov    rdi,r14
    0x2207842: jmp    220785b
    0x2207844: mov    rax,QWORD PTR [rbx]
    0x2207847: mov    esi,0x5
    0x220784c: mov    rdi,rbx
    0x220784f: call   QWORD PTR [rax+0xe8]
    0x2207855: mov    rdi,r14
    0x2207858: mov    rsi,rax
    0x220785b: call   1e89d50 <GameCore::Definition::ProposalType::SetProposalType(char const*)@plt>
    0x2207860: mov    rax,QWORD PTR [rbx]
    0x2207863: mov    esi,0x6
    0x2207868: mov    rdi,rbx
    0x220786b: call   QWORD PTR [rax+0xf8]
    0x2207871: mov    rdi,r14
    0x2207874: mov    esi,eax
    0x2207876: call   1ecab90 <GameCore::Definition::ProposalType::SetSort(int)@plt>
    0x220787b: mov    rax,r14
    0x220787e: add    rsp,0x10
    0x2207882: pop    rbx
    0x2207883: pop    r14
    0x2207885: pop    r15
    0x2207887: ret
    0x2207888: mov    rbx,rax
    0x220788b: mov    rdi,r14
    0x220788e: call   1e79f60 <operator delete(void*)@plt>
    0x2207893: mov    rdi,rbx
    0x2207896: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2207720);
}

// XP2 pending 0x22078a0
const char * ProposalTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22078a0: lea    rax,[rip+0xc37f62]        # 2e3f809 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9be9>
    0x22078a7: ret
    */
    xp2::unimplemented(0x22078a0);
}

// XP2 pending 0x22078b0
const char * ProposalTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22078b0: lea    rax,[rip+0xc37f75]        # 2e3f82c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9c0c>
    0x22078b7: ret
    */
    xp2::unimplemented(0x22078b0);
}

} // namespace xp2::GameCore::Definition
