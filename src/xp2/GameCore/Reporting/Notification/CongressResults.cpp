#include "xp2/GameCore/Reporting/Notification/CongressResults.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2af50
CongressResults::CongressResults() {
    /* XP2 assembly
    0x2d2af50: push   rbx
    0x2d2af51: mov    rbx,rdi
    0x2d2af54: mov    esi,0x5c859e1
    0x2d2af59: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2af5e: mov    rax,QWORD PTR [rip+0xde3473]        # 3b0e3d8 <vtable for GameCore::Reporting::Notification::CongressResults+0x18dd8>
    0x2d2af65: add    rax,0x10
    0x2d2af69: mov    QWORD PTR [rbx],rax
    0x2d2af6c: pop    rbx
    0x2d2af6d: ret
    */
    xp2::unimplemented(0x2d2af50);
}

// XP2 pending 0x2d2af70
GameCore::Reporting::Notification::Instance * CongressResults::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2af70: mov    r9,rcx
    0x2d2af73: mov    eax,edx
    0x2d2af75: mov    ecx,esi
    0x2d2af77: mov    edx,edi
    0x2d2af79: lea    rdi,[rip+0x90]        # 2d2b010 <GameCore::Reporting::Notification::CongressResults::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2af80: lea    rsi,[rip+0xedc639]        # 3c075c0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2af87: mov    r8d,eax
    0x2d2af8a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2af70);
}

// XP2 pending 0x2d2af90
void CongressResults::Register() {
    /* XP2 assembly
    0x2d2af90: push   rax
    0x2d2af91: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2af96: mov    rcx,QWORD PTR [rax]
    0x2d2af99: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2afa0: mov    rdx,QWORD PTR [rip+0xdec209]        # 3b171b0 <GameCore::Reporting::Notification::CongressResults::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdec240>
    0x2d2afa7: mov    esi,0x5c859e1
    0x2d2afac: mov    rdi,rax
    0x2d2afaf: pop    rax
    0x2d2afb0: jmp    rcx
    */
    xp2::unimplemented(0x2d2af90);
}

// XP2 pending 0x2d2b090
CongressResults::~CongressResults() {
    /* XP2 assembly
    0x2d2b090: push   rbx
    0x2d2b091: mov    rbx,rdi
    0x2d2b094: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b099: mov    rdi,rbx
    0x2d2b09c: pop    rbx
    0x2d2b09d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2b090);
}

} // namespace xp2::GameCore::Reporting::Notification
