#include "xp2/GameEffects/Effects/AdjustSpyEstablishTime.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2354250
const char * AdjustSpyEstablishTime::GetTypeName() {
    /* XP2 assembly
    0x2354250: lea    rax,[rip+0xb4465a]        # 2e988b1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3181>
    0x2354257: ret
    */
    xp2::unimplemented(0x2354250);
}

// XP2 pending 0x2354260
void AdjustSpyEstablishTime::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354260: ret
    */
    xp2::unimplemented(0x2354260);
}

// XP2 pending 0x24329c0
AdjustSpyEstablishTime::~AdjustSpyEstablishTime() {
    /* XP2 assembly
    0x24329c0: push   rbx
    0x24329c1: mov    rbx,rdi
    0x24329c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24329c9: mov    rdi,rbx
    0x24329cc: pop    rbx
    0x24329cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24329c0);
}

// XP2 pending 0x24abf40
AdjustSpyEstablishTime::AdjustSpyEstablishTime() {
    /* XP2 assembly
    0x24abf40: push   rbx
    0x24abf41: mov    rbx,rdi
    0x24abf44: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24abf49: mov    rax,QWORD PTR [rip+0x16607c0]        # 3b0c710 <vtable for GameEffects::Effects::AdjustSpyEstablishTime+0xcb2e8>
    0x24abf50: add    rax,0x10
    0x24abf54: mov    QWORD PTR [rbx],rax
    0x24abf57: pop    rbx
    0x24abf58: ret
    */
    xp2::unimplemented(0x24abf40);
}

} // namespace xp2::GameEffects::Effects
