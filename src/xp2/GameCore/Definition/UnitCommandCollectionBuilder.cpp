#include "xp2/GameCore/Definition/UnitCommandCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221cca0
GameCore::Definition::UnitCommand * UnitCommandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221cca0: push   r14
    0x221cca2: push   rbx
    0x221cca3: push   rax
    0x221cca4: mov    rbx,rdi
    0x221cca7: mov    edi,0xd0
    0x221ccac: call   1e72570 <operator new(unsigned long)@plt>
    0x221ccb1: mov    r14,rax
    0x221ccb4: xorps  xmm0,xmm0
    0x221ccb7: movaps XMMWORD PTR [r14+0xc0],xmm0
    0x221ccbf: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x221ccc7: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x221cccf: movaps XMMWORD PTR [r14+0x90],xmm0
    0x221ccd7: movaps XMMWORD PTR [r14+0x80],xmm0
    0x221ccdf: movaps XMMWORD PTR [r14+0x70],xmm0
    0x221cce4: movaps XMMWORD PTR [r14+0x60],xmm0
    0x221cce9: movaps XMMWORD PTR [r14+0x50],xmm0
    0x221ccee: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221ccf3: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221ccf8: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221ccfd: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221cd02: movaps XMMWORD PTR [r14],xmm0
    0x221cd06: mov    rdi,r14
    0x221cd09: call   1e9c500 <GameCore::Definition::UnitCommand::UnitCommand()@plt>
    0x221cd0e: mov    rax,QWORD PTR [rbx]
    0x221cd11: xor    esi,esi
    0x221cd13: mov    rdi,rbx
    0x221cd16: call   QWORD PTR [rax+0xf8]
    0x221cd1c: mov    rdi,r14
    0x221cd1f: mov    esi,eax
    0x221cd21: call   1f644f0 <GameCore::Definition::UnitCommand::SetDatabaseRowId(int)@plt>
    0x221cd26: mov    rax,QWORD PTR [rbx]
    0x221cd29: mov    esi,0x1
    0x221cd2e: mov    rdi,rbx
    0x221cd31: call   QWORD PTR [rax+0xd0]
    0x221cd37: cmp    eax,0x5
    0x221cd3a: jne    221cd43
    0x221cd3c: xor    esi,esi
    0x221cd3e: mov    rdi,r14
    0x221cd41: jmp    221cd5a
    0x221cd43: mov    rax,QWORD PTR [rbx]
    0x221cd46: mov    esi,0x1
    0x221cd4b: mov    rdi,rbx
    0x221cd4e: call   QWORD PTR [rax+0xe8]
    0x221cd54: mov    rdi,r14
    0x221cd57: mov    rsi,rax
    0x221cd5a: call   1e0a7f0 <GameCore::Definition::UnitCommand::SetCategoryInUI(char const*)@plt>
    0x221cd5f: mov    rax,QWORD PTR [rbx]
    0x221cd62: mov    esi,0x2
    0x221cd67: mov    rdi,rbx
    0x221cd6a: call   QWORD PTR [rax+0xe8]
    0x221cd70: mov    rdi,r14
    0x221cd73: mov    rsi,rax
    0x221cd76: call   1eda350 <GameCore::Definition::UnitCommand::SetCommandType(char const*)@plt>
    0x221cd7b: mov    rax,QWORD PTR [rbx]
    0x221cd7e: mov    esi,0x3
    0x221cd83: mov    rdi,rbx
    0x221cd86: call   QWORD PTR [rax+0xe8]
    0x221cd8c: mov    rdi,r14
    0x221cd8f: mov    rsi,rax
    0x221cd92: call   1f30140 <GameCore::Definition::UnitCommand::SetDescription(char const*)@plt>
    0x221cd97: mov    rax,QWORD PTR [rbx]
    0x221cd9a: mov    esi,0x4
    0x221cd9f: mov    rdi,rbx
    0x221cda2: call   QWORD PTR [rax+0xd0]
    0x221cda8: cmp    eax,0x5
    0x221cdab: jne    221cdb4
    0x221cdad: xor    esi,esi
    0x221cdaf: mov    rdi,r14
    0x221cdb2: jmp    221cdcb
    0x221cdb4: mov    rax,QWORD PTR [rbx]
    0x221cdb7: mov    esi,0x4
    0x221cdbc: mov    rdi,rbx
    0x221cdbf: call   QWORD PTR [rax+0xe8]
    0x221cdc5: mov    rdi,r14
    0x221cdc8: mov    rsi,rax
    0x221cdcb: call   1f9a190 <GameCore::Definition::UnitCommand::SetDisabledHelp(char const*)@plt>
    0x221cdd0: mov    rax,QWORD PTR [rbx]
    0x221cdd3: mov    esi,0x5
    0x221cdd8: mov    rdi,rbx
    0x221cddb: call   QWORD PTR [rax+0xd0]
    0x221cde1: cmp    eax,0x5
    0x221cde4: jne    221cded
    0x221cde6: xor    esi,esi
    0x221cde8: mov    rdi,r14
    0x221cdeb: jmp    221ce04
    0x221cded: mov    rax,QWORD PTR [rbx]
    0x221cdf0: mov    esi,0x5
    0x221cdf5: mov    rdi,rbx
    0x221cdf8: call   QWORD PTR [rax+0xe8]
    0x221cdfe: mov    rdi,r14
    0x221ce01: mov    rsi,rax
    0x221ce04: call   1e416f0 <GameCore::Definition::UnitCommand::SetHelp(char const*)@plt>
    0x221ce09: mov    rax,QWORD PTR [rbx]
    0x221ce0c: mov    esi,0x6
    0x221ce11: mov    rdi,rbx
    0x221ce14: call   QWORD PTR [rax+0xf0]
    0x221ce1a: movzx  esi,al
    0x221ce1d: mov    rdi,r14
    0x221ce20: call   1f7a2e0 <GameCore::Definition::UnitCommand::SetIsHoldCycling(bool)@plt>
    0x221ce25: mov    rax,QWORD PTR [rbx]
    0x221ce28: mov    esi,0x7
    0x221ce2d: mov    rdi,rbx
    0x221ce30: call   QWORD PTR [rax+0xd0]
    0x221ce36: cmp    eax,0x5
    0x221ce39: jne    221ce42
    0x221ce3b: xor    esi,esi
    0x221ce3d: mov    rdi,r14
    0x221ce40: jmp    221ce59
    0x221ce42: mov    rax,QWORD PTR [rbx]
    0x221ce45: mov    esi,0x7
    0x221ce4a: mov    rdi,rbx
    0x221ce4d: call   QWORD PTR [rax+0xe8]
    0x221ce53: mov    rdi,r14
    0x221ce56: mov    rsi,rax
    0x221ce59: call   1e3b110 <GameCore::Definition::UnitCommand::SetHotkeyId(char const*)@plt>
    0x221ce5e: mov    rax,QWORD PTR [rbx]
    0x221ce61: mov    esi,0x8
    0x221ce66: mov    rdi,rbx
    0x221ce69: call   QWORD PTR [rax+0xe8]
    0x221ce6f: mov    rdi,r14
    0x221ce72: mov    rsi,rax
    0x221ce75: call   1f65550 <GameCore::Definition::UnitCommand::SetIcon(char const*)@plt>
    0x221ce7a: mov    rax,QWORD PTR [rbx]
    0x221ce7d: mov    esi,0x9
    0x221ce82: mov    rdi,rbx
    0x221ce85: call   QWORD PTR [rax+0xd0]
    0x221ce8b: cmp    eax,0x5
    0x221ce8e: jne    221ce97
    0x221ce90: xor    esi,esi
    0x221ce92: mov    rdi,r14
    0x221ce95: jmp    221ceae
    0x221ce97: mov    rax,QWORD PTR [rbx]
    0x221ce9a: mov    esi,0x9
    0x221ce9f: mov    rdi,rbx
    0x221cea2: call   QWORD PTR [rax+0xe8]
    0x221cea8: mov    rdi,r14
    0x221ceab: mov    rsi,rax
    0x221ceae: call   1e1e1e0 <GameCore::Definition::UnitCommand::SetInterfaceMode(char const*)@plt>
    0x221ceb3: mov    rax,QWORD PTR [rbx]
    0x221ceb6: mov    esi,0xa
    0x221cebb: mov    rdi,rbx
    0x221cebe: call   QWORD PTR [rax+0xf8]
    0x221cec4: mov    rdi,r14
    0x221cec7: mov    esi,eax
    0x221cec9: call   1f6be50 <GameCore::Definition::UnitCommand::SetMaxEra(int)@plt>
    0x221cece: mov    rax,QWORD PTR [rbx]
    0x221ced1: mov    esi,0xb
    0x221ced6: mov    rdi,rbx
    0x221ced9: call   QWORD PTR [rax+0xd0]
    0x221cedf: cmp    eax,0x5
    0x221cee2: jne    221ceeb
    0x221cee4: xor    esi,esi
    0x221cee6: mov    rdi,r14
    0x221cee9: jmp    221cf02
    0x221ceeb: mov    rax,QWORD PTR [rbx]
    0x221ceee: mov    esi,0xb
    0x221cef3: mov    rdi,rbx
    0x221cef6: call   QWORD PTR [rax+0xe8]
    0x221cefc: mov    rdi,r14
    0x221ceff: mov    rsi,rax
    0x221cf02: call   1eccdb0 <GameCore::Definition::UnitCommand::SetPrereqCivic(char const*)@plt>
    0x221cf07: mov    rax,QWORD PTR [rbx]
    0x221cf0a: mov    esi,0xc
    0x221cf0f: mov    rdi,rbx
    0x221cf12: call   QWORD PTR [rax+0xd0]
    0x221cf18: cmp    eax,0x5
    0x221cf1b: jne    221cf24
    0x221cf1d: xor    esi,esi
    0x221cf1f: mov    rdi,r14
    0x221cf22: jmp    221cf3b
    0x221cf24: mov    rax,QWORD PTR [rbx]
    0x221cf27: mov    esi,0xc
    0x221cf2c: mov    rdi,rbx
    0x221cf2f: call   QWORD PTR [rax+0xe8]
    0x221cf35: mov    rdi,r14
    0x221cf38: mov    rsi,rax
    0x221cf3b: call   1e4e930 <GameCore::Definition::UnitCommand::SetPrereqTech(char const*)@plt>
    0x221cf40: mov    rax,QWORD PTR [rbx]
    0x221cf43: mov    esi,0xd
    0x221cf48: mov    rdi,rbx
    0x221cf4b: call   QWORD PTR [rax+0xd0]
    0x221cf51: cmp    eax,0x5
    0x221cf54: jne    221cf5d
    0x221cf56: xor    esi,esi
    0x221cf58: mov    rdi,r14
    0x221cf5b: jmp    221cf74
    0x221cf5d: mov    rax,QWORD PTR [rbx]
    0x221cf60: mov    esi,0xd
    0x221cf65: mov    rdi,rbx
    0x221cf68: call   QWORD PTR [rax+0xe8]
    0x221cf6e: mov    rdi,r14
    0x221cf71: mov    rsi,rax
    0x221cf74: call   1e46040 <GameCore::Definition::UnitCommand::SetSound(char const*)@plt>
    0x221cf79: mov    rax,QWORD PTR [rbx]
    0x221cf7c: mov    esi,0xe
    0x221cf81: mov    rdi,rbx
    0x221cf84: call   QWORD PTR [rax+0xf0]
    0x221cf8a: movzx  esi,al
    0x221cf8d: mov    rdi,r14
    0x221cf90: call   1f084b0 <GameCore::Definition::UnitCommand::SetIsVisibleInUI(bool)@plt>
    0x221cf95: mov    rax,r14
    0x221cf98: add    rsp,0x8
    0x221cf9c: pop    rbx
    0x221cf9d: pop    r14
    0x221cf9f: ret
    0x221cfa0: mov    rbx,rax
    0x221cfa3: mov    rdi,r14
    0x221cfa6: call   1e79f60 <operator delete(void*)@plt>
    0x221cfab: mov    rdi,rbx
    0x221cfae: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221cca0);
}

// XP2 pending 0x221cfc0
const char * UnitCommandCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221cfc0: lea    rax,[rip+0xc25ea2]        # 2e42e69 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd249>
    0x221cfc7: ret
    */
    xp2::unimplemented(0x221cfc0);
}

// XP2 pending 0x221cfd0
const char * UnitCommandCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221cfd0: lea    rax,[rip+0xc25eb4]        # 2e42e8b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd26b>
    0x221cfd7: ret
    */
    xp2::unimplemented(0x221cfd0);
}

} // namespace xp2::GameCore::Definition
