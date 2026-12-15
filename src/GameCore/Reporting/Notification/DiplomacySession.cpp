#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2bb10
void DiplomacySession::Construct() {
    /* XP2 assembly
    0x2d2bb10: push   rbx
    0x2d2bb11: mov    rbx,rdi
    0x2d2bb14: mov    esi,0xe661da67
    0x2d2bb19: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2bb1e: mov    rax,QWORD PTR [rip+0xde46c3]        # 3b101e8 <vtable for GameCore::Reporting::Notification::DiplomacySession+0x1a708>
    0x2d2bb25: add    rax,0x10
    0x2d2bb29: mov    QWORD PTR [rbx],rax
    0x2d2bb2c: pop    rbx
    0x2d2bb2d: ret
    */
    ::xp2::unimplemented(0x2d2bb10);
}

// XP2 pending 0x2d2c0f0
GameCore::Diplomacy::Action::Types::Type DiplomacySession::GetActionType() const {
    /* XP2 assembly
    0x2d2c0f0: push   rbp
    0x2d2c0f1: push   rbx
    0x2d2c0f2: push   rax
    0x2d2c0f3: mov    rax,rdi
    0x2d2c0f6: mov    rdi,rsp
    0x2d2c0f9: mov    rsi,rax
    0x2d2c0fc: call   1e1cb70 <GameCore::Reporting::Notification::DiplomacySession::CreateStatement() const@plt>
    0x2d2c101: mov    rbx,QWORD PTR [rsp]
    0x2d2c105: test   rbx,rbx
    0x2d2c108: je     2d2c128
    0x2d2c10a: mov    rax,QWORD PTR [rbx]
    0x2d2c10d: mov    rdi,rbx
    0x2d2c110: call   QWORD PTR [rax+0x50]
    0x2d2c113: mov    ebp,eax
    0x2d2c115: mov    QWORD PTR [rsp],0x0
    0x2d2c11d: mov    rax,QWORD PTR [rbx]
    0x2d2c120: mov    rdi,rbx
    0x2d2c123: call   QWORD PTR [rax+0x8]
    0x2d2c126: jmp    2d2c135
    0x2d2c128: mov    QWORD PTR [rsp],0x0
    0x2d2c130: mov    ebp,0xffffffff
    0x2d2c135: mov    eax,ebp
    0x2d2c137: add    rsp,0x8
    0x2d2c13b: pop    rbx
    0x2d2c13c: pop    rbp
    0x2d2c13d: ret
    0x2d2c13e: mov    rbp,rax
    0x2d2c141: mov    rax,QWORD PTR [rbx]
    0x2d2c144: mov    rdi,rbx
    0x2d2c147: call   QWORD PTR [rax+0x8]
    0x2d2c14a: mov    rdi,rbp
    0x2d2c14d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d2c0f0);
}

// XP2 pending 0x2d2c160
GameCore::Diplomacy::SessionID DiplomacySession::GetSessionID() const {
    /* XP2 assembly
    0x2d2c160: push   rax
    0x2d2c161: add    rdi,0x140
    0x2d2c168: mov    esi,0xb4d092a9
    0x2d2c16d: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2d2c172: mov    rdi,rax
    0x2d2c175: pop    rax
    0x2d2c176: jmp    1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    */
    ::xp2::unimplemented(0x2d2c160);
}

// XP2 pending 0x2d2c430
GameCore::Reporting::Notification::Instance * DiplomacySession::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2c430: mov    r9,rcx
    0x2d2c433: mov    eax,edx
    0x2d2c435: mov    ecx,esi
    0x2d2c437: mov    edx,edi
    0x2d2c439: lea    rdi,[rip+0x50]        # 2d2c490 <GameCore::Reporting::Notification::DiplomacySession::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2c440: lea    rsi,[rip+0xedb239]        # 3c07680 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2c447: mov    r8d,eax
    0x2d2c44a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    ::xp2::unimplemented(0x2d2c430);
}

// XP2 pending 0x2d2c450
void DiplomacySession::Register() {
    /* XP2 assembly
    0x2d2c450: push   rax
    0x2d2c451: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2c456: mov    rcx,QWORD PTR [rax]
    0x2d2c459: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2c460: mov    rdx,QWORD PTR [rip+0xde7b61]        # 3b13fc8 <GameCore::Reporting::Notification::DiplomacySession::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde7b98>
    0x2d2c467: mov    esi,0xe661da67
    0x2d2c46c: mov    rdi,rax
    0x2d2c46f: pop    rax
    0x2d2c470: jmp    rcx
    */
    ::xp2::unimplemented(0x2d2c450);
}

// XP2 pending 0x2d2c5a0
void DiplomacySession::Destruct() {
    /* XP2 assembly
    0x2d2c5a0: push   rbx
    0x2d2c5a1: mov    rbx,rdi
    0x2d2c5a4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2c5a9: mov    rdi,rbx
    0x2d2c5ac: pop    rbx
    0x2d2c5ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d2c5a0);
}

} // namespace GameCore::Reporting::Notification
