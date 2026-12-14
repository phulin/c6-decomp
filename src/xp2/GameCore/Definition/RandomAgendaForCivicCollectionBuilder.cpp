#include "xp2/GameCore/Definition/RandomAgendaForCivicCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2208110
GameCore::Definition::RandomAgendaForCivic * RandomAgendaForCivicCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2208110: push   r14
    0x2208112: push   rbx
    0x2208113: push   rax
    0x2208114: mov    r14,rdi
    0x2208117: mov    edi,0x58
    0x220811c: call   1e72570 <operator new(unsigned long)@plt>
    0x2208121: mov    rbx,rax
    0x2208124: xorps  xmm0,xmm0
    0x2208127: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x220812b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220812f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2208133: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2208137: movaps XMMWORD PTR [rbx],xmm0
    0x220813a: mov    QWORD PTR [rbx+0x50],0x0
    0x2208142: mov    rdi,rbx
    0x2208145: call   1f38510 <GameCore::Definition::RandomAgendaForCivic::RandomAgendaForCivic()@plt>
    0x220814a: mov    rax,QWORD PTR [r14]
    0x220814d: xor    esi,esi
    0x220814f: mov    rdi,r14
    0x2208152: call   QWORD PTR [rax+0xf8]
    0x2208158: mov    rdi,rbx
    0x220815b: mov    esi,eax
    0x220815d: call   1e58cb0 <GameCore::Definition::RandomAgendaForCivic::SetDatabaseRowId(int)@plt>
    0x2208162: mov    rax,QWORD PTR [r14]
    0x2208165: mov    esi,0x1
    0x220816a: mov    rdi,r14
    0x220816d: call   QWORD PTR [rax+0xe8]
    0x2208173: mov    rdi,rbx
    0x2208176: mov    rsi,rax
    0x2208179: call   1ea6b00 <GameCore::Definition::RandomAgendaForCivic::SetCivicType(char const*)@plt>
    0x220817e: mov    rax,QWORD PTR [r14]
    0x2208181: mov    esi,0x2
    0x2208186: mov    rdi,r14
    0x2208189: call   QWORD PTR [rax+0xf8]
    0x220818f: mov    rdi,rbx
    0x2208192: mov    esi,eax
    0x2208194: call   1e8a230 <GameCore::Definition::RandomAgendaForCivic::SetNumAgendas(int)@plt>
    0x2208199: mov    rax,QWORD PTR [r14]
    0x220819c: mov    esi,0x3
    0x22081a1: mov    rdi,r14
    0x22081a4: call   QWORD PTR [rax+0xe8]
    0x22081aa: mov    rdi,rbx
    0x22081ad: mov    rsi,rax
    0x22081b0: call   1e30450 <GameCore::Definition::RandomAgendaForCivic::SetVisibilityType(char const*)@plt>
    0x22081b5: mov    rax,rbx
    0x22081b8: add    rsp,0x8
    0x22081bc: pop    rbx
    0x22081bd: pop    r14
    0x22081bf: ret
    0x22081c0: mov    r14,rax
    0x22081c3: mov    rdi,rbx
    0x22081c6: call   1e79f60 <operator delete(void*)@plt>
    0x22081cb: mov    rdi,r14
    0x22081ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2208110);
}

// XP2 pending 0x22081e0
const char * RandomAgendaForCivicCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22081e0: lea    rax,[rip+0xc37918]        # 2e3faff <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9edf>
    0x22081e7: ret
    */
    xp2::unimplemented(0x22081e0);
}

// XP2 pending 0x22081f0
const char * RandomAgendaForCivicCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22081f0: lea    rax,[rip+0xc37933]        # 2e3fb2a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9f0a>
    0x22081f7: ret
    */
    xp2::unimplemented(0x22081f0);
}

} // namespace xp2::GameCore::Definition
