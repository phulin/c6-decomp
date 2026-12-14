#include "xp2/GameCore/Definition/BarbarianTribe_UnitConditionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eadd0
GameCore::Definition::BarbarianTribe_UnitCondition * BarbarianTribe_UnitConditionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eadd0: push   r14
    0x21eadd2: push   rbx
    0x21eadd3: push   rax
    0x21eadd4: mov    r14,rdi
    0x21eadd7: mov    edi,0x48
    0x21eaddc: call   1e72570 <operator new(unsigned long)@plt>
    0x21eade1: mov    rbx,rax
    0x21eade4: xorps  xmm0,xmm0
    0x21eade7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21eadeb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21eadef: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eadf3: movaps XMMWORD PTR [rbx],xmm0
    0x21eadf6: mov    QWORD PTR [rbx+0x40],0x0
    0x21eadfe: mov    rdi,rbx
    0x21eae01: call   1e16ec0 <GameCore::Definition::BarbarianTribe_UnitCondition::BarbarianTribe_UnitCondition()@plt>
    0x21eae06: mov    rax,QWORD PTR [r14]
    0x21eae09: xor    esi,esi
    0x21eae0b: mov    rdi,r14
    0x21eae0e: call   QWORD PTR [rax+0xf8]
    0x21eae14: mov    rdi,rbx
    0x21eae17: mov    esi,eax
    0x21eae19: call   1f747d0 <GameCore::Definition::BarbarianTribe_UnitCondition::SetDatabaseRowId(int)@plt>
    0x21eae1e: mov    rax,QWORD PTR [r14]
    0x21eae21: mov    esi,0x1
    0x21eae26: mov    rdi,r14
    0x21eae29: call   QWORD PTR [rax+0xf8]
    0x21eae2f: mov    rdi,rbx
    0x21eae32: mov    esi,eax
    0x21eae34: call   1fadab0 <GameCore::Definition::BarbarianTribe_UnitCondition::SetMaxPerTribe(int)@plt>
    0x21eae39: mov    rax,QWORD PTR [r14]
    0x21eae3c: mov    esi,0x2
    0x21eae41: mov    rdi,r14
    0x21eae44: call   QWORD PTR [rax+0xd0]
    0x21eae4a: cmp    eax,0x5
    0x21eae4d: jne    21eae56
    0x21eae4f: xor    esi,esi
    0x21eae51: mov    rdi,rbx
    0x21eae54: jmp    21eae6d
    0x21eae56: mov    rax,QWORD PTR [r14]
    0x21eae59: mov    esi,0x2
    0x21eae5e: mov    rdi,r14
    0x21eae61: call   QWORD PTR [rax+0xe8]
    0x21eae67: mov    rdi,rbx
    0x21eae6a: mov    rsi,rax
    0x21eae6d: call   1ee4290 <GameCore::Definition::BarbarianTribe_UnitCondition::SetReplacesUnitType(char const*)@plt>
    0x21eae72: mov    rax,QWORD PTR [r14]
    0x21eae75: mov    esi,0x3
    0x21eae7a: mov    rdi,r14
    0x21eae7d: call   QWORD PTR [rax+0xe8]
    0x21eae83: mov    rdi,rbx
    0x21eae86: mov    rsi,rax
    0x21eae89: call   1ec1b40 <GameCore::Definition::BarbarianTribe_UnitCondition::SetTribeType(char const*)@plt>
    0x21eae8e: mov    rax,QWORD PTR [r14]
    0x21eae91: mov    esi,0x4
    0x21eae96: mov    rdi,r14
    0x21eae99: call   QWORD PTR [rax+0xe8]
    0x21eae9f: mov    rdi,rbx
    0x21eaea2: mov    rsi,rax
    0x21eaea5: call   1e9df40 <GameCore::Definition::BarbarianTribe_UnitCondition::SetUnitType(char const*)@plt>
    0x21eaeaa: mov    rax,rbx
    0x21eaead: add    rsp,0x8
    0x21eaeb1: pop    rbx
    0x21eaeb2: pop    r14
    0x21eaeb4: ret
    0x21eaeb5: mov    r14,rax
    0x21eaeb8: mov    rdi,rbx
    0x21eaebb: call   1e79f60 <operator delete(void*)@plt>
    0x21eaec0: mov    rdi,r14
    0x21eaec3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eadd0);
}

// XP2 pending 0x21eaed0
const char * BarbarianTribe_UnitConditionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eaed0: lea    rax,[rip+0xc4bc93]        # 2e36b6a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf4a>
    0x21eaed7: ret
    */
    xp2::unimplemented(0x21eaed0);
}

// XP2 pending 0x21eaee0
const char * BarbarianTribe_UnitConditionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eaee0: lea    rax,[rip+0xc4bcb6]        # 2e36b9d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf7d>
    0x21eaee7: ret
    */
    xp2::unimplemented(0x21eaee0);
}

} // namespace xp2::GameCore::Definition
