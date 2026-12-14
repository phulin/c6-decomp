#include "GameCore/Definition/AiEventCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21e87b0
GameCore::Definition::AiEvent * AiEventCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e87b0: push   r14
    0x21e87b2: push   rbx
    0x21e87b3: push   rax
    0x21e87b4: mov    r14,rdi
    0x21e87b7: mov    edi,0x28
    0x21e87bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21e87c1: mov    rbx,rax
    0x21e87c4: xorps  xmm0,xmm0
    0x21e87c7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e87cb: movaps XMMWORD PTR [rbx],xmm0
    0x21e87ce: mov    QWORD PTR [rbx+0x20],0x0
    0x21e87d6: mov    rdi,rbx
    0x21e87d9: call   1efeb80 <GameCore::Definition::AiEvent::AiEvent()@plt>
    0x21e87de: mov    rax,QWORD PTR [r14]
    0x21e87e1: xor    esi,esi
    0x21e87e3: mov    rdi,r14
    0x21e87e6: call   QWORD PTR [rax+0xf8]
    0x21e87ec: mov    rdi,rbx
    0x21e87ef: mov    esi,eax
    0x21e87f1: call   1f36a30 <GameCore::Definition::AiEvent::SetDatabaseRowId(int)@plt>
    0x21e87f6: mov    rax,QWORD PTR [r14]
    0x21e87f9: mov    esi,0x1
    0x21e87fe: mov    rdi,r14
    0x21e8801: call   QWORD PTR [rax+0xe8]
    0x21e8807: mov    rdi,rbx
    0x21e880a: mov    rsi,rax
    0x21e880d: call   1f71910 <GameCore::Definition::AiEvent::SetEventType(char const*)@plt>
    0x21e8812: mov    rax,rbx
    0x21e8815: add    rsp,0x8
    0x21e8819: pop    rbx
    0x21e881a: pop    r14
    0x21e881c: ret
    0x21e881d: mov    r14,rax
    0x21e8820: mov    rdi,rbx
    0x21e8823: call   1e79f60 <operator delete(void*)@plt>
    0x21e8828: mov    rdi,r14
    0x21e882b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e87b0);
}

// Linux XP2 RVA 0x21e8830
const char* AiEventCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiEvents";
}

// Linux XP2 RVA 0x21e8840
const char* AiEventCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EventType FROM AiEvents ORDER BY rowid";
}

} // namespace GameCore::Definition
