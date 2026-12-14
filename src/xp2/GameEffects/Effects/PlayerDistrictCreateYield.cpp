#include "xp2/GameEffects/Effects/PlayerDistrictCreateYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2370b40
const char * PlayerDistrictCreateYield::GetTypeName() {
    /* XP2 assembly
    0x2370b40: lea    rax,[rip+0xaa1d94]        # 2e128db <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe2b>
    0x2370b47: ret
    */
    xp2::unimplemented(0x2370b40);
}

// XP2 pending 0x2370b50
void PlayerDistrictCreateYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370b50: push   rbx
    0x2370b51: mov    rbx,rdi
    0x2370b54: lea    rsi,[rip+0xb2805b]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2370b5b: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370b60: mov    rdi,rax
    0x2370b63: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x2370b68: lea    rsi,[rip+0xb265a5]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x2370b6f: mov    rdi,rbx
    0x2370b72: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370b77: mov    rdi,rax
    0x2370b7a: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x2370b7f: lea    rsi,[rip+0xbc0002]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x2370b86: mov    rdi,rbx
    0x2370b89: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370b8e: lea    rsi,[rip+0xa9a34f]        # 2e0aee4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x144>
    0x2370b95: mov    rdi,rbx
    0x2370b98: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370b9d: lea    rsi,[rip+0xa9a353]        # 2e0aef7 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x157>
    0x2370ba4: mov    rdi,rbx
    0x2370ba7: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370bac: lea    rsi,[rip+0xacbc65]        # 2e3c818 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6bf8>
    0x2370bb3: mov    rdi,rbx
    0x2370bb6: pop    rbx
    0x2370bb7: jmp    1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    */
    xp2::unimplemented(0x2370b50);
}

// XP2 pending 0x2434ce0
PlayerDistrictCreateYield::~PlayerDistrictCreateYield() {
    /* XP2 assembly
    0x2434ce0: push   rbx
    0x2434ce1: mov    rbx,rdi
    0x2434ce4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434ce9: mov    rdi,rbx
    0x2434cec: pop    rbx
    0x2434ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434ce0);
}

// XP2 pending 0x24f9160
PlayerDistrictCreateYield::PlayerDistrictCreateYield() {
    /* XP2 assembly
    0x24f9160: push   rbx
    0x24f9161: mov    rbx,rdi
    0x24f9164: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f9169: mov    rax,QWORD PTR [rip+0x161a458]        # 3b135c8 <vtable for GameEffects::Effects::PlayerDistrictCreateYield+0xc9030>
    0x24f9170: add    rax,0x10
    0x24f9174: mov    QWORD PTR [rbx],rax
    0x24f9177: pop    rbx
    0x24f9178: ret
    */
    xp2::unimplemented(0x24f9160);
}

} // namespace xp2::GameEffects::Effects
