#include "xp2/GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a14a0
const char * AddUpgradeMilitaryFormationOnCityConquest::GetTypeName() {
    /* XP2 assembly
    0x23a14a0: lea    rax,[rip+0xafc7b6]        # 2e9dc5d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x852d>
    0x23a14a7: ret
    */
    xp2::unimplemented(0x23a14a0);
}

// XP2 pending 0x23a14b0
void AddUpgradeMilitaryFormationOnCityConquest::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a14b0: ret
    */
    xp2::unimplemented(0x23a14b0);
}

// XP2 pending 0x23a14c0
bool AddUpgradeMilitaryFormationOnCityConquest::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23a14c0: mov    al,0x1
    0x23a14c2: ret
    */
    xp2::unimplemented(0x23a14c0);
}

// XP2 pending 0x23a14d0
bool AddUpgradeMilitaryFormationOnCityConquest::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a14d0: push   rax
    0x23a14d1: mov    rdi,rsi
    0x23a14d4: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x23a14d9: mov    esi,0x1
    0x23a14de: mov    rdi,rax
    0x23a14e1: call   1ed2330 <GameCore::Player::Units::ChangeUpgradeMilitaryFormationOnCityConquestCount(int)@plt>
    0x23a14e6: mov    al,0x1
    0x23a14e8: pop    rcx
    0x23a14e9: ret
    */
    xp2::unimplemented(0x23a14d0);
}

// XP2 pending 0x23a14f0
bool AddUpgradeMilitaryFormationOnCityConquest::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23a14f0: push   rax
    0x23a14f1: mov    rdi,rsi
    0x23a14f4: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x23a14f9: mov    esi,0xffffffff
    0x23a14fe: mov    rdi,rax
    0x23a1501: call   1ed2330 <GameCore::Player::Units::ChangeUpgradeMilitaryFormationOnCityConquestCount(int)@plt>
    0x23a1506: mov    al,0x1
    0x23a1508: pop    rcx
    0x23a1509: ret
    */
    xp2::unimplemented(0x23a14f0);
}

// XP2 pending 0x24357d0
AddUpgradeMilitaryFormationOnCityConquest::~AddUpgradeMilitaryFormationOnCityConquest() {
    /* XP2 assembly
    0x24357d0: push   rbx
    0x24357d1: mov    rbx,rdi
    0x24357d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24357d9: mov    rdi,rbx
    0x24357dc: pop    rbx
    0x24357dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24357d0);
}

// XP2 pending 0x2573150
AddUpgradeMilitaryFormationOnCityConquest::AddUpgradeMilitaryFormationOnCityConquest() {
    /* XP2 assembly
    0x2573150: push   rbx
    0x2573151: mov    rbx,rdi
    0x2573154: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2573159: mov    rax,QWORD PTR [rip+0x15aab68]        # 3b1dcc8 <vtable for GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest+0xcdf90>
    0x2573160: add    rax,0x10
    0x2573164: mov    QWORD PTR [rbx],rax
    0x2573167: pop    rbx
    0x2573168: ret
    */
    xp2::unimplemented(0x2573150);
}

} // namespace xp2::GameEffects::Effects
