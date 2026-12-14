#include "xp2/GameCore/Definition/CalendarCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eec60
GameCore::Definition::Calendar * CalendarCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eec60: push   r14
    0x21eec62: push   rbx
    0x21eec63: push   rax
    0x21eec64: mov    r14,rdi
    0x21eec67: mov    edi,0x38
    0x21eec6c: call   1e72570 <operator new(unsigned long)@plt>
    0x21eec71: mov    rbx,rax
    0x21eec74: xorps  xmm0,xmm0
    0x21eec77: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21eec7b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eec7f: movaps XMMWORD PTR [rbx],xmm0
    0x21eec82: mov    QWORD PTR [rbx+0x30],0x0
    0x21eec8a: mov    rdi,rbx
    0x21eec8d: call   1eb5970 <GameCore::Definition::Calendar::Calendar()@plt>
    0x21eec92: mov    rax,QWORD PTR [r14]
    0x21eec95: xor    esi,esi
    0x21eec97: mov    rdi,r14
    0x21eec9a: call   QWORD PTR [rax+0xf8]
    0x21eeca0: mov    rdi,rbx
    0x21eeca3: mov    esi,eax
    0x21eeca5: call   1e0ad70 <GameCore::Definition::Calendar::SetDatabaseRowId(int)@plt>
    0x21eecaa: mov    rax,QWORD PTR [r14]
    0x21eecad: mov    esi,0x1
    0x21eecb2: mov    rdi,r14
    0x21eecb5: call   QWORD PTR [rax+0xe8]
    0x21eecbb: mov    rdi,rbx
    0x21eecbe: mov    rsi,rax
    0x21eecc1: call   1ee83c0 <GameCore::Definition::Calendar::SetCalendarType(char const*)@plt>
    0x21eecc6: mov    rax,QWORD PTR [r14]
    0x21eecc9: mov    esi,0x2
    0x21eecce: mov    rdi,r14
    0x21eecd1: call   QWORD PTR [rax+0xd0]
    0x21eecd7: cmp    eax,0x5
    0x21eecda: jne    21eece3
    0x21eecdc: xor    esi,esi
    0x21eecde: mov    rdi,rbx
    0x21eece1: jmp    21eecfa
    0x21eece3: mov    rax,QWORD PTR [r14]
    0x21eece6: mov    esi,0x2
    0x21eeceb: mov    rdi,r14
    0x21eecee: call   QWORD PTR [rax+0xe8]
    0x21eecf4: mov    rdi,rbx
    0x21eecf7: mov    rsi,rax
    0x21eecfa: call   1ef8e40 <GameCore::Definition::Calendar::SetDescription(char const*)@plt>
    0x21eecff: mov    rax,rbx
    0x21eed02: add    rsp,0x8
    0x21eed06: pop    rbx
    0x21eed07: pop    r14
    0x21eed09: ret
    0x21eed0a: mov    r14,rax
    0x21eed0d: mov    rdi,rbx
    0x21eed10: call   1e79f60 <operator delete(void*)@plt>
    0x21eed15: mov    rdi,r14
    0x21eed18: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eec60);
}

// XP2 pending 0x21eed20
const char * CalendarCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eed20: lea    rax,[rip+0xc4900e]        # 2e37d35 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2115>
    0x21eed27: ret
    */
    xp2::unimplemented(0x21eed20);
}

// XP2 pending 0x21eed30
const char * CalendarCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eed30: lea    rax,[rip+0xc4901d]        # 2e37d54 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2134>
    0x21eed37: ret
    */
    xp2::unimplemented(0x21eed30);
}

} // namespace xp2::GameCore::Definition
