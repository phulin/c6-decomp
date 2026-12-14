#include "xp2/GameEffects/Effects/AdjustGreatPersonPointPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234d1c0
const char * AdjustGreatPersonPointPercent::GetTypeName() {
    /* XP2 assembly
    0x234d1c0: lea    rax,[rip+0xac54f7]        # 2e126be <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc0e>
    0x234d1c7: ret
    */
    xp2::unimplemented(0x234d1c0);
}

// XP2 pending 0x234d1d0
void AdjustGreatPersonPointPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d1d0: ret
    */
    xp2::unimplemented(0x234d1d0);
}

// XP2 pending 0x2431e20
AdjustGreatPersonPointPercent::~AdjustGreatPersonPointPercent() {
    /* XP2 assembly
    0x2431e20: push   rbx
    0x2431e21: mov    rbx,rdi
    0x2431e24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431e29: mov    rdi,rbx
    0x2431e2c: pop    rbx
    0x2431e2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431e20);
}

// XP2 pending 0x248eb00
AdjustGreatPersonPointPercent::AdjustGreatPersonPointPercent() {
    /* XP2 assembly
    0x248eb00: push   rbx
    0x248eb01: mov    rbx,rdi
    0x248eb04: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248eb09: mov    rax,QWORD PTR [rip+0x1677cf8]        # 3b06808 <vtable for GameEffects::Effects::AdjustGreatPersonPointPercent+0xc88c0>
    0x248eb10: add    rax,0x10
    0x248eb14: mov    QWORD PTR [rbx],rax
    0x248eb17: pop    rbx
    0x248eb18: ret
    */
    xp2::unimplemented(0x248eb00);
}

} // namespace xp2::GameEffects::Effects
