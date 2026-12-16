#include "GameCore/AI/ResolutionAnalysis.hpp"

#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2028af0
void ResolutionAnalysis::Initialize(GameCore::ResolutionTypes resolution, const GameCore::Player::Instance * player) {
    if (resolution != ResolutionTypes{-1})
        (void)Definitions::GetResolutionDefinitions().At(unsigned(resolution));
    m_resolution = resolution;
    m_player = player;
    m_value = 0;
    m_bestOption = -1;
    m_optionOneValue = 0;
    m_optionTwoValue = 0;
}

// XP2 pending 0x202a6a0
AutoVariableString ResolutionAnalysis::toString() const {
    /* XP2 assembly
    0x202a6a0: push   rbp
    0x202a6a1: push   r14
    0x202a6a3: push   rbx
    0x202a6a4: mov    rbx,rsi
    0x202a6a7: mov    r14,rdi
    0x202a6aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a6af: mov    esi,0x80
    0x202a6b4: mov    rdi,r14
    0x202a6b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a6bc: mov    ebp,DWORD PTR [rbx]
    0x202a6be: add    rbx,0x10
    0x202a6c2: mov    rdi,rbx
    0x202a6c5: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a6ca: cvtss2sd xmm0,xmm0
    0x202a6ce: lea    rsi,[rip+0xdd728d]        # 2e01962 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x132>
    0x202a6d5: mov    al,0x1
    0x202a6d7: mov    rdi,r14
    0x202a6da: mov    edx,ebp
    0x202a6dc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a6e1: mov    rax,r14
    0x202a6e4: pop    rbx
    0x202a6e5: pop    r14
    0x202a6e7: pop    rbp
    0x202a6e8: ret
    0x202a6e9: mov    rbx,rax
    0x202a6ec: mov    rdi,r14
    0x202a6ef: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a6f4: mov    rdi,rbx
    0x202a6f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202a6a0);
}

// Linux XP2 RVA 0x202b270
ResolutionAnalysis::ResolutionAnalysis()
    : m_resolution{-1}, m_player(nullptr), m_value(-1), m_bestOption(-1),
      m_optionOneValue{}, m_optionTwoValue{} {}

// XP2 pending 0x202b2c0
void ResolutionAnalysis::Execute() {
    /* XP2 assembly
    0x202b2c0: push   rbp
    0x202b2c1: push   r15
    0x202b2c3: push   r14
    0x202b2c5: push   r13
    0x202b2c7: push   r12
    0x202b2c9: push   rbx
    0x202b2ca: sub    rsp,0x28
    0x202b2ce: mov    rbx,rdi
    0x202b2d1: mov    rdi,QWORD PTR [rbx+0x8]
    0x202b2d5: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x202b2da: lea    r15,[rsp+0x20]
    0x202b2df: mov    rdi,r15
    0x202b2e2: mov    rsi,rax
    0x202b2e5: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x202b2ea: mov    ebp,DWORD PTR [rbx]
    0x202b2ec: lea    r14,[rsp+0x18]
    0x202b2f1: mov    rdi,r14
    0x202b2f4: mov    rsi,r15
    0x202b2f7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202b2fc: mov    rax,QWORD PTR [rbx+0x8]
    0x202b300: mov    QWORD PTR [rsp],rax
    0x202b304: lea    r12,[rsp+0x8]
    0x202b309: mov    edx,0x1
    0x202b30e: xor    r8d,r8d
    0x202b311: mov    r9d,0x1e
    0x202b317: mov    esi,ebp
    0x202b319: mov    rdi,r12
    0x202b31c: mov    rcx,r14
    0x202b31f: call   1f19020 <GameCore::AI::ValueManager::Value(GameCore::ResolutionTypes, int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&)@plt>
    0x202b324: lea    r14,[rbx+0x18]
    0x202b328: mov    rdi,r14
    0x202b32b: mov    rsi,r12
    0x202b32e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b333: mov    ebp,DWORD PTR [rbx]
    0x202b335: lea    r12,[rsp+0x10]
    0x202b33a: mov    rdi,r12
    0x202b33d: mov    rsi,r15
    0x202b340: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202b345: mov    rax,QWORD PTR [rbx+0x8]
    0x202b349: mov    QWORD PTR [rsp],rax
    0x202b34d: lea    r13,[rsp+0x8]
    0x202b352: mov    edx,0x2
    0x202b357: xor    r8d,r8d
    0x202b35a: mov    r9d,0x1e
    0x202b360: mov    esi,ebp
    0x202b362: mov    rdi,r13
    0x202b365: mov    rcx,r12
    0x202b368: call   1f19020 <GameCore::AI::ValueManager::Value(GameCore::ResolutionTypes, int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&)@plt>
    0x202b36d: lea    r15,[rbx+0x1c]
    0x202b371: mov    rdi,r15
    0x202b374: mov    rsi,r13
    0x202b377: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b37c: mov    rdi,QWORD PTR [rbx+0x8]
    0x202b380: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202b385: mov    esi,DWORD PTR [rbx]
    0x202b387: mov    rdi,rax
    0x202b38a: call   1e93260 <GameCore::AI::CultureAi::IsResolutionFavored(GameCore::ResolutionTypes) const@plt>
    0x202b38f: test   al,al
    0x202b391: je     202b39c
    0x202b393: mov    DWORD PTR [rbx+0x14],0x1
    0x202b39a: jmp    202b3ef
    0x202b39c: mov    rdi,QWORD PTR [rbx+0x8]
    0x202b3a0: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202b3a5: mov    esi,DWORD PTR [rbx]
    0x202b3a7: mov    rdi,rax
    0x202b3aa: call   1ec4640 <GameCore::AI::CultureAi::IsResolutionDisfavored(GameCore::ResolutionTypes) const@plt>
    0x202b3af: test   al,al
    0x202b3b1: je     202b3c6
    0x202b3b3: mov    DWORD PTR [rbx+0x14],0x2
    0x202b3ba: add    rbx,0x10
    0x202b3be: mov    rdi,rbx
    0x202b3c1: mov    rsi,r15
    0x202b3c4: jmp    202b3f9
    0x202b3c6: mov    rdi,r14
    0x202b3c9: mov    rsi,r15
    0x202b3cc: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x202b3d1: movzx  eax,al
    0x202b3d4: mov    ecx,0x2
    0x202b3d9: sub    ecx,eax
    0x202b3db: mov    DWORD PTR [rbx+0x14],ecx
    0x202b3de: mov    rdi,r14
    0x202b3e1: mov    rsi,r15
    0x202b3e4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202b3e9: test   al,al
    0x202b3eb: cmovne r14,r15
    0x202b3ef: add    rbx,0x10
    0x202b3f3: mov    rdi,rbx
    0x202b3f6: mov    rsi,r14
    0x202b3f9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b3fe: add    rsp,0x28
    0x202b402: pop    rbx
    0x202b403: pop    r12
    0x202b405: pop    r13
    0x202b407: pop    r14
    0x202b409: pop    r15
    0x202b40b: pop    rbp
    0x202b40c: ret
    */
    xp2::unimplemented(0x202b2c0);
}

