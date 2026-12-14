#include "xp2/GameEffects/Effects/GrantTourismPerExcessLuxuries.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236d700
const char * GrantTourismPerExcessLuxuries::GetTypeName() {
    /* XP2 assembly
    0x236d700: lea    rax,[rip+0xb2db5e]        # 2e9b265 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b35>
    0x236d707: ret
    */
    xp2::unimplemented(0x236d700);
}

// XP2 pending 0x236d710
void GrantTourismPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236d710: ret
    */
    xp2::unimplemented(0x236d710);
}

// XP2 pending 0x2434900
GrantTourismPerExcessLuxuries::~GrantTourismPerExcessLuxuries() {
    /* XP2 assembly
    0x2434900: push   rbx
    0x2434901: mov    rbx,rdi
    0x2434904: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434909: mov    rdi,rbx
    0x243490c: pop    rbx
    0x243490d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434900);
}

// XP2 pending 0x24efa30
GrantTourismPerExcessLuxuries::GrantTourismPerExcessLuxuries() {
    /* XP2 assembly
    0x24efa30: push   rbx
    0x24efa31: mov    rbx,rdi
    0x24efa34: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24efa39: mov    rax,QWORD PTR [rip+0x1627e00]        # 3b17840 <vtable for GameEffects::Effects::GrantTourismPerExcessLuxuries+0xce408>
    0x24efa40: add    rax,0x10
    0x24efa44: mov    QWORD PTR [rbx],rax
    0x24efa47: pop    rbx
    0x24efa48: ret
    */
    xp2::unimplemented(0x24efa30);
}

} // namespace xp2::GameEffects::Effects
