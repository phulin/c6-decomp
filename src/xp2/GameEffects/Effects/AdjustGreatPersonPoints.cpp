#include "xp2/GameEffects/Effects/AdjustGreatPersonPoints.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234d2e0
const char * AdjustGreatPersonPoints::GetTypeName() {
    /* XP2 assembly
    0x234d2e0: lea    rax,[rip+0xac53b5]        # 2e1269c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xbec>
    0x234d2e7: ret
    */
    xp2::unimplemented(0x234d2e0);
}

// XP2 pending 0x234d2f0
void AdjustGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d2f0: ret
    */
    xp2::unimplemented(0x234d2f0);
}

// XP2 pending 0x2431e40
AdjustGreatPersonPoints::~AdjustGreatPersonPoints() {
    /* XP2 assembly
    0x2431e40: push   rbx
    0x2431e41: mov    rbx,rdi
    0x2431e44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431e49: mov    rdi,rbx
    0x2431e4c: pop    rbx
    0x2431e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431e40);
}

// XP2 pending 0x248f090
AdjustGreatPersonPoints::AdjustGreatPersonPoints() {
    /* XP2 assembly
    0x248f090: push   rbx
    0x248f091: mov    rbx,rdi
    0x248f094: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248f099: mov    rax,QWORD PTR [rip+0x168b140]        # 3b1a1e0 <vtable for GameEffects::Effects::AdjustGreatPersonPoints+0xdc1f8>
    0x248f0a0: add    rax,0x10
    0x248f0a4: mov    QWORD PTR [rbx],rax
    0x248f0a7: add    rbx,0xc
    0x248f0ab: mov    rdi,rbx
    0x248f0ae: pop    rbx
    0x248f0af: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x248f090);
}

} // namespace xp2::GameEffects::Effects
