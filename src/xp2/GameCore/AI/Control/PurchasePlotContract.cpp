#include "xp2/GameCore/AI/Control/PurchasePlotContract.hpp"
#include "xp2/GameCore/AI/Control/Handle.hpp"

namespace xp2::GameCore::AI::Control {

// XP2 pending 0x200cd80
PurchasePlotContract::PurchasePlotContract() {
    /* XP2 assembly
    0x200cd80: push   r14
    0x200cd82: push   rbx
    0x200cd83: sub    rsp,0x28
    0x200cd87: mov    rbx,rdi
    0x200cd8a: call   1eb1490 <GameCore::AI::Control::Contract::Contract()@plt>
    0x200cd8f: mov    rax,QWORD PTR [rip+0x1b05c8a]        # 3b12a20 <vtable for GameCore::AI::Control::PurchasePlotContract+0x10d958>
    0x200cd96: add    rax,0x10
    0x200cd9a: mov    QWORD PTR [rbx],rax
    0x200cd9d: lea    rsi,[rip+0xdf12ed]        # 2dfe091 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x561>
    0x200cda4: lea    rdi,[rsp+0x8]
    0x200cda9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200cdae: lea    rdi,[rbx+0x170]
    0x200cdb5: lea    rdx,[rbx+0x8]
    0x200cdb9: lea    rsi,[rsp+0x8]
    0x200cdbe: call   1f51480 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x200cdc3: lea    rdi,[rsp+0x8]
    0x200cdc8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200cdcd: add    rsp,0x28
    0x200cdd1: pop    rbx
    0x200cdd2: pop    r14
    0x200cdd4: ret
    0x200cdd5: mov    r14,rax
    0x200cdd8: lea    rdi,[rsp+0x8]
    0x200cddd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200cde2: jmp    200cde7
    0x200cde4: mov    r14,rax
    0x200cde7: mov    rdi,rbx
    0x200cdea: call   1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x200cdef: mov    rdi,r14
    0x200cdf2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x200cd80);
}

// XP2 pending 0x200ce00
GameCore::AI::Control::Handle PurchasePlotContract::Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority) {
    /* XP2 assembly
    0x200ce00: push   rbp
    0x200ce01: push   r15
    0x200ce03: push   r14
    0x200ce05: push   r12
    0x200ce07: push   rbx
    0x200ce08: mov    r14d,r9d
    0x200ce0b: mov    r15d,r8d
    0x200ce0e: mov    r12d,ecx
    0x200ce11: mov    rbp,rsi
    0x200ce14: mov    rbx,rdi
    0x200ce17: lea    rdi,[rbp+0x170]
    0x200ce1e: mov    rsi,rdx
    0x200ce21: call   1ec4810 <void CopyAssignment<GameCore::PlotCoord, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract> >(FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>&, GameCore::PlotCoord const&)@plt>
    0x200ce26: mov    rdi,rbx
    0x200ce29: mov    rsi,rbp
    0x200ce2c: mov    edx,r12d
    0x200ce2f: mov    ecx,r15d
    0x200ce32: mov    r8d,r14d
    0x200ce35: call   1f262b0 <GameCore::AI::Control::Contract::InitializeBase(GameCore::PlayerTypes, unsigned int, int)@plt>
    0x200ce3a: mov    rax,rbx
    0x200ce3d: pop    rbx
    0x200ce3e: pop    r12
    0x200ce40: pop    r14
    0x200ce42: pop    r15
    0x200ce44: pop    rbp
    0x200ce45: ret
    */
    xp2::unimplemented(0x200ce00);
}

// XP2 pending 0x200ce50
bool PurchasePlotContract::Execute(GameCore::AI::Economic & controller) {
    /* XP2 assembly
    0x200ce50: lea    rax,[rdi+0x180]
    0x200ce57: mov    rdi,rsi
    0x200ce5a: mov    rsi,rax
    0x200ce5d: jmp    1f75930 <GameCore::AI::Economic::TryPurchasePlot(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x200ce50);
}

// XP2 pending 0x200ce70
bool PurchasePlotContract::Update(const GameCore::AI::Economic & controller) {
    /* XP2 assembly
    0x200ce70: push   rbx
    0x200ce71: mov    rbx,rdi
    0x200ce74: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x200ce79: mov    rcx,QWORD PTR [rax]
    0x200ce7c: lea    rsi,[rbx+0x180]
    0x200ce83: mov    rdi,rax
    0x200ce86: call   QWORD PTR [rcx+0x78]
    0x200ce89: mov    rdi,rax
    0x200ce8c: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x200ce91: cmp    eax,0xffffffff
    0x200ce94: sete   al
    0x200ce97: pop    rbx
    0x200ce98: ret
    */
    xp2::unimplemented(0x200ce70);
}

// XP2 pending 0x200cea0
bool PurchasePlotContract::Validate(const GameCore::AI::Economic & controller) const {
    /* XP2 assembly
    0x200cea0: lea    rax,[rdi+0x180]
    0x200cea7: mov    rdi,rsi
    0x200ceaa: mov    rsi,rax
    0x200cead: jmp    1f9e8e0 <GameCore::AI::Economic::CanPurchasePlot(GameCore::PlotCoord const&) const@plt>
    */
    xp2::unimplemented(0x200cea0);
}

// XP2 pending 0x200cec0
void PurchasePlotContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200cec0: push   r14
    0x200cec2: push   rbx
    0x200cec3: push   rax
    0x200cec4: mov    rbx,rsi
    0x200cec7: mov    r14,rdi
    0x200ceca: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200cecf: lea    rsi,[rsp+0x4]
    0x200ced4: mov    rdi,rbx
    0x200ced7: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200cedc: lea    rsi,[r14+0x170]
    0x200cee3: mov    rdi,rbx
    0x200cee6: call   1e4f020 <Serialization::IStream& operator>><GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>(Serialization::IStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>&)@plt>
    0x200ceeb: add    rsp,0x8
    0x200ceef: pop    rbx
    0x200cef0: pop    r14
    0x200cef2: ret
    */
    xp2::unimplemented(0x200cec0);
}

