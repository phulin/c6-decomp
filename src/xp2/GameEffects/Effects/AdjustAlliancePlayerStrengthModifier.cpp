#include "xp2/GameEffects/Effects/AdjustAlliancePlayerStrengthModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a1a50
void AdjustAlliancePlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a1a50: ret
    */
    xp2::unimplemented(0x23a1a50);
}

// XP2 pending 0x2435870
// XP2 pending 0x24358a0
AdjustAlliancePlayerStrengthModifier::~AdjustAlliancePlayerStrengthModifier() {
    /* XP2 assembly
    0x2435870: push   rbx
    0x2435871: mov    rbx,rdi
    0x2435874: mov    rax,QWORD PTR [rip+0x16e7e6d]        # 3b1d6e8 <vtable for GameEffects::Effects::AdjustAlliancePlayerStrengthModifier+0xcd690>
    0x243587b: add    rax,0x10
    0x243587f: mov    QWORD PTR [rbx],rax
    0x2435882: lea    rdi,[rbx+0x8]
    0x2435886: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243588b: mov    rdi,rbx
    0x243588e: pop    rbx
    0x243588f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24358a0: push   rbx
    0x24358a1: mov    rbx,rdi
    0x24358a4: call   1eb0710 <GameEffects::Effects::AdjustAlliancePlayerStrengthModifier::~AdjustAlliancePlayerStrengthModifier()@plt>
    0x24358a9: mov    rdi,rbx
    0x24358ac: pop    rbx
    0x24358ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435870);
}

// XP2 pending 0x2574c30
AdjustAlliancePlayerStrengthModifier::AdjustAlliancePlayerStrengthModifier() {
    /* XP2 assembly
    0x2574c30: push   rbx
    0x2574c31: mov    rbx,rdi
    0x2574c34: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2574c39: mov    rax,QWORD PTR [rip+0x15a8aa8]        # 3b1d6e8 <vtable for GameEffects::Effects::AdjustAlliancePlayerStrengthModifier+0xcd690>
    0x2574c40: add    rax,0x10
    0x2574c44: mov    QWORD PTR [rbx],rax
    0x2574c47: xorps  xmm0,xmm0
    0x2574c4a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2574c4e: pop    rbx
    0x2574c4f: ret
    */
    xp2::unimplemented(0x2574c30);
}

} // namespace xp2::GameEffects::Effects
