#include "xp2/GameCore/Definition/TurnTimerCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221ad20
GameCore::Definition::TurnTimer * TurnTimerCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221ad20: push   r14
    0x221ad22: push   rbx
    0x221ad23: push   rax
    0x221ad24: mov    r14,rdi
    0x221ad27: mov    edi,0x38
    0x221ad2c: call   1e72570 <operator new(unsigned long)@plt>
    0x221ad31: mov    rbx,rax
    0x221ad34: xorps  xmm0,xmm0
    0x221ad37: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221ad3b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221ad3f: movaps XMMWORD PTR [rbx],xmm0
    0x221ad42: mov    QWORD PTR [rbx+0x30],0x0
    0x221ad4a: mov    rdi,rbx
    0x221ad4d: call   1f97590 <GameCore::Definition::TurnTimer::TurnTimer()@plt>
    0x221ad52: mov    rax,QWORD PTR [r14]
    0x221ad55: xor    esi,esi
    0x221ad57: mov    rdi,r14
    0x221ad5a: call   QWORD PTR [rax+0xf8]
    0x221ad60: mov    rdi,rbx
    0x221ad63: mov    esi,eax
    0x221ad65: call   1e419b0 <GameCore::Definition::TurnTimer::SetDatabaseRowId(int)@plt>
    0x221ad6a: mov    rax,QWORD PTR [r14]
    0x221ad6d: mov    esi,0x1
    0x221ad72: mov    rdi,r14
    0x221ad75: call   QWORD PTR [rax+0xe8]
    0x221ad7b: mov    rdi,rbx
    0x221ad7e: mov    rsi,rax
    0x221ad81: call   1e73880 <GameCore::Definition::TurnTimer::SetDescription(char const*)@plt>
    0x221ad86: mov    rax,QWORD PTR [r14]
    0x221ad89: mov    esi,0x2
    0x221ad8e: mov    rdi,r14
    0x221ad91: call   QWORD PTR [rax+0xe8]
    0x221ad97: mov    rdi,rbx
    0x221ad9a: mov    rsi,rax
    0x221ad9d: call   1e8fe30 <GameCore::Definition::TurnTimer::SetName(char const*)@plt>
    0x221ada2: mov    rax,QWORD PTR [r14]
    0x221ada5: mov    esi,0x3
    0x221adaa: mov    rdi,r14
    0x221adad: call   QWORD PTR [rax+0xe8]
    0x221adb3: mov    rdi,rbx
    0x221adb6: mov    rsi,rax
    0x221adb9: call   1e3cf90 <GameCore::Definition::TurnTimer::SetTurnTimerType(char const*)@plt>
    0x221adbe: mov    rax,rbx
    0x221adc1: add    rsp,0x8
    0x221adc5: pop    rbx
    0x221adc6: pop    r14
    0x221adc8: ret
    0x221adc9: mov    r14,rax
    0x221adcc: mov    rdi,rbx
    0x221adcf: call   1e79f60 <operator delete(void*)@plt>
    0x221add4: mov    rdi,r14
    0x221add7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221ad20);
}

// XP2 pending 0x221ade0
const char * TurnTimerCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221ade0: lea    rax,[rip+0xc27934]        # 2e4271b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xcafb>
    0x221ade7: ret
    */
    xp2::unimplemented(0x221ade0);
}

// XP2 pending 0x221adf0
const char * TurnTimerCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221adf0: lea    rax,[rip+0xc27944]        # 2e4273b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xcb1b>
    0x221adf7: ret
    */
    xp2::unimplemented(0x221adf0);
}

} // namespace xp2::GameCore::Definition