// XP2 pending 0x200cf00
void PurchasePlotContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200cf00: push   r14
    0x200cf02: push   rbx
    0x200cf03: push   rax
    0x200cf04: mov    rbx,rsi
    0x200cf07: mov    r14,rdi
    0x200cf0a: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200cf0f: mov    DWORD PTR [rsp+0x4],0x1
    0x200cf17: lea    rsi,[rsp+0x4]
    0x200cf1c: mov    rdi,rbx
    0x200cf1f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200cf24: lea    rsi,[r14+0x170]
    0x200cf2b: mov    rdi,rbx
    0x200cf2e: call   1f50d50 <Serialization::OStream& operator<< <GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>(Serialization::OStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract> const&)@plt>
    0x200cf33: add    rsp,0x8
    0x200cf37: pop    rbx
    0x200cf38: pop    r14
    0x200cf3a: ret
    */
    xp2::unimplemented(0x200cf00);
}

// XP2 pending 0x200e7c0
// XP2 pending 0x200e7f0
PurchasePlotContract::~PurchasePlotContract() {
    /* XP2 assembly
    0x200e7c0: push   rbx
    0x200e7c1: mov    rbx,rdi
    0x200e7c4: mov    rax,QWORD PTR [rip+0x1b04255]        # 3b12a20 <vtable for GameCore::AI::Control::PurchasePlotContract+0x10d958>
    0x200e7cb: add    rax,0x10
    0x200e7cf: mov    QWORD PTR [rbx],rax
    0x200e7d2: lea    rdi,[rbx+0x170]
    0x200e7d9: call   1e08cf0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>::~FAutoVariable()@plt>
    0x200e7de: mov    rdi,rbx
    0x200e7e1: pop    rbx
    0x200e7e2: jmp    1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    */
    /* XP2 assembly
    0x200e7f0: push   rbx
    0x200e7f1: mov    rbx,rdi
    0x200e7f4: call   1f0c2b0 <GameCore::AI::Control::PurchasePlotContract::~PurchasePlotContract()@plt>
    0x200e7f9: mov    rdi,rbx
    0x200e7fc: pop    rbx
    0x200e7fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x200e7c0);
}

} // namespace xp2::GameCore::AI::Control
