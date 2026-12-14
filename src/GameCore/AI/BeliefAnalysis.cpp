#include "GameCore/AI/BeliefAnalysis.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include <utility>

namespace GameCore::AI {

// Linux XP2 RVA 0x2171790
void BeliefAnalysis::Initialize(GameCore::BeliefTypes belief, const GameCore::Player::Instance * player) {
    m_belief = belief;
    m_player = player;
    const auto* row = Definitions::GetBeliefDefinitions().At(static_cast<unsigned>(belief));
    if (!row) return;
    if (const auto* type = row->GetBeliefClassTypeReference())
        m_beliefClass = static_cast<BeliefClassTypes>(type->GetCollectionIndex());
    if (m_modAnalyzers.empty()) {
        TreeModifierLists lists;
        Simulation::AICities::AppendTreeModifiers(lists, GameEffects::DatabaseUtility::GetBeliefModifiersSql(),
                                                 row->GetBeliefType());
        m_modAnalyzers = std::move(lists.back());
    }
}

// XP2 pending 0x2171f70
AutoVariableString BeliefAnalysis::toString() const {
    /* XP2 assembly
    0x2171f70: push   rbp
    0x2171f71: push   r15
    0x2171f73: push   r14
    0x2171f75: push   r12
    0x2171f77: push   rbx
    0x2171f78: mov    rbx,rsi
    0x2171f7b: mov    r14,rdi
    0x2171f7e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2171f83: mov    esi,0x40
    0x2171f88: mov    rdi,r14
    0x2171f8b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2171f90: mov    r15d,DWORD PTR [rbx+0x8]
    0x2171f94: mov    r12,QWORD PTR [rbx]
    0x2171f97: movzx  ebp,BYTE PTR [rbx+0x10]
    0x2171f9b: add    rbx,0x14
    0x2171f9f: mov    rdi,rbx
    0x2171fa2: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2171fa7: cvtss2sd xmm0,xmm0
    0x2171fab: lea    rsi,[rip+0xcbb412]        # 2e2d3c4 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x74>
    0x2171fb2: mov    al,0x1
    0x2171fb4: mov    rdi,r14
    0x2171fb7: mov    edx,r15d
    0x2171fba: mov    rcx,r12
    0x2171fbd: mov    r8d,ebp
    0x2171fc0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2171fc5: mov    rax,r14
    0x2171fc8: pop    rbx
    0x2171fc9: pop    r12
    0x2171fcb: pop    r14
    0x2171fcd: pop    r15
    0x2171fcf: pop    rbp
    0x2171fd0: ret
    0x2171fd1: mov    rbx,rax
    0x2171fd4: mov    rdi,r14
    0x2171fd7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2171fdc: mov    rdi,rbx
    0x2171fdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2171f70);
}

// Linux XP2 RVA 0x2172130
BeliefAnalysis::BeliefAnalysis() noexcept
    : m_player(nullptr), m_belief{-1}, m_beliefClass{-1}, m_isTaken(false), m_expectedBonusValue{-1} {}

// Linux XP2 RVA 0x2172170
BeliefAnalysis::BeliefAnalysis(BeliefAnalysis&& rhs) noexcept : BeliefAnalysis() {
    std::swap(m_player, rhs.m_player);
    std::swap(m_belief, rhs.m_belief);
    std::swap(m_beliefClass, rhs.m_beliefClass);
    std::swap(m_isTaken, rhs.m_isTaken);
    std::swap(m_expectedBonusValue, rhs.m_expectedBonusValue);
    std::swap(m_modAnalyzers, rhs.m_modAnalyzers);
}

// XP2 pending 0x2172270
void BeliefAnalysis::Execute(const uint32_t threadId) {
    /* XP2 assembly
    0x2172270: push   rbp
    0x2172271: push   r15
    0x2172273: push   r14
    0x2172275: push   r12
    0x2172277: push   rbx
    0x2172278: sub    rsp,0x20
    0x217227c: mov    r15,rdi
    0x217227f: cmp    QWORD PTR [r15],0x0
    0x2172283: je     21722cf
    0x2172285: cmp    DWORD PTR [r15+0x8],0xffffffff
    0x217228a: je     21722cf
    0x217228c: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2172291: mov    rbx,rax
    0x2172294: mov    BYTE PTR [r15+0x10],0x0
    0x2172299: mov    esi,DWORD PTR [r15+0x8]
    0x217229d: mov    rdi,rbx
    0x21722a0: call   1fb91f0 <GameCore::Game::Religion::IsInSomePantheon(GameCore::BeliefTypes) const@plt>
    0x21722a5: test   al,al
    0x21722a7: jne    21722b9
    0x21722a9: mov    esi,DWORD PTR [r15+0x8]
    0x21722ad: mov    rdi,rbx
    0x21722b0: call   1fb92d0 <GameCore::Game::Religion::IsInSomeReligion(GameCore::BeliefTypes) const@plt>
    0x21722b5: test   al,al
    0x21722b7: je     21722dc
    0x21722b9: mov    BYTE PTR [r15+0x10],0x1
    0x21722be: add    r15,0x14
    0x21722c2: mov    esi,0xffffffff
    0x21722c7: mov    rdi,r15
    0x21722ca: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21722cf: add    rsp,0x20
    0x21722d3: pop    rbx
    0x21722d4: pop    r12
    0x21722d6: pop    r14
    0x21722d8: pop    r15
    0x21722da: pop    rbp
    0x21722db: ret
    0x21722dc: mov    rdi,QWORD PTR [r15]
    0x21722df: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21722e4: mov    rdi,rbx
    0x21722e7: mov    esi,eax
    0x21722e9: call   1f7d6e0 <GameCore::Game::Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes) const@plt>
    0x21722ee: mov    r14,rax
    0x21722f1: test   r14,r14
    0x21722f4: je     2172357
    0x21722f6: add    r14,0x20
    0x21722fa: mov    rdi,r14
    0x21722fd: call   1fa3350 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::begin() const@plt>
    0x2172302: mov    rbx,rax
    0x2172305: mov    rdi,r14
    0x2172308: call   1eafc00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::end() const@plt>
    0x217230d: mov    r14,rax
    0x2172310: cmp    rbx,r14
    0x2172313: je     2172357
    0x2172315: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2172320: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2172325: mov    esi,DWORD PTR [rbx]
    0x2172327: mov    rdi,rax
    0x217232a: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x217232f: test   rax,rax
    0x2172332: je     217234e
    0x2172334: mov    rdi,rax
    0x2172337: call   1f16030 <GameCore::Definition::Belief::GetBeliefClassTypeReference() const@plt>
    0x217233c: mov    rdi,rax
    0x217233f: call   1e347d0 <GameCore::Definition::BeliefClass::GetCollectionIndex() const@plt>
    0x2172344: cmp    eax,DWORD PTR [r15+0xc]
    0x2172348: je     21722b9
    0x217234e: add    rbx,0x4
    0x2172352: cmp    r14,rbx
    0x2172355: jne    2172320
    0x2172357: lea    r14,[r15+0x14]
    0x217235b: xor    esi,esi
    0x217235d: mov    rdi,r14
    0x2172360: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2172365: mov    rdi,QWORD PTR [r15]
    0x2172368: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x217236d: lea    rbx,[rsp+0x18]
    0x2172372: mov    rdi,rbx
    0x2172375: mov    rsi,rax
    0x2172378: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x217237d: mov    ebp,DWORD PTR [r15+0x8]
    0x2172381: lea    r12,[rsp+0x8]
    0x2172386: mov    rdi,r12
    0x2172389: mov    rsi,rbx
    0x217238c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2172391: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2172396: mov    rdi,rax
    0x2172399: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x217239e: mov    esi,0x2
    0x21723a3: mov    rdi,rax
    0x21723a6: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x21723ab: mov    r9,QWORD PTR [r15]
    0x21723ae: add    r15,0x18
    0x21723b2: mov    QWORD PTR [rsp],r15
    0x21723b6: lea    rbx,[rsp+0x10]
    0x21723bb: xor    ecx,ecx
    0x21723bd: mov    esi,ebp
    0x21723bf: mov    rdi,rbx
    0x21723c2: mov    rdx,r12
    0x21723c5: mov    r8d,eax
    0x21723c8: call   1e1e800 <GameCore::AI::ValueManager::Value(GameCore::BeliefTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x21723cd: mov    rdi,r14
    0x21723d0: mov    rsi,rbx
    0x21723d3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21723d8: jmp    21722cf
    */
    xp2::unimplemented(0x2172270);
}

// Linux XP2 RVA 0x2179550
BeliefAnalysis::~BeliefAnalysis() = default;

// Linux XP2 RVA 0x2179f00
GameCore::BeliefTypes BeliefAnalysis::GetBelief() const { return m_belief; }

// Linux XP2 RVA 0x2179f10
bool BeliefAnalysis::IsTaken() const { return m_isTaken; }

// Linux XP2 RVA 0x2179f20
GameCore::FixedPoint BeliefAnalysis::GetBonus() const {
    return m_expectedBonusValue;
}

// Linux XP2 RVA 0x217a5b0
GameCore::BeliefClassTypes BeliefAnalysis::GetBeliefClass() const {
    return m_beliefClass;
}

// XP2 pending 0x217a9e0
GameCore::AI::BeliefAnalysis & BeliefAnalysis::operator=(const GameCore::AI::BeliefAnalysis & rhs) {
    /* XP2 assembly
    0x217a9e0: push   r14
    0x217a9e2: push   rbx
    0x217a9e3: push   rax
    0x217a9e4: mov    rbx,rsi
    0x217a9e7: mov    r14,rdi
    0x217a9ea: mov    al,BYTE PTR [rbx+0x10]
    0x217a9ed: mov    BYTE PTR [r14+0x10],al
    0x217a9f1: movups xmm0,XMMWORD PTR [rbx]
    0x217a9f4: movups XMMWORD PTR [r14],xmm0
    0x217a9f8: lea    rdi,[r14+0x14]
    0x217a9fc: lea    rsi,[rbx+0x14]
    0x217aa00: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x217aa05: lea    rdi,[r14+0x18]
    0x217aa09: add    rbx,0x18
    0x217aa0d: mov    rsi,rbx
    0x217aa10: call   1eab8b0 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x217aa15: mov    rax,r14
    0x217aa18: add    rsp,0x8
    0x217aa1c: pop    rbx
    0x217aa1d: pop    r14
    0x217aa1f: ret
    */
    xp2::unimplemented(0x217a9e0);
}

} // namespace GameCore::AI
