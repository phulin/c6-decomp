#include "xp2/GameEffects/Effects/AdjustSpaceRaceProjectsProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2354080
const char * AdjustSpaceRaceProjectsProduction::GetTypeName() {
    /* XP2 assembly
    0x2354080: lea    rax,[rip+0xabeef2]        # 2e12f79 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14c9>
    0x2354087: ret
    */
    xp2::unimplemented(0x2354080);
}

// XP2 pending 0x2354090
void AdjustSpaceRaceProjectsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354090: ret
    */
    xp2::unimplemented(0x2354090);
}

// XP2 pending 0x24329a0
AdjustSpaceRaceProjectsProduction::~AdjustSpaceRaceProjectsProduction() {
    /* XP2 assembly
    0x24329a0: push   rbx
    0x24329a1: mov    rbx,rdi
    0x24329a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24329a9: mov    rdi,rbx
    0x24329ac: pop    rbx
    0x24329ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24329a0);
}

// XP2 pending 0x24ab9e0
AdjustSpaceRaceProjectsProduction::AdjustSpaceRaceProjectsProduction() {
    /* XP2 assembly
    0x24ab9e0: push   rbx
    0x24ab9e1: mov    rbx,rdi
    0x24ab9e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ab9e9: mov    rax,QWORD PTR [rip+0x1666778]        # 3b12168 <vtable for GameEffects::Effects::AdjustSpaceRaceProjectsProduction+0xd0de0>
    0x24ab9f0: add    rax,0x10
    0x24ab9f4: mov    QWORD PTR [rbx],rax
    0x24ab9f7: pop    rbx
    0x24ab9f8: ret
    */
    xp2::unimplemented(0x24ab9e0);
}

} // namespace xp2::GameEffects::Effects
