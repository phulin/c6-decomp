#include "xp2/GameCore/Definition/District_CitizenYieldChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f5830
GameCore::Definition::District_CitizenYieldChange * District_CitizenYieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5830: push   r14
    0x21f5832: push   rbx
    0x21f5833: push   rax
    0x21f5834: mov    r14,rdi
    0x21f5837: mov    edi,0x40
    0x21f583c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5841: mov    rbx,rax
    0x21f5844: xorps  xmm0,xmm0
    0x21f5847: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f584b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f584f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f5853: movaps XMMWORD PTR [rbx],xmm0
    0x21f5856: mov    rdi,rbx
    0x21f5859: call   1f96830 <GameCore::Definition::District_CitizenYieldChange::District_CitizenYieldChange()@plt>
    0x21f585e: mov    rax,QWORD PTR [r14]
    0x21f5861: xor    esi,esi
    0x21f5863: mov    rdi,r14
    0x21f5866: call   QWORD PTR [rax+0xf8]
    0x21f586c: mov    rdi,rbx
    0x21f586f: mov    esi,eax
    0x21f5871: call   1f72bc0 <GameCore::Definition::District_CitizenYieldChange::SetDatabaseRowId(int)@plt>
    0x21f5876: mov    rax,QWORD PTR [r14]
    0x21f5879: mov    esi,0x1
    0x21f587e: mov    rdi,r14
    0x21f5881: call   QWORD PTR [rax+0xe8]
    0x21f5887: mov    rdi,rbx
    0x21f588a: mov    rsi,rax
    0x21f588d: call   1e9eef0 <GameCore::Definition::District_CitizenYieldChange::SetDistrictType(char const*)@plt>
    0x21f5892: mov    rax,QWORD PTR [r14]
    0x21f5895: mov    esi,0x2
    0x21f589a: mov    rdi,r14
    0x21f589d: call   QWORD PTR [rax+0xf8]
    0x21f58a3: mov    rdi,rbx
    0x21f58a6: mov    esi,eax
    0x21f58a8: call   1f39260 <GameCore::Definition::District_CitizenYieldChange::SetYieldChange(int)@plt>
    0x21f58ad: mov    rax,QWORD PTR [r14]
    0x21f58b0: mov    esi,0x3
    0x21f58b5: mov    rdi,r14
    0x21f58b8: call   QWORD PTR [rax+0xe8]
    0x21f58be: mov    rdi,rbx
    0x21f58c1: mov    rsi,rax
    0x21f58c4: call   1ee8050 <GameCore::Definition::District_CitizenYieldChange::SetYieldType(char const*)@plt>
    0x21f58c9: mov    rax,rbx
    0x21f58cc: add    rsp,0x8
    0x21f58d0: pop    rbx
    0x21f58d1: pop    r14
    0x21f58d3: ret
    0x21f58d4: mov    r14,rax
    0x21f58d7: mov    rdi,rbx
    0x21f58da: call   1e79f60 <operator delete(void*)@plt>
    0x21f58df: mov    rdi,r14
    0x21f58e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f5830);
}

// XP2 pending 0x21f58f0
const char * District_CitizenYieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f58f0: lea    rax,[rip+0xc444a9]        # 2e39da0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4180>
    0x21f58f7: ret
    */
    xp2::unimplemented(0x21f58f0);
}

// XP2 pending 0x21f5900
const char * District_CitizenYieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5900: lea    rax,[rip+0xc444cb]        # 2e39dd2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x41b2>
    0x21f5907: ret
    */
    xp2::unimplemented(0x21f5900);
}

} // namespace xp2::GameCore::Definition
