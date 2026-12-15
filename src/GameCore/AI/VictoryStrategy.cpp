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

// XP2 pending 0x21309b0
GameCore::AI::VictoryStrategy & VictoryStrategy::operator=(const GameCore::AI::VictoryStrategy &) {
    /* XP2 assembly
    0x21309b0: push   r14
    0x21309b2: push   rbx
    0x21309b3: push   rax
    0x21309b4: mov    r14,rsi
    0x21309b7: mov    rbx,rdi
    0x21309ba: call   1e8ae10 <Platform::Job::operator=(Platform::Job const&)@plt>
    0x21309bf: lea    rdi,[rbx+0x28]
    0x21309c3: lea    rsi,[r14+0x28]
    0x21309c7: call   1efe620 <GameCore::ParentPtr<GameCore::Player::Instance>::operator=(GameCore::ParentPtr<GameCore::Player::Instance> const&)@plt>
    0x21309cc: lea    rdi,[rbx+0x30]
    0x21309d0: lea    rsi,[r14+0x30]
    0x21309d4: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21309d9: lea    rdi,[rbx+0x48]
    0x21309dd: lea    rsi,[r14+0x48]
    0x21309e1: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21309e6: lea    rdi,[rbx+0x60]
    0x21309ea: lea    rsi,[r14+0x60]
    0x21309ee: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21309f3: lea    rdi,[rbx+0x78]
    0x21309f7: lea    rsi,[r14+0x78]
    0x21309fb: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2130a00: lea    rdi,[rbx+0x90]
    0x2130a07: lea    rsi,[r14+0x90]
    0x2130a0e: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2130a13: lea    rdi,[rbx+0xa8]
    0x2130a1a: lea    rsi,[r14+0xa8]
    0x2130a21: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2130a26: lea    rdi,[rbx+0xc0]
    0x2130a2d: lea    rsi,[r14+0xc0]
    0x2130a34: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2130a39: lea    rdi,[rbx+0xd8]
    0x2130a40: lea    rsi,[r14+0xd8]
    0x2130a47: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2130a4c: mov    al,BYTE PTR [r14+0xf0]
    0x2130a53: mov    BYTE PTR [rbx+0xf0],al
    0x2130a59: mov    rax,rbx
    0x2130a5c: add    rsp,0x8
    0x2130a60: pop    rbx
    0x2130a61: pop    r14
    0x2130a63: ret
    */
    xp2::unimplemented(0x21309b0);
}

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

// XP2 pending 0x21d89f0
void VictoryStrategy::InitializePostLoad() {
    /* XP2 assembly
    0x21d89f0: push   r15
    0x21d89f2: push   r14
    0x21d89f4: push   r12
    0x21d89f6: push   rbx
    0x21d89f7: push   rax
    0x21d89f8: mov    r14,rdi
    0x21d89fb: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x21d8a00: mov    r12,rax
    0x21d8a03: mov    rdi,r12
    0x21d8a06: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d8a0b: test   eax,eax
    0x21d8a0d: je     21d8a5a
    0x21d8a0f: lea    r15,[r14+0x30]
    0x21d8a13: xor    ebx,ebx
    0x21d8a15: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d8a20: mov    rdi,r15
    0x21d8a23: mov    rsi,rbx
    0x21d8a26: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d8a2b: cmp    BYTE PTR [rax],0x0
    0x21d8a2e: je     21d8a47
    0x21d8a30: mov    rdi,r12
    0x21d8a33: mov    esi,ebx
    0x21d8a35: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d8a3a: xor    edx,edx
    0x21d8a3c: mov    rdi,r14
    0x21d8a3f: mov    rsi,rax
    0x21d8a42: call   1f46a10 <GameCore::AI::VictoryStrategy::StartStrategy(GameCore::Definition::Strategy const&, bool)@plt>
    0x21d8a47: add    rbx,0x1
    0x21d8a4b: mov    rdi,r12
    0x21d8a4e: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d8a53: mov    eax,eax
    0x21d8a55: cmp    rbx,rax
    0x21d8a58: jb     21d8a20
    0x21d8a5a: add    rsp,0x8
    0x21d8a5e: pop    rbx
    0x21d8a5f: pop    r12
    0x21d8a61: pop    r14
    0x21d8a63: pop    r15
    0x21d8a65: ret
    */
    xp2::unimplemented(0x21d89f0);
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
            if (system == Utilities::MakeHash("SettlementPreferences")) apply(ai.GetCitySettlementHandler());
            else if (system == Utilities::MakeHash("PlotEvaluations")) apply(ai.GetCitySiteHandler());
            else if (system == Utilities::MakeHash("PseudoYields")) apply(ai.GetPseudoYieldBonusHandler());
            else if (system == Utilities::MakeHash("Technologies") && m_player->research_ai)
                apply(ai.GetTechsHandler());
        }
    }
}

