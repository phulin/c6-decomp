#include "xp2/GameEffects/Effects/AdjustUnitWaterProtection.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235c130
const char * AdjustUnitWaterProtection::GetTypeName() {
    /* XP2 assembly
    0x235c130: lea    rax,[rip+0xb3d4c3]        # 2e995fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3eca>
    0x235c137: ret
    */
    xp2::unimplemented(0x235c130);
}

// XP2 pending 0x235c140
void AdjustUnitWaterProtection::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235c140: push   rbx
    0x235c141: mov    rbx,rdi
    0x235c144: lea    rsi,[rip+0xb3d4da]        # 2e99625 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ef5>
    0x235c14b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x235c150: mov    rdi,rbx
    0x235c153: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x235c158: lea    rsi,[rip+0xb3cf10]        # 2e9906f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x393f>
    0x235c15f: mov    rdi,rbx
    0x235c162: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x235c167: lea    rsi,[rip+0xb3d4d1]        # 2e9963f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f0f>
    0x235c16e: mov    rdi,rbx
    0x235c171: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235c176: lea    rsi,[rip+0xb3d4ce]        # 2e9964b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f1b>
    0x235c17d: mov    rdi,rax
    0x235c180: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x235c185: lea    rsi,[rip+0xc24360]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x235c18c: mov    rdi,rax
    0x235c18f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235c194: xor    esi,esi
    0x235c196: mov    rdi,rax
    0x235c199: pop    rbx
    0x235c19a: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x235c140);
}

// XP2 pending 0x2433820
AdjustUnitWaterProtection::~AdjustUnitWaterProtection() {
    /* XP2 assembly
    0x2433820: push   rbx
    0x2433821: mov    rbx,rdi
    0x2433824: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433829: mov    rdi,rbx
    0x243382c: pop    rbx
    0x243382d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433820);
}

// XP2 pending 0x24cbb80
AdjustUnitWaterProtection::AdjustUnitWaterProtection() {
    /* XP2 assembly
    0x24cbb80: push   rbx
    0x24cbb81: mov    rbx,rdi
    0x24cbb84: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24cbb89: mov    rax,QWORD PTR [rip+0x163aa60]        # 3b065f0 <vtable for GameEffects::Effects::AdjustUnitWaterProtection+0xc1728>
    0x24cbb90: add    rax,0x10
    0x24cbb94: mov    QWORD PTR [rbx],rax
    0x24cbb97: pop    rbx
    0x24cbb98: ret
    */
    xp2::unimplemented(0x24cbb80);
}

} // namespace xp2::GameEffects::Effects
