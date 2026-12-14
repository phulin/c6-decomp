#include "xp2/GameEffects/Effects/GrantFreeBuildingIgnore.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236a2d0
const char * GrantFreeBuildingIgnore::GetTypeName() {
    /* XP2 assembly
    0x236a2d0: lea    rax,[rip+0xb30bbe]        # 2e9ae95 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5765>
    0x236a2d7: ret
    */
    xp2::unimplemented(0x236a2d0);
}

// XP2 pending 0x236a2e0
void GrantFreeBuildingIgnore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236a2e0: ret
    */
    xp2::unimplemented(0x236a2e0);
}

// XP2 pending 0x2434470
GrantFreeBuildingIgnore::~GrantFreeBuildingIgnore() {
    /* XP2 assembly
    0x2434470: push   rbx
    0x2434471: mov    rbx,rdi
    0x2434474: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434479: mov    rdi,rbx
    0x243447c: pop    rbx
    0x243447d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434470);
}

// XP2 pending 0x24e4f20
GrantFreeBuildingIgnore::GrantFreeBuildingIgnore() {
    /* XP2 assembly
    0x24e4f20: push   rbx
    0x24e4f21: mov    rbx,rdi
    0x24e4f24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e4f29: mov    rax,QWORD PTR [rip+0x162d070]        # 3b11fa0 <vtable for GameEffects::Effects::GrantFreeBuildingIgnore+0xc9e68>
    0x24e4f30: add    rax,0x10
    0x24e4f34: mov    QWORD PTR [rbx],rax
    0x24e4f37: pop    rbx
    0x24e4f38: ret
    */
    xp2::unimplemented(0x24e4f20);
}

} // namespace xp2::GameEffects::Effects
