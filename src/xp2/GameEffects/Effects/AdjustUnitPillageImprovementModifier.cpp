#include "xp2/GameEffects/Effects/AdjustUnitPillageImprovementModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a9800
const char * AdjustUnitPillageImprovementModifier::GetTypeName() {
    /* XP2 assembly
    0x23a9800: lea    rax,[rip+0xa69afe]        # 2e13305 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1855>
    0x23a9807: ret
    */
    xp2::unimplemented(0x23a9800);
}

// XP2 pending 0x23a9810
void AdjustUnitPillageImprovementModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9810: ret
    */
    xp2::unimplemented(0x23a9810);
}

// XP2 pending 0x24365f0
AdjustUnitPillageImprovementModifier::~AdjustUnitPillageImprovementModifier() {
    /* XP2 assembly
    0x24365f0: push   rbx
    0x24365f1: mov    rbx,rdi
    0x24365f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24365f9: mov    rdi,rbx
    0x24365fc: pop    rbx
    0x24365fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24365f0);
}

// XP2 pending 0x2596360
AdjustUnitPillageImprovementModifier::AdjustUnitPillageImprovementModifier() {
    /* XP2 assembly
    0x2596360: push   rbx
    0x2596361: mov    rbx,rdi
    0x2596364: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2596369: mov    rax,QWORD PTR [rip+0x1581488]        # 3b177f8 <vtable for GameEffects::Effects::AdjustUnitPillageImprovementModifier+0xc39d0>
    0x2596370: add    rax,0x10
    0x2596374: mov    QWORD PTR [rbx],rax
    0x2596377: pop    rbx
    0x2596378: ret
    */
    xp2::unimplemented(0x2596360);
}

} // namespace xp2::GameEffects::Effects
