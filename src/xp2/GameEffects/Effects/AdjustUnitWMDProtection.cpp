#include "xp2/GameEffects/Effects/AdjustUnitWMDProtection.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235bf30
const char * AdjustUnitWMDProtection::GetTypeName() {
    /* XP2 assembly
    0x235bf30: lea    rax,[rip+0xb3d5a3]        # 2e994da <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3daa>
    0x235bf37: ret
    */
    xp2::unimplemented(0x235bf30);
}

// XP2 pending 0x235bf40
void AdjustUnitWMDProtection::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235bf40: push   r14
    0x235bf42: push   rbx
    0x235bf43: push   rax
    0x235bf44: mov    rbx,rdi
    0x235bf47: lea    rsi,[rip+0xb3d5ae]        # 2e994fc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3dcc>
    0x235bf4e: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x235bf53: mov    rdi,rbx
    0x235bf56: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x235bf5b: lea    rsi,[rip+0xb3d5b2]        # 2e99514 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3de4>
    0x235bf62: mov    rdi,rbx
    0x235bf65: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x235bf6a: lea    rsi,[rip+0xb3d5fb]        # 2e9956c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3e3c>
    0x235bf71: mov    rdi,rbx
    0x235bf74: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235bf79: lea    rsi,[rip+0xb3d5f2]        # 2e99572 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3e42>
    0x235bf80: mov    rdi,rax
    0x235bf83: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x235bf88: lea    r14,[rip+0xc2455d]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x235bf8f: mov    rdi,rax
    0x235bf92: mov    rsi,r14
    0x235bf95: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235bf9a: xor    esi,esi
    0x235bf9c: mov    rdi,rax
    0x235bf9f: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x235bfa4: lea    rsi,[rip+0xba8a97]        # 2f04a42 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x502>
    0x235bfab: mov    rdi,rbx
    0x235bfae: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235bfb3: lea    rsi,[rip+0xb3d5fc]        # 2e995b6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3e86>
    0x235bfba: mov    rdi,rax
    0x235bfbd: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x235bfc2: mov    rdi,rax
    0x235bfc5: mov    rsi,r14
    0x235bfc8: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235bfcd: xor    esi,esi
    0x235bfcf: mov    rdi,rax
    0x235bfd2: add    rsp,0x8
    0x235bfd6: pop    rbx
    0x235bfd7: pop    r14
    0x235bfd9: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x235bf40);
}

// XP2 pending 0x2433800
AdjustUnitWMDProtection::~AdjustUnitWMDProtection() {
    /* XP2 assembly
    0x2433800: push   rbx
    0x2433801: mov    rbx,rdi
    0x2433804: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433809: mov    rdi,rbx
    0x243380c: pop    rbx
    0x243380d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433800);
}

// XP2 pending 0x24cb620
AdjustUnitWMDProtection::AdjustUnitWMDProtection() {
    /* XP2 assembly
    0x24cb620: push   rbx
    0x24cb621: mov    rbx,rdi
    0x24cb624: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24cb629: mov    rax,QWORD PTR [rip+0x1655a00]        # 3b21030 <vtable for GameEffects::Effects::AdjustUnitWMDProtection+0xdc208>
    0x24cb630: add    rax,0x10
    0x24cb634: mov    QWORD PTR [rbx],rax
    0x24cb637: pop    rbx
    0x24cb638: ret
    */
    xp2::unimplemented(0x24cb620);
}

} // namespace xp2::GameEffects::Effects
