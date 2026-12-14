#include "xp2/GameCore/Definition/BarbarianTribeForceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ea050
GameCore::Definition::BarbarianTribeForce * BarbarianTribeForceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ea050: push   r14
    0x21ea052: push   rbx
    0x21ea053: push   rax
    0x21ea054: mov    rbx,rdi
    0x21ea057: mov    edi,0x40
    0x21ea05c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ea061: mov    r14,rax
    0x21ea064: xorps  xmm0,xmm0
    0x21ea067: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21ea06c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21ea071: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21ea076: movaps XMMWORD PTR [r14],xmm0
    0x21ea07a: mov    rdi,r14
    0x21ea07d: call   1f83f40 <GameCore::Definition::BarbarianTribeForce::BarbarianTribeForce()@plt>
    0x21ea082: mov    rax,QWORD PTR [rbx]
    0x21ea085: xor    esi,esi
    0x21ea087: mov    rdi,rbx
    0x21ea08a: call   QWORD PTR [rax+0xf8]
    0x21ea090: mov    rdi,r14
    0x21ea093: mov    esi,eax
    0x21ea095: call   1f14920 <GameCore::Definition::BarbarianTribeForce::SetDatabaseRowId(int)@plt>
    0x21ea09a: mov    rax,QWORD PTR [rbx]
    0x21ea09d: mov    esi,0x1
    0x21ea0a2: mov    rdi,rbx
    0x21ea0a5: call   QWORD PTR [rax+0xe8]
    0x21ea0ab: mov    rdi,r14
    0x21ea0ae: mov    rsi,rax
    0x21ea0b1: call   1ef5350 <GameCore::Definition::BarbarianTribeForce::SetAttackForceType(char const*)@plt>
    0x21ea0b6: mov    rax,QWORD PTR [rbx]
    0x21ea0b9: mov    esi,0x2
    0x21ea0be: mov    rdi,rbx
    0x21ea0c1: call   QWORD PTR [rax+0xd0]
    0x21ea0c7: cmp    eax,0x5
    0x21ea0ca: jne    21ea0d3
    0x21ea0cc: xor    esi,esi
    0x21ea0ce: mov    rdi,r14
    0x21ea0d1: jmp    21ea0ea
    0x21ea0d3: mov    rax,QWORD PTR [rbx]
    0x21ea0d6: mov    esi,0x2
    0x21ea0db: mov    rdi,rbx
    0x21ea0de: call   QWORD PTR [rax+0xe8]
    0x21ea0e4: mov    rdi,r14
    0x21ea0e7: mov    rsi,rax
    0x21ea0ea: call   1e7e1a0 <GameCore::Definition::BarbarianTribeForce::SetSpecificTribeType(char const*)@plt>
    0x21ea0ef: mov    rax,QWORD PTR [rbx]
    0x21ea0f2: mov    esi,0x3
    0x21ea0f7: mov    rdi,rbx
    0x21ea0fa: call   QWORD PTR [rax+0xd0]
    0x21ea100: cmp    eax,0x5
    0x21ea103: jne    21ea10c
    0x21ea105: xor    esi,esi
    0x21ea107: mov    rdi,r14
    0x21ea10a: jmp    21ea123
    0x21ea10c: mov    rax,QWORD PTR [rbx]
    0x21ea10f: mov    esi,0x3
    0x21ea114: mov    rdi,rbx
    0x21ea117: call   QWORD PTR [rax+0xe8]
    0x21ea11d: mov    rdi,r14
    0x21ea120: mov    rsi,rax
    0x21ea123: call   1ed40b0 <GameCore::Definition::BarbarianTribeForce::SetTribeType(char const*)@plt>
    0x21ea128: mov    rax,r14
    0x21ea12b: add    rsp,0x8
    0x21ea12f: pop    rbx
    0x21ea130: pop    r14
    0x21ea132: ret
    0x21ea133: mov    rbx,rax
    0x21ea136: mov    rdi,r14
    0x21ea139: call   1e79f60 <operator delete(void*)@plt>
    0x21ea13e: mov    rdi,rbx
    0x21ea141: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ea050);
}

// XP2 pending 0x21ea150
const char * BarbarianTribeForceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ea150: lea    rax,[rip+0xc4c694]        # 2e367eb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbcb>
    0x21ea157: ret
    */
    xp2::unimplemented(0x21ea150);
}

// XP2 pending 0x21ea160
const char * BarbarianTribeForceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ea160: lea    rax,[rip+0xc4c6ae]        # 2e36815 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbf5>
    0x21ea167: ret
    */
    xp2::unimplemented(0x21ea160);
}

} // namespace xp2::GameCore::Definition
