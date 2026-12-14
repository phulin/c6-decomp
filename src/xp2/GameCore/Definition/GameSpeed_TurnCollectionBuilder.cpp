#include "xp2/GameCore/Definition/GameSpeed_TurnCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f9ff0
GameCore::Definition::GameSpeed_Turn * GameSpeed_TurnCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9ff0: push   r14
    0x21f9ff2: push   rbx
    0x21f9ff3: push   rax
    0x21f9ff4: mov    r14,rdi
    0x21f9ff7: mov    edi,0x30
    0x21f9ffc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fa001: mov    rbx,rax
    0x21fa004: xorps  xmm0,xmm0
    0x21fa007: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fa00b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fa00f: movaps XMMWORD PTR [rbx],xmm0
    0x21fa012: mov    rdi,rbx
    0x21fa015: call   1ec89a0 <GameCore::Definition::GameSpeed_Turn::GameSpeed_Turn()@plt>
    0x21fa01a: mov    rax,QWORD PTR [r14]
    0x21fa01d: xor    esi,esi
    0x21fa01f: mov    rdi,r14
    0x21fa022: call   QWORD PTR [rax+0xf8]
    0x21fa028: mov    rdi,rbx
    0x21fa02b: mov    esi,eax
    0x21fa02d: call   1fb5fa0 <GameCore::Definition::GameSpeed_Turn::SetDatabaseRowId(int)@plt>
    0x21fa032: mov    rax,QWORD PTR [r14]
    0x21fa035: mov    esi,0x1
    0x21fa03a: mov    rdi,r14
    0x21fa03d: call   QWORD PTR [rax+0xe8]
    0x21fa043: mov    rdi,rbx
    0x21fa046: mov    rsi,rax
    0x21fa049: call   1f19450 <GameCore::Definition::GameSpeed_Turn::SetGameSpeedType(char const*)@plt>
    0x21fa04e: mov    rax,QWORD PTR [r14]
    0x21fa051: mov    esi,0x2
    0x21fa056: mov    rdi,r14
    0x21fa059: call   QWORD PTR [rax+0xf8]
    0x21fa05f: mov    rdi,rbx
    0x21fa062: mov    esi,eax
    0x21fa064: call   1f98700 <GameCore::Definition::GameSpeed_Turn::SetMonthIncrement(int)@plt>
    0x21fa069: mov    rax,QWORD PTR [r14]
    0x21fa06c: mov    esi,0x3
    0x21fa071: mov    rdi,r14
    0x21fa074: call   QWORD PTR [rax+0xf8]
    0x21fa07a: mov    rdi,rbx
    0x21fa07d: mov    esi,eax
    0x21fa07f: call   1e4b850 <GameCore::Definition::GameSpeed_Turn::SetTurnsPerIncrement(int)@plt>
    0x21fa084: mov    rax,rbx
    0x21fa087: add    rsp,0x8
    0x21fa08b: pop    rbx
    0x21fa08c: pop    r14
    0x21fa08e: ret
    0x21fa08f: mov    r14,rax
    0x21fa092: mov    rdi,rbx
    0x21fa095: call   1e79f60 <operator delete(void*)@plt>
    0x21fa09a: mov    rdi,r14
    0x21fa09d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f9ff0);
}

// XP2 pending 0x21fa0b0
const char * GameSpeed_TurnCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fa0b0: lea    rax,[rip+0xc412ae]        # 2e3b365 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5745>
    0x21fa0b7: ret
    */
    xp2::unimplemented(0x21fa0b0);
}

// XP2 pending 0x21fa0c0
const char * GameSpeed_TurnCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fa0c0: lea    rax,[rip+0xc412c3]        # 2e3b38a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x576a>
    0x21fa0c7: ret
    */
    xp2::unimplemented(0x21fa0c0);
}

} // namespace xp2::GameCore::Definition
