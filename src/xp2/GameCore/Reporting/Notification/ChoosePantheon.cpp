#include "xp2/GameCore/Reporting/Notification/ChoosePantheon.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d29f20
ChoosePantheon::ChoosePantheon() {
    /* XP2 assembly
    0x2d29f20: push   rbx
    0x2d29f21: mov    rbx,rdi
    0x2d29f24: mov    esi,0x9456ed4a
    0x2d29f29: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d29f2e: mov    rax,QWORD PTR [rip+0xde4f0b]        # 3b0ee40 <vtable for GameCore::Reporting::Notification::ChoosePantheon+0x19f90>
    0x2d29f35: add    rax,0x10
    0x2d29f39: mov    QWORD PTR [rbx],rax
    0x2d29f3c: pop    rbx
    0x2d29f3d: ret
    */
    xp2::unimplemented(0x2d29f20);
}

// XP2 pending 0x2d29fd0
GameCore::Reporting::Notification::Instance * ChoosePantheon::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d29fd0: mov    eax,edx
    0x2d29fd2: mov    ecx,esi
    0x2d29fd4: mov    edx,edi
    0x2d29fd6: lea    rdi,[rip+0x53]        # 2d2a030 <GameCore::Reporting::Notification::ChoosePantheon::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d29fdd: lea    rsi,[rip+0xedd4bc]        # 3c074a0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d29fe4: xor    r9d,r9d
    0x2d29fe7: mov    r8d,eax
    0x2d29fea: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d29fd0);
}

// XP2 pending 0x2d29ff0
void ChoosePantheon::Register() {
    /* XP2 assembly
    0x2d29ff0: push   rax
    0x2d29ff1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d29ff6: mov    rcx,QWORD PTR [rax]
    0x2d29ff9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a000: mov    rdx,QWORD PTR [rip+0xde0d01]        # 3b0ad08 <GameCore::Reporting::Notification::ChoosePantheon::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde0d38>
    0x2d2a007: mov    esi,0x9456ed4a
    0x2d2a00c: mov    rdi,rax
    0x2d2a00f: pop    rax
    0x2d2a010: jmp    rcx
    */
    xp2::unimplemented(0x2d29ff0);
}

// XP2 pending 0x2d2a0b0
ChoosePantheon::~ChoosePantheon() {
    /* XP2 assembly
    0x2d2a0b0: push   rbx
    0x2d2a0b1: mov    rbx,rdi
    0x2d2a0b4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a0b9: mov    rdi,rbx
    0x2d2a0bc: pop    rbx
    0x2d2a0bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2a0b0);
}

} // namespace xp2::GameCore::Reporting::Notification
