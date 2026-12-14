#include "GameCore/AI/CivicAnalyzer.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x202b490
CivicAnalyzer::CivicAnalyzer() : m_analyzers(nullptr), m_isUpdated(false) {}

// XP2 pending 0x202b4c0
void CivicAnalyzer::Initialize(std::vector<GameCore::AI::CivicAnalysis> & analyzers) {
    /* XP2 assembly
    0x202b4c0: mov    QWORD PTR [rdi+0x28],rsi
    0x202b4c4: ret
    */
    xp2::unimplemented(0x202b4c0);
}

// XP2 pending 0x202b4d0
void CivicAnalyzer::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x202b4d0: push   r15
    0x202b4d2: push   r14
    0x202b4d4: push   rbx
    0x202b4d5: mov    r14,rdi
    0x202b4d8: mov    r15,QWORD PTR [r14+0x28]
    0x202b4dc: test   r15,r15
    0x202b4df: je     202b511
    0x202b4e1: mov    rdi,r15
    0x202b4e4: call   1f17b40 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202b4e9: mov    rbx,rax
    0x202b4ec: mov    rdi,r15
    0x202b4ef: call   1f9b8c0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202b4f4: mov    r15,rax
    0x202b4f7: cmp    rbx,r15
    0x202b4fa: je     202b511
    0x202b4fc: nop    DWORD PTR [rax+0x0]
    0x202b500: mov    rdi,rbx
    0x202b503: call   1e938f0 <GameCore::AI::CivicAnalysis::Execute(unsigned int)@plt>
    0x202b508: add    rbx,0x50
    0x202b50c: cmp    r15,rbx
    0x202b50f: jne    202b500
    0x202b511: mov    BYTE PTR [r14+0x30],0x1
    0x202b516: pop    rbx
    0x202b517: pop    r14
    0x202b519: pop    r15
    0x202b51b: ret
    */
    xp2::unimplemented(0x202b4d0);
}

// XP2 pending 0x2036270
void CivicAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x2036270: mov    BYTE PTR [rdi+0x30],0x0
    0x2036274: ret
    */
    xp2::unimplemented(0x2036270);
}

// Linux XP2 RVA 0x203bc20
CivicAnalyzer::~CivicAnalyzer() = default;

// XP2 pending 0x203bd60
bool CivicAnalyzer::IsUpdated() const {
    /* XP2 assembly
    0x203bd60: mov    al,BYTE PTR [rdi+0x30]
    0x203bd63: ret
    */
    xp2::unimplemented(0x203bd60);
}

} // namespace GameCore::AI
