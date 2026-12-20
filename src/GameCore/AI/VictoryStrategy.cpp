#include "GameCore/AI/VictoryStrategy.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/AiList.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include <algorithm>
#include <cstring>

namespace GameCore::AI {

// Linux XP2 RVA 0x21279a0
void VictoryStrategy::BeginTurn() {
    m_isDone = false;
}

// Linux XP2 RVA 0x2127c80
FixedPointT<8> VictoryStrategy::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_pseudoYieldPriorities.size() ? m_pseudoYieldPriorities[index] : FixedPointT<8>{};
}

// Linux XP2 RVA 0x2127f40
FixedPointT<8> VictoryStrategy::YieldBonus(GameCore::YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    return index < m_yieldPriorities.size() ? m_yieldPriorities[index] : FixedPointT<8>{};
}

// Linux XP2 RVA 0x21309b0
VictoryStrategy& VictoryStrategy::operator=(const VictoryStrategy&) = default;

// Linux XP2 RVA 0x21d8390
void VictoryStrategy::InitializeLists(const GameCore::Player::Instance * player) {
    const auto count = Definitions::GetStrategyDefinitions().GetCount();
    // Host catalogs may lack a prepared leader query.
    m_extraStrategyConditions.assign(count, 0);
    if (GlobalAi::HasAiPersonality(player)) {
        const auto leader = GlobalAi::GetLeaderType(player);
        if (leader != LeaderTypes{-1}) {
            auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetVictoryStrategyHandler();
            const auto* name = Definitions::GetLeaderDefinitions().At(unsigned(leader))->GetLeaderType();
            handler.ExecuteLeaderQuery(m_extraStrategyConditions, name,
                CivilizationTypes{player->GetCivilizationType(player->game->config)}, HandicapTypes{player->difficulty});
        }
    }
    m_pursuingStrategies.assign(count, false);
    m_forbiddenStrategies.assign(count, false);
    m_mustChangeState.assign(count, false);
    m_meetsExclusiveCondition.assign(count, false);
    m_nextTurnChangeAllowed.assign(count, -1);
    m_pseudoYieldPriorities.assign(Definitions::GetPseudoYieldDefinitions().GetCount(), FixedPointT<8>{});
    m_yieldPriorities.assign(Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>{});
}

