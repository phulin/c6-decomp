#include "xp2/GameEffects/Effects/AdjustUnitCombatUnitCapture.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a9020
void AdjustUnitCombatUnitCapture::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9020: ret
    */
    xp2::unimplemented(0x23a9020);
}

// XP2 pending 0x24364b0
// XP2 pending 0x24364e0
AdjustUnitCombatUnitCapture::~AdjustUnitCombatUnitCapture() {
    /* XP2 assembly
    0x24364b0: push   rbx
    0x24364b1: mov    rbx,rdi
    0x24364b4: mov    rax,QWORD PTR [rip+0x16d2ae5]        # 3b08fa0 <vtable for GameEffects::Effects::AdjustUnitCombatUnitCapture+0xb55c8>
    0x24364bb: add    rax,0x10
    0x24364bf: mov    QWORD PTR [rbx],rax
    0x24364c2: lea    rdi,[rbx+0x28]
    0x24364c6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24364cb: lea    rdi,[rbx+0x10]
    0x24364cf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24364d4: mov    rdi,rbx
    0x24364d7: pop    rbx
    0x24364d8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24364e0: push   rbx
    0x24364e1: mov    rbx,rdi
    0x24364e4: call   1e54ca0 <GameEffects::Effects::AdjustUnitCombatUnitCapture::~AdjustUnitCombatUnitCapture()@plt>
    0x24364e9: mov    rdi,rbx
    0x24364ec: pop    rbx
    0x24364ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24364b0);
}

// XP2 pending 0x2593db0
AdjustUnitCombatUnitCapture::AdjustUnitCombatUnitCapture() {
    /* XP2 assembly
    0x2593db0: push   rbx
    0x2593db1: mov    rbx,rdi
    0x2593db4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2593db9: mov    rax,QWORD PTR [rip+0x15751e0]        # 3b08fa0 <vtable for GameEffects::Effects::AdjustUnitCombatUnitCapture+0xb55c8>
    0x2593dc0: add    rax,0x10
    0x2593dc4: mov    QWORD PTR [rbx],rax
    0x2593dc7: xorps  xmm0,xmm0
    0x2593dca: movups XMMWORD PTR [rbx+0x20],xmm0
    0x2593dce: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2593dd2: mov    QWORD PTR [rbx+0x30],0x0
    0x2593dda: pop    rbx
    0x2593ddb: ret
    */
    xp2::unimplemented(0x2593db0);
}

} // namespace xp2::GameEffects::Effects
