#include "xp2/GameCore/AI/AllDistrictsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bba10
void AllDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bba10: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bba18: je     20bba25
    0x20bba1a: mov    QWORD PTR [rsi+0xd0],0x0
    0x20bba25: ret
    */
    xp2::unimplemented(0x20bba10);
}

// XP2 pending 0x20bba30
bool AllDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bba30: push   r15
    0x20bba32: push   r14
    0x20bba34: push   r13
    0x20bba36: push   r12
    0x20bba38: push   rbx
    0x20bba39: sub    rsp,0x20
    0x20bba3d: mov    r13,rsi
    0x20bba40: mov    rdi,QWORD PTR [r13+0x80]
    0x20bba47: test   rdi,rdi
    0x20bba4a: je     20bbb6c
    0x20bba50: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bba55: mov    rdi,rax
    0x20bba58: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bba5d: mov    r14,rax
    0x20bba60: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bba67: mov    rdi,r14
    0x20bba6a: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bba6f: mov    rdi,rax
    0x20bba72: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bba77: cmp    ebx,eax
    0x20bba79: jge    20bbb6c
    0x20bba7f: lea    r15,[rsp+0x8]
    0x20bba84: mov    rdi,r14
    0x20bba87: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bba8c: movsxd rsi,DWORD PTR [r13+0xd0]
    0x20bba93: mov    rdi,rax
    0x20bba96: call   1f725a0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20bba9b: mov    rdi,r15
    0x20bba9e: mov    rsi,rax
    0x20bbaa1: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20bbaa6: mov    rdi,r15
    0x20bbaa9: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20bbaae: test   rax,rax
    0x20bbab1: je     20bbb38
    0x20bbab7: mov    rdi,rax
    0x20bbaba: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bbabf: mov    r12,rax
    0x20bbac2: mov    rdi,r12
    0x20bbac5: call   1e69580 <GameCore::City::Districts::GetList() const@plt>
    0x20bbaca: mov    rdi,r15
    0x20bbacd: mov    rsi,rax
    0x20bbad0: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20bbad5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bbae0: mov    ebx,DWORD PTR [r13+0xd4]
    0x20bbae7: mov    rdi,r15
    0x20bbaea: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bbaef: cmp    ebx,eax
    0x20bbaf1: jae    20bbb30
    0x20bbaf3: movsxd rsi,DWORD PTR [r13+0xd4]
    0x20bbafa: lea    eax,[rsi+0x1]
    0x20bbafd: mov    DWORD PTR [r13+0xd4],eax
    0x20bbb04: mov    rdi,r15
    0x20bbb07: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20bbb0c: mov    esi,DWORD PTR [rax]
    0x20bbb0e: mov    rdi,r12
    0x20bbb11: call   1f03be0 <GameCore::City::Districts::GetDistrictByID(unsigned int) const@plt>
    0x20bbb16: mov    rbx,rax
    0x20bbb19: mov    rdi,rbx
    0x20bbb1c: call   1e78370 <GameCore::District::Instance::IsMarkedForDelete() const@plt>
    0x20bbb21: test   al,al
    0x20bbb23: jne    20bbae0
    0x20bbb25: jmp    20bbb7c
    0x20bbb27: nop    WORD PTR [rax+rax*1+0x0]
    0x20bbb30: mov    rdi,r15
    0x20bbb33: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bbb38: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bbb3f: add    ebx,0x1
    0x20bbb42: mov    DWORD PTR [r13+0xd0],ebx
    0x20bbb49: mov    DWORD PTR [r13+0xd4],0x0
    0x20bbb54: mov    rdi,r14
    0x20bbb57: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bbb5c: mov    rdi,rax
    0x20bbb5f: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bbb64: cmp    ebx,eax
    0x20bbb66: jl     20bba84
    0x20bbb6c: xor    eax,eax
    0x20bbb6e: add    rsp,0x20
    0x20bbb72: pop    rbx
    0x20bbb73: pop    r12
    0x20bbb75: pop    r13
    0x20bbb77: pop    r14
    0x20bbb79: pop    r15
    0x20bbb7b: ret
    0x20bbb7c: mov    QWORD PTR [r13+0x78],rbx
    0x20bbb80: lea    rdi,[rsp+0x8]
    0x20bbb85: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bbb8a: mov    al,0x1
    0x20bbb8c: jmp    20bbb6e
    0x20bbb8e: mov    rbx,rax
    0x20bbb91: lea    rdi,[rsp+0x8]
    0x20bbb96: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bbb9b: mov    rdi,rbx
    0x20bbb9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20bba30);
}

// XP2 pending 0x20bbbb0
void AllDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbbb0: mov    QWORD PTR [rsi+0x78],0x0
    0x20bbbb8: ret
    */
    xp2::unimplemented(0x20bbbb0);
}

} // namespace xp2::GameCore::AI
