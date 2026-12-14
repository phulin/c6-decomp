#include "xp2/GameEffects/Effects/AdjustBorderExpansion.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2344dc0
const char * AdjustBorderExpansion::GetTypeName() {
    /* XP2 assembly
    0x2344dc0: lea    rax,[rip+0xacd046]        # 2e11e0d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x35d>
    0x2344dc7: ret
    */
    xp2::unimplemented(0x2344dc0);
}

// XP2 pending 0x2344dd0
void AdjustBorderExpansion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344dd0: ret
    */
    xp2::unimplemented(0x2344dd0);
}

// XP2 pending 0x2431010
AdjustBorderExpansion::~AdjustBorderExpansion() {
    /* XP2 assembly
    0x2431010: push   rbx
    0x2431011: mov    rbx,rdi
    0x2431014: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431019: mov    rdi,rbx
    0x243101c: pop    rbx
    0x243101d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431010);
}

// XP2 pending 0x246db30
AdjustBorderExpansion::AdjustBorderExpansion() {
    /* XP2 assembly
    0x246db30: push   rbx
    0x246db31: mov    rbx,rdi
    0x246db34: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246db39: mov    rax,QWORD PTR [rip+0x1698da0]        # 3b068e0 <vtable for GameEffects::Effects::AdjustBorderExpansion+0xcc668>
    0x246db40: add    rax,0x10
    0x246db44: mov    QWORD PTR [rbx],rax
    0x246db47: pop    rbx
    0x246db48: ret
    */
    xp2::unimplemented(0x246db30);
}

} // namespace xp2::GameEffects::Effects
