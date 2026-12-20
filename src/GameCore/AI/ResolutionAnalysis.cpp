#include "GameCore/AI/ResolutionAnalysis.hpp"

#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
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

// Linux XP2 RVA 0x202b2c0
void ResolutionAnalysis::Execute() {
    const auto discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    m_optionOneValue = ValueManager::Value(m_resolution, 1, discount, 0, 30, *m_player);
    m_optionTwoValue = ValueManager::Value(m_resolution, 2, discount, 0, 30, *m_player);
    const auto& culture = m_player->GetCultureAI();
    if (culture.IsResolutionFavored(m_resolution)) m_bestOption = 1;
    else if (culture.IsResolutionDisfavored(m_resolution)) m_bestOption = 2;
    else m_bestOption = m_optionOneValue >= m_optionTwoValue ? 1 : 2;
    m_value = m_bestOption == 1 ? m_optionOneValue : m_optionTwoValue;
}

// Linux XP2 RVA 0x2037ab0
GameCore::FixedPoint ResolutionAnalysis::Value() const {
    return m_value;
}

// Linux XP2 RVA 0x2037ad0
int ResolutionAnalysis::BestOption() const {
    return m_bestOption;
}

// Linux XP2 RVA 0x203d650
GameCore::AI::ResolutionAnalysis & ResolutionAnalysis::operator=(const GameCore::AI::ResolutionAnalysis &) = default;

// Linux XP2 RVA 0x204a100
ResolutionAnalysis::ResolutionAnalysis(GameCore::AI::ResolutionAnalysis &&) = default;

// Linux XP2 RVA 0x20526b0
ResolutionAnalysis::ResolutionAnalysis(const GameCore::AI::ResolutionAnalysis &) = default;

} // namespace GameCore::AI
