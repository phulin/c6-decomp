#include "xp2/GameCore/Definition/SavingTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2216f00
GameCore::Definition::SavingType * SavingTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216f00: push   r14
    0x2216f02: push   rbx
    0x2216f03: push   rax
    0x2216f04: mov    r14,rdi
    0x2216f07: mov    edi,0x28
    0x2216f0c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216f11: mov    rbx,rax
    0x2216f14: xorps  xmm0,xmm0
    0x2216f17: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2216f1b: movaps XMMWORD PTR [rbx],xmm0
    0x2216f1e: mov    QWORD PTR [rbx+0x20],0x0
    0x2216f26: mov    rdi,rbx
    0x2216f29: call   1e8c8d0 <GameCore::Definition::SavingType::SavingType()@plt>
    0x2216f2e: mov    rax,QWORD PTR [r14]
    0x2216f31: xor    esi,esi
    0x2216f33: mov    rdi,r14
    0x2216f36: call   QWORD PTR [rax+0xf8]
    0x2216f3c: mov    rdi,rbx
    0x2216f3f: mov    esi,eax
    0x2216f41: call   1e06dc0 <GameCore::Definition::SavingType::SetDatabaseRowId(int)@plt>
    0x2216f46: mov    rax,QWORD PTR [r14]
    0x2216f49: mov    esi,0x1
    0x2216f4e: mov    rdi,r14
    0x2216f51: call   QWORD PTR [rax+0xe8]
    0x2216f57: mov    rdi,rbx
    0x2216f5a: mov    rsi,rax
    0x2216f5d: call   1f51aa0 <GameCore::Definition::SavingType::SetSavingType(char const*)@plt>
    0x2216f62: mov    rax,rbx
    0x2216f65: add    rsp,0x8
    0x2216f69: pop    rbx
    0x2216f6a: pop    r14
    0x2216f6c: ret
    0x2216f6d: mov    r14,rax
    0x2216f70: mov    rdi,rbx
    0x2216f73: call   1e79f60 <operator delete(void*)@plt>
    0x2216f78: mov    rdi,r14
    0x2216f7b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2216f00);
}

// XP2 pending 0x2216f80
const char * SavingTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216f80: lea    rax,[rip+0xc2a238]        # 2e411bf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb59f>
    0x2216f87: ret
    */
    xp2::unimplemented(0x2216f80);
}

// XP2 pending 0x2216f90
const char * SavingTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216f90: lea    rax,[rip+0xc2a249]        # 2e411e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb5c0>
    0x2216f97: ret
    */
    xp2::unimplemented(0x2216f90);
}

} // namespace xp2::GameCore::Definition
