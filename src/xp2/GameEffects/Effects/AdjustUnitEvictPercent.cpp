#include "xp2/GameEffects/Effects/AdjustUnitEvictPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23572f0
const char * AdjustUnitEvictPercent::GetTypeName() {
    /* XP2 assembly
    0x23572f0: lea    rax,[rip+0xb41a4b]        # 2e98d42 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3612>
    0x23572f7: ret
    */
    xp2::unimplemented(0x23572f0);
}

// XP2 pending 0x2357300
void AdjustUnitEvictPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357300: ret
    */
    xp2::unimplemented(0x2357300);
}

// XP2 pending 0x2432ec0
// XP2 pending 0x2432ef0
AdjustUnitEvictPercent::~AdjustUnitEvictPercent() {
    /* XP2 assembly
    0x2432ec0: push   rbx
    0x2432ec1: mov    rbx,rdi
    0x2432ec4: mov    rax,QWORD PTR [rip+0x16de80d]        # 3b116d8 <vtable for GameEffects::Effects::AdjustUnitEvictPercent+0xced80>
    0x2432ecb: add    rax,0x10
    0x2432ecf: mov    QWORD PTR [rbx],rax
    0x2432ed2: lea    rdi,[rbx+0x10]
    0x2432ed6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2432edb: mov    rdi,rbx
    0x2432ede: pop    rbx
    0x2432edf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2432ef0: push   rbx
    0x2432ef1: mov    rbx,rdi
    0x2432ef4: call   1ee7280 <GameEffects::Effects::AdjustUnitEvictPercent::~AdjustUnitEvictPercent()@plt>
    0x2432ef9: mov    rdi,rbx
    0x2432efc: pop    rbx
    0x2432efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432ec0);
}

// XP2 pending 0x24b7790
AdjustUnitEvictPercent::AdjustUnitEvictPercent() {
    /* XP2 assembly
    0x24b7790: push   rbx
    0x24b7791: mov    rbx,rdi
    0x24b7794: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b7799: mov    rax,QWORD PTR [rip+0x1659f38]        # 3b116d8 <vtable for GameEffects::Effects::AdjustUnitEvictPercent+0xced80>
    0x24b77a0: add    rax,0x10
    0x24b77a4: mov    QWORD PTR [rbx],rax
    0x24b77a7: xorps  xmm0,xmm0
    0x24b77aa: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24b77ae: pop    rbx
    0x24b77af: ret
    */
    xp2::unimplemented(0x24b7790);
}

} // namespace xp2::GameEffects::Effects
