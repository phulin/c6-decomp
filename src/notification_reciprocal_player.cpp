#include "c6/notification_reciprocal_player.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d31e60
bool ReciprocalPlayer::IsDuplicate(const Notification& candidate, const Notification& other) {
    if (candidate.type != other.type) return false;
    const auto first = candidate.Integer(0xf06a2af2);
    const auto second = candidate.Integer(0x876d1a64);
    const auto a = other.Integer(0xf06a2af2);
    const auto b = other.Integer(0x876d1a64);
    return (first == a && second == b) || (first == b && second == a);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ReciprocalPlayer
// XP2 pending 0x2d32050
GameCore::Reporting::Notification::ReciprocalPlayer::~ReciprocalPlayer() {
    /* XP2 assembly
    0x2d32050: push   rbx
    0x2d32051: mov    rbx,rdi
    0x2d32054: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d32059: mov    rdi,rbx
    0x2d3205c: pop    rbx
    0x2d3205d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d32050";
}
// XP2 pending 0x2d31e40
GameCore::Reporting::Notification::ReciprocalPlayer::ReciprocalPlayer() {
    /* XP2 assembly
    0x2d31e40: push   rbx
    0x2d31e41: mov    rbx,rdi
    0x2d31e44: mov    esi,0xcb8684ca
    0x2d31e49: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d31e4e: mov    rax,QWORD PTR [rip+0xdddc83]        # 3b0fad8 <vtable for GameCore::Reporting::Notification::ReciprocalPlayer+0x19418>
    0x2d31e55: add    rax,0x10
    0x2d31e59: mov    QWORD PTR [rbx],rax
    0x2d31e5c: pop    rbx
    0x2d31e5d: ret
    */
    throw "TODO: reconstruct 0x2d31e40";
}
// XP2 pending 0x2d31f50
void GameCore::Reporting::Notification::ReciprocalPlayer::Register() {
    /* XP2 assembly
    0x2d31f50: push   rbx
    0x2d31f51: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d31f56: mov    rcx,QWORD PTR [rax]
    0x2d31f59: mov    rbx,QWORD PTR [rip+0xde6b60]        # 3b18ac0 <GameCore::Reporting::Notification::ReciprocalPlayer::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde6b90>
    0x2d31f60: mov    esi,0x492b0432
    0x2d31f65: mov    rdi,rax
    0x2d31f68: mov    rdx,rbx
    0x2d31f6b: call   QWORD PTR [rcx+0xd8]
    0x2d31f71: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d31f76: mov    rcx,QWORD PTR [rax]
    0x2d31f79: mov    esi,0x2e66c50c
    0x2d31f7e: mov    rdi,rax
    0x2d31f81: mov    rdx,rbx
    0x2d31f84: call   QWORD PTR [rcx+0xd8]
    0x2d31f8a: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d31f8f: mov    rcx,QWORD PTR [rax]
    0x2d31f92: mov    esi,0xab7dbb2e
    0x2d31f97: mov    rdi,rax
    0x2d31f9a: mov    rdx,rbx
    0x2d31f9d: call   QWORD PTR [rcx+0xd8]
    0x2d31fa3: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d31fa8: mov    rcx,QWORD PTR [rax]
    0x2d31fab: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d31fb2: mov    esi,0xb3eff359
    0x2d31fb7: mov    rdi,rax
    0x2d31fba: mov    rdx,rbx
    0x2d31fbd: pop    rbx
    0x2d31fbe: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d31f50";
}
// XP2 pending 0x2d31f30
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::ReciprocalPlayer::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d31f30: mov    r9,rcx
    0x2d31f33: mov    eax,edx
    0x2d31f35: mov    ecx,esi
    0x2d31f37: mov    edx,edi
    0x2d31f39: lea    rdi,[rip+0x90]        # 2d31fd0 <GameCore::Reporting::Notification::ReciprocalPlayer::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d31f40: lea    rsi,[rip+0xed5969]        # 3c078b0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d31f47: mov    r8d,eax
    0x2d31f4a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d31f30";
}
#endif // XP2 scaffold
