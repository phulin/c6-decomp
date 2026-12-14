#include "xp2/GameCore/Definition/Building_GreatWorkCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21edef0
GameCore::Definition::Building_GreatWork * Building_GreatWorkCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21edef0: push   r14
    0x21edef2: push   rbx
    0x21edef3: push   rax
    0x21edef4: mov    rbx,rdi
    0x21edef7: mov    edi,0x70
    0x21edefc: call   1e72570 <operator new(unsigned long)@plt>
    0x21edf01: mov    r14,rax
    0x21edf04: xorps  xmm0,xmm0
    0x21edf07: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21edf0c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21edf11: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21edf16: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21edf1b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21edf20: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21edf25: movaps XMMWORD PTR [r14],xmm0
    0x21edf29: mov    rdi,r14
    0x21edf2c: call   1f5bb80 <GameCore::Definition::Building_GreatWork::Building_GreatWork()@plt>
    0x21edf31: mov    rax,QWORD PTR [rbx]
    0x21edf34: xor    esi,esi
    0x21edf36: mov    rdi,rbx
    0x21edf39: call   QWORD PTR [rax+0xf8]
    0x21edf3f: mov    rdi,r14
    0x21edf42: mov    esi,eax
    0x21edf44: call   1e4d8e0 <GameCore::Definition::Building_GreatWork::SetDatabaseRowId(int)@plt>
    0x21edf49: mov    rax,QWORD PTR [rbx]
    0x21edf4c: mov    esi,0x1
    0x21edf51: mov    rdi,rbx
    0x21edf54: call   QWORD PTR [rax+0xe8]
    0x21edf5a: mov    rdi,r14
    0x21edf5d: mov    rsi,rax
    0x21edf60: call   1ec4710 <GameCore::Definition::Building_GreatWork::SetBuildingType(char const*)@plt>
    0x21edf65: mov    rax,QWORD PTR [rbx]
    0x21edf68: mov    esi,0x2
    0x21edf6d: mov    rdi,rbx
    0x21edf70: call   QWORD PTR [rax+0xe8]
    0x21edf76: mov    rdi,r14
    0x21edf79: mov    rsi,rax
    0x21edf7c: call   1fac240 <GameCore::Definition::Building_GreatWork::SetGreatWorkSlotType(char const*)@plt>
    0x21edf81: mov    rax,QWORD PTR [rbx]
    0x21edf84: mov    esi,0x3
    0x21edf89: mov    rdi,rbx
    0x21edf8c: call   QWORD PTR [rax+0xf8]
    0x21edf92: mov    rdi,r14
    0x21edf95: mov    esi,eax
    0x21edf97: call   1e47ce0 <GameCore::Definition::Building_GreatWork::SetNonUniquePersonTourism(int)@plt>
    0x21edf9c: mov    rax,QWORD PTR [rbx]
    0x21edf9f: mov    esi,0x4
    0x21edfa4: mov    rdi,rbx
    0x21edfa7: call   QWORD PTR [rax+0xf8]
    0x21edfad: mov    rdi,r14
    0x21edfb0: mov    esi,eax
    0x21edfb2: call   1f2e740 <GameCore::Definition::Building_GreatWork::SetNonUniquePersonYield(int)@plt>
    0x21edfb7: mov    rax,QWORD PTR [rbx]
    0x21edfba: mov    esi,0x5
    0x21edfbf: mov    rdi,rbx
    0x21edfc2: call   QWORD PTR [rax+0xf8]
    0x21edfc8: mov    rdi,r14
    0x21edfcb: mov    esi,eax
    0x21edfcd: call   1e8ce30 <GameCore::Definition::Building_GreatWork::SetNumSlots(int)@plt>
    0x21edfd2: mov    rax,QWORD PTR [rbx]
    0x21edfd5: mov    esi,0x6
    0x21edfda: mov    rdi,rbx
    0x21edfdd: call   QWORD PTR [rax+0xd0]
    0x21edfe3: cmp    eax,0x5
    0x21edfe6: jne    21edfef
    0x21edfe8: xor    esi,esi
    0x21edfea: mov    rdi,r14
    0x21edfed: jmp    21ee006
    0x21edfef: mov    rax,QWORD PTR [rbx]
    0x21edff2: mov    esi,0x6
    0x21edff7: mov    rdi,rbx
    0x21edffa: call   QWORD PTR [rax+0xe8]
    0x21ee000: mov    rdi,r14
    0x21ee003: mov    rsi,rax
    0x21ee006: call   1f3a210 <GameCore::Definition::Building_GreatWork::SetThemingBonusDescription(char const*)@plt>
    0x21ee00b: mov    rax,QWORD PTR [rbx]
    0x21ee00e: mov    esi,0x7
    0x21ee013: mov    rdi,rbx
    0x21ee016: call   QWORD PTR [rax+0xf0]
    0x21ee01c: movzx  esi,al
    0x21ee01f: mov    rdi,r14
    0x21ee022: call   1fa7570 <GameCore::Definition::Building_GreatWork::SetIsThemingSameEras(bool)@plt>
    0x21ee027: mov    rax,QWORD PTR [rbx]
    0x21ee02a: mov    esi,0x8
    0x21ee02f: mov    rdi,rbx
    0x21ee032: call   QWORD PTR [rax+0xf0]
    0x21ee038: movzx  esi,al
    0x21ee03b: mov    rdi,r14
    0x21ee03e: call   1f26aa0 <GameCore::Definition::Building_GreatWork::SetIsThemingSameObjectType(bool)@plt>
    0x21ee043: mov    rax,QWORD PTR [rbx]
    0x21ee046: mov    esi,0x9
    0x21ee04b: mov    rdi,rbx
    0x21ee04e: call   QWORD PTR [rax+0xf8]
    0x21ee054: mov    rdi,r14
    0x21ee057: mov    esi,eax
    0x21ee059: call   1ec6fd0 <GameCore::Definition::Building_GreatWork::SetThemingTourismMultiplier(int)@plt>
    0x21ee05e: mov    rax,QWORD PTR [rbx]
    0x21ee061: mov    esi,0xa
    0x21ee066: mov    rdi,rbx
    0x21ee069: call   QWORD PTR [rax+0xf0]
    0x21ee06f: movzx  esi,al
    0x21ee072: mov    rdi,r14
    0x21ee075: call   1e16b40 <GameCore::Definition::Building_GreatWork::SetIsThemingUniqueCivs(bool)@plt>
    0x21ee07a: mov    rax,QWORD PTR [rbx]
    0x21ee07d: mov    esi,0xb
    0x21ee082: mov    rdi,rbx
    0x21ee085: call   QWORD PTR [rax+0xf0]
    0x21ee08b: movzx  esi,al
    0x21ee08e: mov    rdi,r14
    0x21ee091: call   1e2dd90 <GameCore::Definition::Building_GreatWork::SetIsThemingUniquePerson(bool)@plt>
    0x21ee096: mov    rax,QWORD PTR [rbx]
    0x21ee099: mov    esi,0xc
    0x21ee09e: mov    rdi,rbx
    0x21ee0a1: call   QWORD PTR [rax+0xf8]
    0x21ee0a7: mov    rdi,r14
    0x21ee0aa: mov    esi,eax
    0x21ee0ac: call   1f5b780 <GameCore::Definition::Building_GreatWork::SetThemingYieldMultiplier(int)@plt>
    0x21ee0b1: mov    rax,r14
    0x21ee0b4: add    rsp,0x8
    0x21ee0b8: pop    rbx
    0x21ee0b9: pop    r14
    0x21ee0bb: ret
    0x21ee0bc: mov    rbx,rax
    0x21ee0bf: mov    rdi,r14
    0x21ee0c2: call   1e79f60 <operator delete(void*)@plt>
    0x21ee0c7: mov    rdi,rbx
    0x21ee0ca: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21edef0);
}

// XP2 pending 0x21ee0d0
const char * Building_GreatWorkCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ee0d0: lea    rax,[rip+0xc49645]        # 2e3771c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1afc>
    0x21ee0d7: ret
    */
    xp2::unimplemented(0x21ee0d0);
}

// XP2 pending 0x21ee0e0
const char * Building_GreatWorkCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ee0e0: lea    rax,[rip+0xc4965e]        # 2e37745 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b25>
    0x21ee0e7: ret
    */
    xp2::unimplemented(0x21ee0e0);
}

} // namespace xp2::GameCore::Definition
