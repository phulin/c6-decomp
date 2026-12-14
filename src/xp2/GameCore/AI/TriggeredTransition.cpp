#include "xp2/GameCore/AI/TriggeredTransition.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2095c20
TriggeredTransition::TriggeredTransition() {
    /* XP2 assembly
    0x2095c20: push   rbx
    0x2095c21: mov    rbx,rdi
    0x2095c24: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2095c29: mov    QWORD PTR [rbx+0x8],0xffffffffffffffff
    0x2095c31: pop    rbx
    0x2095c32: ret
    */
    xp2::unimplemented(0x2095c20);
}

// XP2 pending 0x2095c40
void TriggeredTransition::Initialize(const GameCore::Definition::DiplomaticTriggeredTransition * trigger) {
    /* XP2 assembly
    0x2095c40: push   r14
    0x2095c42: push   rbx
    0x2095c43: push   rax
    0x2095c44: mov    rbx,rsi
    0x2095c47: mov    r14,rdi
    0x2095c4a: mov    rdi,rbx
    0x2095c4d: call   1ebcb40 <GameCore::Definition::DiplomaticTriggeredTransition::GetTransitionState() const@plt>
    0x2095c52: mov    rdi,r14
    0x2095c55: mov    rsi,rax
    0x2095c58: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2095c5d: mov    rdi,rbx
    0x2095c60: call   1e25fa0 <GameCore::Definition::DiplomaticTriggeredTransition::GetTransitionStateReference() const@plt>
    0x2095c65: mov    rdi,rax
    0x2095c68: call   1ec8b40 <GameCore::Definition::DiplomaticState::GetCollectionIndex() const@plt>
    0x2095c6d: mov    DWORD PTR [r14+0x8],eax
    0x2095c71: mov    rdi,rbx
    0x2095c74: call   1f2b570 <GameCore::Definition::DiplomaticTriggeredTransition::GetTriggerReference() const@plt>
    0x2095c79: mov    rdi,rax
    0x2095c7c: call   1e5a940 <GameCore::Definition::DiplomaticTrigger::GetCollectionIndex() const@plt>
    0x2095c81: mov    DWORD PTR [r14+0xc],eax
    0x2095c85: add    rsp,0x8
    0x2095c89: pop    rbx
    0x2095c8a: pop    r14
    0x2095c8c: ret
    */
    xp2::unimplemented(0x2095c40);
}

// XP2 pending 0x2096fb0
GameCore::AI::DiplomaticTriggers TriggeredTransition::Trigger() const {
    /* XP2 assembly
    0x2096fb0: mov    eax,DWORD PTR [rdi+0xc]
    0x2096fb3: ret
    */
    xp2::unimplemented(0x2096fb0);
}

// XP2 pending 0x2096fc0
int TriggeredTransition::Next() const {
    /* XP2 assembly
    0x2096fc0: mov    eax,DWORD PTR [rdi+0x8]
    0x2096fc3: ret
    */
    xp2::unimplemented(0x2096fc0);
}

// XP2 pending 0x2098be0
TriggeredTransition::~TriggeredTransition() {
    /* XP2 assembly
    0x2098be0: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2098be0);
}

// XP2 pending 0x2098c60
GameCore::AI::TriggeredTransition & TriggeredTransition::operator=(const GameCore::AI::TriggeredTransition &) {
    /* XP2 assembly
    0x2098c60: push   r14
    0x2098c62: push   rbx
    0x2098c63: push   rax
    0x2098c64: mov    r14,rsi
    0x2098c67: mov    rbx,rdi
    0x2098c6a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2098c6f: mov    rax,QWORD PTR [r14+0x8]
    0x2098c73: mov    QWORD PTR [rbx+0x8],rax
    0x2098c77: mov    rax,rbx
    0x2098c7a: add    rsp,0x8
    0x2098c7e: pop    rbx
    0x2098c7f: pop    r14
    0x2098c81: ret
    */
    xp2::unimplemented(0x2098c60);
}

// XP2 pending 0x2098d80
TriggeredTransition::TriggeredTransition(const GameCore::AI::TriggeredTransition &) {
    /* XP2 assembly
    0x2098d80: push   r14
    0x2098d82: push   rbx
    0x2098d83: push   rax
    0x2098d84: mov    rbx,rsi
    0x2098d87: mov    r14,rdi
    0x2098d8a: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2098d8f: mov    rax,QWORD PTR [rbx+0x8]
    0x2098d93: mov    QWORD PTR [r14+0x8],rax
    0x2098d97: add    rsp,0x8
    0x2098d9b: pop    rbx
    0x2098d9c: pop    r14
    0x2098d9e: ret
    */
    xp2::unimplemented(0x2098d80);
}

// XP2 pending 0x209a3a0
GameCore::AI::TriggeredTransition & TriggeredTransition::operator=(GameCore::AI::TriggeredTransition &&) {
    /* XP2 assembly
    0x209a3a0: push   r14
    0x209a3a2: push   rbx
    0x209a3a3: push   rax
    0x209a3a4: mov    r14,rsi
    0x209a3a7: mov    rbx,rdi
    0x209a3aa: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x209a3af: mov    rax,QWORD PTR [r14+0x8]
    0x209a3b3: mov    QWORD PTR [rbx+0x8],rax
    0x209a3b7: mov    rax,rbx
    0x209a3ba: add    rsp,0x8
    0x209a3be: pop    rbx
    0x209a3bf: pop    r14
    0x209a3c1: ret
    */
    xp2::unimplemented(0x209a3a0);
}

// XP2 pending 0x209a470
TriggeredTransition::TriggeredTransition(GameCore::AI::TriggeredTransition &&) {
    /* XP2 assembly
    0x209a470: push   r14
    0x209a472: push   rbx
    0x209a473: push   rax
    0x209a474: mov    rbx,rsi
    0x209a477: mov    r14,rdi
    0x209a47a: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x209a47f: mov    rax,QWORD PTR [rbx+0x8]
    0x209a483: mov    QWORD PTR [r14+0x8],rax
    0x209a487: add    rsp,0x8
    0x209a48b: pop    rbx
    0x209a48c: pop    r14
    0x209a48e: ret
    */
    xp2::unimplemented(0x209a470);
}

} // namespace xp2::GameCore::AI
