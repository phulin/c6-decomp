#include "xp2/GameCore/Definition/VisibilityCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221f010
GameCore::Definition::Visibility * VisibilityCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221f010: push   r14
    0x221f012: push   rbx
    0x221f013: push   rax
    0x221f014: mov    r14,rdi
    0x221f017: mov    edi,0x38
    0x221f01c: call   1e72570 <operator new(unsigned long)@plt>
    0x221f021: mov    rbx,rax
    0x221f024: xorps  xmm0,xmm0
    0x221f027: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221f02b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221f02f: movaps XMMWORD PTR [rbx],xmm0
    0x221f032: mov    QWORD PTR [rbx+0x30],0x0
    0x221f03a: mov    rdi,rbx
    0x221f03d: call   1f8da60 <GameCore::Definition::Visibility::Visibility()@plt>
    0x221f042: mov    rax,QWORD PTR [r14]
    0x221f045: xor    esi,esi
    0x221f047: mov    rdi,r14
    0x221f04a: call   QWORD PTR [rax+0xf8]
    0x221f050: mov    rdi,rbx
    0x221f053: mov    esi,eax
    0x221f055: call   1f024e0 <GameCore::Definition::Visibility::SetDatabaseRowId(int)@plt>
    0x221f05a: mov    rax,QWORD PTR [r14]
    0x221f05d: mov    esi,0x1
    0x221f062: mov    rdi,r14
    0x221f065: call   QWORD PTR [rax+0xe8]
    0x221f06b: mov    rdi,rbx
    0x221f06e: mov    rsi,rax
    0x221f071: call   1e85c70 <GameCore::Definition::Visibility::SetName(char const*)@plt>
    0x221f076: mov    rax,QWORD PTR [r14]
    0x221f079: mov    esi,0x2
    0x221f07e: mov    rdi,r14
    0x221f081: call   QWORD PTR [rax+0xf0]
    0x221f087: movzx  esi,al
    0x221f08a: mov    rdi,rbx
    0x221f08d: call   1ebb490 <GameCore::Definition::Visibility::SetIsRevealAgendas(bool)@plt>
    0x221f092: mov    rax,QWORD PTR [r14]
    0x221f095: mov    esi,0x3
    0x221f09a: mov    rdi,r14
    0x221f09d: call   QWORD PTR [rax+0xe8]
    0x221f0a3: mov    rdi,rbx
    0x221f0a6: mov    rsi,rax
    0x221f0a9: call   1e01250 <GameCore::Definition::Visibility::SetVisibilityType(char const*)@plt>
    0x221f0ae: mov    rax,rbx
    0x221f0b1: add    rsp,0x8
    0x221f0b5: pop    rbx
    0x221f0b6: pop    r14
    0x221f0b8: ret
    0x221f0b9: mov    r14,rax
    0x221f0bc: mov    rdi,rbx
    0x221f0bf: call   1e79f60 <operator delete(void*)@plt>
    0x221f0c4: mov    rdi,r14
    0x221f0c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221f010);
}

// XP2 pending 0x221f0d0
const char * VisibilityCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221f0d0: lea    rax,[rip+0xc247b1]        # 2e43888 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdc68>
    0x221f0d7: ret
    */
    xp2::unimplemented(0x221f0d0);
}

// XP2 pending 0x221f0e0
const char * VisibilityCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221f0e0: lea    rax,[rip+0xc247c3]        # 2e438aa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdc8a>
    0x221f0e7: ret
    */
    xp2::unimplemented(0x221f0e0);
}

} // namespace xp2::GameCore::Definition
