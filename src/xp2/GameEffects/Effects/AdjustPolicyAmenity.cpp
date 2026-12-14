#include "xp2/GameEffects/Effects/AdjustPolicyAmenity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2353320
const char * AdjustPolicyAmenity::GetTypeName() {
    /* XP2 assembly
    0x2353320: lea    rax,[rip+0xabfbca]        # 2e12ef1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1441>
    0x2353327: ret
    */
    xp2::unimplemented(0x2353320);
}

// XP2 pending 0x2353330
void AdjustPolicyAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353330: ret
    */
    xp2::unimplemented(0x2353330);
}

// XP2 pending 0x24327f0
AdjustPolicyAmenity::~AdjustPolicyAmenity() {
    /* XP2 assembly
    0x24327f0: push   rbx
    0x24327f1: mov    rbx,rdi
    0x24327f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24327f9: mov    rdi,rbx
    0x24327fc: pop    rbx
    0x24327fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24327f0);
}

// XP2 pending 0x24a7960
AdjustPolicyAmenity::AdjustPolicyAmenity() {
    /* XP2 assembly
    0x24a7960: push   rbx
    0x24a7961: mov    rbx,rdi
    0x24a7964: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24a7969: mov    rax,QWORD PTR [rip+0x16662b8]        # 3b0dc28 <vtable for GameEffects::Effects::AdjustPolicyAmenity+0xcd010>
    0x24a7970: add    rax,0x10
    0x24a7974: mov    QWORD PTR [rbx],rax
    0x24a7977: pop    rbx
    0x24a7978: ret
    */
    xp2::unimplemented(0x24a7960);
}

} // namespace xp2::GameEffects::Effects
