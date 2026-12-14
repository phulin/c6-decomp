#include "xp2/GameEffects/Effects/CityRecommissionReactor.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d98e0
const char * CityRecommissionReactor::GetTypeName() {
    /* XP2 assembly
    0x23d98e0: lea    rax,[rip+0xa39e7e]        # 2e13765 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cb5>
    0x23d98e7: ret
    */
    xp2::unimplemented(0x23d98e0);
}

// XP2 pending 0x23d98f0
void CityRecommissionReactor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d98f0: ret
    */
    xp2::unimplemented(0x23d98f0);
}

// XP2 pending 0x2438850
CityRecommissionReactor::~CityRecommissionReactor() {
    /* XP2 assembly
    0x2438850: push   rbx
    0x2438851: mov    rbx,rdi
    0x2438854: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438859: mov    rdi,rbx
    0x243885c: pop    rbx
    0x243885d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438850);
}

// XP2 pending 0x2618430
CityRecommissionReactor::CityRecommissionReactor() {
    /* XP2 assembly
    0x2618430: push   rbx
    0x2618431: mov    rbx,rdi
    0x2618434: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2618439: mov    rax,QWORD PTR [rip+0x1503a80]        # 3b1bec0 <vtable for GameEffects::Effects::CityRecommissionReactor+0xbdf68>
    0x2618440: add    rax,0x10
    0x2618444: mov    QWORD PTR [rbx],rax
    0x2618447: pop    rbx
    0x2618448: ret
    */
    xp2::unimplemented(0x2618430);
}

} // namespace xp2::GameEffects::Effects
