#include "xp2/GameEffects/Effects/AttachModifierToMinorCivBonusType.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d8fe0
void AttachModifierToMinorCivBonusType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8fe0: push   rbx
    0x23d8fe1: mov    rbx,rdi
    0x23d8fe4: lea    rsi,[rip+0xacb07b]        # 2ea4066 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe936>
    0x23d8feb: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d8ff0: lea    rsi,[rip+0xacb094]        # 2ea408b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe95b>
    0x23d8ff7: mov    rdi,rbx
    0x23d8ffa: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d8fff: mov    rdi,rbx
    0x23d9002: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23d9007: lea    rsi,[rip+0xac8334]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x23d900e: mov    rdi,rbx
    0x23d9011: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d9016: lea    rsi,[rip+0xba6a40]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23d901d: mov    rdi,rax
    0x23d9020: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d9025: mov    rdi,rax
    0x23d9028: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23d902d: lea    rsi,[rip+0xacb045]        # 2ea4079 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe949>
    0x23d9034: mov    rdi,rbx
    0x23d9037: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d903c: lea    rsi,[rip+0xba74a9]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d9043: mov    rdi,rax
    0x23d9046: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d904b: mov    rdi,rax
    0x23d904e: pop    rbx
    0x23d904f: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23d8fe0);
}

// XP2 pending 0x2438790
// XP2 pending 0x24387c0
AttachModifierToMinorCivBonusType::~AttachModifierToMinorCivBonusType() {
    /* XP2 assembly
    0x2438790: push   rbx
    0x2438791: mov    rbx,rdi
    0x2438794: mov    rax,QWORD PTR [rip+0x16dd4dd]        # 3b15c78 <vtable for GameEffects::Effects::AttachModifierToMinorCivBonusType+0xb7ee0>
    0x243879b: add    rax,0x10
    0x243879f: mov    QWORD PTR [rbx],rax
    0x24387a2: lea    rdi,[rbx+0x18]
    0x24387a6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24387ab: mov    rdi,rbx
    0x24387ae: pop    rbx
    0x24387af: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24387c0: push   rbx
    0x24387c1: mov    rbx,rdi
    0x24387c4: call   1f52d10 <GameEffects::Effects::AttachModifierToMinorCivBonusType::~AttachModifierToMinorCivBonusType()@plt>
    0x24387c9: mov    rdi,rbx
    0x24387cc: pop    rbx
    0x24387cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438790);
}

// XP2 pending 0x2617400
AttachModifierToMinorCivBonusType::AttachModifierToMinorCivBonusType() {
    /* XP2 assembly
    0x2617400: push   rbx
    0x2617401: mov    rbx,rdi
    0x2617404: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2617409: mov    rax,QWORD PTR [rip+0x14fe868]        # 3b15c78 <vtable for GameEffects::Effects::AttachModifierToMinorCivBonusType+0xb7ee0>
    0x2617410: add    rax,0x10
    0x2617414: mov    QWORD PTR [rbx],rax
    0x2617417: xorps  xmm0,xmm0
    0x261741a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x261741e: mov    QWORD PTR [rbx+0x28],0x0
    0x2617426: pop    rbx
    0x2617427: ret
    */
    xp2::unimplemented(0x2617400);
}

} // namespace xp2::GameEffects::Effects
