#include "xp2/GameEffects/Effects/GovernorAdjustCityCopyStrategicsForImport.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dca40
const char * GovernorAdjustCityCopyStrategicsForImport::GetTypeName() {
    /* XP2 assembly
    0x23dca40: lea    rax,[rip+0xa36def]        # 2e13836 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d86>
    0x23dca47: ret
    */
    xp2::unimplemented(0x23dca40);
}

// XP2 pending 0x23dca50
void GovernorAdjustCityCopyStrategicsForImport::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dca50: ret
    */
    xp2::unimplemented(0x23dca50);
}

// XP2 pending 0x2438b40
GovernorAdjustCityCopyStrategicsForImport::~GovernorAdjustCityCopyStrategicsForImport() {
    /* XP2 assembly
    0x2438b40: push   rbx
    0x2438b41: mov    rbx,rdi
    0x2438b44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438b49: mov    rdi,rbx
    0x2438b4c: pop    rbx
    0x2438b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438b40);
}

// XP2 pending 0x261e500
GovernorAdjustCityCopyStrategicsForImport::GovernorAdjustCityCopyStrategicsForImport() {
    /* XP2 assembly
    0x261e500: push   rbx
    0x261e501: mov    rbx,rdi
    0x261e504: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x261e509: mov    rax,QWORD PTR [rip+0x1500e50]        # 3b1f360 <vtable for GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport+0xc07c8>
    0x261e510: add    rax,0x10
    0x261e514: mov    QWORD PTR [rbx],rax
    0x261e517: pop    rbx
    0x261e518: ret
    */
    xp2::unimplemented(0x261e500);
}

} // namespace xp2::GameEffects::Effects
