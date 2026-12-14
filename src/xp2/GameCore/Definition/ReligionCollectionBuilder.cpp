#include "xp2/GameCore/Definition/ReligionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x220a110
GameCore::Definition::Religion * ReligionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x220a110: push   r14
    0x220a112: push   rbx
    0x220a113: push   rax
    0x220a114: mov    rbx,rdi
    0x220a117: mov    edi,0x48
    0x220a11c: call   1e72570 <operator new(unsigned long)@plt>
    0x220a121: mov    r14,rax
    0x220a124: xorps  xmm0,xmm0
    0x220a127: movaps XMMWORD PTR [r14+0x30],xmm0
    0x220a12c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x220a131: movaps XMMWORD PTR [r14+0x10],xmm0
    0x220a136: movaps XMMWORD PTR [r14],xmm0
    0x220a13a: mov    QWORD PTR [r14+0x40],0x0
    0x220a142: mov    rdi,r14
    0x220a145: call   1ed76d0 <GameCore::Definition::Religion::Religion()@plt>
    0x220a14a: mov    rax,QWORD PTR [rbx]
    0x220a14d: xor    esi,esi
    0x220a14f: mov    rdi,rbx
    0x220a152: call   QWORD PTR [rax+0xf8]
    0x220a158: mov    rdi,r14
    0x220a15b: mov    esi,eax
    0x220a15d: call   1f487f0 <GameCore::Definition::Religion::SetDatabaseRowId(int)@plt>
    0x220a162: mov    rax,QWORD PTR [rbx]
    0x220a165: mov    esi,0x1
    0x220a16a: mov    rdi,rbx
    0x220a16d: call   QWORD PTR [rax+0xe8]
    0x220a173: mov    rdi,r14
    0x220a176: mov    rsi,rax
    0x220a179: call   1e308f0 <GameCore::Definition::Religion::SetColor(char const*)@plt>
    0x220a17e: mov    rax,QWORD PTR [rbx]
    0x220a181: mov    esi,0x2
    0x220a186: mov    rdi,rbx
    0x220a189: call   QWORD PTR [rax+0xe8]
    0x220a18f: mov    rdi,r14
    0x220a192: mov    rsi,rax
    0x220a195: call   1ef4810 <GameCore::Definition::Religion::SetIconString(char const*)@plt>
    0x220a19a: mov    rax,QWORD PTR [rbx]
    0x220a19d: mov    esi,0x3
    0x220a1a2: mov    rdi,rbx
    0x220a1a5: call   QWORD PTR [rax+0xe8]
    0x220a1ab: mov    rdi,r14
    0x220a1ae: mov    rsi,rax
    0x220a1b1: call   1e93210 <GameCore::Definition::Religion::SetName(char const*)@plt>
    0x220a1b6: mov    rax,QWORD PTR [rbx]
    0x220a1b9: mov    esi,0x4
    0x220a1be: mov    rdi,rbx
    0x220a1c1: call   QWORD PTR [rax+0xf0]
    0x220a1c7: movzx  esi,al
    0x220a1ca: mov    rdi,r14
    0x220a1cd: call   1f50650 <GameCore::Definition::Religion::SetIsPantheon(bool)@plt>
    0x220a1d2: mov    rax,QWORD PTR [rbx]
    0x220a1d5: mov    esi,0x5
    0x220a1da: mov    rdi,rbx
    0x220a1dd: call   QWORD PTR [rax+0xe8]
    0x220a1e3: mov    rdi,r14
    0x220a1e6: mov    rsi,rax
    0x220a1e9: call   1ef8e50 <GameCore::Definition::Religion::SetReligionType(char const*)@plt>
    0x220a1ee: mov    rax,QWORD PTR [rbx]
    0x220a1f1: mov    esi,0x6
    0x220a1f6: mov    rdi,rbx
    0x220a1f9: call   QWORD PTR [rax+0xf0]
    0x220a1ff: movzx  esi,al
    0x220a202: mov    rdi,r14
    0x220a205: call   1e68d30 <GameCore::Definition::Religion::SetIsRequiresCustomName(bool)@plt>
    0x220a20a: mov    rax,r14
    0x220a20d: add    rsp,0x8
    0x220a211: pop    rbx
    0x220a212: pop    r14
    0x220a214: ret
    0x220a215: mov    rbx,rax
    0x220a218: mov    rdi,r14
    0x220a21b: call   1e79f60 <operator delete(void*)@plt>
    0x220a220: mov    rdi,rbx
    0x220a223: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x220a110);
}

// XP2 pending 0x220a230
const char * ReligionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x220a230: lea    rax,[rip+0xc3639f]        # 2e405d6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa9b6>
    0x220a237: ret
    */
    xp2::unimplemented(0x220a230);
}

// XP2 pending 0x220a240
const char * ReligionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x220a240: lea    rax,[rip+0xc363ae]        # 2e405f5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa9d5>
    0x220a247: ret
    */
    xp2::unimplemented(0x220a240);
}

} // namespace xp2::GameCore::Definition
