#include "xp2/GameCore/Definition/CivilizationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21efa90
GameCore::Definition::Civilization * CivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21efa90: push   r14
    0x21efa92: push   rbx
    0x21efa93: push   rax
    0x21efa94: mov    rbx,rdi
    0x21efa97: mov    edi,0x120
    0x21efa9c: call   1e72570 <operator new(unsigned long)@plt>
    0x21efaa1: mov    r14,rax
    0x21efaa4: xor    esi,esi
    0x21efaa6: mov    edx,0x120
    0x21efaab: mov    rdi,r14
    0x21efaae: call   1f59c70 <memset@plt>
    0x21efab3: mov    rdi,r14
    0x21efab6: call   1f71b20 <GameCore::Definition::Civilization::Civilization()@plt>
    0x21efabb: mov    rax,QWORD PTR [rbx]
    0x21efabe: xor    esi,esi
    0x21efac0: mov    rdi,rbx
    0x21efac3: call   QWORD PTR [rax+0xf8]
    0x21efac9: mov    rdi,r14
    0x21efacc: mov    esi,eax
    0x21eface: call   1f58020 <GameCore::Definition::Civilization::SetDatabaseRowId(int)@plt>
    0x21efad3: mov    rax,QWORD PTR [rbx]
    0x21efad6: mov    esi,0x1
    0x21efadb: mov    rdi,rbx
    0x21efade: call   QWORD PTR [rax+0xe8]
    0x21efae4: mov    rdi,r14
    0x21efae7: mov    rsi,rax
    0x21efaea: call   1e24750 <GameCore::Definition::Civilization::SetAdjective(char const*)@plt>
    0x21efaef: mov    rax,QWORD PTR [rbx]
    0x21efaf2: mov    esi,0x2
    0x21efaf7: mov    rdi,rbx
    0x21efafa: call   QWORD PTR [rax+0xe8]
    0x21efb00: mov    rdi,r14
    0x21efb03: mov    rsi,rax
    0x21efb06: call   1efc0f0 <GameCore::Definition::Civilization::SetCivilizationType(char const*)@plt>
    0x21efb0b: mov    rax,QWORD PTR [rbx]
    0x21efb0e: mov    esi,0x3
    0x21efb13: mov    rdi,rbx
    0x21efb16: call   QWORD PTR [rax+0xd0]
    0x21efb1c: cmp    eax,0x5
    0x21efb1f: jne    21efb28
    0x21efb21: xor    esi,esi
    0x21efb23: mov    rdi,r14
    0x21efb26: jmp    21efb3f
    0x21efb28: mov    rax,QWORD PTR [rbx]
    0x21efb2b: mov    esi,0x3
    0x21efb30: mov    rdi,rbx
    0x21efb33: call   QWORD PTR [rax+0xe8]
    0x21efb39: mov    rdi,r14
    0x21efb3c: mov    rsi,rax
    0x21efb3f: call   1ecbcb0 <GameCore::Definition::Civilization::SetDescription(char const*)@plt>
    0x21efb44: mov    rax,QWORD PTR [rbx]
    0x21efb47: mov    esi,0x4
    0x21efb4c: mov    rdi,rbx
    0x21efb4f: call   QWORD PTR [rax+0xd0]
    0x21efb55: cmp    eax,0x5
    0x21efb58: jne    21efb61
    0x21efb5a: xor    esi,esi
    0x21efb5c: mov    rdi,r14
    0x21efb5f: jmp    21efb78
    0x21efb61: mov    rax,QWORD PTR [rbx]
    0x21efb64: mov    esi,0x4
    0x21efb69: mov    rdi,rbx
    0x21efb6c: call   QWORD PTR [rax+0xe8]
    0x21efb72: mov    rdi,r14
    0x21efb75: mov    rsi,rax
    0x21efb78: call   1f35b20 <GameCore::Definition::Civilization::SetEthnicity(char const*)@plt>
    0x21efb7d: mov    rax,QWORD PTR [rbx]
    0x21efb80: mov    esi,0x5
    0x21efb85: mov    rdi,rbx
    0x21efb88: call   QWORD PTR [rax+0xe8]
    0x21efb8e: mov    rdi,r14
    0x21efb91: mov    rsi,rax
    0x21efb94: call   1f405c0 <GameCore::Definition::Civilization::SetName(char const*)@plt>
    0x21efb99: mov    rax,QWORD PTR [rbx]
    0x21efb9c: mov    esi,0x6
    0x21efba1: mov    rdi,rbx
    0x21efba4: call   QWORD PTR [rax+0xf8]
    0x21efbaa: mov    rdi,r14
    0x21efbad: mov    esi,eax
    0x21efbaf: call   1fa6450 <GameCore::Definition::Civilization::SetRandomCityNameDepth(int)@plt>
    0x21efbb4: mov    rax,QWORD PTR [rbx]
    0x21efbb7: mov    esi,0x7
    0x21efbbc: mov    rdi,rbx
    0x21efbbf: call   QWORD PTR [rax+0xe8]
    0x21efbc5: mov    rdi,r14
    0x21efbc8: mov    rsi,rax
    0x21efbcb: call   1eda470 <GameCore::Definition::Civilization::SetStartingCivilizationLevelType(char const*)@plt>
    0x21efbd0: mov    rax,r14
    0x21efbd3: add    rsp,0x8
    0x21efbd7: pop    rbx
    0x21efbd8: pop    r14
    0x21efbda: ret
    0x21efbdb: mov    rbx,rax
    0x21efbde: mov    rdi,r14
    0x21efbe1: call   1e79f60 <operator delete(void*)@plt>
    0x21efbe6: mov    rdi,rbx
    0x21efbe9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21efa90);
}

// XP2 pending 0x21efbf0
const char * CivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21efbf0: lea    rax,[rip+0xc48497]        # 2e3808e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x246e>
    0x21efbf7: ret
    */
    xp2::unimplemented(0x21efbf0);
}

// XP2 pending 0x21efc00
const char * CivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21efc00: lea    rax,[rip+0xc484aa]        # 2e380b1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2491>
    0x21efc07: ret
    */
    xp2::unimplemented(0x21efc00);
}

} // namespace xp2::GameCore::Definition
