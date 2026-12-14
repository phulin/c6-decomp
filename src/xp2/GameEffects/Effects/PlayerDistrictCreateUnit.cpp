#include "xp2/GameEffects/Effects/PlayerDistrictCreateUnit.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2370990
const char * PlayerDistrictCreateUnit::GetTypeName() {
    /* XP2 assembly
    0x2370990: lea    rax,[rip+0xb2ae29]        # 2e9b7c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6090>
    0x2370997: ret
    */
    xp2::unimplemented(0x2370990);
}

// XP2 pending 0x23709a0
void PlayerDistrictCreateUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23709a0: push   r14
    0x23709a2: push   rbx
    0x23709a3: push   rax
    0x23709a4: mov    rbx,rdi
    0x23709a7: lea    rsi,[rip+0xbc01da]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23709ae: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23709b3: lea    r14,[rip+0xb27d23]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23709ba: mov    rdi,rax
    0x23709bd: mov    rsi,r14
    0x23709c0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23709c5: lea    rsi,[rip+0xb2ae1e]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23709cc: mov    rdi,rax
    0x23709cf: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23709d4: mov    rdi,rax
    0x23709d7: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23709dc: lea    rsi,[rip+0xb99097]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x23709e3: mov    rdi,rbx
    0x23709e6: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23709eb: mov    rdi,rax
    0x23709ee: mov    rsi,r14
    0x23709f1: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23709f6: lea    rsi,[rip+0xb2a91c]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x23709fd: mov    rdi,rax
    0x2370a00: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x2370a05: mov    rdi,rax
    0x2370a08: add    rsp,0x8
    0x2370a0c: pop    rbx
    0x2370a0d: pop    r14
    0x2370a0f: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23709a0);
}

// XP2 pending 0x2434cc0
PlayerDistrictCreateUnit::~PlayerDistrictCreateUnit() {
    /* XP2 assembly
    0x2434cc0: push   rbx
    0x2434cc1: mov    rbx,rdi
    0x2434cc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434cc9: mov    rdi,rbx
    0x2434ccc: pop    rbx
    0x2434ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434cc0);
}

// XP2 pending 0x24f8c10
PlayerDistrictCreateUnit::PlayerDistrictCreateUnit() {
    /* XP2 assembly
    0x24f8c10: push   rbx
    0x24f8c11: mov    rbx,rdi
    0x24f8c14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f8c19: mov    rax,QWORD PTR [rip+0x160e2c0]        # 3b06ee0 <vtable for GameEffects::Effects::PlayerDistrictCreateUnit+0xbc9e8>
    0x24f8c20: add    rax,0x10
    0x24f8c24: mov    QWORD PTR [rbx],rax
    0x24f8c27: pop    rbx
    0x24f8c28: ret
    */
    xp2::unimplemented(0x24f8c10);
}

} // namespace xp2::GameEffects::Effects
