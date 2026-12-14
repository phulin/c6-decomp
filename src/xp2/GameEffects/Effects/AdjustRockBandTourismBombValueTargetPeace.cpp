#include "xp2/GameEffects/Effects/AdjustRockBandTourismBombValueTargetPeace.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d6a60
const char * AdjustRockBandTourismBombValueTargetPeace::GetTypeName() {
    /* XP2 assembly
    0x23d6a60: lea    rax,[rip+0xa3ca69]        # 2e134d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a20>
    0x23d6a67: ret
    */
    xp2::unimplemented(0x23d6a60);
}

// XP2 pending 0x23d6a70
void AdjustRockBandTourismBombValueTargetPeace::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6a70: ret
    */
    xp2::unimplemented(0x23d6a70);
}

// XP2 pending 0x24382e0
AdjustRockBandTourismBombValueTargetPeace::~AdjustRockBandTourismBombValueTargetPeace() {
    /* XP2 assembly
    0x24382e0: push   rbx
    0x24382e1: mov    rbx,rdi
    0x24382e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24382e9: mov    rdi,rbx
    0x24382ec: pop    rbx
    0x24382ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24382e0);
}

// XP2 pending 0x260c260
AdjustRockBandTourismBombValueTargetPeace::AdjustRockBandTourismBombValueTargetPeace() {
    /* XP2 assembly
    0x260c260: push   rbx
    0x260c261: mov    rbx,rdi
    0x260c264: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260c269: mov    rax,QWORD PTR [rip+0x1504308]        # 3b10578 <vtable for GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace+0xb3c70>
    0x260c270: add    rax,0x10
    0x260c274: mov    QWORD PTR [rbx],rax
    0x260c277: pop    rbx
    0x260c278: ret
    */
    xp2::unimplemented(0x260c260);
}

} // namespace xp2::GameEffects::Effects
