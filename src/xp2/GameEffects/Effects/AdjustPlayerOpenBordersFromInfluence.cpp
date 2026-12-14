#include "xp2/GameEffects/Effects/AdjustPlayerOpenBordersFromInfluence.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234f5e0
const char * AdjustPlayerOpenBordersFromInfluence::GetTypeName() {
    /* XP2 assembly
    0x234f5e0: lea    rax,[rip+0xac34a3]        # 2e12a8a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfda>
    0x234f5e7: ret
    */
    xp2::unimplemented(0x234f5e0);
}

// XP2 pending 0x234f5f0
void AdjustPlayerOpenBordersFromInfluence::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f5f0: ret
    */
    xp2::unimplemented(0x234f5f0);
}

// XP2 pending 0x2432230
AdjustPlayerOpenBordersFromInfluence::~AdjustPlayerOpenBordersFromInfluence() {
    /* XP2 assembly
    0x2432230: push   rbx
    0x2432231: mov    rbx,rdi
    0x2432234: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432239: mov    rdi,rbx
    0x243223c: pop    rbx
    0x243223d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432230);
}

// XP2 pending 0x2499300
AdjustPlayerOpenBordersFromInfluence::AdjustPlayerOpenBordersFromInfluence() {
    /* XP2 assembly
    0x2499300: push   rbx
    0x2499301: mov    rbx,rdi
    0x2499304: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2499309: mov    rax,QWORD PTR [rip+0x167ffc0]        # 3b192d0 <vtable for GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence+0xda038>
    0x2499310: add    rax,0x10
    0x2499314: mov    QWORD PTR [rbx],rax
    0x2499317: pop    rbx
    0x2499318: ret
    */
    xp2::unimplemented(0x2499300);
}

} // namespace xp2::GameEffects::Effects
