#include "xp2/GameEffects/Effects/AdjustCityYieldFromForeignTradeRoutesPassingThrough.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2349050
const char * AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeName() {
    /* XP2 assembly
    0x2349050: lea    rax,[rip+0xb4e6fa]        # 2e97751 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2021>
    0x2349057: ret
    */
    xp2::unimplemented(0x2349050);
}

// XP2 pending 0x2349060
void AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2349060: ret
    */
    xp2::unimplemented(0x2349060);
}

// XP2 pending 0x2431690
AdjustCityYieldFromForeignTradeRoutesPassingThrough::~AdjustCityYieldFromForeignTradeRoutesPassingThrough() {
    /* XP2 assembly
    0x2431690: push   rbx
    0x2431691: mov    rbx,rdi
    0x2431694: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431699: mov    rdi,rbx
    0x243169c: pop    rbx
    0x243169d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431690);
}

// XP2 pending 0x247d6d0
AdjustCityYieldFromForeignTradeRoutesPassingThrough::AdjustCityYieldFromForeignTradeRoutesPassingThrough() {
    /* XP2 assembly
    0x247d6d0: push   rbx
    0x247d6d1: mov    rbx,rdi
    0x247d6d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247d6d9: mov    rax,QWORD PTR [rip+0x169bb00]        # 3b191e0 <vtable for GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough+0xdd288>
    0x247d6e0: add    rax,0x10
    0x247d6e4: mov    QWORD PTR [rbx],rax
    0x247d6e7: pop    rbx
    0x247d6e8: ret
    */
    xp2::unimplemented(0x247d6d0);
}

} // namespace xp2::GameEffects::Effects
