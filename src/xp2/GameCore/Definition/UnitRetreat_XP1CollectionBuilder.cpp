#include "xp2/GameCore/Definition/UnitRetreat_XP1CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221e110
GameCore::Definition::UnitRetreat_XP1 * UnitRetreat_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e110: push   r14
    0x221e112: push   rbx
    0x221e113: push   rax
    0x221e114: mov    r14,rdi
    0x221e117: mov    edi,0x58
    0x221e11c: call   1e72570 <operator new(unsigned long)@plt>
    0x221e121: mov    rbx,rax
    0x221e124: xorps  xmm0,xmm0
    0x221e127: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x221e12b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221e12f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221e133: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221e137: movaps XMMWORD PTR [rbx],xmm0
    0x221e13a: mov    QWORD PTR [rbx+0x50],0x0
    0x221e142: mov    rdi,rbx
    0x221e145: call   1fb2430 <GameCore::Definition::UnitRetreat_XP1::UnitRetreat_XP1()@plt>
    0x221e14a: mov    rax,QWORD PTR [r14]
    0x221e14d: xor    esi,esi
    0x221e14f: mov    rdi,r14
    0x221e152: call   QWORD PTR [rax+0xf8]
    0x221e158: mov    rdi,rbx
    0x221e15b: mov    esi,eax
    0x221e15d: call   1e118e0 <GameCore::Definition::UnitRetreat_XP1::SetDatabaseRowId(int)@plt>
    0x221e162: mov    rax,QWORD PTR [r14]
    0x221e165: mov    esi,0x1
    0x221e16a: mov    rdi,r14
    0x221e16d: call   QWORD PTR [rax+0xd0]
    0x221e173: cmp    eax,0x5
    0x221e176: jne    221e17f
    0x221e178: xor    esi,esi
    0x221e17a: mov    rdi,rbx
    0x221e17d: jmp    221e196
    0x221e17f: mov    rax,QWORD PTR [r14]
    0x221e182: mov    esi,0x1
    0x221e187: mov    rdi,r14
    0x221e18a: call   QWORD PTR [rax+0xe8]
    0x221e190: mov    rdi,rbx
    0x221e193: mov    rsi,rax
    0x221e196: call   1e623e0 <GameCore::Definition::UnitRetreat_XP1::SetBuildingType(char const*)@plt>
    0x221e19b: mov    rax,QWORD PTR [r14]
    0x221e19e: mov    esi,0x2
    0x221e1a3: mov    rdi,r14
    0x221e1a6: call   QWORD PTR [rax+0xd0]
    0x221e1ac: cmp    eax,0x5
    0x221e1af: jne    221e1b8
    0x221e1b1: xor    esi,esi
    0x221e1b3: mov    rdi,rbx
    0x221e1b6: jmp    221e1cf
    0x221e1b8: mov    rax,QWORD PTR [r14]
    0x221e1bb: mov    esi,0x2
    0x221e1c0: mov    rdi,r14
    0x221e1c3: call   QWORD PTR [rax+0xe8]
    0x221e1c9: mov    rdi,rbx
    0x221e1cc: mov    rsi,rax
    0x221e1cf: call   1fa8dc0 <GameCore::Definition::UnitRetreat_XP1::SetImprovementType(char const*)@plt>
    0x221e1d4: mov    rax,QWORD PTR [r14]
    0x221e1d7: mov    esi,0x3
    0x221e1dc: mov    rdi,r14
    0x221e1df: call   QWORD PTR [rax+0xe8]
    0x221e1e5: mov    rdi,rbx
    0x221e1e8: mov    rsi,rax
    0x221e1eb: call   1ee1970 <GameCore::Definition::UnitRetreat_XP1::SetUnitRetreatType(char const*)@plt>
    0x221e1f0: mov    rax,QWORD PTR [r14]
    0x221e1f3: mov    esi,0x4
    0x221e1f8: mov    rdi,r14
    0x221e1fb: call   QWORD PTR [rax+0xe8]
    0x221e201: mov    rdi,rbx
    0x221e204: mov    rsi,rax
    0x221e207: call   1f2c2e0 <GameCore::Definition::UnitRetreat_XP1::SetUnitType(char const*)@plt>
    0x221e20c: mov    rax,rbx
    0x221e20f: add    rsp,0x8
    0x221e213: pop    rbx
    0x221e214: pop    r14
    0x221e216: ret
    0x221e217: mov    r14,rax
    0x221e21a: mov    rdi,rbx
    0x221e21d: call   1e79f60 <operator delete(void*)@plt>
    0x221e222: mov    rdi,r14
    0x221e225: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221e110);
}

// XP2 pending 0x221e230
const char * UnitRetreat_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e230: lea    rax,[rip+0xc25117]        # 2e4334e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd72e>
    0x221e237: ret
    */
    xp2::unimplemented(0x221e230);
}

// XP2 pending 0x221e240
const char * UnitRetreat_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e240: lea    rax,[rip+0xc2512d]        # 2e43374 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd754>
    0x221e247: ret
    */
    xp2::unimplemented(0x221e240);
}

} // namespace xp2::GameCore::Definition
