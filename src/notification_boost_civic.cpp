#include "c6/notification_boost_civic.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d29090
bool BoostCivic::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.type == other.type && candidate.Integer(0xe4d94f18) == other.Integer(0xe4d94f18);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::BoostCivic
// XP2 pending 0x2d291e0
GameCore::Reporting::Notification::BoostCivic::~BoostCivic() {
    /* XP2 assembly
    0x2d291e0: push   rbx
    0x2d291e1: mov    rbx,rdi
    0x2d291e4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d291e9: mov    rdi,rbx
    0x2d291ec: pop    rbx
    0x2d291ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d291e0";
}
// XP2 pending 0x2d29070
GameCore::Reporting::Notification::BoostCivic::BoostCivic() {
    /* XP2 assembly
    0x2d29070: push   rbx
    0x2d29071: mov    rbx,rdi
    0x2d29074: mov    esi,0xf94c970d
    0x2d29079: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2907e: mov    rax,QWORD PTR [rip+0xdf40db]        # 3b1d160 <vtable for GameCore::Reporting::Notification::BoostCivic+0x28930>
    0x2d29085: add    rax,0x10
    0x2d29089: mov    QWORD PTR [rbx],rax
    0x2d2908c: pop    rbx
    0x2d2908d: ret
    */
    throw "TODO: reconstruct 0x2d29070";
}
// XP2 pending 0x2d29120
void GameCore::Reporting::Notification::BoostCivic::Register() {
    /* XP2 assembly
    0x2d29120: push   rax
    0x2d29121: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d29126: mov    rcx,QWORD PTR [rax]
    0x2d29129: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d29130: mov    rdx,QWORD PTR [rip+0xde6341]        # 3b0f478 <GameCore::Reporting::Notification::BoostCivic::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde6378>
    0x2d29137: mov    esi,0xf94c970d
    0x2d2913c: mov    rdi,rax
    0x2d2913f: pop    rax
    0x2d29140: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d29120";
}
// XP2 pending 0x2d29100
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::BoostCivic::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d29100: mov    r9,rcx
    0x2d29103: mov    eax,edx
    0x2d29105: mov    ecx,esi
    0x2d29107: mov    edx,edi
    0x2d29109: lea    rdi,[rip+0x50]        # 2d29160 <GameCore::Reporting::Notification::BoostCivic::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d29110: lea    rsi,[rip+0xede289]        # 3c073a0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d29117: mov    r8d,eax
    0x2d2911a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d29100";
}
#endif // XP2 scaffold
