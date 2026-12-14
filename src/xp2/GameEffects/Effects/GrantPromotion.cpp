#include "xp2/GameEffects/Effects/GrantPromotion.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236c770
const char * GrantPromotion::GetTypeName() {
    /* XP2 assembly
    0x236c770: lea    rax,[rip+0xb2e9fe]        # 2e9b175 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a45>
    0x236c777: ret
    */
    xp2::unimplemented(0x236c770);
}

// XP2 pending 0x236c780
void GrantPromotion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236c780: push   rax
    0x236c781: lea    rsi,[rip+0xb3310c]        # 2e9f894 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa164>
    0x236c788: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236c78d: lea    rsi,[rip+0xb2bf49]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236c794: mov    rdi,rax
    0x236c797: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236c79c: lea    rsi,[rip+0xb2e9e9]        # 2e9b18c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a5c>
    0x236c7a3: mov    rdi,rax
    0x236c7a6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236c7ab: mov    rdi,rax
    0x236c7ae: pop    rax
    0x236c7af: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x236c780);
}

// XP2 pending 0x2434790
// XP2 pending 0x24347c0
GrantPromotion::~GrantPromotion() {
    /* XP2 assembly
    0x2434790: push   rbx
    0x2434791: mov    rbx,rdi
    0x2434794: mov    rax,QWORD PTR [rip+0x16ea43d]        # 3b1ebd8 <vtable for GameEffects::Effects::GrantPromotion+0xd5c90>
    0x243479b: add    rax,0x10
    0x243479f: mov    QWORD PTR [rbx],rax
    0x24347a2: lea    rdi,[rbx+0x8]
    0x24347a6: call   1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24347ab: mov    rdi,rbx
    0x24347ae: pop    rbx
    0x24347af: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24347c0: push   rbx
    0x24347c1: mov    rbx,rdi
    0x24347c4: call   1e1f720 <GameEffects::Effects::GrantPromotion::~GrantPromotion()@plt>
    0x24347c9: mov    rdi,rbx
    0x24347cc: pop    rbx
    0x24347cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434790);
}

// XP2 pending 0x24ecd10
GrantPromotion::GrantPromotion() {
    /* XP2 assembly
    0x24ecd10: push   r14
    0x24ecd12: push   rbx
    0x24ecd13: push   rax
    0x24ecd14: mov    rbx,rdi
    0x24ecd17: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ecd1c: mov    rax,QWORD PTR [rip+0x1631eb5]        # 3b1ebd8 <vtable for GameEffects::Effects::GrantPromotion+0xd5c90>
    0x24ecd23: add    rax,0x10
    0x24ecd27: mov    QWORD PTR [rbx],rax
    0x24ecd2a: lea    rdi,[rbx+0x8]
    0x24ecd2e: call   1eef2a0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24ecd33: add    rsp,0x8
    0x24ecd37: pop    rbx
    0x24ecd38: pop    r14
    0x24ecd3a: ret
    0x24ecd3b: mov    r14,rax
    0x24ecd3e: mov    rdi,rbx
    0x24ecd41: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24ecd46: mov    rdi,r14
    0x24ecd49: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x24ecd10);
}

} // namespace xp2::GameEffects::Effects
