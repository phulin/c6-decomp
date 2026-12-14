#include "xp2/GameEffects/Effects/AdjustUnitSeeThroughFeatures.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235b2e0
const char * AdjustUnitSeeThroughFeatures::GetTypeName() {
    /* XP2 assembly
    0x235b2e0: lea    rax,[rip+0xab804e]        # 2e13335 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1885>
    0x235b2e7: ret
    */
    xp2::unimplemented(0x235b2e0);
}

// XP2 pending 0x235b2f0
void AdjustUnitSeeThroughFeatures::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b2f0: ret
    */
    xp2::unimplemented(0x235b2f0);
}

// XP2 pending 0x2433680
AdjustUnitSeeThroughFeatures::~AdjustUnitSeeThroughFeatures() {
    /* XP2 assembly
    0x2433680: push   rbx
    0x2433681: mov    rbx,rdi
    0x2433684: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433689: mov    rdi,rbx
    0x243368c: pop    rbx
    0x243368d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433680);
}

// XP2 pending 0x24c8590
AdjustUnitSeeThroughFeatures::AdjustUnitSeeThroughFeatures() {
    /* XP2 assembly
    0x24c8590: push   rbx
    0x24c8591: mov    rbx,rdi
    0x24c8594: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c8599: mov    rax,QWORD PTR [rip+0x1644be8]        # 3b0d188 <vtable for GameEffects::Effects::AdjustUnitSeeThroughFeatures+0xc8900>
    0x24c85a0: add    rax,0x10
    0x24c85a4: mov    QWORD PTR [rbx],rax
    0x24c85a7: pop    rbx
    0x24c85a8: ret
    */
    xp2::unimplemented(0x24c8590);
}

} // namespace xp2::GameEffects::Effects
