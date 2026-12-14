#include "xp2/GameCore/AI/Control/Instance.hpp"

namespace xp2::GameCore::AI::Control {

// XP2 pending 0x200dc90
GameCore::AI::Control::Callbacks & Instance::GetCallbacks() const {
    /* XP2 assembly
    0x200dc90: mov    rax,QWORD PTR [rdi+0x10]
    0x200dc94: ret
    */
    xp2::unimplemented(0x200dc90);
}

// XP2 pending 0x201ce00
void Instance::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x201ce00: push   r14
    0x201ce02: push   rbx
    0x201ce03: push   rax
    0x201ce04: mov    rbx,rsi
    0x201ce07: mov    r14,rdi
    0x201ce0a: mov    DWORD PTR [rsp+0x4],0x2
    0x201ce12: lea    rsi,[rsp+0x4]
    0x201ce17: mov    rdi,rbx
    0x201ce1a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x201ce1f: mov    rdi,rbx
    0x201ce22: mov    rsi,r14
    0x201ce25: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x201ce2a: lea    rsi,[r14+0x4]
    0x201ce2e: mov    rdi,rbx
    0x201ce31: call   1f2d330 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::Control::ControlPriority const&)@plt>
    0x201ce36: lea    rsi,[r14+0x8]
    0x201ce3a: mov    rdi,rbx
    0x201ce3d: call   1f2d330 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::Control::ControlPriority const&)@plt>
    0x201ce42: add    rsp,0x8
    0x201ce46: pop    rbx
    0x201ce47: pop    r14
    0x201ce49: ret
    */
    xp2::unimplemented(0x201ce00);
}

// XP2 pending 0x201ce70
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x201ce70: push   r14
    0x201ce72: push   rbx
    0x201ce73: sub    rsp,0x18
    0x201ce77: mov    rbx,rsi
    0x201ce7a: mov    r14,rdi
    0x201ce7d: lea    rsi,[rsp+0x14]
    0x201ce82: mov    rdi,rbx
    0x201ce85: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x201ce8a: mov    rdi,rbx
    0x201ce8d: mov    rsi,r14
    0x201ce90: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x201ce95: lea    rsi,[rsp+0x10]
    0x201ce9a: mov    rdi,rbx
    0x201ce9d: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x201cea2: mov    eax,DWORD PTR [rsp+0x10]
    0x201cea6: mov    DWORD PTR [r14+0x4],eax
    0x201ceaa: lea    rsi,[r14+0x8]
    0x201ceae: mov    edx,DWORD PTR [rsp+0x14]
    0x201ceb2: mov    DWORD PTR [rsp+0xc],0x2
    0x201ceba: mov    DWORD PTR [rsp+0x8],0x2
    0x201cec2: lea    rcx,[rsp+0xc]
    0x201cec7: lea    r8,[rsp+0x8]
    0x201cecc: mov    rdi,rbx
    0x201cecf: call   1ec3860 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::ControlPriority>(Serialization::IStream&, GameCore::AI::Control::ControlPriority&, int, int&&, GameCore::AI::Control::ControlPriority&&)@plt>
    0x201ced4: add    rsp,0x18
    0x201ced8: pop    rbx
    0x201ced9: pop    r14
    0x201cedb: ret
    */
    xp2::unimplemented(0x201ce70);
}

// XP2 pending 0x201cee0
Instance::Instance() {
    /* XP2 assembly
    0x201cee0: movabs rax,0x1ffffffff
    0x201ceea: mov    QWORD PTR [rdi],rax
    0x201ceed: mov    DWORD PTR [rdi+0x8],0x1
    0x201cef4: mov    BYTE PTR [rdi+0xc],0x0
    0x201cef8: mov    QWORD PTR [rdi+0x10],0x0
    0x201cf00: ret
    */
    xp2::unimplemented(0x201cee0);
}

// XP2 pending 0x201cf10
Instance::~Instance() {
    /* XP2 assembly
    0x201cf10: ret
    */
    xp2::unimplemented(0x201cf10);
}

// XP2 pending 0x201cf20
bool Instance::Initialize(GameCore::IDType id, GameCore::AI::Control::Callbacks * functionoid) {
    /* XP2 assembly
    0x201cf20: xor    eax,eax
    0x201cf22: cmp    esi,0xffffffff
    0x201cf25: je     201cf34
    0x201cf27: test   rdx,rdx
    0x201cf2a: je     201cf34
    0x201cf2c: mov    DWORD PTR [rdi],esi
    0x201cf2e: mov    QWORD PTR [rdi+0x10],rdx
    0x201cf32: mov    al,0x1
    0x201cf34: ret
    */
    xp2::unimplemented(0x201cf20);
}

// XP2 pending 0x2021440
GameCore::AI::Control::ControlPriority Instance::GetRecruitPriority() const {
    /* XP2 assembly
    0x2021440: mov    eax,DWORD PTR [rdi+0x8]
    0x2021443: ret
    */
    xp2::unimplemented(0x2021440);
}

// XP2 pending 0x213c870
void Instance::SetRunPriority(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x213c870: mov    DWORD PTR [rdi+0x4],esi
    0x213c873: mov    DWORD PTR [rdi+0x8],esi
    0x213c876: ret
    */
    xp2::unimplemented(0x213c870);
}

} // namespace xp2::GameCore::AI::Control
