#include "xp2/GameEffects/Effects/DisableGrievanceDecay.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dc710
const char * DisableGrievanceDecay::GetTypeName() {
    /* XP2 assembly
    0x23dc710: lea    rax,[rip+0xa3706f]        # 2e13786 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cd6>
    0x23dc717: ret
    */
    xp2::unimplemented(0x23dc710);
}

// XP2 pending 0x23dc720
void DisableGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc720: push   rax
    0x23dc721: lea    rsi,[rip+0xa2e835]        # 2e0af5d <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1bd>
    0x23dc728: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23dc72d: lea    rsi,[rip+0xabb8af]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23dc734: mov    rdi,rax
    0x23dc737: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23dc73c: mov    rdi,rax
    0x23dc73f: pop    rax
    0x23dc740: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23dc720);
}

// XP2 pending 0x2438ae0
DisableGrievanceDecay::~DisableGrievanceDecay() {
    /* XP2 assembly
    0x2438ae0: push   rbx
    0x2438ae1: mov    rbx,rdi
    0x2438ae4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438ae9: mov    rdi,rbx
    0x2438aec: pop    rbx
    0x2438aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438ae0);
}

// XP2 pending 0x261d500
DisableGrievanceDecay::DisableGrievanceDecay() {
    /* XP2 assembly
    0x261d500: push   rbx
    0x261d501: mov    rbx,rdi
    0x261d504: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261d509: mov    rax,QWORD PTR [rip+0x14f0ca8]        # 3b0e1b8 <vtable for GameEffects::Effects::DisableGrievanceDecay+0xaf800>
    0x261d510: add    rax,0x10
    0x261d514: mov    QWORD PTR [rbx],rax
    0x261d517: pop    rbx
    0x261d518: ret
    */
    xp2::unimplemented(0x261d500);
}

} // namespace xp2::GameEffects::Effects
