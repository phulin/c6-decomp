#include "xp2/GameEffects/Effects/AdjustUnitTradeRoutePlunderImmunity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235bd10
const char * AdjustUnitTradeRoutePlunderImmunity::GetTypeName() {
    /* XP2 assembly
    0x235bd10: lea    rax,[rip+0xab72b2]        # 2e12fc9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1519>
    0x235bd17: ret
    */
    xp2::unimplemented(0x235bd10);
}

// XP2 pending 0x235bd20
void AdjustUnitTradeRoutePlunderImmunity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235bd20: ret
    */
    xp2::unimplemented(0x235bd20);
}

// XP2 pending 0x24337c0
AdjustUnitTradeRoutePlunderImmunity::~AdjustUnitTradeRoutePlunderImmunity() {
    /* XP2 assembly
    0x24337c0: push   rbx
    0x24337c1: mov    rbx,rdi
    0x24337c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24337c9: mov    rdi,rbx
    0x24337cc: pop    rbx
    0x24337cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24337c0);
}

// XP2 pending 0x24cab60
AdjustUnitTradeRoutePlunderImmunity::AdjustUnitTradeRoutePlunderImmunity() {
    /* XP2 assembly
    0x24cab60: push   rbx
    0x24cab61: mov    rbx,rdi
    0x24cab64: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24cab69: mov    rax,QWORD PTR [rip+0x163f9c8]        # 3b0a538 <vtable for GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity+0xc5850>
    0x24cab70: add    rax,0x10
    0x24cab74: mov    QWORD PTR [rbx],rax
    0x24cab77: pop    rbx
    0x24cab78: ret
    */
    xp2::unimplemented(0x24cab60);
}

} // namespace xp2::GameEffects::Effects
