#include "xp2/GameCore/AI/PlayerCapitalDistrictsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bc8c0
void PlayerCapitalDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc8c0: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bc8ca: ret
    */
    xp2::unimplemented(0x20bc8c0);
}

// XP2 pending 0x20bc8d0
bool PlayerCapitalDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc8d0: push   r15
    0x20bc8d2: push   r14
    0x20bc8d4: push   r13
    0x20bc8d6: push   r12
    0x20bc8d8: push   rbx
    0x20bc8d9: sub    rsp,0x20
    0x20bc8dd: mov    r13,rsi
    0x20bc8e0: mov    rdi,QWORD PTR [r13+0x80]
    0x20bc8e7: test   rdi,rdi
    0x20bc8ea: je     20bca0c
    0x20bc8f0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc8f5: mov    rdi,rax
    0x20bc8f8: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x20bc8fd: mov    QWORD PTR [rsp],rax
    0x20bc901: mov    rdi,QWORD PTR [r13+0x80]
    0x20bc908: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc90d: mov    rdi,rax
    0x20bc910: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20bc915: mov    QWORD PTR [rsp+0x8],rax
    0x20bc91a: mov    rdi,rsp
    0x20bc91d: lea    rsi,[rsp+0x8]
    0x20bc922: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20bc927: test   al,al
    0x20bc929: je     20bca0c
    0x20bc92f: mov    r14,rsp
    0x20bc932: lea    r15,[rsp+0x8]
    0x20bc937: nop    WORD PTR [rax+rax*1+0x0]
    0x20bc940: mov    rdi,r14
    0x20bc943: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x20bc948: mov    rdi,rax
    0x20bc94b: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x20bc950: test   al,al
    0x20bc952: je     20bc9d8
    0x20bc958: mov    rdi,r14
    0x20bc95b: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x20bc960: mov    rdi,rax
    0x20bc963: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bc968: mov    r12,rax
    0x20bc96b: mov    rdi,r12
    0x20bc96e: call   1e69580 <GameCore::City::Districts::GetList() const@plt>
    0x20bc973: mov    rdi,r15
    0x20bc976: mov    rsi,rax
    0x20bc979: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20bc97e: xchg   ax,ax
    0x20bc980: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bc987: mov    rdi,r15
    0x20bc98a: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bc98f: cmp    ebx,eax
    0x20bc991: jae    20bc9d0
    0x20bc993: movsxd rsi,DWORD PTR [r13+0xd0]
    0x20bc99a: lea    eax,[rsi+0x1]
    0x20bc99d: mov    DWORD PTR [r13+0xd0],eax
    0x20bc9a4: mov    rdi,r15
    0x20bc9a7: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20bc9ac: mov    esi,DWORD PTR [rax]
    0x20bc9ae: mov    rdi,r12
    0x20bc9b1: call   1f03be0 <GameCore::City::Districts::GetDistrictByID(unsigned int) const@plt>
    0x20bc9b6: mov    rbx,rax
    0x20bc9b9: mov    rdi,rbx
    0x20bc9bc: call   1e78370 <GameCore::District::Instance::IsMarkedForDelete() const@plt>
    0x20bc9c1: test   al,al
    0x20bc9c3: jne    20bc980
    0x20bc9c5: jmp    20bca1c
    0x20bc9c7: nop    WORD PTR [rax+rax*1+0x0]
    0x20bc9d0: mov    rdi,r15
    0x20bc9d3: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bc9d8: mov    rdi,r14
    0x20bc9db: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20bc9e0: mov    rdi,QWORD PTR [r13+0x80]
    0x20bc9e7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bc9ec: mov    rdi,rax
    0x20bc9ef: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20bc9f4: mov    QWORD PTR [rsp+0x8],rax
    0x20bc9f9: mov    rdi,r14
    0x20bc9fc: mov    rsi,r15
    0x20bc9ff: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20bca04: test   al,al
    0x20bca06: jne    20bc940
    0x20bca0c: xor    eax,eax
    0x20bca0e: add    rsp,0x20
    0x20bca12: pop    rbx
    0x20bca13: pop    r12
    0x20bca15: pop    r13
    0x20bca17: pop    r14
    0x20bca19: pop    r15
    0x20bca1b: ret
    0x20bca1c: mov    QWORD PTR [r13+0x78],rbx
    0x20bca20: lea    rdi,[rsp+0x8]
    0x20bca25: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bca2a: mov    al,0x1
    0x20bca2c: jmp    20bca0e
    0x20bca2e: mov    rbx,rax
    0x20bca31: lea    rdi,[rsp+0x8]
    0x20bca36: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bca3b: mov    rdi,rbx
    0x20bca3e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20bc8d0);
}

// XP2 pending 0x20bca50
void PlayerCapitalDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bca50: mov    QWORD PTR [rsi+0x78],0x0
    0x20bca58: ret
    */
    xp2::unimplemented(0x20bca50);
}

} // namespace xp2::GameCore::AI
