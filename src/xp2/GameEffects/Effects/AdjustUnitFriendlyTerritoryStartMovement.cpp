#include "xp2/GameEffects/Effects/AdjustUnitFriendlyTerritoryStartMovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357ad0
const char * AdjustUnitFriendlyTerritoryStartMovement::GetTypeName() {
    /* XP2 assembly
    0x2357ad0: lea    rax,[rip+0xabb75f]        # 2e13236 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1786>
    0x2357ad7: ret
    */
    xp2::unimplemented(0x2357ad0);
}

// XP2 pending 0x2357ae0
void AdjustUnitFriendlyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357ae0: ret
    */
    xp2::unimplemented(0x2357ae0);
}

// XP2 pending 0x2433040
AdjustUnitFriendlyTerritoryStartMovement::~AdjustUnitFriendlyTerritoryStartMovement() {
    /* XP2 assembly
    0x2433040: push   rbx
    0x2433041: mov    rbx,rdi
    0x2433044: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433049: mov    rdi,rbx
    0x243304c: pop    rbx
    0x243304d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433040);
}

// XP2 pending 0x24ba7f0
AdjustUnitFriendlyTerritoryStartMovement::AdjustUnitFriendlyTerritoryStartMovement() {
    /* XP2 assembly
    0x24ba7f0: push   rbx
    0x24ba7f1: mov    rbx,rdi
    0x24ba7f4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ba7f9: mov    rax,QWORD PTR [rip+0x1666ce0]        # 3b214e0 <vtable for GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement+0xde5e8>
    0x24ba800: add    rax,0x10
    0x24ba804: mov    QWORD PTR [rbx],rax
    0x24ba807: pop    rbx
    0x24ba808: ret
    */
    xp2::unimplemented(0x24ba7f0);
}

} // namespace xp2::GameEffects::Effects
