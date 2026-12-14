#include "xp2/GameEffects/Effects/AdjustPlayerYieldChangePerUsedInfluenceToken.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2352970
const char * AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeName() {
    /* XP2 assembly
    0x2352970: lea    rax,[rip+0xac0431]        # 2e12da8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x12f8>
    0x2352977: ret
    */
    xp2::unimplemented(0x2352970);
}

// XP2 pending 0x2352980
void AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352980: ret
    */
    xp2::unimplemented(0x2352980);
}

// XP2 pending 0x2432720
AdjustPlayerYieldChangePerUsedInfluenceToken::~AdjustPlayerYieldChangePerUsedInfluenceToken() {
    /* XP2 assembly
    0x2432720: push   rbx
    0x2432721: mov    rbx,rdi
    0x2432724: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432729: mov    rdi,rbx
    0x243272c: pop    rbx
    0x243272d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432720);
}

// XP2 pending 0x24a5b70
AdjustPlayerYieldChangePerUsedInfluenceToken::AdjustPlayerYieldChangePerUsedInfluenceToken() {
    /* XP2 assembly
    0x24a5b70: push   rbx
    0x24a5b71: mov    rbx,rdi
    0x24a5b74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a5b79: mov    rax,QWORD PTR [rip+0x167a0b0]        # 3b1fc30 <vtable for GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken+0xdf328>
    0x24a5b80: add    rax,0x10
    0x24a5b84: mov    QWORD PTR [rbx],rax
    0x24a5b87: pop    rbx
    0x24a5b88: ret
    */
    xp2::unimplemented(0x24a5b70);
}

} // namespace xp2::GameEffects::Effects
