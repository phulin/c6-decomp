#include "xp2/GameCore/Diplomacy/Statement/Defeat.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x2919330
bool Defeat::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x2919330: mov    r8,rdx
    0x2919333: mov    rcx,rsi
    0x2919336: mov    rdx,QWORD PTR [rdi]
    0x2919339: mov    rax,QWORD PTR [rdx+0x68]
    0x291933d: lea    rsi,[rip+0x582ea8]        # 2e9c1ec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6abc>
    0x2919344: mov    rdx,rcx
    0x2919347: mov    rcx,r8
    0x291934a: jmp    rax
    */
    xp2::unimplemented(0x2919330);
}

// XP2 pending 0x29194c0
Defeat::~Defeat() {
    /* XP2 assembly
    0x29194c0: push   rbx
    0x29194c1: mov    rbx,rdi
    0x29194c4: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x29194c9: mov    rdi,rbx
    0x29194cc: pop    rbx
    0x29194cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29194c0);
}

} // namespace xp2::GameCore::Diplomacy::Statement
