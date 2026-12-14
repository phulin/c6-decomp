#include "xp2/GameEffects/Effects/AdjustBuildingYieldChange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a2010
const char * AdjustBuildingYieldChange::GetTypeName() {
    /* XP2 assembly
    0x23a2010: lea    rax,[rip+0xa6fc39]        # 2e11c50 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a0>
    0x23a2017: ret
    */
    xp2::unimplemented(0x23a2010);
}

// XP2 pending 0x23a2020
void AdjustBuildingYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2020: ret
    */
    xp2::unimplemented(0x23a2020);
}

// XP2 pending 0x2435930
AdjustBuildingYieldChange::~AdjustBuildingYieldChange() {
    /* XP2 assembly
    0x2435930: push   rbx
    0x2435931: mov    rbx,rdi
    0x2435934: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435939: mov    rdi,rbx
    0x243593c: pop    rbx
    0x243593d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435930);
}

// XP2 pending 0x2575c70
AdjustBuildingYieldChange::AdjustBuildingYieldChange() {
    /* XP2 assembly
    0x2575c70: push   rbx
    0x2575c71: mov    rbx,rdi
    0x2575c74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2575c79: mov    rax,QWORD PTR [rip+0x15a8b10]        # 3b1e790 <vtable for GameEffects::Effects::AdjustBuildingYieldChange+0xce578>
    0x2575c80: add    rax,0x10
    0x2575c84: mov    QWORD PTR [rbx],rax
    0x2575c87: pop    rbx
    0x2575c88: ret
    */
    xp2::unimplemented(0x2575c70);
}

} // namespace xp2::GameEffects::Effects