// XP2 pending 0x2037ab0
GameCore::FixedPoint ResolutionAnalysis::Value() const {
    /* XP2 assembly
    0x2037ab0: push   rbx
    0x2037ab1: mov    rbx,rdi
    0x2037ab4: add    rsi,0x10
    0x2037ab8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2037abd: mov    rax,rbx
    0x2037ac0: pop    rbx
    0x2037ac1: ret
    */
    xp2::unimplemented(0x2037ab0);
}

// XP2 pending 0x2037ad0
int ResolutionAnalysis::BestOption() const {
    /* XP2 assembly
    0x2037ad0: mov    eax,DWORD PTR [rdi+0x14]
    0x2037ad3: ret
    */
    xp2::unimplemented(0x2037ad0);
}

// XP2 pending 0x203d650
GameCore::AI::ResolutionAnalysis & ResolutionAnalysis::operator=(const GameCore::AI::ResolutionAnalysis &) {
    /* XP2 assembly
    0x203d650: push   r14
    0x203d652: push   rbx
    0x203d653: push   rax
    0x203d654: mov    rbx,rsi
    0x203d657: mov    r14,rdi
    0x203d65a: movups xmm0,XMMWORD PTR [rbx]
    0x203d65d: movups XMMWORD PTR [r14],xmm0
    0x203d661: lea    rdi,[r14+0x10]
    0x203d665: lea    rsi,[rbx+0x10]
    0x203d669: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203d66e: mov    eax,DWORD PTR [rbx+0x14]
    0x203d671: mov    DWORD PTR [r14+0x14],eax
    0x203d675: lea    rdi,[r14+0x18]
    0x203d679: lea    rsi,[rbx+0x18]
    0x203d67d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203d682: lea    rdi,[r14+0x1c]
    0x203d686: add    rbx,0x1c
    0x203d68a: mov    rsi,rbx
    0x203d68d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203d692: mov    rax,r14
    0x203d695: add    rsp,0x8
    0x203d699: pop    rbx
    0x203d69a: pop    r14
    0x203d69c: ret
    */
    xp2::unimplemented(0x203d650);
}

// Linux XP2 RVA 0x204a100
ResolutionAnalysis::ResolutionAnalysis(GameCore::AI::ResolutionAnalysis &&) = default;

// Linux XP2 RVA 0x20526b0
ResolutionAnalysis::ResolutionAnalysis(const GameCore::AI::ResolutionAnalysis &) = default;

} // namespace GameCore::AI
