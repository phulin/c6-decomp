#include "xp2/GameEffects/Effects/AdjustValidFeaturesDistricts.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235c260
const char * AdjustValidFeaturesDistricts::GetTypeName() {
    /* XP2 assembly
    0x235c260: lea    rax,[rip+0xab72f7]        # 2e1355e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1aae>
    0x235c267: ret
    */
    xp2::unimplemented(0x235c260);
}

// XP2 pending 0x235c270
void AdjustValidFeaturesDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235c270: ret
    */
    xp2::unimplemented(0x235c270);
}

// XP2 pending 0x2433840
AdjustValidFeaturesDistricts::~AdjustValidFeaturesDistricts() {
    /* XP2 assembly
    0x2433840: push   rbx
    0x2433841: mov    rbx,rdi
    0x2433844: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433849: mov    rdi,rbx
    0x243384c: pop    rbx
    0x243384d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433840);
}

// XP2 pending 0x24cc0e0
AdjustValidFeaturesDistricts::AdjustValidFeaturesDistricts() {
    /* XP2 assembly
    0x24cc0e0: push   rbx
    0x24cc0e1: mov    rbx,rdi
    0x24cc0e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24cc0e9: mov    rax,QWORD PTR [rip+0x163fad0]        # 3b0bbc0 <vtable for GameEffects::Effects::AdjustValidFeaturesDistricts+0xc6c58>
    0x24cc0f0: add    rax,0x10
    0x24cc0f4: mov    QWORD PTR [rbx],rax
    0x24cc0f7: pop    rbx
    0x24cc0f8: ret
    */
    xp2::unimplemented(0x24cc0e0);
}

} // namespace xp2::GameEffects::Effects
