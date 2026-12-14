#include "xp2/GameEffects/Effects/AdjustCityAmenitiesFromGovernors.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a29a0
const char * AdjustCityAmenitiesFromGovernors::GetTypeName() {
    /* XP2 assembly
    0x23a29a0: lea    rax,[rip+0xa6f3cd]        # 2e11d74 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c4>
    0x23a29a7: ret
    */
    xp2::unimplemented(0x23a29a0);
}

// XP2 pending 0x23a29b0
void AdjustCityAmenitiesFromGovernors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a29b0: ret
    */
    xp2::unimplemented(0x23a29b0);
}

// XP2 pending 0x2435a10
AdjustCityAmenitiesFromGovernors::~AdjustCityAmenitiesFromGovernors() {
    /* XP2 assembly
    0x2435a10: push   rbx
    0x2435a11: mov    rbx,rdi
    0x2435a14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435a19: mov    rdi,rbx
    0x2435a1c: pop    rbx
    0x2435a1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435a10);
}

// XP2 pending 0x2578210
AdjustCityAmenitiesFromGovernors::AdjustCityAmenitiesFromGovernors() {
    /* XP2 assembly
    0x2578210: push   rbx
    0x2578211: mov    rbx,rdi
    0x2578214: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2578219: mov    rax,QWORD PTR [rip+0x15a1200]        # 3b19420 <vtable for GameEffects::Effects::AdjustCityAmenitiesFromGovernors+0xc8da8>
    0x2578220: add    rax,0x10
    0x2578224: mov    QWORD PTR [rbx],rax
    0x2578227: pop    rbx
    0x2578228: ret
    */
    xp2::unimplemented(0x2578210);
}

} // namespace xp2::GameEffects::Effects
