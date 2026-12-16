#include "GameCore/AI/RockBandAnalysis.hpp"

namespace GameCore::AI {

// XP2 pending 0x202a750
AutoVariableString RockBandAnalysis::toString() const {
    /* XP2 assembly
    0x202a750: push   rbp
    0x202a751: push   r15
    0x202a753: push   r14
    0x202a755: push   r12
    0x202a757: push   rbx
    0x202a758: sub    rsp,0x10
    0x202a75c: mov    rbx,rsi
    0x202a75f: mov    r14,rdi
    0x202a762: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a767: mov    esi,0x80
    0x202a76c: mov    rdi,r14
    0x202a76f: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a774: mov    r15d,DWORD PTR [rbx]
    0x202a777: mov    r12d,DWORD PTR [rbx+0x14]
    0x202a77b: mov    ebp,DWORD PTR [rbx+0x18]
    0x202a77e: lea    rdi,[rbx+0x4]
    0x202a782: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a787: cvtss2sd xmm0,xmm0
    0x202a78b: mov    r9d,DWORD PTR [rbx+0x8]
    0x202a78f: mov    eax,DWORD PTR [rbx+0xc]
    0x202a792: mov    DWORD PTR [rsp],eax
    0x202a795: lea    rsi,[rip+0xdd71e1]        # 2e0197d <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x14d>
    0x202a79c: mov    al,0x1
    0x202a79e: mov    rdi,r14
    0x202a7a1: mov    edx,r15d
    0x202a7a4: mov    ecx,r12d
    0x202a7a7: mov    r8d,ebp
    0x202a7aa: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a7af: mov    rax,r14
    0x202a7b2: add    rsp,0x10
    0x202a7b6: pop    rbx
    0x202a7b7: pop    r12
    0x202a7b9: pop    r14
    0x202a7bb: pop    r15
    0x202a7bd: pop    rbp
    0x202a7be: ret
    0x202a7bf: mov    rbx,rax
    0x202a7c2: mov    rdi,r14
    0x202a7c5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a7ca: mov    rdi,rbx
    0x202a7cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202a750);
}

// Linux XP2 RVA 0x202b410
RockBandAnalysis::RockBandAnalysis()
    : m_player{-1}, m_baseValue{}, m_district{-1}, m_improvement{-1}, m_nationalPark(false),
      m_location(PlotCoord::Default()), m_bestUnit(UINT32_MAX) {}

// XP2 pending 0x202b440
void RockBandAnalysis::Initialize(GameCore::PlayerTypes player, const GameCore::PlotCoord & plot, GameCore::FixedPoint baseValue, GameCore::DistrictTypes district, GameCore::ImprovementTypes improvement, bool isPark) {
    /* XP2 assembly
    0x202b440: push   rbp
    0x202b441: push   r15
    0x202b443: push   r14
    0x202b445: push   rbx
    0x202b446: push   rax
    0x202b447: mov    r14d,r9d
    0x202b44a: mov    ebp,r8d
    0x202b44d: mov    rbx,rdi
    0x202b450: mov    r15b,BYTE PTR [rsp+0x30]
    0x202b455: mov    DWORD PTR [rbx],esi
    0x202b457: mov    rax,QWORD PTR [rdx]
    0x202b45a: mov    QWORD PTR [rbx+0x14],rax
    0x202b45e: lea    rdi,[rbx+0x4]
    0x202b462: mov    rsi,rcx
    0x202b465: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b46a: mov    DWORD PTR [rbx+0x8],ebp
    0x202b46d: mov    DWORD PTR [rbx+0xc],r14d
    0x202b471: mov    BYTE PTR [rbx+0x10],r15b
    0x202b475: mov    DWORD PTR [rbx+0x1c],0xffffffff
    0x202b47c: add    rsp,0x8
    0x202b480: pop    rbx
    0x202b481: pop    r14
    0x202b483: pop    r15
    0x202b485: pop    rbp
    0x202b486: ret
    */
    xp2::unimplemented(0x202b440);
}

// Linux XP2 RVA 0x203dc10
RockBandAnalysis::RockBandAnalysis(const GameCore::AI::RockBandAnalysis &) = default;

// Linux XP2 RVA 0x203dce0
RockBandAnalysis::RockBandAnalysis(GameCore::AI::RockBandAnalysis &&) = default;

// Linux XP2 RVA 0x203ef70
GameCore::PlotCoord RockBandAnalysis::Location() const { return m_location; }

// XP2 pending 0x203ef90
GameCore::FixedPoint RockBandAnalysis::BaseValue() const {
    /* XP2 assembly
    0x203ef90: push   rbx
    0x203ef91: mov    rbx,rdi
    0x203ef94: add    rsi,0x4
    0x203ef98: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x203ef9d: mov    rax,rbx
    0x203efa0: pop    rbx
    0x203efa1: ret
    */
    xp2::unimplemented(0x203ef90);
}

// XP2 pending 0x203efb0
GameCore::DistrictTypes RockBandAnalysis::District() const {
    /* XP2 assembly
    0x203efb0: mov    eax,DWORD PTR [rdi+0x8]
    0x203efb3: ret
    */
    xp2::unimplemented(0x203efb0);
}

// XP2 pending 0x203eff0
GameCore::ImprovementTypes RockBandAnalysis::Improvement() const {
    /* XP2 assembly
    0x203eff0: mov    eax,DWORD PTR [rdi+0xc]
    0x203eff3: ret
    */
    xp2::unimplemented(0x203eff0);
}

// XP2 pending 0x203f020
bool RockBandAnalysis::IsNationalPark() const {
    /* XP2 assembly
    0x203f020: mov    al,BYTE PTR [rdi+0x10]
    0x203f023: ret
    */
    xp2::unimplemented(0x203f020);
}

// XP2 pending 0x203f050
GameCore::PlayerTypes RockBandAnalysis::Opponent() const {
    /* XP2 assembly
    0x203f050: mov    eax,DWORD PTR [rdi]
    0x203f052: ret
    */
    xp2::unimplemented(0x203f050);
}

// XP2 pending 0x203f0a0
GameCore::IDType & RockBandAnalysis::BestUnit() {
    /* XP2 assembly
    0x203f0a0: lea    rax,[rdi+0x1c]
    0x203f0a4: ret
    */
    xp2::unimplemented(0x203f0a0);
}

// XP2 pending 0x213d040
const GameCore::IDType & RockBandAnalysis::BestUnit() const {
    /* XP2 assembly
    0x213d040: lea    rax,[rdi+0x1c]
    0x213d044: ret
    */
    xp2::unimplemented(0x213d040);
}

} // namespace GameCore::AI
