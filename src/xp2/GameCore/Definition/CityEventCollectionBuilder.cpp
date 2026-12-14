#include "xp2/GameCore/Definition/CityEventCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eed80
GameCore::Definition::CityEvent * CityEventCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eed80: push   r14
    0x21eed82: push   rbx
    0x21eed83: push   rax
    0x21eed84: mov    r14,rdi
    0x21eed87: mov    edi,0x28
    0x21eed8c: call   1e72570 <operator new(unsigned long)@plt>
    0x21eed91: mov    rbx,rax
    0x21eed94: xorps  xmm0,xmm0
    0x21eed97: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eed9b: movaps XMMWORD PTR [rbx],xmm0
    0x21eed9e: mov    QWORD PTR [rbx+0x20],0x0
    0x21eeda6: mov    rdi,rbx
    0x21eeda9: call   1f085d0 <GameCore::Definition::CityEvent::CityEvent()@plt>
    0x21eedae: mov    rax,QWORD PTR [r14]
    0x21eedb1: xor    esi,esi
    0x21eedb3: mov    rdi,r14
    0x21eedb6: call   QWORD PTR [rax+0xf8]
    0x21eedbc: mov    rdi,rbx
    0x21eedbf: mov    esi,eax
    0x21eedc1: call   1e9b5e0 <GameCore::Definition::CityEvent::SetDatabaseRowId(int)@plt>
    0x21eedc6: mov    rax,QWORD PTR [r14]
    0x21eedc9: mov    esi,0x1
    0x21eedce: mov    rdi,r14
    0x21eedd1: call   QWORD PTR [rax+0xe8]
    0x21eedd7: mov    rdi,rbx
    0x21eedda: mov    rsi,rax
    0x21eeddd: call   1f0e560 <GameCore::Definition::CityEvent::SetEventType(char const*)@plt>
    0x21eede2: mov    rax,rbx
    0x21eede5: add    rsp,0x8
    0x21eede9: pop    rbx
    0x21eedea: pop    r14
    0x21eedec: ret
    0x21eeded: mov    r14,rax
    0x21eedf0: mov    rdi,rbx
    0x21eedf3: call   1e79f60 <operator delete(void*)@plt>
    0x21eedf8: mov    rdi,r14
    0x21eedfb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eed80);
}

// XP2 pending 0x21eee00
const char * CityEventCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eee00: lea    rax,[rip+0xc48f93]        # 2e37d9a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x217a>
    0x21eee07: ret
    */
    xp2::unimplemented(0x21eee00);
}

// XP2 pending 0x21eee10
const char * CityEventCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eee10: lea    rax,[rip+0xc48fa3]        # 2e37dba <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x219a>
    0x21eee17: ret
    */
    xp2::unimplemented(0x21eee10);
}

} // namespace xp2::GameCore::Definition
