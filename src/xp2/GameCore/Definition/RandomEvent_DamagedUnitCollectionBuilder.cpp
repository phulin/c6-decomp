#include "xp2/GameCore/Definition/RandomEvent_DamagedUnitCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2209030
GameCore::Definition::RandomEvent_DamagedUnit * RandomEvent_DamagedUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209030: push   r14
    0x2209032: push   rbx
    0x2209033: push   rax
    0x2209034: mov    r14,rdi
    0x2209037: mov    edi,0x30
    0x220903c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209041: mov    rbx,rax
    0x2209044: xorps  xmm0,xmm0
    0x2209047: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220904b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220904f: movaps XMMWORD PTR [rbx],xmm0
    0x2209052: mov    rdi,rbx
    0x2209055: call   1e13870 <GameCore::Definition::RandomEvent_DamagedUnit::RandomEvent_DamagedUnit()@plt>
    0x220905a: mov    rax,QWORD PTR [r14]
    0x220905d: xor    esi,esi
    0x220905f: mov    rdi,r14
    0x2209062: call   QWORD PTR [rax+0xf8]
    0x2209068: mov    rdi,rbx
    0x220906b: mov    esi,eax
    0x220906d: call   1eb9ad0 <GameCore::Definition::RandomEvent_DamagedUnit::SetDatabaseRowId(int)@plt>
    0x2209072: mov    rax,QWORD PTR [r14]
    0x2209075: mov    esi,0x1
    0x220907a: mov    rdi,r14
    0x220907d: call   QWORD PTR [rax+0xe8]
    0x2209083: mov    rdi,rbx
    0x2209086: mov    rsi,rax
    0x2209089: call   1e00cf0 <GameCore::Definition::RandomEvent_DamagedUnit::SetRandomEventType(char const*)@plt>
    0x220908e: mov    rax,QWORD PTR [r14]
    0x2209091: mov    esi,0x2
    0x2209096: mov    rdi,r14
    0x2209099: call   QWORD PTR [rax+0xe8]
    0x220909f: mov    rdi,rbx
    0x22090a2: mov    rsi,rax
    0x22090a5: call   1e49610 <GameCore::Definition::RandomEvent_DamagedUnit::SetUnitType(char const*)@plt>
    0x22090aa: mov    rax,rbx
    0x22090ad: add    rsp,0x8
    0x22090b1: pop    rbx
    0x22090b2: pop    r14
    0x22090b4: ret
    0x22090b5: mov    r14,rax
    0x22090b8: mov    rdi,rbx
    0x22090bb: call   1e79f60 <operator delete(void*)@plt>
    0x22090c0: mov    rdi,r14
    0x22090c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2209030);
}

// XP2 pending 0x22090d0
const char * RandomEvent_DamagedUnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22090d0: lea    rax,[rip+0xc36e6d]        # 2e3ff44 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa324>
    0x22090d7: ret
    */
    xp2::unimplemented(0x22090d0);
}

// XP2 pending 0x22090e0
const char * RandomEvent_DamagedUnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22090e0: lea    rax,[rip+0xc36e8b]        # 2e3ff72 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa352>
    0x22090e7: ret
    */
    xp2::unimplemented(0x22090e0);
}

} // namespace xp2::GameCore::Definition