// Linux XP2 RVA 0x21d8a70
void VictoryStrategy::StartStrategy(const GameCore::Definition::Strategy & strategy, bool signalStart) {
    /* XP2 assembly
    0x21d8a70: push   rbp
    0x21d8a71: push   r15
    0x21d8a73: push   r14
    0x21d8a75: push   r13
    0x21d8a77: push   r12
    0x21d8a79: push   rbx
    0x21d8a7a: sub    rsp,0x48
    0x21d8a7e: mov    DWORD PTR [rsp+0x14],edx
    0x21d8a82: mov    QWORD PTR [rsp+0x8],rdi
    0x21d8a87: mov    QWORD PTR [rsp+0x18],rsi
    0x21d8a8c: mov    rdi,rsi
    0x21d8a8f: call   1f66820 <GameCore::Definition::Strategy::GetYieldCollection() const@plt>
    0x21d8a94: mov    rbp,rax
    0x21d8a97: mov    rdi,rbp
    0x21d8a9a: call   1e50dc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::begin() const@plt>
    0x21d8a9f: mov    rbx,rax
    0x21d8aa2: mov    rdi,rbp
    0x21d8aa5: call   1e665d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::end() const@plt>
    0x21d8aaa: mov    rbp,rax
    0x21d8aad: cmp    rbx,rbp
    0x21d8ab0: je     21d8b98
    0x21d8ab6: mov    rax,QWORD PTR [rsp+0x8]
    0x21d8abb: lea    r14,[rax+0xd8]
    0x21d8ac2: lea    r15,[rax+0xc0]
    0x21d8ac9: lea    r12,[rsp+0x38]
    0x21d8ace: lea    r13,[rsp+0x40]
    0x21d8ad3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d8ae0: mov    rdi,QWORD PTR [rbx]
    0x21d8ae3: test   rdi,rdi
    0x21d8ae6: je     21d8b8b
    0x21d8aec: call   1e94320 <GameCore::Definition::Strategy_YieldPriority::GetYieldReference() const@plt>
    0x21d8af1: test   rax,rax
    0x21d8af4: je     21d8b3a
    0x21d8af6: mov    rdi,QWORD PTR [rbx]
    0x21d8af9: call   1ee7a70 <GameCore::Definition::Strategy_YieldPriority::GetPercentageDelta() const@plt>
    0x21d8afe: xorps  xmm0,xmm0
    0x21d8b01: cvtsi2ss xmm0,eax
    0x21d8b05: mulss  xmm0,DWORD PTR [rip+0xc25077]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21d8b0d: mov    rdi,r13
    0x21d8b10: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d8b15: mov    rdi,QWORD PTR [rbx]
    0x21d8b18: call   1e94320 <GameCore::Definition::Strategy_YieldPriority::GetYieldReference() const@plt>
    0x21d8b1d: mov    rdi,rax
    0x21d8b20: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21d8b25: mov    esi,eax
    0x21d8b27: mov    rdi,r14
    0x21d8b2a: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d8b2f: mov    rdi,rax
    0x21d8b32: mov    rsi,r13
    0x21d8b35: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d8b3a: mov    rdi,QWORD PTR [rbx]
    0x21d8b3d: call   1e2e0c0 <GameCore::Definition::Strategy_YieldPriority::GetPseudoYieldReference() const@plt>
    0x21d8b42: test   rax,rax
    0x21d8b45: je     21d8b8b
    0x21d8b47: mov    rdi,QWORD PTR [rbx]
    0x21d8b4a: call   1ee7a70 <GameCore::Definition::Strategy_YieldPriority::GetPercentageDelta() const@plt>
    0x21d8b4f: xorps  xmm0,xmm0
    0x21d8b52: cvtsi2ss xmm0,eax
    0x21d8b56: mulss  xmm0,DWORD PTR [rip+0xc25026]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21d8b5e: mov    rdi,r12
    0x21d8b61: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d8b66: mov    rdi,QWORD PTR [rbx]
    0x21d8b69: call   1e2e0c0 <GameCore::Definition::Strategy_YieldPriority::GetPseudoYieldReference() const@plt>
    0x21d8b6e: mov    rdi,rax
    0x21d8b71: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21d8b76: mov    esi,eax
    0x21d8b78: mov    rdi,r15
    0x21d8b7b: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d8b80: mov    rdi,rax
    0x21d8b83: mov    rsi,r12
    0x21d8b86: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d8b8b: add    rbx,0x8
    0x21d8b8f: cmp    rbp,rbx
    0x21d8b92: jne    21d8ae0
    0x21d8b98: call   1e6ce80 <GameCore::Definitions::GetAiListDefinitions()@plt>
    0x21d8b9d: mov    QWORD PTR [rsp+0x20],rax
    0x21d8ba2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d8ba7: mov    rdi,rax
    0x21d8baa: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21d8baf: mov    QWORD PTR [rsp],rax
    0x21d8bb3: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d8bb8: call   1e2ed80 <GameCore::Definition::Strategy::GetPriorityCollection() const@plt>
    0x21d8bbd: mov    r14,rax
    0x21d8bc0: mov    rdi,r14
    0x21d8bc3: call   1e5ac90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::begin() const@plt>
    0x21d8bc8: mov    rbx,rax
    0x21d8bcb: mov    rdi,r14
    0x21d8bce: call   1efe6f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::end() const@plt>
    0x21d8bd3: mov    QWORD PTR [rsp+0x28],rax
    0x21d8bd8: cmp    rbx,rax
    0x21d8bdb: je     21d8f01
    0x21d8be1: mov    rax,QWORD PTR [rsp+0x8]
    0x21d8be6: lea    r14,[rax+0x28]
    0x21d8bea: nop    WORD PTR [rax+rax*1+0x0]
    0x21d8bf0: mov    QWORD PTR [rsp+0x30],rbx
    0x21d8bf5: mov    rdi,QWORD PTR [rbx]
    0x21d8bf8: test   rdi,rdi
    0x21d8bfb: je     21d8eed
    0x21d8c01: call   1ef4550 <GameCore::Definition::Strategy_Priority::GetListType() const@plt>
    0x21d8c06: mov    r12,rax
    0x21d8c09: mov    rbx,QWORD PTR [rsp+0x20]
    0x21d8c0e: mov    rdi,rbx
    0x21d8c11: call   1ec5170 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::begin() const@plt>
    0x21d8c16: mov    r15,rax
    0x21d8c19: mov    rdi,rbx
    0x21d8c1c: call   1f30cc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::end() const@plt>
    0x21d8c21: mov    r13,rax
    0x21d8c24: cmp    r15,r13
    0x21d8c27: je     21d8eed
    0x21d8c2d: nop    DWORD PTR [rax]
    0x21d8c30: mov    rdi,QWORD PTR [r15]
    0x21d8c33: call   1e7ac50 <GameCore::Definition::AiList::GetListType() const@plt>
    0x21d8c38: mov    rdi,r12
    0x21d8c3b: mov    rsi,rax
    0x21d8c3e: call   1fb52f0 <strcmp@plt>
    0x21d8c43: test   eax,eax
    0x21d8c45: jne    21d8ee0
    0x21d8c4b: mov    rdi,QWORD PTR [r15]
    0x21d8c4e: call   1eb75a0 <GameCore::Definition::AiList::GetSystem() const@plt>
    0x21d8c53: mov    rdi,rax
    0x21d8c56: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d8c5b: cmp    eax,0x14310ae0
    0x21d8c60: jle    21d8c98
    0x21d8c62: cmp    eax,0x54ab82b4
    0x21d8c67: jg     21d8cce
    0x21d8c69: cmp    eax,0x413f7bdd
    0x21d8c6e: jg     21d8d5d
    0x21d8c74: cmp    eax,0x14310ae1
    0x21d8c79: je     21d8dcd
    0x21d8c7f: cmp    eax,0x15ed6580
    0x21d8c84: jne    21d8ee0
    0x21d8c8a: mov    rdi,QWORD PTR [rsp]
    0x21d8c8e: call   1e3ab60 <GameCore::AI::GlobalAi::GetDistrictsHandler()@plt>
    0x21d8c93: jmp    21d8e15
    0x21d8c98: cmp    eax,0xe501003e
    0x21d8c9d: jle    21d8cfd
    0x21d8c9f: cmp    eax,0xea560de0
    0x21d8ca4: jg     21d8d81
    0x21d8caa: cmp    eax,0xe501003f
    0x21d8caf: je     21d8dc2
    0x21d8cb5: cmp    eax,0xe9d065dc
    0x21d8cba: jne    21d8ee0
    0x21d8cc0: mov    rdi,QWORD PTR [rsp]
    0x21d8cc4: call   1f3e6c0 <GameCore::AI::GlobalAi::GetCitySettlementHandler()@plt>
    0x21d8cc9: jmp    21d8e15
    0x21d8cce: cmp    eax,0x6ffd0611
    0x21d8cd3: jg     21d8da2
    0x21d8cd9: cmp    eax,0x54ab82b5
    0x21d8cde: je     21d8e0c
    0x21d8ce4: cmp    eax,0x5a1a2e0d
    0x21d8ce9: jne    21d8ee0
    0x21d8cef: mov    rdi,QWORD PTR [rsp]
    0x21d8cf3: call   1f26370 <GameCore::AI::GlobalAi::GetProjectsHandler()@plt>
    0x21d8cf8: jmp    21d8e15
    0x21d8cfd: cmp    eax,0xab05df1f
    0x21d8d02: je     21d8e4b
    0x21d8d08: cmp    eax,0xd1258a11
    0x21d8d0d: je     21d8e87
    0x21d8d13: cmp    eax,0xd83be4e8
    0x21d8d18: jne    21d8ee0
    0x21d8d1e: mov    rdi,QWORD PTR [rsp]
    0x21d8d22: call   1ebdcd0 <GameCore::AI::GlobalAi::GetCitySiteHandler()@plt>
    0x21d8d27: mov    rbx,rax
    0x21d8d2a: mov    rdi,r14
    0x21d8d2d: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8d32: mov    rbp,rax
    0x21d8d35: mov    rdi,r14
    0x21d8d38: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d8d3d: mov    rdi,rax
    0x21d8d40: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d8d45: xor    r8d,r8d
    0x21d8d48: mov    rdi,rbx
    0x21d8d4b: mov    rsi,r12
    0x21d8d4e: mov    rdx,rbp
    0x21d8d51: mov    ecx,eax
    0x21d8d53: call   1efc120 <GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d8d58: jmp    21d8ee0
    0x21d8d5d: cmp    eax,0x413f7bde
    0x21d8d62: je     21d8e92
    0x21d8d68: cmp    eax,0x51650bec
    0x21d8d6d: jne    21d8ee0
    0x21d8d73: mov    rdi,QWORD PTR [rsp]
    0x21d8d77: call   1e02760 <GameCore::AI::GlobalAi::GetOperationsHandler()@plt>
    0x21d8d7c: jmp    21d8e15
    0x21d8d81: cmp    eax,0xea560de1
    0x21d8d86: je     21d8e9d
    0x21d8d8c: cmp    eax,0x751ffb9
    0x21d8d91: jne    21d8ee0
    0x21d8d97: mov    rdi,QWORD PTR [rsp]
    0x21d8d9b: call   1f50270 <GameCore::AI::GlobalAi::GetCommemorationsHandler()@plt>
    0x21d8da0: jmp    21d8e15
    0x21d8da2: cmp    eax,0x6ffd0612
    0x21d8da7: je     21d8dc2
    0x21d8da9: cmp    eax,0x7436a90f
    0x21d8dae: jne    21d8ee0
    0x21d8db4: mov    rdi,QWORD PTR [rsp]
    0x21d8db8: call   1e6bca0 <GameCore::AI::GlobalAi::GetYieldBonusHandler()@plt>
    0x21d8dbd: jmp    21d8ea6
    0x21d8dc2: mov    rdi,QWORD PTR [rsp]
    0x21d8dc6: call   1f33310 <GameCore::AI::GlobalAi::GetAgendaHandler()@plt>
    0x21d8dcb: jmp    21d8e15
    0x21d8dcd: mov    rdi,QWORD PTR [rsp]
    0x21d8dd1: call   1e37810 <GameCore::AI::GlobalAi::GetTriggeredTreesHandler()@plt>
    0x21d8dd6: mov    rbx,rax
    0x21d8dd9: mov    rdi,r14
    0x21d8ddc: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8de1: mov    rbp,rax
    0x21d8de4: mov    rdi,r14
    0x21d8de7: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d8dec: mov    rdi,rax
    0x21d8def: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d8df4: xor    r8d,r8d
    0x21d8df7: mov    rdi,rbx
    0x21d8dfa: mov    rsi,r12
    0x21d8dfd: mov    rdx,rbp
    0x21d8e00: mov    ecx,eax
    0x21d8e02: call   1e64e40 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d8e07: jmp    21d8ee0
    0x21d8e0c: mov    rdi,QWORD PTR [rsp]
    0x21d8e10: call   1eb74a0 <GameCore::AI::GlobalAi::GetDiploActionHandler()@plt>
    0x21d8e15: mov    rbx,rax
    0x21d8e18: mov    rdi,r14
    0x21d8e1b: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8e20: mov    rbp,rax
    0x21d8e23: mov    rdi,r14
    0x21d8e26: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d8e2b: mov    rdi,rax
    0x21d8e2e: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d8e33: xor    r8d,r8d
    0x21d8e36: mov    rdi,rbx
    0x21d8e39: mov    rsi,r12
    0x21d8e3c: mov    rdx,rbp
    0x21d8e3f: mov    ecx,eax
    0x21d8e41: call   1e46550 <GameCore::AI::Lists::Handler<int>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d8e46: jmp    21d8ee0
    0x21d8e4b: mov    rdi,QWORD PTR [rsp]
    0x21d8e4f: call   1e43dd0 <GameCore::AI::GlobalAi::GetTechsHandler()@plt>
    0x21d8e54: mov    rbx,rax
    0x21d8e57: mov    rdi,r14
    0x21d8e5a: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8e5f: mov    rbp,rax
    0x21d8e62: mov    rdi,r14
    0x21d8e65: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d8e6a: mov    rdi,rax
    0x21d8e6d: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d8e72: xor    r8d,r8d
    0x21d8e75: mov    rdi,rbx
    0x21d8e78: mov    rsi,r12
    0x21d8e7b: mov    rdx,rbp
    0x21d8e7e: mov    ecx,eax
    0x21d8e80: call   1eac9c0 <GameCore::AI::Lists::Handler<bool>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d8e85: jmp    21d8ee0
    0x21d8e87: mov    rdi,QWORD PTR [rsp]
    0x21d8e8b: call   1f66b80 <GameCore::AI::GlobalAi::GetYieldSensitivityHandler()@plt>
    0x21d8e90: jmp    21d8ea6
    0x21d8e92: mov    rdi,QWORD PTR [rsp]
    0x21d8e96: call   1f92bd0 <GameCore::AI::GlobalAi::GetPseudoYieldBonusHandler()@plt>
    0x21d8e9b: jmp    21d8ea6
    0x21d8e9d: mov    rdi,QWORD PTR [rsp]
    0x21d8ea1: call   1f59070 <GameCore::AI::GlobalAi::GetScoutUseHandler()@plt>
    0x21d8ea6: mov    rbx,rax
    0x21d8ea9: mov    rdi,r14
    0x21d8eac: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8eb1: mov    rbp,rax
    0x21d8eb4: mov    rdi,r14
    0x21d8eb7: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d8ebc: mov    rdi,rax
    0x21d8ebf: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d8ec4: xor    r8d,r8d
    0x21d8ec7: mov    rdi,rbx
    0x21d8eca: mov    rsi,r12
    0x21d8ecd: mov    rdx,rbp
    0x21d8ed0: mov    ecx,eax
    0x21d8ed2: call   1e57d30 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d8ed7: nop    WORD PTR [rax+rax*1+0x0]
    0x21d8ee0: add    r15,0x8
    0x21d8ee4: cmp    r13,r15
    0x21d8ee7: jne    21d8c30
    0x21d8eed: mov    rbx,QWORD PTR [rsp+0x30]
    0x21d8ef2: add    rbx,0x8
    0x21d8ef6: cmp    rbx,QWORD PTR [rsp+0x28]
    0x21d8efb: jne    21d8bf0
    0x21d8f01: cmp    BYTE PTR [rsp+0x14],0x0
    0x21d8f06: je     21d8f7c
    0x21d8f08: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d8f0d: mov    rdi,rax
    0x21d8f10: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21d8f15: mov    ebx,eax
    0x21d8f17: add    ebx,0x14
    0x21d8f1a: mov    rbp,QWORD PTR [rsp+0x8]
    0x21d8f1f: lea    r15,[rbp+0x90]
    0x21d8f26: mov    r14,QWORD PTR [rsp+0x18]
    0x21d8f2b: mov    rdi,r14
    0x21d8f2e: call   1efaf90 <GameCore::Definition::Strategy::GetCollectionIndex() const@plt>
    0x21d8f33: mov    esi,eax
    0x21d8f35: mov    rdi,r15
    0x21d8f38: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d8f3d: mov    DWORD PTR [rax],ebx
    0x21d8f3f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d8f44: mov    rdi,rax
    0x21d8f47: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21d8f4c: lea    rbx,[rax+0x1098]
    0x21d8f53: add    rbp,0x28
    0x21d8f57: mov    rdi,rbp
    0x21d8f5a: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8f5f: mov    rbp,rax
    0x21d8f62: mov    rdi,r14
    0x21d8f65: call   1efaf90 <GameCore::Definition::Strategy::GetCollectionIndex() const@plt>
    0x21d8f6a: mov    ecx,0x1
    0x21d8f6f: mov    rdi,rbx
    0x21d8f72: mov    rsi,rbp
    0x21d8f75: mov    edx,eax
    0x21d8f77: call   1e1c0f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const&, int, bool)@plt>
    0x21d8f7c: add    rsp,0x48
    0x21d8f80: pop    rbx
    0x21d8f81: pop    r12
    0x21d8f83: pop    r13
    0x21d8f85: pop    r14
    0x21d8f87: pop    r15
    0x21d8f89: pop    rbp
    0x21d8f8a: ret
    */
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
    /* XP2 assembly
    0x21d9210: push   rbp
    0x21d9211: push   r15
    0x21d9213: push   r14
    0x21d9215: push   r13
    0x21d9217: push   r12
    0x21d9219: push   rbx
    0x21d921a: sub    rsp,0x48
    0x21d921e: mov    DWORD PTR [rsp+0x14],edx
    0x21d9222: mov    r15,rsi
    0x21d9225: mov    rbp,rdi
    0x21d9228: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d922d: mov    rdi,rax
    0x21d9230: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21d9235: mov    ebx,eax
    0x21d9237: add    ebx,0x14
    0x21d923a: mov    QWORD PTR [rsp+0x8],rbp
    0x21d923f: lea    r14,[rbp+0x90]
    0x21d9246: mov    rdi,r15
    0x21d9249: call   1efaf90 <GameCore::Definition::Strategy::GetCollectionIndex() const@plt>
    0x21d924e: mov    esi,eax
    0x21d9250: mov    rdi,r14
    0x21d9253: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9258: mov    DWORD PTR [rax],ebx
    0x21d925a: mov    QWORD PTR [rsp+0x18],r15
    0x21d925f: mov    rdi,r15
    0x21d9262: call   1f66820 <GameCore::Definition::Strategy::GetYieldCollection() const@plt>
    0x21d9267: mov    rbp,rax
    0x21d926a: mov    rdi,rbp
    0x21d926d: call   1e50dc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::begin() const@plt>
    0x21d9272: mov    rbx,rax
    0x21d9275: mov    rdi,rbp
    0x21d9278: call   1e665d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::end() const@plt>
    0x21d927d: mov    rbp,rax
    0x21d9280: cmp    rbx,rbp
    0x21d9283: je     21d9368
    0x21d9289: mov    rax,QWORD PTR [rsp+0x8]
    0x21d928e: lea    r14,[rax+0xd8]
    0x21d9295: lea    r15,[rax+0xc0]
    0x21d929c: lea    r12,[rsp+0x38]
    0x21d92a1: lea    r13,[rsp+0x40]
    0x21d92a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21d92b0: mov    rdi,QWORD PTR [rbx]
    0x21d92b3: test   rdi,rdi
    0x21d92b6: je     21d935b
    0x21d92bc: call   1e94320 <GameCore::Definition::Strategy_YieldPriority::GetYieldReference() const@plt>
    0x21d92c1: test   rax,rax
    0x21d92c4: je     21d930a
    0x21d92c6: mov    rdi,QWORD PTR [rbx]
    0x21d92c9: call   1ee7a70 <GameCore::Definition::Strategy_YieldPriority::GetPercentageDelta() const@plt>
    0x21d92ce: xorps  xmm0,xmm0
    0x21d92d1: cvtsi2ss xmm0,eax
    0x21d92d5: mulss  xmm0,DWORD PTR [rip+0xc248a7]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21d92dd: mov    rdi,r13
    0x21d92e0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d92e5: mov    rdi,QWORD PTR [rbx]
    0x21d92e8: call   1e94320 <GameCore::Definition::Strategy_YieldPriority::GetYieldReference() const@plt>
    0x21d92ed: mov    rdi,rax
    0x21d92f0: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21d92f5: mov    esi,eax
    0x21d92f7: mov    rdi,r14
    0x21d92fa: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d92ff: mov    rdi,rax
    0x21d9302: mov    rsi,r13
    0x21d9305: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21d930a: mov    rdi,QWORD PTR [rbx]
    0x21d930d: call   1e2e0c0 <GameCore::Definition::Strategy_YieldPriority::GetPseudoYieldReference() const@plt>
    0x21d9312: test   rax,rax
    0x21d9315: je     21d935b
    0x21d9317: mov    rdi,QWORD PTR [rbx]
    0x21d931a: call   1ee7a70 <GameCore::Definition::Strategy_YieldPriority::GetPercentageDelta() const@plt>
    0x21d931f: xorps  xmm0,xmm0
    0x21d9322: cvtsi2ss xmm0,eax
    0x21d9326: mulss  xmm0,DWORD PTR [rip+0xc24856]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21d932e: mov    rdi,r12
    0x21d9331: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d9336: mov    rdi,QWORD PTR [rbx]
    0x21d9339: call   1e2e0c0 <GameCore::Definition::Strategy_YieldPriority::GetPseudoYieldReference() const@plt>
    0x21d933e: mov    rdi,rax
    0x21d9341: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21d9346: mov    esi,eax
    0x21d9348: mov    rdi,r15
    0x21d934b: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9350: mov    rdi,rax
    0x21d9353: mov    rsi,r12
    0x21d9356: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21d935b: add    rbx,0x8
    0x21d935f: cmp    rbp,rbx
    0x21d9362: jne    21d92b0
    0x21d9368: call   1e6ce80 <GameCore::Definitions::GetAiListDefinitions()@plt>
    0x21d936d: mov    QWORD PTR [rsp+0x20],rax
    0x21d9372: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d9377: mov    rdi,rax
    0x21d937a: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21d937f: mov    QWORD PTR [rsp],rax
    0x21d9383: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d9388: call   1e2ed80 <GameCore::Definition::Strategy::GetPriorityCollection() const@plt>
    0x21d938d: mov    r14,rax
    0x21d9390: mov    rdi,r14
    0x21d9393: call   1e5ac90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::begin() const@plt>
    0x21d9398: mov    rbx,rax
    0x21d939b: mov    rdi,r14
    0x21d939e: call   1efe6f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::end() const@plt>
    0x21d93a3: mov    QWORD PTR [rsp+0x28],rax
    0x21d93a8: cmp    rbx,rax
    0x21d93ab: je     21d96e1
    0x21d93b1: mov    rax,QWORD PTR [rsp+0x8]
    0x21d93b6: lea    r14,[rax+0x28]
    0x21d93ba: nop    WORD PTR [rax+rax*1+0x0]
    0x21d93c0: mov    QWORD PTR [rsp+0x30],rbx
    0x21d93c5: mov    rdi,QWORD PTR [rbx]
    0x21d93c8: test   rdi,rdi
    0x21d93cb: je     21d96cd
    0x21d93d1: call   1ef4550 <GameCore::Definition::Strategy_Priority::GetListType() const@plt>
    0x21d93d6: mov    r12,rax
    0x21d93d9: mov    rbx,QWORD PTR [rsp+0x20]
    0x21d93de: mov    rdi,rbx
    0x21d93e1: call   1ec5170 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::begin() const@plt>
    0x21d93e6: mov    r15,rax
    0x21d93e9: mov    rdi,rbx
    0x21d93ec: call   1f30cc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::end() const@plt>
    0x21d93f1: mov    r13,rax
    0x21d93f4: cmp    r15,r13
    0x21d93f7: je     21d96cd
    0x21d93fd: nop    DWORD PTR [rax]
    0x21d9400: mov    rdi,QWORD PTR [r15]
    0x21d9403: call   1e7ac50 <GameCore::Definition::AiList::GetListType() const@plt>
    0x21d9408: mov    rdi,r12
    0x21d940b: mov    rsi,rax
    0x21d940e: call   1fb52f0 <strcmp@plt>
    0x21d9413: test   eax,eax
    0x21d9415: jne    21d96c0
    0x21d941b: mov    rdi,QWORD PTR [r15]
    0x21d941e: call   1eb75a0 <GameCore::Definition::AiList::GetSystem() const@plt>
    0x21d9423: mov    rdi,rax
    0x21d9426: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d942b: cmp    eax,0x14310ae0
    0x21d9430: jle    21d9468
    0x21d9432: cmp    eax,0x54ab82b4
    0x21d9437: jg     21d949e
    0x21d9439: cmp    eax,0x413f7bdd
    0x21d943e: jg     21d9530
    0x21d9444: cmp    eax,0x14310ae1
    0x21d9449: je     21d95a0
    0x21d944f: cmp    eax,0x15ed6580
    0x21d9454: jne    21d96c0
    0x21d945a: mov    rdi,QWORD PTR [rsp]
    0x21d945e: call   1e3ab60 <GameCore::AI::GlobalAi::GetDistrictsHandler()@plt>
    0x21d9463: jmp    21d95eb
    0x21d9468: cmp    eax,0xe501003e
    0x21d946d: jle    21d94cd
    0x21d946f: cmp    eax,0xea560de0
    0x21d9474: jg     21d9554
    0x21d947a: cmp    eax,0xe501003f
    0x21d947f: je     21d9595
    0x21d9485: cmp    eax,0xe9d065dc
    0x21d948a: jne    21d96c0
    0x21d9490: mov    rdi,QWORD PTR [rsp]
    0x21d9494: call   1f3e6c0 <GameCore::AI::GlobalAi::GetCitySettlementHandler()@plt>
    0x21d9499: jmp    21d95eb
    0x21d949e: cmp    eax,0x6ffd0611
    0x21d94a3: jg     21d9575
    0x21d94a9: cmp    eax,0x54ab82b5
    0x21d94ae: je     21d95e2
    0x21d94b4: cmp    eax,0x5a1a2e0d
    0x21d94b9: jne    21d96c0
    0x21d94bf: mov    rdi,QWORD PTR [rsp]
    0x21d94c3: call   1f26370 <GameCore::AI::GlobalAi::GetProjectsHandler()@plt>
    0x21d94c8: jmp    21d95eb
    0x21d94cd: cmp    eax,0xab05df1f
    0x21d94d2: je     21d9624
    0x21d94d8: cmp    eax,0xd1258a11
    0x21d94dd: je     21d9663
    0x21d94e3: cmp    eax,0xd83be4e8
    0x21d94e8: jne    21d96c0
    0x21d94ee: mov    rdi,QWORD PTR [rsp]
    0x21d94f2: call   1ebdcd0 <GameCore::AI::GlobalAi::GetCitySiteHandler()@plt>
    0x21d94f7: mov    rbx,rax
    0x21d94fa: mov    rdi,r14
    0x21d94fd: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d9502: mov    rbp,rax
    0x21d9505: mov    rdi,r14
    0x21d9508: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d950d: mov    rdi,rax
    0x21d9510: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d9515: mov    r8d,0x1
    0x21d951b: mov    rdi,rbx
    0x21d951e: mov    rsi,r12
    0x21d9521: mov    rdx,rbp
    0x21d9524: mov    ecx,eax
    0x21d9526: call   1efc120 <GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d952b: jmp    21d96c0
    0x21d9530: cmp    eax,0x413f7bde
    0x21d9535: je     21d966e
    0x21d953b: cmp    eax,0x51650bec
    0x21d9540: jne    21d96c0
    0x21d9546: mov    rdi,QWORD PTR [rsp]
    0x21d954a: call   1e02760 <GameCore::AI::GlobalAi::GetOperationsHandler()@plt>
    0x21d954f: jmp    21d95eb
    0x21d9554: cmp    eax,0xea560de1
    0x21d9559: je     21d9679
    0x21d955f: cmp    eax,0x751ffb9
    0x21d9564: jne    21d96c0
    0x21d956a: mov    rdi,QWORD PTR [rsp]
    0x21d956e: call   1f50270 <GameCore::AI::GlobalAi::GetCommemorationsHandler()@plt>
    0x21d9573: jmp    21d95eb
    0x21d9575: cmp    eax,0x6ffd0612
    0x21d957a: je     21d9595
    0x21d957c: cmp    eax,0x7436a90f
    0x21d9581: jne    21d96c0
    0x21d9587: mov    rdi,QWORD PTR [rsp]
    0x21d958b: call   1e6bca0 <GameCore::AI::GlobalAi::GetYieldBonusHandler()@plt>
    0x21d9590: jmp    21d9682
    0x21d9595: mov    rdi,QWORD PTR [rsp]
    0x21d9599: call   1f33310 <GameCore::AI::GlobalAi::GetAgendaHandler()@plt>
    0x21d959e: jmp    21d95eb
    0x21d95a0: mov    rdi,QWORD PTR [rsp]
    0x21d95a4: call   1e37810 <GameCore::AI::GlobalAi::GetTriggeredTreesHandler()@plt>
    0x21d95a9: mov    rbx,rax
    0x21d95ac: mov    rdi,r14
    0x21d95af: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d95b4: mov    rbp,rax
    0x21d95b7: mov    rdi,r14
    0x21d95ba: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d95bf: mov    rdi,rax
    0x21d95c2: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d95c7: mov    r8d,0x1
    0x21d95cd: mov    rdi,rbx
    0x21d95d0: mov    rsi,r12
    0x21d95d3: mov    rdx,rbp
    0x21d95d6: mov    ecx,eax
    0x21d95d8: call   1e64e40 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d95dd: jmp    21d96c0
    0x21d95e2: mov    rdi,QWORD PTR [rsp]
    0x21d95e6: call   1eb74a0 <GameCore::AI::GlobalAi::GetDiploActionHandler()@plt>
    0x21d95eb: mov    rbx,rax
    0x21d95ee: mov    rdi,r14
    0x21d95f1: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d95f6: mov    rbp,rax
    0x21d95f9: mov    rdi,r14
    0x21d95fc: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d9601: mov    rdi,rax
    0x21d9604: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d9609: mov    r8d,0x1
    0x21d960f: mov    rdi,rbx
    0x21d9612: mov    rsi,r12
    0x21d9615: mov    rdx,rbp
    0x21d9618: mov    ecx,eax
    0x21d961a: call   1e46550 <GameCore::AI::Lists::Handler<int>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d961f: jmp    21d96c0
    0x21d9624: mov    rdi,QWORD PTR [rsp]
    0x21d9628: call   1e43dd0 <GameCore::AI::GlobalAi::GetTechsHandler()@plt>
    0x21d962d: mov    rbx,rax
    0x21d9630: mov    rdi,r14
    0x21d9633: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d9638: mov    rbp,rax
    0x21d963b: mov    rdi,r14
    0x21d963e: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d9643: mov    rdi,rax
    0x21d9646: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d964b: mov    r8d,0x1
    0x21d9651: mov    rdi,rbx
    0x21d9654: mov    rsi,r12
    0x21d9657: mov    rdx,rbp
    0x21d965a: mov    ecx,eax
    0x21d965c: call   1eac9c0 <GameCore::AI::Lists::Handler<bool>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d9661: jmp    21d96c0
    0x21d9663: mov    rdi,QWORD PTR [rsp]
    0x21d9667: call   1f66b80 <GameCore::AI::GlobalAi::GetYieldSensitivityHandler()@plt>
    0x21d966c: jmp    21d9682
    0x21d966e: mov    rdi,QWORD PTR [rsp]
    0x21d9672: call   1f92bd0 <GameCore::AI::GlobalAi::GetPseudoYieldBonusHandler()@plt>
    0x21d9677: jmp    21d9682
    0x21d9679: mov    rdi,QWORD PTR [rsp]
    0x21d967d: call   1f59070 <GameCore::AI::GlobalAi::GetScoutUseHandler()@plt>
    0x21d9682: mov    rbx,rax
    0x21d9685: mov    rdi,r14
    0x21d9688: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d968d: mov    rbp,rax
    0x21d9690: mov    rdi,r14
    0x21d9693: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d9698: mov    rdi,rax
    0x21d969b: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d96a0: mov    r8d,0x1
    0x21d96a6: mov    rdi,rbx
    0x21d96a9: mov    rsi,r12
    0x21d96ac: mov    rdx,rbp
    0x21d96af: mov    ecx,eax
    0x21d96b1: call   1e57d30 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d96b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21d96c0: add    r15,0x8
    0x21d96c4: cmp    r13,r15
    0x21d96c7: jne    21d9400
    0x21d96cd: mov    rbx,QWORD PTR [rsp+0x30]
    0x21d96d2: add    rbx,0x8
    0x21d96d6: cmp    rbx,QWORD PTR [rsp+0x28]
    0x21d96db: jne    21d93c0
    0x21d96e1: cmp    BYTE PTR [rsp+0x14],0x0
    0x21d96e6: je     21d9726
    0x21d96e8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d96ed: mov    rdi,rax
    0x21d96f0: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21d96f5: lea    rbx,[rax+0x1098]
    0x21d96fc: mov    rdi,QWORD PTR [rsp+0x8]
    0x21d9701: add    rdi,0x28
    0x21d9705: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d970a: mov    rbp,rax
    0x21d970d: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d9712: call   1efaf90 <GameCore::Definition::Strategy::GetCollectionIndex() const@plt>
    0x21d9717: xor    ecx,ecx
    0x21d9719: mov    rdi,rbx
    0x21d971c: mov    rsi,rbp
    0x21d971f: mov    edx,eax
    0x21d9721: call   1e1c0f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const&, int, bool)@plt>
    0x21d9726: add    rsp,0x48
    0x21d972a: pop    rbx
    0x21d972b: pop    r12
    0x21d972d: pop    r13
    0x21d972f: pop    r14
    0x21d9731: pop    r15
    0x21d9733: pop    rbp
    0x21d9734: ret
    */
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

// XP2 pending 0x21d9e40
void VictoryStrategy::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x21d9e40: push   rbp
    0x21d9e41: push   r15
    0x21d9e43: push   r14
    0x21d9e45: push   rbx
    0x21d9e46: push   rax
    0x21d9e47: mov    r14d,esi
    0x21d9e4a: mov    rbx,rdi
    0x21d9e4d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d9e52: mov    rdi,rax
    0x21d9e55: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21d9e5a: mov    rdi,rax
    0x21d9e5d: call   1f320f0 <GameCore::AI::GlobalAi::GetVictoryStrategyHandler()@plt>
    0x21d9e62: mov    rbp,rax
    0x21d9e65: lea    r15,[rbx+0xa8]
    0x21d9e6c: add    rbx,0x28
    0x21d9e70: mov    rdi,rbx
    0x21d9e73: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d9e78: mov    rdi,rax
    0x21d9e7b: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d9e80: mov    rdi,rbp
    0x21d9e83: mov    rsi,r15
    0x21d9e86: mov    edx,r14d
    0x21d9e89: mov    ecx,eax
    0x21d9e8b: add    rsp,0x8
    0x21d9e8f: pop    rbx
    0x21d9e90: pop    r14
    0x21d9e92: pop    r15
    0x21d9e94: pop    rbp
    0x21d9e95: jmp    1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    */
    xp2::unimplemented(0x21d9e40);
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
