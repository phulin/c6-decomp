#include "xp2/GameCore/Game/Gossip/TurnVisibility.hpp"

namespace xp2::GameCore::Game::Gossip {

// XP2 pending 0x29b38b0
xp2::Type<"AutoVariableString"> TurnVisibility::toString() const {
    /* XP2 assembly
    0x29b38b0: push   rbp
    0x29b38b1: push   r15
    0x29b38b3: push   r14
    0x29b38b5: push   r13
    0x29b38b7: push   r12
    0x29b38b9: push   rbx
    0x29b38ba: push   rax
    0x29b38bb: mov    rbx,rsi
    0x29b38be: mov    r14,rdi
    0x29b38c1: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29b38c6: mov    esi,0x100
    0x29b38cb: mov    rdi,r14
    0x29b38ce: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29b38d3: mov    rdi,rbx
    0x29b38d6: call   1fadf70 <GameCore::Game::Gossip::TurnVisibility::GetTurn() const@plt>
    0x29b38db: mov    DWORD PTR [rsp+0x4],eax
    0x29b38df: mov    rdi,rbx
    0x29b38e2: call   1f0e650 <GameCore::Game::Gossip::TurnVisibility::GetViewingPlayer() const@plt>
    0x29b38e7: mov    r12d,eax
    0x29b38ea: mov    rdi,rbx
    0x29b38ed: call   1f3ae60 <GameCore::Game::Gossip::TurnVisibility::GetViewedPlayer() const@plt>
    0x29b38f2: mov    r13d,eax
    0x29b38f5: mov    rdi,rbx
    0x29b38f8: call   1dfe2a0 <GameCore::Game::Gossip::TurnVisibility::GetVisibility() const@plt>
    0x29b38fd: mov    ebp,eax
    0x29b38ff: mov    rdi,rbx
    0x29b3902: call   1e92520 <GameCore::Game::Gossip::TurnVisibility::GetSource() const@plt>
    0x29b3907: mov    r15d,eax
    0x29b390a: mov    rdi,rbx
    0x29b390d: call   1eb5180 <GameCore::Game::Gossip::TurnVisibility::GetSourceNameIndex() const@plt>
    0x29b3912: mov    ebx,eax
    0x29b3914: lea    rsi,[rip+0x58bbd5]        # 2f3f4f0 <typeinfo name for GameCore::Game::Gossip::Manager::SubscribeToSignals()::$_1+0x100>
    0x29b391b: mov    eax,0x0
    0x29b3920: mov    rdi,r14
    0x29b3923: mov    edx,DWORD PTR [rsp+0x4]
    0x29b3927: mov    ecx,r12d
    0x29b392a: mov    r8d,r13d
    0x29b392d: mov    r9d,ebp
    0x29b3930: push   rbx
    0x29b3931: push   r15
    0x29b3933: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x29b3938: add    rsp,0x10
    0x29b393c: mov    rax,r14
    0x29b393f: add    rsp,0x8
    0x29b3943: pop    rbx
    0x29b3944: pop    r12
    0x29b3946: pop    r13
    0x29b3948: pop    r14
    0x29b394a: pop    r15
    0x29b394c: pop    rbp
    0x29b394d: ret
    0x29b394e: mov    rbx,rax
    0x29b3951: mov    rdi,r14
    0x29b3954: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29b3959: mov    rdi,rbx
    0x29b395c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29b38b0);
}

} // namespace xp2::GameCore::Game::Gossip
