#include "xp2/GameCore/Definition/LoyaltyLevelCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2201a10
GameCore::Definition::LoyaltyLevel * LoyaltyLevelCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201a10: push   r14
    0x2201a12: push   rbx
    0x2201a13: push   rax
    0x2201a14: mov    rbx,rdi
    0x2201a17: mov    edi,0x50
    0x2201a1c: call   1e72570 <operator new(unsigned long)@plt>
    0x2201a21: mov    r14,rax
    0x2201a24: xorps  xmm0,xmm0
    0x2201a27: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2201a2c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2201a31: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2201a36: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2201a3b: movaps XMMWORD PTR [r14],xmm0
    0x2201a3f: mov    rdi,r14
    0x2201a42: call   1e526f0 <GameCore::Definition::LoyaltyLevel::LoyaltyLevel()@plt>
    0x2201a47: mov    rax,QWORD PTR [rbx]
    0x2201a4a: xor    esi,esi
    0x2201a4c: mov    rdi,rbx
    0x2201a4f: call   QWORD PTR [rax+0xf8]
    0x2201a55: mov    rdi,r14
    0x2201a58: mov    esi,eax
    0x2201a5a: call   1ebe1c0 <GameCore::Definition::LoyaltyLevel::SetDatabaseRowId(int)@plt>
    0x2201a5f: mov    rax,QWORD PTR [rbx]
    0x2201a62: mov    esi,0x1
    0x2201a67: mov    rdi,rbx
    0x2201a6a: call   QWORD PTR [rax+0xd0]
    0x2201a70: cmp    eax,0x5
    0x2201a73: jne    2201a7c
    0x2201a75: xor    esi,esi
    0x2201a77: mov    rdi,r14
    0x2201a7a: jmp    2201a93
    0x2201a7c: mov    rax,QWORD PTR [rbx]
    0x2201a7f: mov    esi,0x1
    0x2201a84: mov    rdi,rbx
    0x2201a87: call   QWORD PTR [rax+0xe8]
    0x2201a8d: mov    rdi,r14
    0x2201a90: mov    rsi,rax
    0x2201a93: call   1f83520 <GameCore::Definition::LoyaltyLevel::SetDescription(char const*)@plt>
    0x2201a98: mov    rax,QWORD PTR [rbx]
    0x2201a9b: mov    esi,0x2
    0x2201aa0: mov    rdi,rbx
    0x2201aa3: call   QWORD PTR [rax+0x118]
    0x2201aa9: mov    rdi,r14
    0x2201aac: call   1e3aa50 <GameCore::Definition::LoyaltyLevel::SetGrowthChange(float)@plt>
    0x2201ab1: mov    rax,QWORD PTR [rbx]
    0x2201ab4: mov    esi,0x3
    0x2201ab9: mov    rdi,rbx
    0x2201abc: call   QWORD PTR [rax+0x118]
    0x2201ac2: mov    rdi,r14
    0x2201ac5: call   1e2ed90 <GameCore::Definition::LoyaltyLevel::SetIdentityChange(float)@plt>
    0x2201aca: mov    rax,QWORD PTR [rbx]
    0x2201acd: mov    esi,0x4
    0x2201ad2: mov    rdi,rbx
    0x2201ad5: call   QWORD PTR [rax+0xe8]
    0x2201adb: mov    rdi,r14
    0x2201ade: mov    rsi,rax
    0x2201ae1: call   1e36d90 <GameCore::Definition::LoyaltyLevel::SetLoyaltyLevelType(char const*)@plt>
    0x2201ae6: mov    rax,QWORD PTR [rbx]
    0x2201ae9: mov    esi,0x5
    0x2201aee: mov    rdi,rbx
    0x2201af1: call   QWORD PTR [rax+0xf8]
    0x2201af7: mov    rdi,r14
    0x2201afa: mov    esi,eax
    0x2201afc: call   1f5e570 <GameCore::Definition::LoyaltyLevel::SetLoyaltyMax(int)@plt>
    0x2201b01: mov    rax,QWORD PTR [rbx]
    0x2201b04: mov    esi,0x6
    0x2201b09: mov    rdi,rbx
    0x2201b0c: call   QWORD PTR [rax+0xf8]
    0x2201b12: mov    rdi,r14
    0x2201b15: mov    esi,eax
    0x2201b17: call   1e97310 <GameCore::Definition::LoyaltyLevel::SetLoyaltyMin(int)@plt>
    0x2201b1c: mov    rax,QWORD PTR [rbx]
    0x2201b1f: mov    esi,0x7
    0x2201b24: mov    rdi,rbx
    0x2201b27: call   QWORD PTR [rax+0xe8]
    0x2201b2d: mov    rdi,r14
    0x2201b30: mov    rsi,rax
    0x2201b33: call   1fb60d0 <GameCore::Definition::LoyaltyLevel::SetName(char const*)@plt>
    0x2201b38: mov    rax,QWORD PTR [rbx]
    0x2201b3b: mov    esi,0x8
    0x2201b40: mov    rdi,rbx
    0x2201b43: call   QWORD PTR [rax+0x118]
    0x2201b49: mov    rdi,r14
    0x2201b4c: call   1f66170 <GameCore::Definition::LoyaltyLevel::SetYieldChange(float)@plt>
    0x2201b51: mov    rax,r14
    0x2201b54: add    rsp,0x8
    0x2201b58: pop    rbx
    0x2201b59: pop    r14
    0x2201b5b: ret
    0x2201b5c: mov    rbx,rax
    0x2201b5f: mov    rdi,r14
    0x2201b62: call   1e79f60 <operator delete(void*)@plt>
    0x2201b67: mov    rdi,rbx
    0x2201b6a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2201a10);
}

// XP2 pending 0x2201b70
const char * LoyaltyLevelCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201b70: lea    rax,[rip+0xc3bfac]        # 2e3db23 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7f03>
    0x2201b77: ret
    */
    xp2::unimplemented(0x2201b70);
}

// XP2 pending 0x2201b80
const char * LoyaltyLevelCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201b80: lea    rax,[rip+0xc3bfbf]        # 2e3db46 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7f26>
    0x2201b87: ret
    */
    xp2::unimplemented(0x2201b80);
}

} // namespace xp2::GameCore::Definition
