#include "xp2/GameEffects/Effects/AdjustUnitDirectLoyaltyDamage.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a9350
const char * AdjustUnitDirectLoyaltyDamage::GetTypeName() {
    /* XP2 assembly
    0x23a9350: lea    rax,[rip+0xa69e4f]        # 2e131a6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16f6>
    0x23a9357: ret
    */
    xp2::unimplemented(0x23a9350);
}

// XP2 pending 0x23a9360
void AdjustUnitDirectLoyaltyDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9360: ret
    */
    xp2::unimplemented(0x23a9360);
}

// XP2 pending 0x2436520
AdjustUnitDirectLoyaltyDamage::~AdjustUnitDirectLoyaltyDamage() {
    /* XP2 assembly
    0x2436520: push   rbx
    0x2436521: mov    rbx,rdi
    0x2436524: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436529: mov    rdi,rbx
    0x243652c: pop    rbx
    0x243652d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436520);
}

// XP2 pending 0x2594880
AdjustUnitDirectLoyaltyDamage::AdjustUnitDirectLoyaltyDamage() {
    /* XP2 assembly
    0x2594880: push   rbx
    0x2594881: mov    rbx,rdi
    0x2594884: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2594889: mov    rax,QWORD PTR [rip+0x157f4b0]        # 3b13d40 <vtable for GameEffects::Effects::AdjustUnitDirectLoyaltyDamage+0xc0238>
    0x2594890: add    rax,0x10
    0x2594894: mov    QWORD PTR [rbx],rax
    0x2594897: pop    rbx
    0x2594898: ret
    */
    xp2::unimplemented(0x2594880);
}

} // namespace xp2::GameEffects::Effects
