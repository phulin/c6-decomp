#include "xp2/GameEffects/Effects/TreatHolySiteAsHolyCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23af740
const char * TreatHolySiteAsHolyCity::GetTypeName() {
    /* XP2 assembly
    0x23af740: lea    rax,[rip+0xaefee1]        # 2e9f628 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ef8>
    0x23af747: ret
    */
    xp2::unimplemented(0x23af740);
}

// XP2 pending 0x23af750
void TreatHolySiteAsHolyCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23af750: push   rax
    0x23af751: lea    rsi,[rip+0xa7bd7d]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x23af758: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af75d: lea    rsi,[rip+0xae887f]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23af764: mov    rdi,rax
    0x23af767: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af76c: mov    rdi,rax
    0x23af76f: pop    rax
    0x23af770: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23af750);
}

// XP2 pending 0x2436f20
TreatHolySiteAsHolyCity::~TreatHolySiteAsHolyCity() {
    /* XP2 assembly
    0x2436f20: push   rbx
    0x2436f21: mov    rbx,rdi
    0x2436f24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436f29: mov    rdi,rbx
    0x2436f2c: pop    rbx
    0x2436f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436f20);
}

// XP2 pending 0x25a4080
TreatHolySiteAsHolyCity::TreatHolySiteAsHolyCity() {
    /* XP2 assembly
    0x25a4080: push   rbx
    0x25a4081: mov    rbx,rdi
    0x25a4084: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25a4089: mov    rax,QWORD PTR [rip+0x1570a78]        # 3b14b08 <vtable for GameEffects::Effects::TreatHolySiteAsHolyCity+0xbf188>
    0x25a4090: add    rax,0x10
    0x25a4094: mov    QWORD PTR [rbx],rax
    0x25a4097: pop    rbx
    0x25a4098: ret
    */
    xp2::unimplemented(0x25a4080);
}

} // namespace xp2::GameEffects::Effects
