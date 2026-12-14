#include "xp2/GameEffects/Effects/AddReligiousBuilding.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2344390
const char * AddReligiousBuilding::GetTypeName() {
    /* XP2 assembly
    0x2344390: lea    rax,[rip+0xacd817]        # 2e11bae <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfe>
    0x2344397: ret
    */
    xp2::unimplemented(0x2344390);
}

// XP2 pending 0x23443a0
void AddReligiousBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23443a0: ret
    */
    xp2::unimplemented(0x23443a0);
}

// XP2 pending 0x2430f10
AddReligiousBuilding::~AddReligiousBuilding() {
    /* XP2 assembly
    0x2430f10: push   rbx
    0x2430f11: mov    rbx,rdi
    0x2430f14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430f19: mov    rdi,rbx
    0x2430f1c: pop    rbx
    0x2430f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430f10);
}

// XP2 pending 0x246b010
AddReligiousBuilding::AddReligiousBuilding() {
    /* XP2 assembly
    0x246b010: push   rbx
    0x246b011: mov    rbx,rdi
    0x246b014: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x246b019: mov    rax,QWORD PTR [rip+0x16a37e8]        # 3b0e808 <vtable for GameEffects::Effects::AddReligiousBuilding+0xd4ab0>
    0x246b020: add    rax,0x10
    0x246b024: mov    QWORD PTR [rbx],rax
    0x246b027: pop    rbx
    0x246b028: ret
    */
    xp2::unimplemented(0x246b010);
}

} // namespace xp2::GameEffects::Effects
