#include "xp2/GameCore/AI/PlayerCapitalCityAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc7b0
void PlayerCapitalCityAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc7b0: mov    QWORD PTR [rsi+0x70],0x0
    0x20bc7b8: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bc7bf: ret
    */
    xp2::unimplemented(0x20bc7b0);
}

// XP2 pending 0x20bc7c0
bool PlayerCapitalCityAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc7c0: push   r15
    0x20bc7c2: push   r14
    0x20bc7c4: push   rbx
    0x20bc7c5: sub    rsp,0x10
    0x20bc7c9: mov    r14,rsi
    0x20bc7cc: cmp    BYTE PTR [r14+0xcc],0x0
    0x20bc7d4: je     20bc7e2
    0x20bc7d6: xor    eax,eax
    0x20bc7d8: add    rsp,0x10
    0x20bc7dc: pop    rbx
    0x20bc7dd: pop    r14
    0x20bc7df: pop    r15
    0x20bc7e1: ret
    0x20bc7e2: mov    rdi,QWORD PTR [r14+0x80]
    0x20bc7e9: test   rdi,rdi
    0x20bc7ec: je     20bc7d6
    0x20bc7ee: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc7f3: mov    rdi,rax
    0x20bc7f6: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x20bc7fb: mov    QWORD PTR [rsp+0x8],rax
    0x20bc800: mov    rdi,QWORD PTR [r14+0x80]
    0x20bc807: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc80c: mov    rdi,rax
    0x20bc80f: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20bc814: mov    QWORD PTR [rsp],rax
    0x20bc818: lea    rdi,[rsp+0x8]
    0x20bc81d: mov    rsi,rsp
    0x20bc820: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20bc825: test   al,al
    0x20bc827: je     20bc7d6
    0x20bc829: lea    rbx,[rsp+0x8]
    0x20bc82e: mov    r15,rsp
    0x20bc831: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bc840: mov    rdi,rbx
    0x20bc843: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x20bc848: mov    rdi,rax
    0x20bc84b: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x20bc850: test   al,al
    0x20bc852: jne    20bc888
    0x20bc854: mov    rdi,rbx
    0x20bc857: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20bc85c: mov    rdi,QWORD PTR [r14+0x80]
    0x20bc863: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc868: mov    rdi,rax
    0x20bc86b: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20bc870: mov    QWORD PTR [rsp],rax
    0x20bc874: mov    rdi,rbx
    0x20bc877: mov    rsi,r15
    0x20bc87a: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20bc87f: test   al,al
    0x20bc881: jne    20bc840
    0x20bc883: jmp    20bc7d6
    0x20bc888: lea    rdi,[rsp+0x8]
    0x20bc88d: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20bc892: mov    QWORD PTR [r14+0x70],rax
    0x20bc896: mov    BYTE PTR [r14+0xcc],0x1
    0x20bc89e: mov    al,0x1
    0x20bc8a0: jmp    20bc7d8
    */
    xp2::unimplemented(0x20bc7c0);
}

// XP2 pending 0x20bc8b0
void PlayerCapitalCityAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc8b0: mov    QWORD PTR [rsi+0x70],0x0
    0x20bc8b8: ret
    */
    xp2::unimplemented(0x20bc8b0);
}

} // namespace xp2::GameCore::AI
