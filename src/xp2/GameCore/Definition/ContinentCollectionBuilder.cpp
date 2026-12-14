#include "xp2/GameCore/Definition/ContinentCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f0f90
GameCore::Definition::Continent * ContinentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f0f90: push   r14
    0x21f0f92: push   rbx
    0x21f0f93: push   rax
    0x21f0f94: mov    r14,rdi
    0x21f0f97: mov    edi,0x38
    0x21f0f9c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f0fa1: mov    rbx,rax
    0x21f0fa4: xorps  xmm0,xmm0
    0x21f0fa7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f0fab: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f0faf: movaps XMMWORD PTR [rbx],xmm0
    0x21f0fb2: mov    QWORD PTR [rbx+0x30],0x0
    0x21f0fba: mov    rdi,rbx
    0x21f0fbd: call   1e6e550 <GameCore::Definition::Continent::Continent()@plt>
    0x21f0fc2: mov    rax,QWORD PTR [r14]
    0x21f0fc5: xor    esi,esi
    0x21f0fc7: mov    rdi,r14
    0x21f0fca: call   QWORD PTR [rax+0xf8]
    0x21f0fd0: mov    rdi,rbx
    0x21f0fd3: mov    esi,eax
    0x21f0fd5: call   1f02890 <GameCore::Definition::Continent::SetDatabaseRowId(int)@plt>
    0x21f0fda: mov    rax,QWORD PTR [r14]
    0x21f0fdd: mov    esi,0x1
    0x21f0fe2: mov    rdi,r14
    0x21f0fe5: call   QWORD PTR [rax+0xe8]
    0x21f0feb: mov    rdi,rbx
    0x21f0fee: mov    rsi,rax
    0x21f0ff1: call   1ee9e50 <GameCore::Definition::Continent::SetContinentType(char const*)@plt>
    0x21f0ff6: mov    rax,QWORD PTR [r14]
    0x21f0ff9: mov    esi,0x2
    0x21f0ffe: mov    rdi,r14
    0x21f1001: call   QWORD PTR [rax+0xd0]
    0x21f1007: cmp    eax,0x5
    0x21f100a: jne    21f1013
    0x21f100c: xor    esi,esi
    0x21f100e: mov    rdi,rbx
    0x21f1011: jmp    21f102a
    0x21f1013: mov    rax,QWORD PTR [r14]
    0x21f1016: mov    esi,0x2
    0x21f101b: mov    rdi,r14
    0x21f101e: call   QWORD PTR [rax+0xe8]
    0x21f1024: mov    rdi,rbx
    0x21f1027: mov    rsi,rax
    0x21f102a: call   1e2d870 <GameCore::Definition::Continent::SetDescription(char const*)@plt>
    0x21f102f: mov    rax,rbx
    0x21f1032: add    rsp,0x8
    0x21f1036: pop    rbx
    0x21f1037: pop    r14
    0x21f1039: ret
    0x21f103a: mov    r14,rax
    0x21f103d: mov    rdi,rbx
    0x21f1040: call   1e79f60 <operator delete(void*)@plt>
    0x21f1045: mov    rdi,r14
    0x21f1048: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f0f90);
}

// XP2 pending 0x21f1050
const char * ContinentCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f1050: lea    rax,[rip+0xc47720]        # 2e38777 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2b57>
    0x21f1057: ret
    */
    xp2::unimplemented(0x21f1050);
}

// XP2 pending 0x21f1060
const char * ContinentCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f1060: lea    rax,[rip+0xc47730]        # 2e38797 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2b77>
    0x21f1067: ret
    */
    xp2::unimplemented(0x21f1060);
}

} // namespace xp2::GameCore::Definition