// XP2 pending 0x21d8620
AutoVariableString VictoryStrategy::toString() const {
    /* XP2 assembly
    0x21d8620: push   r15
    0x21d8622: push   r14
    0x21d8624: push   r12
    0x21d8626: push   rbx
    0x21d8627: sub    rsp,0x18
    0x21d862b: mov    r14,rsi
    0x21d862e: mov    rbx,rdi
    0x21d8631: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21d8636: mov    esi,0x80
    0x21d863b: mov    rdi,rbx
    0x21d863e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21d8643: lea    rsi,[rip+0xd8018d]        # 2f587d7 <Serialization::CurrentVersion+0x87b>
    0x21d864a: xor    eax,eax
    0x21d864c: mov    rdi,rbx
    0x21d864f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21d8654: lea    r15,[r14+0x28]
    0x21d8658: lea    r12,[rsp+0x10]
    0x21d865d: xor    esi,esi
    0x21d865f: mov    rdi,r12
    0x21d8662: call   1f18c60 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance*)@plt>
    0x21d8667: mov    rdi,r15
    0x21d866a: mov    rsi,r12
    0x21d866d: call   1e12e40 <GameCore::ParentPtr<GameCore::Player::Instance>::operator!=(GameCore::ParentPtr<GameCore::Player::Instance> const&) const@plt>
    0x21d8672: mov    ecx,eax
    0x21d8674: mov    eax,0xffffffff
    0x21d8679: test   cl,cl
    0x21d867b: je     21d868d
    0x21d867d: mov    rdi,r15
    0x21d8680: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x21d8685: mov    rdi,rax
    0x21d8688: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d868d: mov    DWORD PTR [rsp+0xc],eax
    0x21d8691: lea    rsi,[rsp+0xc]
    0x21d8696: mov    rdi,rbx
    0x21d8699: call   1ee4e20 <operator<<(AutoVariableString&, GameCore::PlayerTypes const&)@plt>
    0x21d869e: lea    rdi,[rsp+0x10]
    0x21d86a3: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x21d86a8: lea    rsi,[rip+0xc5b807]        # 2e33eb6 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xd6>
    0x21d86af: mov    rdi,rbx
    0x21d86b2: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d86b7: lea    rsi,[r14+0x30]
    0x21d86bb: mov    rdi,rbx
    0x21d86be: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d86c3: lea    rsi,[rip+0xc5b7fb]        # 2e33ec5 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xe5>
    0x21d86ca: mov    rdi,rbx
    0x21d86cd: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d86d2: lea    rsi,[r14+0x48]
    0x21d86d6: mov    rdi,rbx
    0x21d86d9: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d86de: lea    rsi,[rip+0xc5b7ee]        # 2e33ed3 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xf3>
    0x21d86e5: mov    rdi,rbx
    0x21d86e8: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d86ed: lea    rsi,[r14+0x60]
    0x21d86f1: mov    rdi,rbx
    0x21d86f4: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d86f9: lea    rsi,[rip+0xc5b7e7]        # 2e33ee7 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x107>
    0x21d8700: mov    rdi,rbx
    0x21d8703: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d8708: lea    rsi,[r14+0x90]
    0x21d870f: mov    rdi,rbx
    0x21d8712: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d8717: lea    rsi,[rip+0xc570c5]        # 2e2f7e3 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x153>
    0x21d871e: mov    rdi,rbx
    0x21d8721: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d8726: lea    rsi,[r14+0xd8]
    0x21d872d: mov    rdi,rbx
    0x21d8730: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d8735: lea    rsi,[rip+0xc5b7bb]        # 2e33ef7 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x117>
    0x21d873c: mov    rdi,rbx
    0x21d873f: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d8744: lea    rsi,[r14+0xc0]
    0x21d874b: mov    rdi,rbx
    0x21d874e: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d8753: lea    rsi,[rip+0xc5b7ae]        # 2e33f08 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x128>
    0x21d875a: mov    rdi,rbx
    0x21d875d: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d8762: add    r14,0xa8
    0x21d8769: mov    rdi,rbx
    0x21d876c: mov    rsi,r14
    0x21d876f: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d8774: mov    rax,rbx
    0x21d8777: add    rsp,0x18
    0x21d877b: pop    rbx
    0x21d877c: pop    r12
    0x21d877e: pop    r14
    0x21d8780: pop    r15
    0x21d8782: ret
    0x21d8783: mov    r14,rax
    0x21d8786: lea    rdi,[rsp+0x10]
    0x21d878b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x21d8790: jmp    21d8795
    0x21d8792: mov    r14,rax
    0x21d8795: mov    rdi,rbx
    0x21d8798: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21d879d: mov    rdi,r14
    0x21d87a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21d8620);
}

// Linux XP2 RVA 0x21d87b0
VictoryStrategy::VictoryStrategy() : m_player(nullptr) {
    // XP2 leaves m_isDone for BeginTurn.
}

// Linux XP2 RVA 0x21d8980
// Linux XP2 RVA 0x21d8900
VictoryStrategy::~VictoryStrategy() = default;

// Linux XP2 RVA 0x21d89a0
void VictoryStrategy::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    InitializeLists(m_player.edit());
}

// Linux XP2 RVA 0x21d89f0
void VictoryStrategy::InitializePostLoad() {
    if (m_pursuingStrategies.empty()) return;
    const auto& strategies = Definitions::GetStrategyDefinitions();
    for (unsigned i = 0; i < strategies.GetCount(); ++i)
        if (m_pursuingStrategies.at(i)) StartStrategy(*strategies.At(i), false);
}

void VictoryStrategy::applyPriorities(const Definition::Strategy& strategy, bool remove) {
    for (const auto* row : strategy.GetYieldCollection()) {
        if (!row) continue;
        const auto change = [&](auto& value) {
            const FixedPointT<8> delta(static_cast<float>(row->GetPercentageDelta()) * 0.01f);
            value.SetRaw(static_cast<int>(unsigned(value.GetRaw()) +
                (remove ? 0u - delta.GetRaw() : unsigned(delta.GetRaw()))));
        };
        if (const auto* yield = row->GetYieldReference())
            change(m_yieldPriorities[yield->GetCollectionIndex()]);
        if (const auto* pseudo = row->GetPseudoYieldReference())
            change(m_pseudoYieldPriorities[pseudo->GetCollectionIndex()]);
    }
    const auto& lists = Definitions::GetAiListDefinitions();
    auto& ai = Context::Globals::GetGame()->GetGlobalAi();
    for (const auto* priority : strategy.GetPriorityCollection()) {
        if (!priority) continue;
        const char* name = priority->GetListType();
        for (const auto& list : lists) {
            if (std::strcmp(name, list->GetListType())) continue;
            const auto system = Utilities::MakeHash(list->GetSystem());
            const auto apply = [&](auto& handler) {
                handler.AddListDirectly(name, *m_player, HandicapTypes{m_player->difficulty}, remove);
            };
            if (system == Utilities::MakeHash("Districts")) apply(ai.GetDistrictsHandler());
            else if (system == Utilities::MakeHash("Projects")) apply(ai.GetProjectsHandler());
            else if (system == Utilities::MakeHash("Commemorations")) apply(ai.GetCommemorationsHandler());
            else if (system == Utilities::MakeHash("Yields")) apply(ai.GetYieldBonusHandler());
            else if (system == Utilities::MakeHash("YieldSensitivities")) apply(ai.GetYieldSensitivityHandler());
            // Both XP2 switches route Resolutions (0x6ffd0612) to the agenda handler.
            else if (system == Utilities::MakeHash("Agendas") || system == Utilities::MakeHash("Resolutions"))
                apply(ai.GetAgendaHandler());
            else if (system == Utilities::MakeHash("TriggeredTrees") && m_player->behavior_trees)
                apply(ai.GetTriggeredTreesHandler());
            else if (system == Utilities::MakeHash("DiplomaticActions") && m_player->m_pkDiplomaticAi)
                apply(ai.GetDiploActionHandler());
            else if (system == Utilities::MakeHash("AiOperationTypes") && m_player->military_ai)
                apply(ai.GetOperationsHandler());
            else if (system == Utilities::MakeHash("AiScoutUses") && m_player->military_ai)
                apply(ai.GetScoutUseHandler());
            else if (system == Utilities::MakeHash("SettlementPreferences")) apply(ai.GetCitySettlementHandler());
            else if (system == Utilities::MakeHash("PlotEvaluations")) apply(ai.GetCitySiteHandler());
            else if (system == Utilities::MakeHash("PseudoYields")) apply(ai.GetPseudoYieldBonusHandler());
            else if (system == Utilities::MakeHash("Technologies") && m_player->research_ai)
                apply(ai.GetTechsHandler());
        }
    }
}

// Linux XP2 RVA 0x21d8a70
void VictoryStrategy::StartStrategy(const GameCore::Definition::Strategy & strategy, bool signalStart) {
    applyPriorities(strategy, false);
    if (signalStart) {
        const unsigned index = strategy.GetCollectionIndex();
        m_nextTurnChangeAllowed[index] =
            static_cast<int>(unsigned(m_player->game->GetCurrentGameTurn()) + MIN_TIME_IN_STRATEGY);
        m_player->game->GetSignals().ai_strategy_change.Emit(*m_player, index, true);
    }
}

// Linux XP2 RVA 0x21d8f90
void VictoryStrategy::Uninitialize() {
    m_pursuingStrategies.clear();
    m_forbiddenStrategies.clear();
    m_nextTurnChangeAllowed.clear();
    m_pseudoYieldPriorities.clear();
    m_yieldPriorities.clear();
}

// Linux XP2 RVA 0x21d8fd0
void VictoryStrategy::DoTurnActivate() {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    for (unsigned i = 0; i < strategies.GetCount(); ++i) {
        if (!strategies.At(i)->GetVictoryReference() || !m_meetsExclusiveCondition[i] ||
            (!m_pursuingStrategies[i] && !m_mustChangeState[i])) continue;
        for (unsigned j = 0; j < strategies.GetCount(); ++j)
            if (i != j && strategies.At(j)->GetVictoryReference())
                m_mustChangeState[j] = m_pursuingStrategies[j];
        break;
    }
    for (unsigned i = 0; i < strategies.GetCount(); ++i) {
        if (!m_mustChangeState[i]) continue;
        if (m_pursuingStrategies[i]) {
            EndStrategy(*strategies.At(i), true);
            m_pursuingStrategies[i] = false;
        } else if (!m_forbiddenStrategies[i]) {
            StartStrategy(*strategies.At(i), true);
            m_pursuingStrategies[i] = true;
        }
    }
}

// Linux XP2 RVA 0x21d9210
void VictoryStrategy::EndStrategy(const GameCore::Definition::Strategy & strategy, bool signalEnd) {
    applyPriorities(strategy, true);
    if (signalEnd)
        m_player->game->GetSignals().ai_strategy_change.Emit(*m_player, strategy.GetCollectionIndex(), false);
}

// XP2 pending 0x21d9740
void VictoryStrategy::LogVictories(bool startedExclusive) const {
    /* XP2 assembly
    0x21d9740: push   rbp
    0x21d9741: push   r15
    0x21d9743: push   r14
    0x21d9745: push   r13
    0x21d9747: push   r12
    0x21d9749: push   rbx
    0x21d974a: sub    rsp,0x38
    0x21d974e: mov    DWORD PTR [rsp+0xc],esi
    0x21d9752: mov    r13,rdi
    0x21d9755: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21d975a: mov    rcx,QWORD PTR [rax]
    0x21d975d: mov    esi,0x1dc59580
    0x21d9762: mov    rdi,rax
    0x21d9765: call   QWORD PTR [rcx+0x48]
    0x21d9768: mov    rbx,rax
    0x21d976b: test   rbx,rbx
    0x21d976e: je     21d9947
    0x21d9774: mov    rax,QWORD PTR [rbx]
    0x21d9777: mov    rdi,rbx
    0x21d977a: call   QWORD PTR [rax+0x38]
    0x21d977d: test   al,al
    0x21d977f: je     21d9947
    0x21d9785: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x21d978a: mov    rbp,rax
    0x21d978d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d9792: mov    rdi,rax
    0x21d9795: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21d979a: mov    DWORD PTR [rsp+0x8],eax
    0x21d979e: mov    rdi,rbp
    0x21d97a1: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d97a6: test   eax,eax
    0x21d97a8: je     21d9947
    0x21d97ae: lea    rax,[r13+0x28]
    0x21d97b2: mov    QWORD PTR [rsp+0x18],rax
    0x21d97b7: lea    rax,[r13+0x30]
    0x21d97bb: mov    QWORD PTR [rsp+0x10],rax
    0x21d97c0: lea    rax,[r13+0x60]
    0x21d97c4: mov    QWORD PTR [rsp+0x30],rax
    0x21d97c9: lea    rax,[r13+0x48]
    0x21d97cd: mov    QWORD PTR [rsp+0x28],rax
    0x21d97d2: lea    rax,[r13+0x78]
    0x21d97d6: mov    QWORD PTR [rsp+0x20],rax
    0x21d97db: xor    r13d,r13d
    0x21d97de: xchg   ax,ax
    0x21d97e0: mov    rdi,QWORD PTR [rsp+0x30]
    0x21d97e5: mov    rsi,r13
    0x21d97e8: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d97ed: cmp    BYTE PTR [rax],0x0
    0x21d97f0: je     21d98a0
    0x21d97f6: mov    rax,QWORD PTR [rbx]
    0x21d97f9: mov    r14,QWORD PTR [rax+0x10]
    0x21d97fd: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d9802: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x21d9807: mov    rdi,rax
    0x21d980a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d980f: mov    r15d,eax
    0x21d9812: mov    rdi,rbp
    0x21d9815: mov    esi,r13d
    0x21d9818: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d981d: mov    rdi,rax
    0x21d9820: call   1eb7150 <GameCore::Definition::Strategy::GetStrategyType() const@plt>
    0x21d9825: mov    r12,rax
    0x21d9828: mov    rdi,QWORD PTR [rsp+0x28]
    0x21d982d: mov    rsi,r13
    0x21d9830: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d9835: cmp    BYTE PTR [rax],0x0
    0x21d9838: lea    r9,[rip+0xc5a651]        # 2e33e90 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xb0>
    0x21d983f: jne    21d987c
    0x21d9841: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d9846: mov    rsi,r13
    0x21d9849: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d984e: cmp    BYTE PTR [rax],0x0
    0x21d9851: lea    r9,[rip+0xc5a656]        # 2e33eae <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xce>
    0x21d9858: je     21d987c
    0x21d985a: mov    rdi,QWORD PTR [rsp+0x20]
    0x21d985f: mov    rsi,r13
    0x21d9862: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d9867: cmp    BYTE PTR [rax],0x0
    0x21d986a: lea    r9,[rip+0xc5a629]        # 2e33e9a <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xba>
    0x21d9871: lea    rax,[rip+0xc5a62c]        # 2e33ea4 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xc4>
    0x21d9878: cmove  r9,rax
    0x21d987c: xor    eax,eax
    0x21d987e: mov    rdi,rbx
    0x21d9881: lea    rsi,[rip+0xc530bf]        # 2e2c947 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x4e7>
    0x21d9888: mov    edx,DWORD PTR [rsp+0x8]
    0x21d988c: mov    ecx,r15d
    0x21d988f: mov    r8,r12
    0x21d9892: call   r14
    0x21d9895: jmp    21d9930
    0x21d989a: nop    WORD PTR [rax+rax*1+0x0]
    0x21d98a0: cmp    BYTE PTR [rsp+0xc],0x0
    0x21d98a5: je     21d9930
    0x21d98ab: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d98b0: mov    rsi,r13
    0x21d98b3: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d98b8: cmp    BYTE PTR [rax],0x0
    0x21d98bb: je     21d9930
    0x21d98bd: mov    rdi,rbp
    0x21d98c0: mov    esi,r13d
    0x21d98c3: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d98c8: mov    rdi,rax
    0x21d98cb: call   1f01cb0 <GameCore::Definition::Strategy::GetVictoryReference() const@plt>
    0x21d98d0: test   rax,rax
    0x21d98d3: je     21d9930
    0x21d98d5: mov    rax,QWORD PTR [rbx]
    0x21d98d8: mov    r14,QWORD PTR [rax+0x10]
    0x21d98dc: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d98e1: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x21d98e6: mov    rdi,rax
    0x21d98e9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d98ee: mov    r15d,eax
    0x21d98f1: mov    rdi,rbp
    0x21d98f4: mov    esi,r13d
    0x21d98f7: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d98fc: mov    rdi,rax
    0x21d98ff: call   1eb7150 <GameCore::Definition::Strategy::GetStrategyType() const@plt>
    0x21d9904: mov    r8,rax
    0x21d9907: xor    eax,eax
    0x21d9909: mov    rdi,rbx
    0x21d990c: lea    rsi,[rip+0xc53034]        # 2e2c947 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x4e7>
    0x21d9913: mov    edx,DWORD PTR [rsp+0x8]
    0x21d9917: mov    ecx,r15d
    0x21d991a: lea    r9,[rip+0xc5a579]        # 2e33e9a <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xba>
    0x21d9921: jmp    21d9892
    0x21d9926: cs nop WORD PTR [rax+rax*1+0x0]
    0x21d9930: add    r13,0x1
    0x21d9934: mov    rdi,rbp
    0x21d9937: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d993c: mov    eax,eax
    0x21d993e: cmp    r13,rax
    0x21d9941: jb     21d97e0
    0x21d9947: add    rsp,0x38
    0x21d994b: pop    rbx
    0x21d994c: pop    r12
    0x21d994e: pop    r13
    0x21d9950: pop    r14
    0x21d9952: pop    r15
    0x21d9954: pop    rbp
    0x21d9955: ret
    */
    xp2::unimplemented(0x21d9740);
}

