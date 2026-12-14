#include "xp2/GameEffects/Effects/AdjustPlayerScienceVPPerTurn.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d4c60
const char * AdjustPlayerScienceVPPerTurn::GetTypeName() {
    /* XP2 assembly
    0x23d4c60: lea    rax,[rip+0xa3dea6]        # 2e12b0d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x105d>
    0x23d4c67: ret
    */
    xp2::unimplemented(0x23d4c60);
}

// XP2 pending 0x23d4c70
void AdjustPlayerScienceVPPerTurn::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4c70: ret
    */
    xp2::unimplemented(0x23d4c70);
}

// XP2 pending 0x2437fe0
AdjustPlayerScienceVPPerTurn::~AdjustPlayerScienceVPPerTurn() {
    /* XP2 assembly
    0x2437fe0: push   rbx
    0x2437fe1: mov    rbx,rdi
    0x2437fe4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437fe9: mov    rdi,rbx
    0x2437fec: pop    rbx
    0x2437fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437fe0);
}

// XP2 pending 0x2604150
AdjustPlayerScienceVPPerTurn::AdjustPlayerScienceVPPerTurn() {
    /* XP2 assembly
    0x2604150: push   rbx
    0x2604151: mov    rbx,rdi
    0x2604154: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2604159: mov    rax,QWORD PTR [rip+0x151c580]        # 3b206e0 <vtable for GameEffects::Effects::AdjustPlayerScienceVPPerTurn+0xc4cd8>
    0x2604160: add    rax,0x10
    0x2604164: mov    QWORD PTR [rbx],rax
    0x2604167: add    rbx,0x8
    0x260416b: mov    rdi,rbx
    0x260416e: pop    rbx
    0x260416f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2604150);
}

} // namespace xp2::GameEffects::Effects
