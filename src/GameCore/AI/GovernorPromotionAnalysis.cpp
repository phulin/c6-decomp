#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Player/Governors.hpp"

namespace GameCore::AI {

// XP2 pending 0x2116210
AutoVariableString GovernorPromotionAnalysis::toString() const {
    /* XP2 assembly
    0x2116210: push   rbp
    0x2116211: push   r14
    0x2116213: push   rbx
    0x2116214: mov    rbx,rsi
    0x2116217: mov    r14,rdi
    0x211621a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x211621f: mov    esi,0x40
    0x2116224: mov    rdi,r14
    0x2116227: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x211622c: mov    ebp,DWORD PTR [rbx+0x8]
    0x211622f: add    rbx,0x30
    0x2116233: mov    rdi,rbx
    0x2116236: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x211623b: mov    ecx,eax
    0x211623d: lea    rsi,[rip+0xd11639]        # 2e2787d <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x6d>
    0x2116244: xor    eax,eax
    0x2116246: mov    rdi,r14
    0x2116249: mov    edx,ebp
    0x211624b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2116250: mov    rax,r14
    0x2116253: pop    rbx
    0x2116254: pop    r14
    0x2116256: pop    rbp
    0x2116257: ret
    0x2116258: mov    rbx,rax
    0x211625b: mov    rdi,r14
    0x211625e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2116263: mov    rdi,rbx
    0x2116266: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2116210);
}

// Linux XP2 RVA 0x21168f0
GovernorPromotionAnalysis::GovernorPromotionAnalysis() = default;

// Linux XP2 RVA 0x2116940
void GovernorPromotionAnalysis::Initialize(GameCore::GovernorPromotionTypes promotion, const GameCore::Player::Instance * player) {
    m_player = player;
    m_promotion = promotion;
    m_forGovernors.clear();
    const auto& definitions = Definitions::GetGovernorDefinitions();
    const auto* governors = Governors::Titles(*player);
    if (!governors) return;
    for (const auto& definition : definitions) {
        const auto index = definition->GetCollectionIndex();
        if (governors->CanEverEarnPromotion(int(index), int(promotion)))
            m_forGovernors.push_back(GovernorTypes{int(index)});
    }
}

// XP2 pending 0x21169f0
void GovernorPromotionAnalysis::Evaluate() {
    /* XP2 assembly
    0x21169f0: push   rbp
    0x21169f1: push   r15
    0x21169f3: push   r14
    0x21169f5: push   r13
    0x21169f7: push   r12
    0x21169f9: push   rbx
    0x21169fa: sub    rsp,0x28
    0x21169fe: mov    rbx,rdi
    0x2116a01: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x2116a05: je     2116ab2
    0x2116a0b: mov    rdi,QWORD PTR [rbx]
    0x2116a0e: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2116a13: lea    r14,[rsp+0x20]
    0x2116a18: mov    rdi,r14
    0x2116a1b: mov    rsi,rax
    0x2116a1e: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2116a23: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2116a28: mov    rdi,rax
    0x2116a2b: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2116a30: mov    rdi,rax
    0x2116a33: call   1ef3d30 <GameCore::AI::GlobalAi::GetGovernorPromotionModifierAnalyzers() const@plt>
    0x2116a38: mov    r15,rax
    0x2116a3b: mov    r13d,DWORD PTR [rbx+0x8]
    0x2116a3f: lea    r12,[rsp+0x10]
    0x2116a44: mov    rdi,r12
    0x2116a47: mov    rsi,r14
    0x2116a4a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2116a4f: mov    r14,QWORD PTR [rbx]
    0x2116a52: movsxd rsi,DWORD PTR [rbx+0x8]
    0x2116a56: mov    rdi,r15
    0x2116a59: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2116a5e: mov    QWORD PTR [rsp],rax
    0x2116a62: lea    rbp,[rsp+0x18]
    0x2116a67: xor    ecx,ecx
    0x2116a69: mov    r8d,0x64
    0x2116a6f: mov    esi,r13d
    0x2116a72: mov    rdi,rbp
    0x2116a75: mov    rdx,r12
    0x2116a78: mov    r9,r14
    0x2116a7b: call   1e1e660 <GameCore::AI::ValueManager::Value(GameCore::GovernorPromotionTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2116a80: lea    r14,[rsp+0x8]
    0x2116a85: mov    esi,0xa
    0x2116a8a: mov    rdi,r14
    0x2116a8d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2116a92: mov    rdi,rbp
    0x2116a95: mov    rsi,r14
    0x2116a98: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2116a9d: test   al,al
    0x2116a9f: cmovne rbp,r14
    0x2116aa3: add    rbx,0x30
    0x2116aa7: mov    rdi,rbx
    0x2116aaa: mov    rsi,rbp
    0x2116aad: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2116ab2: add    rsp,0x28
    0x2116ab6: pop    rbx
    0x2116ab7: pop    r12
    0x2116ab9: pop    r13
    0x2116abb: pop    r14
    0x2116abd: pop    r15
    0x2116abf: pop    rbp
    0x2116ac0: ret
    */
    xp2::unimplemented(0x21169f0);
}

// XP2 pending 0x2118030
bool GovernorPromotionAnalysis::HasGovernor(GameCore::GovernorTypes eGovernor) const {
    /* XP2 assembly
    0x2118030: push   rbp
    0x2118031: push   r14
    0x2118033: push   rbx
    0x2118034: mov    ebp,esi
    0x2118036: mov    r14,rdi
    0x2118039: add    r14,0x10
    0x211803d: mov    rdi,r14
    0x2118040: call   1e9a930 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::begin() const@plt>
    0x2118045: mov    rbx,rax
    0x2118048: mov    rdi,r14
    0x211804b: call   1e8f0c0 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::end() const@plt>
    0x2118050: cmp    rbx,rax
    0x2118053: je     211806d
    0x2118055: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2118060: cmp    DWORD PTR [rbx],ebp
    0x2118062: je     2118071
    0x2118064: add    rbx,0x4
    0x2118068: cmp    rax,rbx
    0x211806b: jne    2118060
    0x211806d: xor    eax,eax
    0x211806f: jmp    2118073
    0x2118071: mov    al,0x1
    0x2118073: pop    rbx
    0x2118074: pop    r14
    0x2118076: pop    rbp
    0x2118077: ret
    */
    xp2::unimplemented(0x2118030);
}

// XP2 pending 0x2119370
GameCore::FixedPoint GovernorPromotionAnalysis::Value() const {
    /* XP2 assembly
    0x2119370: push   rbx
    0x2119371: mov    rbx,rdi
    0x2119374: add    rsi,0x30
    0x2119378: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x211937d: mov    rax,rbx
    0x2119380: pop    rbx
    0x2119381: ret
    */
    xp2::unimplemented(0x2119370);
}

// Linux XP2 RVA 0x211a090
GameCore::AI::GovernorPromotionAnalysis & GovernorPromotionAnalysis::operator=(GameCore::AI::GovernorPromotionAnalysis &&) = default;

// Linux XP2 RVA 0x211a0d0
GovernorPromotionAnalysis::~GovernorPromotionAnalysis() = default;

// Linux XP2 RVA 0x211a520
GovernorPromotionAnalysis::GovernorPromotionAnalysis(GameCore::AI::GovernorPromotionAnalysis &&) = default;

// Linux XP2 RVA 0x211a690
GameCore::AI::GovernorPromotionAnalysis & GovernorPromotionAnalysis::operator=(const GameCore::AI::GovernorPromotionAnalysis &) = default;

// Linux XP2 RVA 0x211a6d0
GovernorPromotionAnalysis::GovernorPromotionAnalysis(const GameCore::AI::GovernorPromotionAnalysis &) = default;

} // namespace GameCore::AI
