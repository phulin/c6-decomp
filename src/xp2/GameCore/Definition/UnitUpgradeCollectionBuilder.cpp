#include "xp2/GameCore/Definition/UnitUpgradeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221e2b0
GameCore::Definition::UnitUpgrade * UnitUpgradeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e2b0: push   r14
    0x221e2b2: push   rbx
    0x221e2b3: push   rax
    0x221e2b4: mov    r14,rdi
    0x221e2b7: mov    edi,0x40
    0x221e2bc: call   1e72570 <operator new(unsigned long)@plt>
    0x221e2c1: mov    rbx,rax
    0x221e2c4: xorps  xmm0,xmm0
    0x221e2c7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221e2cb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221e2cf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221e2d3: movaps XMMWORD PTR [rbx],xmm0
    0x221e2d6: mov    rdi,rbx
    0x221e2d9: call   1e9e4f0 <GameCore::Definition::UnitUpgrade::UnitUpgrade()@plt>
    0x221e2de: mov    rax,QWORD PTR [r14]
    0x221e2e1: xor    esi,esi
    0x221e2e3: mov    rdi,r14
    0x221e2e6: call   QWORD PTR [rax+0xf8]
    0x221e2ec: mov    rdi,rbx
    0x221e2ef: mov    esi,eax
    0x221e2f1: call   1edf100 <GameCore::Definition::UnitUpgrade::SetDatabaseRowId(int)@plt>
    0x221e2f6: mov    rax,QWORD PTR [r14]
    0x221e2f9: mov    esi,0x1
    0x221e2fe: mov    rdi,r14
    0x221e301: call   QWORD PTR [rax+0xe8]
    0x221e307: mov    rdi,rbx
    0x221e30a: mov    rsi,rax
    0x221e30d: call   1fb40d0 <GameCore::Definition::UnitUpgrade::SetUnit(char const*)@plt>
    0x221e312: mov    rax,QWORD PTR [r14]
    0x221e315: mov    esi,0x2
    0x221e31a: mov    rdi,r14
    0x221e31d: call   QWORD PTR [rax+0xe8]
    0x221e323: mov    rdi,rbx
    0x221e326: mov    rsi,rax
    0x221e329: call   1f0c7e0 <GameCore::Definition::UnitUpgrade::SetUpgradeUnit(char const*)@plt>
    0x221e32e: mov    rax,rbx
    0x221e331: add    rsp,0x8
    0x221e335: pop    rbx
    0x221e336: pop    r14
    0x221e338: ret
    0x221e339: mov    r14,rax
    0x221e33c: mov    rdi,rbx
    0x221e33f: call   1e79f60 <operator delete(void*)@plt>
    0x221e344: mov    rdi,r14
    0x221e347: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221e2b0);
}

// XP2 pending 0x221e350
const char * UnitUpgradeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e350: lea    rax,[rip+0xc25089]        # 2e433e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd7c0>
    0x221e357: ret
    */
    xp2::unimplemented(0x221e350);
}

// XP2 pending 0x221e360
const char * UnitUpgradeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e360: lea    rax,[rip+0xc2509b]        # 2e43402 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd7e2>
    0x221e367: ret
    */
    xp2::unimplemented(0x221e360);
}

} // namespace xp2::GameCore::Definition
