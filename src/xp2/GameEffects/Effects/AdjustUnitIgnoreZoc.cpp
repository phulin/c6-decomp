#include "xp2/GameEffects/Effects/AdjustUnitIgnoreZoc.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359240
const char * AdjustUnitIgnoreZoc::GetTypeName() {
    /* XP2 assembly
    0x2359240: lea    rax,[rip+0xaba19c]        # 2e133e3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1933>
    0x2359247: ret
    */
    xp2::unimplemented(0x2359240);
}

// XP2 pending 0x2359250
void AdjustUnitIgnoreZoc::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359250: ret
    */
    xp2::unimplemented(0x2359250);
}

// XP2 pending 0x2433220
AdjustUnitIgnoreZoc::~AdjustUnitIgnoreZoc() {
    /* XP2 assembly
    0x2433220: push   rbx
    0x2433221: mov    rbx,rdi
    0x2433224: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433229: mov    rdi,rbx
    0x243322c: pop    rbx
    0x243322d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433220);
}

// XP2 pending 0x24bf8a0
AdjustUnitIgnoreZoc::AdjustUnitIgnoreZoc() {
    /* XP2 assembly
    0x24bf8a0: push   rbx
    0x24bf8a1: mov    rbx,rdi
    0x24bf8a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bf8a9: mov    rax,QWORD PTR [rip+0x16554e0]        # 3b14d90 <vtable for GameEffects::Effects::AdjustUnitIgnoreZoc+0xd1538>
    0x24bf8b0: add    rax,0x10
    0x24bf8b4: mov    QWORD PTR [rbx],rax
    0x24bf8b7: pop    rbx
    0x24bf8b8: ret
    */
    xp2::unimplemented(0x24bf8a0);
}

} // namespace xp2::GameEffects::Effects
