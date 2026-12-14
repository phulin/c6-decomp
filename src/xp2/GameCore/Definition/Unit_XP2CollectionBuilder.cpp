#include "xp2/GameCore/Definition/Unit_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221ea20
GameCore::Definition::Unit_XP2 * Unit_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221ea20: push   r14
    0x221ea22: push   rbx
    0x221ea23: push   rax
    0x221ea24: mov    rbx,rdi
    0x221ea27: mov    edi,0x58
    0x221ea2c: call   1e72570 <operator new(unsigned long)@plt>
    0x221ea31: mov    r14,rax
    0x221ea34: xorps  xmm0,xmm0
    0x221ea37: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221ea3c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221ea41: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221ea46: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221ea4b: movaps XMMWORD PTR [r14],xmm0
    0x221ea4f: mov    QWORD PTR [r14+0x50],0x0
    0x221ea57: mov    rdi,r14
    0x221ea5a: call   1f46ff0 <GameCore::Definition::Unit_XP2::Unit_XP2()@plt>
    0x221ea5f: mov    rax,QWORD PTR [rbx]
    0x221ea62: xor    esi,esi
    0x221ea64: mov    rdi,rbx
    0x221ea67: call   QWORD PTR [rax+0xf8]
    0x221ea6d: mov    rdi,r14
    0x221ea70: mov    esi,eax
    0x221ea72: call   1f3f610 <GameCore::Definition::Unit_XP2::SetDatabaseRowId(int)@plt>
    0x221ea77: mov    rax,QWORD PTR [rbx]
    0x221ea7a: mov    esi,0x1
    0x221ea7f: mov    rdi,rbx
    0x221ea82: call   QWORD PTR [rax+0xf0]
    0x221ea88: movzx  esi,al
    0x221ea8b: mov    rdi,r14
    0x221ea8e: call   1fa5e60 <GameCore::Definition::Unit_XP2::SetIsCanCauseDisasters(bool)@plt>
    0x221ea93: mov    rax,QWORD PTR [rbx]
    0x221ea96: mov    esi,0x2
    0x221ea9b: mov    rdi,rbx
    0x221ea9e: call   QWORD PTR [rax+0xf0]
    0x221eaa4: movzx  esi,al
    0x221eaa7: mov    rdi,r14
    0x221eaaa: call   1f05430 <GameCore::Definition::Unit_XP2::SetIsCanEarnExperience(bool)@plt>
    0x221eaaf: mov    rax,QWORD PTR [rbx]
    0x221eab2: mov    esi,0x3
    0x221eab7: mov    rdi,rbx
    0x221eaba: call   QWORD PTR [rax+0xf0]
    0x221eac0: movzx  esi,al
    0x221eac3: mov    rdi,r14
    0x221eac6: call   1e017e0 <GameCore::Definition::Unit_XP2::SetIsCanFormMilitaryFormation(bool)@plt>
    0x221eacb: mov    rax,QWORD PTR [rbx]
    0x221eace: mov    esi,0x4
    0x221ead3: mov    rdi,rbx
    0x221ead6: call   QWORD PTR [rax+0xf0]
    0x221eadc: movzx  esi,al
    0x221eadf: mov    rdi,r14
    0x221eae2: call   1e5d6e0 <GameCore::Definition::Unit_XP2::SetIsCanSacrificeUnits(bool)@plt>
    0x221eae7: mov    rax,QWORD PTR [rbx]
    0x221eaea: mov    esi,0x5
    0x221eaef: mov    rdi,rbx
    0x221eaf2: call   QWORD PTR [rax+0xf0]
    0x221eaf8: movzx  esi,al
    0x221eafb: mov    rdi,r14
    0x221eafe: call   1f5c690 <GameCore::Definition::Unit_XP2::SetIsMajorCivOnly(bool)@plt>
    0x221eb03: mov    rax,QWORD PTR [rbx]
    0x221eb06: mov    esi,0x6
    0x221eb0b: mov    rdi,rbx
    0x221eb0e: call   QWORD PTR [rax+0xf8]
    0x221eb14: mov    rdi,r14
    0x221eb17: mov    esi,eax
    0x221eb19: call   1f724e0 <GameCore::Definition::Unit_XP2::SetResourceCost(int)@plt>
    0x221eb1e: mov    rax,QWORD PTR [rbx]
    0x221eb21: mov    esi,0x7
    0x221eb26: mov    rdi,rbx
    0x221eb29: call   QWORD PTR [rax+0xf8]
    0x221eb2f: mov    rdi,r14
    0x221eb32: mov    esi,eax
    0x221eb34: call   1e572d0 <GameCore::Definition::Unit_XP2::SetResourceMaintenanceAmount(int)@plt>
    0x221eb39: mov    rax,QWORD PTR [rbx]
    0x221eb3c: mov    esi,0x8
    0x221eb41: mov    rdi,rbx
    0x221eb44: call   QWORD PTR [rax+0xd0]
    0x221eb4a: cmp    eax,0x5
    0x221eb4d: jne    221eb56
    0x221eb4f: xor    esi,esi
    0x221eb51: mov    rdi,r14
    0x221eb54: jmp    221eb6d
    0x221eb56: mov    rax,QWORD PTR [rbx]
    0x221eb59: mov    esi,0x8
    0x221eb5e: mov    rdi,rbx
    0x221eb61: call   QWORD PTR [rax+0xe8]
    0x221eb67: mov    rdi,r14
    0x221eb6a: mov    rsi,rax
    0x221eb6d: call   1e99950 <GameCore::Definition::Unit_XP2::SetResourceMaintenanceType(char const*)@plt>
    0x221eb72: mov    rax,QWORD PTR [rbx]
    0x221eb75: mov    esi,0x9
    0x221eb7a: mov    rdi,rbx
    0x221eb7d: call   QWORD PTR [rax+0xf8]
    0x221eb83: mov    rdi,r14
    0x221eb86: mov    esi,eax
    0x221eb88: call   1e58c20 <GameCore::Definition::Unit_XP2::SetTourismBomb(int)@plt>
    0x221eb8d: mov    rax,QWORD PTR [rbx]
    0x221eb90: mov    esi,0xa
    0x221eb95: mov    rdi,rbx
    0x221eb98: call   QWORD PTR [rax+0xf0]
    0x221eb9e: movzx  esi,al
    0x221eba1: mov    rdi,r14
    0x221eba4: call   1f2a230 <GameCore::Definition::Unit_XP2::SetIsTourismBombPossible(bool)@plt>
    0x221eba9: mov    rax,QWORD PTR [rbx]
    0x221ebac: mov    esi,0xb
    0x221ebb1: mov    rdi,rbx
    0x221ebb4: call   QWORD PTR [rax+0xe8]
    0x221ebba: mov    rdi,r14
    0x221ebbd: mov    rsi,rax
    0x221ebc0: call   1e2fe40 <GameCore::Definition::Unit_XP2::SetUnitType(char const*)@plt>
    0x221ebc5: mov    rax,r14
    0x221ebc8: add    rsp,0x8
    0x221ebcc: pop    rbx
    0x221ebcd: pop    r14
    0x221ebcf: ret
    0x221ebd0: mov    rbx,rax
    0x221ebd3: mov    rdi,r14
    0x221ebd6: call   1e79f60 <operator delete(void*)@plt>
    0x221ebdb: mov    rdi,rbx
    0x221ebde: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221ea20);
}

// XP2 pending 0x221ebf0
const char * Unit_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221ebf0: lea    rax,[rip+0xc24aa5]        # 2e4369c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xda7c>
    0x221ebf7: ret
    */
    xp2::unimplemented(0x221ebf0);
}

// XP2 pending 0x221ec00
const char * Unit_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221ec00: lea    rax,[rip+0xc24ab4]        # 2e436bb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xda9b>
    0x221ec07: ret
    */
    xp2::unimplemented(0x221ec00);
}

} // namespace xp2::GameCore::Definition
