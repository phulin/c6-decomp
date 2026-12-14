#include "xp2/GameCore/AI/AllCapitalDistrictsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bb750
void AllCapitalDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb750: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bb758: je     20bb765
    0x20bb75a: mov    QWORD PTR [rsi+0xd0],0x0
    0x20bb765: ret
    */
    xp2::unimplemented(0x20bb750);
}

// XP2 pending 0x20bb770
bool AllCapitalDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb770: push   r15
    0x20bb772: push   r14
    0x20bb774: push   r13
    0x20bb776: push   r12
    0x20bb778: push   rbx
    0x20bb779: sub    rsp,0x20
    0x20bb77d: mov    r13,rsi
    0x20bb780: mov    rdi,QWORD PTR [r13+0x80]
    0x20bb787: test   rdi,rdi
    0x20bb78a: je     20bb8bc
    0x20bb790: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bb795: mov    rdi,rax
    0x20bb798: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bb79d: mov    r14,rax
    0x20bb7a0: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bb7a7: mov    rdi,r14
    0x20bb7aa: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb7af: mov    rdi,rax
    0x20bb7b2: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb7b7: cmp    ebx,eax
    0x20bb7b9: jge    20bb8bc
    0x20bb7bf: lea    r15,[rsp+0x8]
    0x20bb7c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bb7d0: mov    rdi,r14
    0x20bb7d3: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb7d8: movsxd rsi,DWORD PTR [r13+0xd0]
    0x20bb7df: mov    rdi,rax
    0x20bb7e2: call   1f725a0 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20bb7e7: mov    rdi,r15
    0x20bb7ea: mov    rsi,rax
    0x20bb7ed: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20bb7f2: mov    rdi,r15
    0x20bb7f5: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20bb7fa: mov    rbx,rax
    0x20bb7fd: test   rbx,rbx
    0x20bb800: je     20bb888
    0x20bb806: mov    rdi,rbx
    0x20bb809: call   1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x20bb80e: test   al,al
    0x20bb810: je     20bb888
    0x20bb812: mov    rdi,rbx
    0x20bb815: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bb81a: mov    r12,rax
    0x20bb81d: mov    rdi,r12
    0x20bb820: call   1e69580 <GameCore::City::Districts::GetList() const@plt>
    0x20bb825: mov    rdi,r15
    0x20bb828: mov    rsi,rax
    0x20bb82b: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20bb830: mov    ebx,DWORD PTR [r13+0xd4]
    0x20bb837: mov    rdi,r15
    0x20bb83a: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb83f: cmp    ebx,eax
    0x20bb841: jae    20bb880
    0x20bb843: movsxd rsi,DWORD PTR [r13+0xd4]
    0x20bb84a: lea    eax,[rsi+0x1]
    0x20bb84d: mov    DWORD PTR [r13+0xd4],eax
    0x20bb854: mov    rdi,r15
    0x20bb857: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20bb85c: mov    esi,DWORD PTR [rax]
    0x20bb85e: mov    rdi,r12
    0x20bb861: call   1f03be0 <GameCore::City::Districts::GetDistrictByID(unsigned int) const@plt>
    0x20bb866: mov    rbx,rax
    0x20bb869: mov    rdi,rbx
    0x20bb86c: call   1e78370 <GameCore::District::Instance::IsMarkedForDelete() const@plt>
    0x20bb871: test   al,al
    0x20bb873: jne    20bb830
    0x20bb875: jmp    20bb8cc
    0x20bb877: nop    WORD PTR [rax+rax*1+0x0]
    0x20bb880: mov    rdi,r15
    0x20bb883: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bb888: mov    ebx,DWORD PTR [r13+0xd0]
    0x20bb88f: add    ebx,0x1
    0x20bb892: mov    DWORD PTR [r13+0xd0],ebx
    0x20bb899: mov    DWORD PTR [r13+0xd4],0x0
    0x20bb8a4: mov    rdi,r14
    0x20bb8a7: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bb8ac: mov    rdi,rax
    0x20bb8af: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bb8b4: cmp    ebx,eax
    0x20bb8b6: jl     20bb7d0
    0x20bb8bc: xor    eax,eax
    0x20bb8be: add    rsp,0x20
    0x20bb8c2: pop    rbx
    0x20bb8c3: pop    r12
    0x20bb8c5: pop    r13
    0x20bb8c7: pop    r14
    0x20bb8c9: pop    r15
    0x20bb8cb: ret
    0x20bb8cc: mov    QWORD PTR [r13+0x78],rbx
    0x20bb8d0: lea    rdi,[rsp+0x8]
    0x20bb8d5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bb8da: mov    al,0x1
    0x20bb8dc: jmp    20bb8be
    0x20bb8de: mov    rbx,rax
    0x20bb8e1: lea    rdi,[rsp+0x8]
    0x20bb8e6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20bb8eb: mov    rdi,rbx
    0x20bb8ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20bb770);
}

// XP2 pending 0x20bb900
void AllCapitalDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bb900: mov    QWORD PTR [rsi+0x78],0x0
    0x20bb908: ret
    */
    xp2::unimplemented(0x20bb900);
}

} // namespace xp2::GameCore::AI
