#include "xp2/GameEffects/Effects/AdjustCityEntertainmentFromWonderAdjacentNextToLake.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2346700
const char * AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeName() {
    /* XP2 assembly
    0x2346700: lea    rax,[rip+0xb50c5c]        # 2e97363 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c33>
    0x2346707: ret
    */
    xp2::unimplemented(0x2346700);
}

// XP2 pending 0x2346710
void AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346710: ret
    */
    xp2::unimplemented(0x2346710);
}

// XP2 pending 0x2431260
AdjustCityEntertainmentFromWonderAdjacentNextToLake::~AdjustCityEntertainmentFromWonderAdjacentNextToLake() {
    /* XP2 assembly
    0x2431260: push   rbx
    0x2431261: mov    rbx,rdi
    0x2431264: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431269: mov    rdi,rbx
    0x243126c: pop    rbx
    0x243126d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431260);
}

// XP2 pending 0x2472790
AdjustCityEntertainmentFromWonderAdjacentNextToLake::AdjustCityEntertainmentFromWonderAdjacentNextToLake() {
    /* XP2 assembly
    0x2472790: push   rbx
    0x2472791: mov    rbx,rdi
    0x2472794: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2472799: mov    rax,QWORD PTR [rip+0x16af490]        # 3b21c30 <vtable for GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake+0xe70d8>
    0x24727a0: add    rax,0x10
    0x24727a4: mov    QWORD PTR [rbx],rax
    0x24727a7: pop    rbx
    0x24727a8: ret
    */
    xp2::unimplemented(0x2472790);
}

} // namespace xp2::GameEffects::Effects
