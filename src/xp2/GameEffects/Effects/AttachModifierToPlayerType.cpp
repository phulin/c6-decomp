#include "xp2/GameEffects/Effects/AttachModifierToPlayerType.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d9450
void AttachModifierToPlayerType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d9450: push   rbx
    0x23d9451: mov    rbx,rdi
    0x23d9454: lea    rsi,[rip+0xacac8f]        # 2ea40ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe9ba>
    0x23d945b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d9460: lea    rsi,[rip+0xacaca1]        # 2ea4108 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe9d8>
    0x23d9467: mov    rdi,rbx
    0x23d946a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d946f: mov    rdi,rbx
    0x23d9472: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23d9477: lea    rsi,[rip+0xac7ec4]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23d947e: mov    rdi,rbx
    0x23d9481: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d9486: lea    rsi,[rip+0xba65d0]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23d948d: mov    rdi,rax
    0x23d9490: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d9495: mov    rdi,rax
    0x23d9498: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23d949d: lea    rsi,[rip+0xacac59]        # 2ea40fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe9cd>
    0x23d94a4: mov    rdi,rbx
    0x23d94a7: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d94ac: lea    rsi,[rip+0xba7039]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d94b3: mov    rdi,rax
    0x23d94b6: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d94bb: mov    rdi,rax
    0x23d94be: pop    rbx
    0x23d94bf: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23d9450);
}

// XP2 pending 0x24387e0
// XP2 pending 0x2438810
AttachModifierToPlayerType::~AttachModifierToPlayerType() {
    /* XP2 assembly
    0x24387e0: push   rbx
    0x24387e1: mov    rbx,rdi
    0x24387e4: mov    rax,QWORD PTR [rip+0x16d0efd]        # 3b096e8 <vtable for GameEffects::Effects::AttachModifierToPlayerType+0xab8c0>
    0x24387eb: add    rax,0x10
    0x24387ef: mov    QWORD PTR [rbx],rax
    0x24387f2: lea    rdi,[rbx+0x18]
    0x24387f6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24387fb: mov    rdi,rbx
    0x24387fe: pop    rbx
    0x24387ff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2438810: push   rbx
    0x2438811: mov    rbx,rdi
    0x2438814: call   1e5d0b0 <GameEffects::Effects::AttachModifierToPlayerType::~AttachModifierToPlayerType()@plt>
    0x2438819: mov    rdi,rbx
    0x243881c: pop    rbx
    0x243881d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24387e0);
}

// XP2 pending 0x2617980
AttachModifierToPlayerType::AttachModifierToPlayerType() {
    /* XP2 assembly
    0x2617980: push   rbx
    0x2617981: mov    rbx,rdi
    0x2617984: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2617989: mov    rax,QWORD PTR [rip+0x14f1d58]        # 3b096e8 <vtable for GameEffects::Effects::AttachModifierToPlayerType+0xab8c0>
    0x2617990: add    rax,0x10
    0x2617994: mov    QWORD PTR [rbx],rax
    0x2617997: xorps  xmm0,xmm0
    0x261799a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x261799e: mov    QWORD PTR [rbx+0x28],0x0
    0x26179a6: pop    rbx
    0x26179a7: ret
    */
    xp2::unimplemented(0x2617980);
}

} // namespace xp2::GameEffects::Effects
