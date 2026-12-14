#include "xp2/GameEffects/Effects/AdjustWarWeariness.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235c440
const char * AdjustWarWeariness::GetTypeName() {
    /* XP2 assembly
    0x235c440: lea    rax,[rip+0xab7163]        # 2e135aa <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1afa>
    0x235c447: ret
    */
    xp2::unimplemented(0x235c440);
}

// XP2 pending 0x235c450
void AdjustWarWeariness::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235c450: ret
    */
    xp2::unimplemented(0x235c450);
}

// XP2 pending 0x2433880
AdjustWarWeariness::~AdjustWarWeariness() {
    /* XP2 assembly
    0x2433880: push   rbx
    0x2433881: mov    rbx,rdi
    0x2433884: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433889: mov    rdi,rbx
    0x243388c: pop    rbx
    0x243388d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433880);
}

// XP2 pending 0x24ccba0
AdjustWarWeariness::AdjustWarWeariness() {
    /* XP2 assembly
    0x24ccba0: push   rbx
    0x24ccba1: mov    rbx,rdi
    0x24ccba4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ccba9: mov    rax,QWORD PTR [rip+0x1645a60]        # 3b12610 <vtable for GameEffects::Effects::AdjustWarWeariness+0xcd568>
    0x24ccbb0: add    rax,0x10
    0x24ccbb4: mov    QWORD PTR [rbx],rax
    0x24ccbb7: pop    rbx
    0x24ccbb8: ret
    */
    xp2::unimplemented(0x24ccba0);
}

} // namespace xp2::GameEffects::Effects
