#include "c6/notification_boost_tech.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d29230
bool BoostTech::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.type == other.type && candidate.Integer(0x772a31a3) == other.Integer(0x772a31a3);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::BoostTech
// XP2 pending 0x2d29380
GameCore::Reporting::Notification::BoostTech::~BoostTech() {
    /* XP2 assembly
    0x2d29380: push   rbx
    0x2d29381: mov    rbx,rdi
    0x2d29384: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29389: mov    rdi,rbx
    0x2d2938c: pop    rbx
    0x2d2938d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d29380";
}
// XP2 pending 0x2d29210
GameCore::Reporting::Notification::BoostTech::BoostTech() {
    /* XP2 assembly
    0x2d29210: push   rbx
    0x2d29211: mov    rbx,rdi
    0x2d29214: mov    esi,0x223fbe46
    0x2d29219: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2921e: mov    rax,QWORD PTR [rip+0xdf474b]        # 3b1d970 <vtable for GameCore::Reporting::Notification::BoostTech+0x29070>
    0x2d29225: add    rax,0x10
    0x2d29229: mov    QWORD PTR [rbx],rax
    0x2d2922c: pop    rbx
    0x2d2922d: ret
    */
    throw "TODO: reconstruct 0x2d29210";
}
// XP2 pending 0x2d292c0
void GameCore::Reporting::Notification::BoostTech::Register() {
    /* XP2 assembly
    0x2d292c0: push   rax
    0x2d292c1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d292c6: mov    rcx,QWORD PTR [rax]
    0x2d292c9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d292d0: mov    rdx,QWORD PTR [rip+0xdf3ae1]        # 3b1cdb8 <GameCore::Reporting::Notification::BoostTech::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf3b18>
    0x2d292d7: mov    esi,0x223fbe46
    0x2d292dc: mov    rdi,rax
    0x2d292df: pop    rax
    0x2d292e0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d292c0";
}
// XP2 pending 0x2d292a0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::BoostTech::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d292a0: mov    r9,rcx
    0x2d292a3: mov    eax,edx
    0x2d292a5: mov    ecx,esi
    0x2d292a7: mov    edx,edi
    0x2d292a9: lea    rdi,[rip+0x50]        # 2d29300 <GameCore::Reporting::Notification::BoostTech::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d292b0: lea    rsi,[rip+0xede109]        # 3c073c0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d292b7: mov    r8d,eax
    0x2d292ba: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d292a0";
}
#endif // XP2 scaffold
