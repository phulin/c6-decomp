#include "xp2/GameEffects/Effects/AdjustPlayerFullAccessOneStrategic.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234e9a0
const char * AdjustPlayerFullAccessOneStrategic::GetTypeName() {
    /* XP2 assembly
    0x234e9a0: lea    rax,[rip+0xac3cb1]        # 2e12658 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xba8>
    0x234e9a7: ret
    */
    xp2::unimplemented(0x234e9a0);
}

// XP2 pending 0x234e9b0
void AdjustPlayerFullAccessOneStrategic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e9b0: push   rax
    0x234e9b1: lea    rsi,[rip+0xabc5f6]        # 2e0afae <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x20e>
    0x234e9b8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x234e9bd: lea    rsi,[rip+0xb4961f]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x234e9c4: mov    rdi,rax
    0x234e9c7: pop    rax
    0x234e9c8: jmp    1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    */
    xp2::unimplemented(0x234e9b0);
}

// XP2 pending 0x24320c0
AdjustPlayerFullAccessOneStrategic::~AdjustPlayerFullAccessOneStrategic() {
    /* XP2 assembly
    0x24320c0: push   rbx
    0x24320c1: mov    rbx,rdi
    0x24320c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24320c9: mov    rdi,rbx
    0x24320cc: pop    rbx
    0x24320cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24320c0);
}

// XP2 pending 0x2495c60
AdjustPlayerFullAccessOneStrategic::AdjustPlayerFullAccessOneStrategic() {
    /* XP2 assembly
    0x2495c60: push   rbx
    0x2495c61: mov    rbx,rdi
    0x2495c64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2495c69: mov    rax,QWORD PTR [rip+0x167db88]        # 3b137f8 <vtable for GameEffects::Effects::AdjustPlayerFullAccessOneStrategic+0xd4ba0>
    0x2495c70: add    rax,0x10
    0x2495c74: mov    QWORD PTR [rbx],rax
    0x2495c77: pop    rbx
    0x2495c78: ret
    */
    xp2::unimplemented(0x2495c60);
}

} // namespace xp2::GameEffects::Effects
