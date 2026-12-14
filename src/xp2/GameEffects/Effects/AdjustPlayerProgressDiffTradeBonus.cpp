#include "xp2/GameEffects/Effects/AdjustPlayerProgressDiffTradeBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234f9a0
const char * AdjustPlayerProgressDiffTradeBonus::GetTypeName() {
    /* XP2 assembly
    0x234f9a0: lea    rax,[rip+0xb488bd]        # 2e98264 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b34>
    0x234f9a7: ret
    */
    xp2::unimplemented(0x234f9a0);
}

// XP2 pending 0x234f9b0
void AdjustPlayerProgressDiffTradeBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f9b0: ret
    */
    xp2::unimplemented(0x234f9b0);
}

// XP2 pending 0x24322b0
AdjustPlayerProgressDiffTradeBonus::~AdjustPlayerProgressDiffTradeBonus() {
    /* XP2 assembly
    0x24322b0: push   rbx
    0x24322b1: mov    rbx,rdi
    0x24322b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24322b9: mov    rdi,rbx
    0x24322bc: pop    rbx
    0x24322bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24322b0);
}

// XP2 pending 0x249a880
AdjustPlayerProgressDiffTradeBonus::AdjustPlayerProgressDiffTradeBonus() {
    /* XP2 assembly
    0x249a880: push   rbx
    0x249a881: mov    rbx,rdi
    0x249a884: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249a889: mov    rax,QWORD PTR [rip+0x1685878]        # 3b20108 <vtable for GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus+0xe0bf0>
    0x249a890: add    rax,0x10
    0x249a894: mov    QWORD PTR [rbx],rax
    0x249a897: pop    rbx
    0x249a898: ret
    */
    xp2::unimplemented(0x249a880);
}

} // namespace xp2::GameEffects::Effects
