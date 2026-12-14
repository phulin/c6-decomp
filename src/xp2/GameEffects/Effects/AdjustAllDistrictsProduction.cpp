#include "xp2/GameEffects/Effects/AdjustAllDistrictsProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23449f0
const char * AdjustAllDistrictsProduction::GetTypeName() {
    /* XP2 assembly
    0x23449f0: lea    rax,[rip+0xacd154]        # 2e11b4b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9b>
    0x23449f7: ret
    */
    xp2::unimplemented(0x23449f0);
}

// XP2 pending 0x2344a00
void AdjustAllDistrictsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344a00: ret
    */
    xp2::unimplemented(0x2344a00);
}

// XP2 pending 0x2430fd0
AdjustAllDistrictsProduction::~AdjustAllDistrictsProduction() {
    /* XP2 assembly
    0x2430fd0: push   rbx
    0x2430fd1: mov    rbx,rdi
    0x2430fd4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430fd9: mov    rdi,rbx
    0x2430fdc: pop    rbx
    0x2430fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430fd0);
}

// XP2 pending 0x246d070
AdjustAllDistrictsProduction::AdjustAllDistrictsProduction() {
    /* XP2 assembly
    0x246d070: push   rbx
    0x246d071: mov    rbx,rdi
    0x246d074: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246d079: mov    rax,QWORD PTR [rip+0x16a8230]        # 3b152b0 <vtable for GameEffects::Effects::AdjustAllDistrictsProduction+0xdb178>
    0x246d080: add    rax,0x10
    0x246d084: mov    QWORD PTR [rbx],rax
    0x246d087: pop    rbx
    0x246d088: ret
    */
    xp2::unimplemented(0x246d070);
}

} // namespace xp2::GameEffects::Effects
