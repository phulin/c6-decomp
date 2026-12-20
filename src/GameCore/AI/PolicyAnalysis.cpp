#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Quests/Upkeep.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2028880
void PolicyAnalysis::Initialize(PolicyTypes policy, const Player::Instance* player) {
    m_policy = policy;
    m_slotType = GovernmentSlotTypes{-1};
    const Definition::Policy_XP1* extension = nullptr;
    if (policy != PolicyTypes{-1}) {
        const auto* row = Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(policy));
        m_slotType = GovernmentSlotTypes{static_cast<int>(row->GetSlotReference()->GetCollectionIndex())};
        extension = Definitions::GetPolicy_XP1Definitions().Find(row->GetTypeHash());
    }
    m_darkAgePolicy = extension && extension->IsRequiresDarkAge();
    m_goldenAgePolicy = extension && extension->IsRequiresGoldenAge();
    m_minEraChronology = extension ? extension->GetMinimumGameEraReference()->GetChronologyIndex() : -1;
    m_maxEraChronology = extension ? extension->GetMaximumGameEraReference()->GetChronologyIndex() : -1;
    m_player = player;
}

// XP2 pending 0x202a5f0
AutoVariableString PolicyAnalysis::toString() const {
    /* XP2 assembly
    0x202a5f0: push   rbp
    0x202a5f1: push   r14
    0x202a5f3: push   rbx
    0x202a5f4: mov    rbx,rsi
    0x202a5f7: mov    r14,rdi
    0x202a5fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a5ff: mov    esi,0x80
    0x202a604: mov    rdi,r14
    0x202a607: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a60c: mov    ebp,DWORD PTR [rbx+0x28]
    0x202a60f: add    rbx,0x48
    0x202a613: mov    rdi,rbx
    0x202a616: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a61b: cvtss2sd xmm0,xmm0
    0x202a61f: lea    rsi,[rip+0xdd7325]        # 2e0194b <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x11b>
    0x202a626: mov    al,0x1
    0x202a628: mov    rdi,r14
    0x202a62b: mov    edx,ebp
    0x202a62d: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a632: mov    rax,r14
    0x202a635: pop    rbx
    0x202a636: pop    r14
    0x202a638: pop    rbp
    0x202a639: ret
    0x202a63a: mov    rbx,rax
    0x202a63d: mov    rdi,r14
    0x202a640: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a645: mov    rdi,rbx
    0x202a648: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202a5f0);
}

// Linux XP2 RVA 0x202afb0
PolicyAnalysis::PolicyAnalysis()
    : m_policy{-1}, m_slotType{-1}, m_darkAgePolicy(false), m_goldenAgePolicy(false),
      m_minEraChronology(-1), m_maxEraChronology(-1), m_player(nullptr), m_value(-1) {}

// Linux XP2 RVA 0x202b010
void PolicyAnalysis::Execute(uint32_t) {
    if (!m_player || m_policy == PolicyTypes{-1}) return;
    m_value = -1;
    const auto index = static_cast<unsigned>(m_policy);
    const auto* civic = Definitions::GetPolicyDefinitions().At(index)->GetPrereqCivicReference();
    if (!m_darkAgePolicy) {
        if (!civic) return;
        const int id = static_cast<int>(civic->GetCollectionIndex());
        if (id == -1 || (!m_player->GetCulture()->HasCivic(civicRules(*m_player), id) &&
                         m_player->GetCultureAI().CivicValue(CivicTypes{id}).raw <= 0)) return;
    }

    const auto discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const auto* eras = m_player->GetEras();
    const auto era = eras ? eras->GetGameEra() : m_player->game_era;
    const int chronology = Definitions::GetEraDefinitions().At(era)->GetChronologyIndex();
    if (m_darkAgePolicy && (!eras || !eras->HasDarkAge())) return;
    if (m_goldenAgePolicy && (!eras || !eras->HasGoldenAge())) return;
    if (m_minEraChronology >= 0 && chronology < m_minEraChronology) return;
    if (m_maxEraChronology >= 0 && chronology > m_maxEraChronology) return;
    const auto horizon = Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::SHORT);
    const auto& modifiers = m_player->GetCultureAI().GetPolicyAnalyzers();
    m_value = ValueManager::Value(m_policy, discount, 0, horizon, *m_player, &modifiers[index]);
}

// Linux XP2 RVA 0x20379e0
FixedPoint PolicyAnalysis::Value() const { return m_value; }

// Linux XP2 RVA 0x203bbf0
GameCore::PolicyTypes PolicyAnalysis::Policy() const { return m_policy; }

// Linux XP2 RVA 0x203bc00
PolicyAnalysis::~PolicyAnalysis() = default;

// Linux XP2 RVA 0x203bd40
GameCore::GovernmentSlotTypes PolicyAnalysis::SlotType() const { return m_slotType; }

// Linux XP2 RVA 0x203cf00
PolicyAnalysis& PolicyAnalysis::operator=(const PolicyAnalysis&) = default;

// Linux XP2 RVA 0x2048f00
PolicyAnalysis::PolicyAnalysis(PolicyAnalysis&&) = default;

// Linux XP2 RVA 0x20525b0
PolicyAnalysis::PolicyAnalysis(const PolicyAnalysis&) = default;

} // namespace GameCore::AI