// Linux XP2 RVA 0x21d9960
void VictoryStrategy::Execute(const uint32_t nThreadID) {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    std::fill(m_mustChangeState.begin(), m_mustChangeState.end(), false);
    std::fill(m_meetsExclusiveCondition.begin(), m_meetsExclusiveCondition.end(), false);
    auto& support = Context::Globals::GetGame()->GetGlobalAi().GetVictorySupport();
    const auto* victories = m_player->game->GetVictoryManager();
    const int turn = m_player->game->GetCurrentGameTurn();
    for (unsigned i = 0; i < strategies.GetCount(); ++i) {
        if (m_forbiddenStrategies[i]) continue;
        const auto& strategy = *strategies.At(i);
        const auto* victory = strategy.GetVictoryReference();
        const auto& conditions = strategy.GetConditionCollection();
        const int needed = static_cast<int>(unsigned(strategy.GetNumConditionsNeeded()) + m_extraStrategyConditions[i]);
        if ((victory && !(victories ? victories->IsVictoryEnabled(victory->GetCollectionIndex())
                                    : victory->IsEnabledByDefault())) ||
            needed > static_cast<int>(conditions.GetCount())) {
            m_forbiddenStrategies[i] = m_mustChangeState[i] = true;
            continue;
        }

        int met = 0;
        bool forbidden = false;
        for (const auto* condition : conditions) {
            if (!condition || !support.MeetsCondition(condition->GetConditionFunctionHash(), *m_player,
                    condition->GetThresholdValue(), condition->GetStringValue())) continue;
            if (condition->IsExclusive()) m_meetsExclusiveCondition[i] = true;
            else ++met;
            if (condition->IsDisqualifier()) {
                m_forbiddenStrategies[i] = m_mustChangeState[i] = true;
                met = -1;
                break;
            }
            if (condition->IsForbidden()) forbidden = true;
        }
        // Temporary exclusion overrides the turn lock, including when an
        // earlier condition was forbidden and a later one disqualified us.
        if (forbidden) m_mustChangeState[i] = m_pursuingStrategies[i];
        else if (met >= 0 && turn >= m_nextTurnChangeAllowed[i])
            m_mustChangeState[i] = m_pursuingStrategies[i] != (met >= needed);
    }
    m_isDone = true;
}

// Linux XP2 RVA 0x21d9e40
void VictoryStrategy::AddPlayerAgenda(AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetVictoryStrategyHandler();
    handler.ExecuteAgendaQuery(m_extraStrategyConditions, agenda, HandicapTypes{m_player->difficulty});
}

// Linux XP2 RVA 0x21d9ea0
bool VictoryStrategy::IsPursuingStrategy(int iStrategyIndex) const {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    return iStrategyIndex >= 0 && unsigned(iStrategyIndex) < strategies.GetCount() &&
           unsigned(iStrategyIndex) < m_pursuingStrategies.size() && m_pursuingStrategies[iStrategyIndex];
}

::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>& VictoryStrategy::yieldPriorities() { return m_yieldPriorities; }

::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>& VictoryStrategy::pseudoYieldPriorities() { return m_pseudoYieldPriorities; }

} // namespace GameCore::AI
