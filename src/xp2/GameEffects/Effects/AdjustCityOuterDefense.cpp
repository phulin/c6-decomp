#include "xp2/GameEffects/Effects/AdjustCityOuterDefense.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2347250
const char * AdjustCityOuterDefense::GetTypeName() {
    /* XP2 assembly
    0x2347250: lea    rax,[rip+0xacad48]        # 2e11f9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x4ef>
    0x2347257: ret
    */
    xp2::unimplemented(0x2347250);
}

// XP2 pending 0x2347260
void AdjustCityOuterDefense::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347260: ret
    */
    xp2::unimplemented(0x2347260);
}

// XP2 pending 0x2431380
AdjustCityOuterDefense::~AdjustCityOuterDefense() {
    /* XP2 assembly
    0x2431380: push   rbx
    0x2431381: mov    rbx,rdi
    0x2431384: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431389: mov    rdi,rbx
    0x243138c: pop    rbx
    0x243138d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431380);
}

// XP2 pending 0x2475820
AdjustCityOuterDefense::AdjustCityOuterDefense() {
    /* XP2 assembly
    0x2475820: push   rbx
    0x2475821: mov    rbx,rdi
    0x2475824: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2475829: mov    rax,QWORD PTR [rip+0x1690df0]        # 3b06620 <vtable for GameEffects::Effects::AdjustCityOuterDefense+0xcb528>
    0x2475830: add    rax,0x10
    0x2475834: mov    QWORD PTR [rbx],rax
    0x2475837: pop    rbx
    0x2475838: ret
    */
    xp2::unimplemented(0x2475820);
}

} // namespace xp2::GameEffects::Effects
