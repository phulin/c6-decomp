#include "xp2/GameEffects/Effects/PlayerSendOutGoldToEmergenciesOfType.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dd6a0
const char * PlayerSendOutGoldToEmergenciesOfType::GetTypeName() {
    /* XP2 assembly
    0x23dd6a0: lea    rax,[rip+0xac6f3d]        # 2ea45e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeeb4>
    0x23dd6a7: ret
    */
    xp2::unimplemented(0x23dd6a0);
}

// XP2 pending 0x23dd6b0
void PlayerSendOutGoldToEmergenciesOfType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dd6b0: ret
    */
    xp2::unimplemented(0x23dd6b0);
}

// XP2 pending 0x2438c40
PlayerSendOutGoldToEmergenciesOfType::~PlayerSendOutGoldToEmergenciesOfType() {
    /* XP2 assembly
    0x2438c40: push   rbx
    0x2438c41: mov    rbx,rdi
    0x2438c44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438c49: mov    rdi,rbx
    0x2438c4c: pop    rbx
    0x2438c4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438c40);
}

// XP2 pending 0x26211b0
PlayerSendOutGoldToEmergenciesOfType::PlayerSendOutGoldToEmergenciesOfType() {
    /* XP2 assembly
    0x26211b0: push   rbx
    0x26211b1: mov    rbx,rdi
    0x26211b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26211b9: mov    rax,QWORD PTR [rip+0x14fbda0]        # 3b1cf60 <vtable for GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType+0xbded8>
    0x26211c0: add    rax,0x10
    0x26211c4: mov    QWORD PTR [rbx],rax
    0x26211c7: add    rbx,0x8
    0x26211cb: mov    rdi,rbx
    0x26211ce: pop    rbx
    0x26211cf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x26211b0);
}

} // namespace xp2::GameEffects::Effects
