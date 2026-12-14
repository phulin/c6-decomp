#include "xp2/GameCore/Definition/UnitPromotionClassCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221dca0
GameCore::Definition::UnitPromotionClass * UnitPromotionClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221dca0: push   r14
    0x221dca2: push   rbx
    0x221dca3: push   rax
    0x221dca4: mov    r14,rdi
    0x221dca7: mov    edi,0x60
    0x221dcac: call   1e72570 <operator new(unsigned long)@plt>
    0x221dcb1: mov    rbx,rax
    0x221dcb4: xorps  xmm0,xmm0
    0x221dcb7: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x221dcbb: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x221dcbf: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221dcc3: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221dcc7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221dccb: movaps XMMWORD PTR [rbx],xmm0
    0x221dcce: mov    rdi,rbx
    0x221dcd1: call   1ea10a0 <GameCore::Definition::UnitPromotionClass::UnitPromotionClass()@plt>
    0x221dcd6: mov    rax,QWORD PTR [r14]
    0x221dcd9: xor    esi,esi
    0x221dcdb: mov    rdi,r14
    0x221dcde: call   QWORD PTR [rax+0xf8]
    0x221dce4: mov    rdi,rbx
    0x221dce7: mov    esi,eax
    0x221dce9: call   1ec7510 <GameCore::Definition::UnitPromotionClass::SetDatabaseRowId(int)@plt>
    0x221dcee: mov    rax,QWORD PTR [r14]
    0x221dcf1: mov    esi,0x1
    0x221dcf6: mov    rdi,r14
    0x221dcf9: call   QWORD PTR [rax+0xe8]
    0x221dcff: mov    rdi,rbx
    0x221dd02: mov    rsi,rax
    0x221dd05: call   1eabfc0 <GameCore::Definition::UnitPromotionClass::SetName(char const*)@plt>
    0x221dd0a: mov    rax,QWORD PTR [r14]
    0x221dd0d: mov    esi,0x2
    0x221dd12: mov    rdi,r14
    0x221dd15: call   QWORD PTR [rax+0xe8]
    0x221dd1b: mov    rdi,rbx
    0x221dd1e: mov    rsi,rax
    0x221dd21: call   1f01ef0 <GameCore::Definition::UnitPromotionClass::SetPromotionClassType(char const*)@plt>
    0x221dd26: mov    rax,rbx
    0x221dd29: add    rsp,0x8
    0x221dd2d: pop    rbx
    0x221dd2e: pop    r14
    0x221dd30: ret
    0x221dd31: mov    r14,rax
    0x221dd34: mov    rdi,rbx
    0x221dd37: call   1e79f60 <operator delete(void*)@plt>
    0x221dd3c: mov    rdi,r14
    0x221dd3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221dca0);
}

// XP2 pending 0x221dd50
const char * UnitPromotionClassCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221dd50: lea    rax,[rip+0xc25484]        # 2e431db <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd5bb>
    0x221dd57: ret
    */
    xp2::unimplemented(0x221dd50);
}

// XP2 pending 0x221dd60
const char * UnitPromotionClassCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221dd60: lea    rax,[rip+0xc2549e]        # 2e43205 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd5e5>
    0x221dd67: ret
    */
    xp2::unimplemented(0x221dd60);
}

} // namespace xp2::GameCore::Definition
