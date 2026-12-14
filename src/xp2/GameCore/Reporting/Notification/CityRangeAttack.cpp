#include "xp2/GameCore/Reporting/Notification/CityRangeAttack.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2a4b0
CityRangeAttack::CityRangeAttack() {
    /* XP2 assembly
    0x2d2a4b0: push   rbx
    0x2d2a4b1: mov    rbx,rdi
    0x2d2a4b4: mov    esi,0xb9985c59
    0x2d2a4b9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2a4be: mov    rax,QWORD PTR [rip+0xdeb54b]        # 3b15a10 <vtable for GameCore::Reporting::Notification::CityRangeAttack+0x208f0>
    0x2d2a4c5: add    rax,0x10
    0x2d2a4c9: mov    QWORD PTR [rbx],rax
    0x2d2a4cc: pop    rbx
    0x2d2a4cd: ret
    */
    xp2::unimplemented(0x2d2a4b0);
}

// XP2 pending 0x2d2a580
GameCore::Reporting::Notification::Instance * CityRangeAttack::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2a580: mov    eax,edx
    0x2d2a582: mov    ecx,esi
    0x2d2a584: mov    edx,edi
    0x2d2a586: lea    rdi,[rip+0x53]        # 2d2a5e0 <GameCore::Reporting::Notification::CityRangeAttack::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2a58d: lea    rsi,[rip+0xedcf6c]        # 3c07500 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2a594: xor    r9d,r9d
    0x2d2a597: mov    r8d,eax
    0x2d2a59a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2a580);
}

// XP2 pending 0x2d2a5a0
void CityRangeAttack::Register() {
    /* XP2 assembly
    0x2d2a5a0: push   rax
    0x2d2a5a1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2a5a6: mov    rcx,QWORD PTR [rax]
    0x2d2a5a9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a5b0: mov    rdx,QWORD PTR [rip+0xdf1329]        # 3b1b8e0 <GameCore::Reporting::Notification::CityRangeAttack::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf1360>
    0x2d2a5b7: mov    esi,0xb9985c59
    0x2d2a5bc: mov    rdi,rax
    0x2d2a5bf: pop    rax
    0x2d2a5c0: jmp    rcx
    */
    xp2::unimplemented(0x2d2a5a0);
}

// XP2 pending 0x2d2a660
CityRangeAttack::~CityRangeAttack() {
    /* XP2 assembly
    0x2d2a660: push   rbx
    0x2d2a661: mov    rbx,rdi
    0x2d2a664: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a669: mov    rdi,rbx
    0x2d2a66c: pop    rbx
    0x2d2a66d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2a660);
}

} // namespace xp2::GameCore::Reporting::Notification
